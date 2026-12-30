#include "Person.h"

#include <stdexcept>
#include <utility>

namespace {
void checkResult(int result) {
    if (result < 1 || result > 10)
        throw std::out_of_range("Result " + std::to_string(result) + " is not in range 1-10");
}
}  // namespace

Person::Person() : exam_(0), finalAverage_(0.0), finalMedian_(0.0) {}

Person::Person(std::string firstName, std::string lastName, std::vector<int> homework, int exam)
    : firstName_(std::move(firstName)), lastName_(std::move(lastName)),
      homework_(std::move(homework)), exam_(exam), finalAverage_(0.0), finalMedian_(0.0) {
    if (homework_.empty())
        throw std::invalid_argument("Student " + firstName_ + " " + lastName_ + " has no homework results");
    for (int result : homework_) checkResult(result);
    checkResult(exam_);
    calculateFinal();
}

Person::Person(const Person& other)
    : firstName_(other.firstName_), lastName_(other.lastName_),
      homework_(other.homework_), exam_(other.exam_),
      finalAverage_(other.finalAverage_), finalMedian_(other.finalMedian_) {}

Person& Person::operator=(const Person& other) {
    if (this == &other) return *this;
    firstName_ = other.firstName_;
    lastName_ = other.lastName_;
    homework_ = other.homework_;
    exam_ = other.exam_;
    finalAverage_ = other.finalAverage_;
    finalMedian_ = other.finalMedian_;
    return *this;
}

Person::~Person() { homework_.clear(); }

Person::Person(Person&& other) noexcept
    : firstName_(std::move(other.firstName_)), lastName_(std::move(other.lastName_)),
      homework_(std::move(other.homework_)), exam_(other.exam_),
      finalAverage_(other.finalAverage_), finalMedian_(other.finalMedian_) {}

Person& Person::operator=(Person&& other) noexcept {
    if (this == &other) return *this;
    firstName_ = std::move(other.firstName_);
    lastName_ = std::move(other.lastName_);
    homework_ = std::move(other.homework_);
    exam_ = other.exam_;
    finalAverage_ = other.finalAverage_;
    finalMedian_ = other.finalMedian_;
    return *this;
}

void Person::calculateFinal() {
    finalAverage_ = 0.4 * average(homework_) + 0.6 * exam_;
    finalMedian_ = 0.4 * median(homework_) + 0.6 * exam_;
}
