#ifndef GRADES_H
#define GRADES_H

#include <vector>

enum class Method { Average, Median };

// Students with lower final points have failed.
const double kPassMark = 5.0;

// Both throw std::domain_error when there are no values.
double average(const std::vector<int>& values);
double median(std::vector<int> values);

// Random result from 1 to 10, seeded with the current time.
int randomResult();

#endif
