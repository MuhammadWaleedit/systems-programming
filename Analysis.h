#ifndef ANALYSIS_H
#define ANALYSIS_H

// Creates the test files data/students1000.txt ... data/students10000000.txt.
void generateTestFiles();

// Read, sort, split and write times for the chosen containers and strategies.
void performanceAnalysis();

// Split times of the <algorithm> versions, for std::vector.
void compareAlgorithms();

#endif
