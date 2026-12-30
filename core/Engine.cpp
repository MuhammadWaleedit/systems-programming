#include "Engine.h"

#include <algorithm>
#include <cstdio>
#include <deque>
#include <list>
#include <stdexcept>

#include "FileIO.h"
#include "Grades.h"
#include "Person.h"
#include "Processing.h"
#include "Splitting.h"
#include "Timer.h"

struct Engine::Data {
    std::vector<Person> students;  // always sorted by `order`
    Method method = Method::Average;
    Order order = Order::Surname;

    void sort() {
        switch (order) {
            case Order::Name: sortByName(students); break;
            case Order::Surname: sortBySurname(students); break;
            case Order::FinalPoints: sortByFinal(students, method); break;
        }
    }

    bool isVisible(const Person& person, View view) const {
        return view == View::All || IsFailed{method}(person) == (view == View::Failed);
    }
};

namespace {
// Erasing one by one from std::vector and std::deque is O(n^2), so larger
// amounts of students are not measured.
const size_t kEraseLoopLimit = 20000;

void addReportLine(std::string& report, const std::string& container, const char* strategy,
                   const std::string& result) {
    char line[128];
    std::snprintf(line, sizeof(line), "%-14s%-32s%14s\n", container.c_str(), strategy, result.c_str());
    report += line;
}

std::string formatSeconds(double seconds) {
    char text[32];
    std::snprintf(text, sizeof(text), "%.5f s", seconds);
    return text;
}

template <typename Container>
void measureContainer(const std::vector<Person>& source, Method method, std::string& report) {
    const std::string name = containerName<Container>();
    Timer timer;
    {
        Container students(source.begin(), source.end()), failed, passed;
        timer.reset();
        copyWithLoop(students, method, failed, passed);
        addReportLine(report, name, "1: copy to two containers", formatSeconds(timer.elapsed()));
    }
    if (IsList<Container>::value || source.size() <= kEraseLoopLimit) {
        Container students(source.begin(), source.end()), failed;
        timer.reset();
        moveWithEraseLoop(students, method, failed);
        addReportLine(report, name, "2: erase one by one", formatSeconds(timer.elapsed()));
    } else {
        addReportLine(report, name, "2: erase one by one", "too slow");
    }
    {
        Container students(source.begin(), source.end()), failed;
        timer.reset();
        moveWithPartition(students, method, failed);
        addReportLine(report, name, "2 with std::partition", formatSeconds(timer.elapsed()));
    }
}
}  // namespace

Engine::Engine() : data_(new Data) {}
Engine::~Engine() = default;

size_t Engine::load(const std::wstring& fileName) {
    size_t skipped = 0;
    std::vector<Person> students = readStudents<std::vector<Person>>(fileName, skipped);
    if (students.empty()) throw std::runtime_error("No students were found in this file.");
    data_->students = std::move(students);
    data_->sort();
    return skipped;
}

void Engine::add(const std::string& firstName, const std::string& lastName,
                 const std::vector<int>& homework, int exam) {
    // Files separate columns with spaces, so a name must be one word.
    const char* spaces = " \t\r\n";
    if (firstName.empty() || lastName.empty() ||
        firstName.find_first_of(spaces) != std::string::npos ||
        lastName.find_first_of(spaces) != std::string::npos)
        throw std::invalid_argument("Name and surname must be one word each.");
    data_->students.emplace_back(firstName, lastName, homework, exam);
    data_->sort();
}

void Engine::setMedian(bool median) {
    data_->method = median ? Method::Median : Method::Average;
    data_->sort();
}

void Engine::setOrder(Order order) {
    data_->order = order;
    data_->sort();
}

size_t Engine::count(View view) const {
    return std::count_if(data_->students.begin(), data_->students.end(),
                         [&](const Person& person) { return data_->isVisible(person, view); });
}

std::string Engine::table(View view, size_t maxStudents) const {
    std::string text = outputHeader(data_->method);
    size_t shown = 0;
    for (const Person& person : data_->students) {
        if (shown == maxStudents) break;
        if (!data_->isVisible(person, view)) continue;
        appendOutputLine(text, person, data_->method);
        ++shown;
    }
    return text;
}

void Engine::save(const std::wstring& fileName, View view) const {
    writeStudents(fileName, data_->students, data_->method,
                  [&](const Person& person) { return data_->isVisible(person, view); });
}

std::string Engine::speedReport() const {
    if (data_->students.empty()) throw std::runtime_error("Open a data file first.");
    std::vector<Person> sorted = data_->students;
    sortByFinal(sorted, data_->method);

    std::string report = "Splitting " + std::to_string(sorted.size()) +
                         " students into passed and failed\n\n";
    addReportLine(report, "Container", "Strategy", "Time");
    report += std::string(60, '-') + "\n";
    measureContainer<std::vector<Person>>(sorted, data_->method, report);
    measureContainer<std::list<Person>>(sorted, data_->method, report);
    measureContainer<std::deque<Person>>(sorted, data_->method, report);
    return report;
}

void Engine::generateFile(const std::wstring& fileName, size_t count, int homeworkCount) {
    generateStudentFile(fileName, count, homeworkCount);
}

int Engine::randomResult() { return ::randomResult(); }
