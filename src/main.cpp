#include <iomanip>
#include <iostream>
#include <new>
#include <stdexcept>
#include <string>
#include <vector>

#include "Analysis.h"
#include "FileIO.h"
#include "Grades.h"
#include "Input.h"
#include "Person.h"
#include "Processing.h"

namespace {
void sortForPrinting(std::vector<Person>& students) {
    std::string answer;
    while (answer != "n" && answer != "s") {
        std::cout << "Sort by (n)ame or (s)urname? ";
        if (!(std::cin >> answer)) throw std::runtime_error("Input ended unexpectedly");
    }
    if (answer == "n")
        sortByName(students);
    else
        sortBySurname(students);
}

// Output with one final points column, for the chosen method.
void printOneMethod(const std::vector<Person>& students, Method method) {
    std::string header = method == Method::Average ? "Final_Point(Aver.)" : "Final_Point(Med.)";
    std::cout << "\n" << std::left << std::setw(15) << "Name"
              << std::setw(15) << "Surname"
              << std::right << std::setw(18) << header << "\n";
    std::cout << std::string(48, '-') << "\n";
    for (const Person& person : students) {
        std::cout << std::left << std::setw(15) << person.firstName()
                  << std::setw(15) << person.lastName()
                  << std::right << std::fixed << std::setprecision(2)
                  << std::setw(18) << person.finalPoints(method) << "\n";
    }
}

// Output with both final points columns.
void printBothMethods(const std::vector<Person>& students) {
    std::cout << "\n" << std::left << std::setw(15) << "Name"
              << std::setw(15) << "Surname"
              << std::right << std::setw(14) << "Final (Avg.)" << " |"
              << std::setw(13) << "Final (Med.)" << "\n";
    std::cout << std::string(59, '-') << "\n";
    for (const Person& person : students) std::cout << person << "\n";
}

void enterStudents(bool randomResults) {
    std::vector<Person> students;
    do {
        std::cout << "\nStudent " << students.size() + 1 << "\n";
        if (randomResults) {
            students.push_back(generatePerson());
        } else {
            Person person;
            std::cin >> person;
            students.push_back(person);
        }
    } while (askYesNo("Add another student?"));

    Method method = askMethod();
    sortForPrinting(students);
    printOneMethod(students, method);
}

void readAndPrint() {
    std::string fileName = askFileName("Students.txt");
    size_t skipped = 0;
    std::vector<Person> students = readStudents<std::vector<Person>>(fileName, skipped);
    if (skipped > 0) std::cout << "Skipped " << skipped << " invalid line(s).\n";
    if (students.empty()) throw std::runtime_error("No students found in " + fileName);
    sortForPrinting(students);
    printBothMethods(students);
}
}  // namespace

int main() {
    while (true) {
        std::cout << "\n1 - enter all data manually\n"
                  << "2 - enter names, generate homework and exam results randomly\n"
                  << "3 - read data from file and print it\n"
                  << "4 - generate test files (1 000 ... 10 000 000 students)\n"
                  << "5 - performance analysis by container and splitting strategy\n"
                  << "6 - compare <algorithm> versions of the split (std::vector)\n"
                  << "0 - exit\n"
                  << "Choice: ";
        try {
            int choice = readNumber(std::cin, 0, 6);
            switch (choice) {
                case 0: return 0;
                case 1: enterStudents(false); break;
                case 2: enterStudents(true); break;
                case 3: readAndPrint(); break;
                case 4: generateTestFiles(); break;
                case 5: performanceAnalysis(); break;
                case 6: compareAlgorithms(); break;
            }
        } catch (const std::bad_alloc&) {
            std::cout << "Error: not enough memory.\n";
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
            if (!std::cin) return 1;  // input ended, nothing more to do
        }
    }
}
