#ifndef SPLITTING_H
#define SPLITTING_H

#include <algorithm>
#include <iterator>
#include <utility>

#include "Grades.h"
#include "Person.h"
#include "Processing.h"

// Different ways to divide students into "failed" and "passed".
//
// Strategy 1 functions take (students, method, failed, passed): every student is
// copied to one of two new containers and `students` is not changed.
//
// Strategy 2 functions take (students, method, failed): failed students are moved
// to `failed` and removed, so only passed students stay in `students`.
//
// `failed` and `passed` must be empty when a function is called.

const double kPassMark = 5.0;

struct IsFailed {
    Method method;
    bool operator()(const Person& person) const { return person.finalPoints(method) < kPassMark; }
};

struct IsPassed {
    Method method;
    bool operator()(const Person& person) const { return !(person.finalPoints(method) < kPassMark); }
};

// ---------- Strategy 1: copy to two new containers ----------

// Hand-written loop, the same as in v0.25.
template <typename Container>
void copyWithLoop(const Container& students, Method method, Container& failed, Container& passed) {
    for (const Person& person : students) {
        if (person.finalPoints(method) < kPassMark)
            failed.push_back(person);
        else
            passed.push_back(person);
    }
}

// std::remove_copy_if copies everything except the elements that match.
template <typename Container>
void copyWithRemoveCopyIf(const Container& students, Method method, Container& failed,
                          Container& passed) {
    std::remove_copy_if(students.begin(), students.end(), std::back_inserter(failed), IsPassed{method});
    std::remove_copy_if(students.begin(), students.end(), std::back_inserter(passed), IsFailed{method});
}

// Only for students sorted by final points (highest first): everyone after the
// first failed student has failed too.
template <typename Container>
void copyWithFindIf(const Container& students, Method method, Container& failed, Container& passed) {
    auto firstFailed = std::find_if(students.begin(), students.end(), IsFailed{method});
    std::copy(students.begin(), firstFailed, std::back_inserter(passed));
    std::copy(firstFailed, students.end(), std::back_inserter(failed));
}

// ---------- Strategy 2: move failed students out of the base container ----------

// Hand-written loop with one erase() per failed student. Each erase() is O(1) for
// std::list, but O(n) for std::vector and std::deque, so there the loop is O(n^2).
template <typename Container>
void moveWithEraseLoop(Container& students, Method method, Container& failed) {
    for (auto it = students.begin(); it != students.end();) {
        if (it->finalPoints(method) < kPassMark) {
            failed.push_back(std::move(*it));
            it = students.erase(it);
        } else {
            ++it;
        }
    }
}

// Moves the range [firstFailed, end) to `failed` and shrinks `students` once.
template <typename Container>
void moveTail(Container& students, typename Container::iterator firstFailed, Container& failed) {
    if constexpr (IsList<Container>::value) {
        // A list can hand over its nodes without touching the students.
        failed.splice(failed.end(), students, firstFailed, students.end());
    } else {
        failed.assign(std::make_move_iterator(firstFailed), std::make_move_iterator(students.end()));
        students.erase(firstFailed, students.end());
    }
}

// Copies failed students out, then closes the gaps with the erase-remove idiom.
template <typename Container>
void moveWithRemoveIf(Container& students, Method method, Container& failed) {
    std::remove_copy_if(students.begin(), students.end(), std::back_inserter(failed), IsPassed{method});
    students.erase(std::remove_if(students.begin(), students.end(), IsFailed{method}), students.end());
}

// Works for students in any order, but does not keep that order.
// Students that are already sorted by final points stay sorted.
template <typename Container>
void moveWithPartition(Container& students, Method method, Container& failed) {
    moveTail(students, std::partition(students.begin(), students.end(), IsPassed{method}), failed);
}

// The same, but always keeps the order inside both groups.
template <typename Container>
void moveWithStablePartition(Container& students, Method method, Container& failed) {
    moveTail(students, std::stable_partition(students.begin(), students.end(), IsPassed{method}), failed);
}

// Only for students sorted by final points (highest first).
template <typename Container>
void moveWithFindIf(Container& students, Method method, Container& failed) {
    moveTail(students, std::find_if(students.begin(), students.end(), IsFailed{method}), failed);
}

#endif
