#include "Analysis.h"

#include <algorithm>
#include <deque>
#include <filesystem>
#include <functional>
#include <iomanip>
#include <iostream>
#include <list>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "FileIO.h"
#include "Grades.h"
#include "Input.h"
#include "Person.h"
#include "Processing.h"
#include "Splitting.h"
#include "Timer.h"

namespace {
const std::string kDataFolder = "data";
const std::vector<size_t> kTestSizes = {1000, 10000, 100000, 1000000, 10000000};
const int kGeneratedHomeworkCount = 7;

// The erase() loop is O(n^2) for std::vector and std::deque: 10x more students
// take about 100x longer, so larger files are skipped.
const size_t kEraseLoopLimit = 100000;

const int kRepeats = 3;  // compareAlgorithms() reports the best of 3 runs

enum class Strategy { CopyToTwo = 1, EraseLoop = 2, Optimized = 3 };

std::string strategyName(Strategy strategy) {
    switch (strategy) {
        case Strategy::CopyToTwo: return "1";
        case Strategy::EraseLoop: return "2";
        case Strategy::Optimized: return "2 + partition";
    }
    return "";
}

std::string testFileName(size_t size) {
    return kDataFolder + "/students" + std::to_string(size) + ".txt";
}

// "data/students1000.txt" -> "data/students1000_failed.txt"
std::string outputFileName(const std::string& inputName, const std::string& suffix) {
    std::string base = inputName;
    size_t dot = base.rfind('.');
    if (dot != std::string::npos) base = base.substr(0, dot);
    return base + "_" + suffix + ".txt";
}

// Returns the test sizes up to the one chosen by the user.
std::vector<size_t> askTestSizes() {
    std::cout << "Largest file to test:";
    for (size_t i = 0; i < kTestSizes.size(); ++i)
        std::cout << (i == 0 ? " " : ", ") << i + 1 << " - " << kTestSizes[i];
    std::cout << ": ";
    int count = readNumber(std::cin, 1, static_cast<int>(kTestSizes.size()));
    return std::vector<size_t>(kTestSizes.begin(), kTestSizes.begin() + count);
}

struct Timings {
    std::string container, strategy;
    size_t records = 0;
    double read = 0, sort = 0, split = 0, write = 0, total = 0;
    double memory = 0;  // MB used by all containers after the split
};

template <typename Container>
Timings analyseFile(const std::string& fileName, Method method, Strategy strategy) {
    Timings t;
    t.container = containerName<Container>();
    t.strategy = strategyName(strategy);
    Timer step;

    size_t skipped = 0;
    Container students = readStudents<Container>(fileName, skipped);
    t.read = step.elapsed();
    t.records = students.size();

    step.reset();
    sortByFinal(students, method);
    t.sort = step.elapsed();

    step.reset();
    Container failed, passed;
    switch (strategy) {
        case Strategy::CopyToTwo: copyWithLoop(students, method, failed, passed); break;
        case Strategy::EraseLoop: moveWithEraseLoop(students, method, failed); break;
        case Strategy::Optimized: moveWithPartition(students, method, failed); break;
    }
    t.split = step.elapsed();

    t.memory = memoryMB(students) + memoryMB(failed) + memoryMB(passed);

    // With strategy 2 the passed students are the ones left in the base container.
    const Container& passedStudents = strategy == Strategy::CopyToTwo ? passed : students;
    step.reset();
    writeStudents(outputFileName(fileName, "failed"), failed, method);
    writeStudents(outputFileName(fileName, "passed"), passedStudents, method);
    t.write = step.elapsed();

    t.total = t.read + t.sort + t.split + t.write;

    std::cout << "\n" << t.container << ", strategy " << t.strategy << ": " << fileName
              << " (" << t.records << " records";
    if (skipped > 0) std::cout << ", " << skipped << " invalid lines skipped";
    std::cout << ")\n" << std::right << std::fixed << std::setprecision(4)
              << "  Read from file:   " << t.read << " s\n"
              << "  Sort:             " << t.sort << " s\n"
              << "  Split:            " << t.split << " s  (failed " << failed.size()
              << ", passed " << passedStudents.size() << ")\n"
              << "  Write both files: " << t.write << " s\n"
              << "  Total:            " << t.total << " s\n"
              << std::setprecision(1)
              << "  Memory:           " << t.memory << " MB\n";
    return t;
}

template <typename Container>
void analyseContainer(const std::vector<size_t>& sizes, const std::vector<Strategy>& strategies,
                      Method method, std::vector<Timings>& results) {
    for (Strategy strategy : strategies) {
        for (size_t size : sizes) {
            if (strategy == Strategy::EraseLoop && !IsList<Container>::value && size > kEraseLoopLimit) {
                std::cout << "\n" << containerName<Container>() << ", strategy 2: " << size
                          << " records skipped, erasing one by one would take too long.\n";
                continue;
            }
            try {
                results.push_back(analyseFile<Container>(testFileName(size), method, strategy));
            } catch (const std::runtime_error& e) {
                std::cout << "\n" << e.what() << " - generate the test files first (option 4).\n";
            }
        }
    }
}

using Students = std::vector<Person>;

struct SplitVersion {
    std::string strategy, name;
    bool needsSorted;
    std::function<void(Students&, Method, Students& failed, Students& passed)> split;
};

// Wraps a strategy 2 function, which has no `passed` container.
template <typename Function>
auto strategy2(Function function) {
    return [function](Students& students, Method method, Students& failed, Students&) {
        function(students, method, failed);
    };
}

std::vector<SplitVersion> splitVersions() {
    return {
        {"1", "loop + push_back", false, copyWithLoop<Students>},
        {"1", "std::remove_copy_if x2", false, copyWithRemoveCopyIf<Students>},
        {"1", "std::find_if + std::copy", true, copyWithFindIf<Students>},
        {"2", "loop + erase", false, strategy2(moveWithEraseLoop<Students>)},
        {"2", "std::remove_copy_if + std::remove_if", false, strategy2(moveWithRemoveIf<Students>)},
        {"2", "std::stable_partition", false, strategy2(moveWithStablePartition<Students>)},
        {"2", "std::partition", false, strategy2(moveWithPartition<Students>)},
        {"2", "std::find_if", true, strategy2(moveWithFindIf<Students>)},
    };
}

// Best split time in seconds. Copying the original students is not included.
double measureSplit(const Students& original, Method method, const SplitVersion& version, int repeats) {
    double best = 0;
    for (int i = 0; i < repeats; ++i) {
        Students students = original;
        Students failed, passed;
        Timer timer;
        version.split(students, method, failed, passed);
        double time = timer.elapsed();
        if (i == 0 || time < best) best = time;
    }
    return best;
}

std::string formatTime(double seconds) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(5) << seconds;
    return out.str();
}
}  // namespace

void generateTestFiles() {
    std::filesystem::create_directories(kDataFolder);
    for (size_t size : kTestSizes) {
        Timer timer;
        generateStudentFile(testFileName(size), size, kGeneratedHomeworkCount);
        std::cout << std::left << std::setw(32) << testFileName(size)
                  << "generated in " << std::fixed << std::setprecision(4)
                  << timer.elapsed() << " s\n";
    }
}

void performanceAnalysis() {
    std::cout << "Container: 1 - std::vector, 2 - std::list, 3 - std::deque, 4 - all three: ";
    int container = readNumber(std::cin, 1, 4);
    std::cout << "Splitting strategy:\n"
              << "  1 - copy students to two new containers\n"
              << "  2 - move failed students to one new container, erase them one by one\n"
              << "  3 - strategy 2 optimized with std::partition\n"
              << "  4 - all of them\n"
              << "Choice: ";
    int choice = readNumber(std::cin, 1, 4);
    std::vector<size_t> sizes = askTestSizes();
    Method method = askMethod();

    std::vector<Strategy> strategies = {Strategy::CopyToTwo, Strategy::EraseLoop, Strategy::Optimized};
    if (choice != 4) strategies = {static_cast<Strategy>(choice)};

    std::vector<Timings> results;
    if (container == 1 || container == 4)
        analyseContainer<std::vector<Person>>(sizes, strategies, method, results);
    if (container == 2 || container == 4)
        analyseContainer<std::list<Person>>(sizes, strategies, method, results);
    if (container == 3 || container == 4)
        analyseContainer<std::deque<Person>>(sizes, strategies, method, results);

    // Summary table (Markdown), ready to paste into README.
    std::cout << "\n| Container | Strategy | Records | Read (s) | Sort (s) | Split (s) | Write (s) | Total (s) | Memory (MB) |\n"
              << "|---|---|---:|---:|---:|---:|---:|---:|---:|\n";
    for (const Timings& t : results) {
        std::cout << std::fixed << std::setprecision(4)
                  << "| " << t.container << " | " << t.strategy << " | " << t.records
                  << " | " << t.read << " | " << t.sort << " | " << t.split << " | " << t.write
                  << " | " << t.total << " | " << std::setprecision(1) << t.memory << " |\n";
    }
}

void compareAlgorithms() {
    std::vector<size_t> sizes = askTestSizes();
    Method method = askMethod();

    // Summary table (Markdown), ready to paste into README.
    std::cout << "\nSplit time of std::vector, best of " << kRepeats << " runs.\n\n"
              << "| Records | Strategy | Implementation | Students in file order (s) | Students sorted by final points (s) |\n"
              << "|---:|---|---|---:|---:|\n";
    for (size_t size : sizes) {
        size_t skipped = 0;
        Students students = readStudents<Students>(testFileName(size), skipped);

        std::vector<SplitVersion> versions = splitVersions();
        std::vector<std::string> unsortedTimes, sortedTimes;
        for (bool sorted : {false, true}) {
            if (sorted) sortByFinal(students, method);
            for (const SplitVersion& version : versions) {
                bool eraseLoop = version.name == "loop + erase";
                std::string time = "-";
                if (!(version.needsSorted && !sorted) && !(eraseLoop && size > kEraseLoopLimit))
                    time = formatTime(measureSplit(students, method, version, kRepeats));
                (sorted ? sortedTimes : unsortedTimes).push_back(time);
            }
        }
        for (size_t i = 0; i < versions.size(); ++i) {
            std::cout << "| " << size << " | " << versions[i].strategy << " | " << versions[i].name
                      << " | " << unsortedTimes[i] << " | " << sortedTimes[i] << " |\n";
        }
        std::cout << std::flush;
    }
    std::cout << "\n\"-\": the version needs sorted students, or erasing one by one would take too long.\n";
}
