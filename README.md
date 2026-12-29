# Student Final Points Calculator

A C++ console application that collects students' homework and exam results,
calculates each student's final points and splits students into "failed" and
"passed". It also measures how fast this works with different containers.

## Formula

Final points are calculated from the homework results (average **or** median,
chosen by the user) and the exam result:

```
Final points = 0.4 * (Average of HW | Median of HW) + 0.6 * Exam
```

All results use a 10-point grading scale.

## Usage guide

### 1. Requirements

- A C++17 compiler (g++ 8 or newer, clang 9 or newer, or Visual Studio 2019).
- `make` on Unix, or CMake 3.16 or newer on any OS.
- For the 10 000 000 record test: about 2.5 GB of free disk space and 4-6 GB of free RAM.

### 2. Build and start

Unix (Linux, macOS), with the `Makefile`:

```
make          # builds ./final_points
./final_points
```

`make run` builds and starts the program, `make clean` removes everything the
build created.

Any OS (Windows, Linux, macOS), with `CMakeLists.txt`:

```
cmake -S . -B build
cmake --build build --config Release
```

Then start `./build/final_points` (Linux, macOS), `build\final_points.exe`
(MinGW) or `build\Release\final_points.exe` (Visual Studio).

Start the program from the project folder: it looks for `Students.txt` and the
`data/` folder in the current folder.

### 3. Menu

```
1 - enter all data manually
2 - enter names, generate homework and exam results randomly
3 - read data from file and print it
4 - generate test files (1 000 ... 10 000 000 students)
5 - performance analysis by container and splitting strategy
6 - compare <algorithm> versions of the split (std::vector)
0 - exit
```

- **Calculate final points of a few students:** choose `1` or `2`, enter the
  students, then choose average or median and how to sort.
- **Read students from a file:** choose `3` and enter a file name, or `-` for
  `Students.txt` (the format is described in [v0.1](#v01)).
- **Repeat the speed analysis:**
  1. Choose `4` once to create the test files in `data/`.
  2. Choose `5`, then the container, the splitting strategy, the largest file to
     test, and average or median. The two groups are written to
     `data/studentsN_failed.txt` and `data/studentsN_passed.txt`, and a summary
     table is printed at the end.
  3. Choose `6` to compare the `<algorithm>` versions of the split.

## Releases

- [v0.1](#v01) - `Person` class, manual/random/file input, average or median.
- [v0.2](#v02) - refactoring into header files, exception handling, test file
  generation, splitting students into failed/passed, speed analysis.
- [v0.25](#v025) - the same program with `std::list` and `std::deque`,
  speed analysis of all three containers.
- [v1.0](#v10) - two splitting strategies, optimization with the `<algorithm>`
  library, speed and memory analysis, `Makefile`.

Each release has its own branch and tag (`v0.1`, `v0.2`, `v0.25`, `v1.0`); `main`
contains the latest version.

## v1.0

### Changes

- Two strategies for splitting students into "failed" (final points < 5.0) and
  "passed", for `std::vector`, `std::list` and `std::deque`:
  - **Strategy 1** - copy every student to one of two new containers, `failed` or
    `passed`. The base container keeps all students.
  - **Strategy 2** - move failed students to one new container, `failed`, and erase
    them from the base container. Only passed students stay in it.
- Menu option `5` asks for the container, the strategy and the largest file.
- Strategy 2 was optimized with the `<algorithm>` library (**2 + partition** in the
  tables), and menu option `6` compares the possible versions.
- New files: `include/Splitting.h` (all versions of the split),
  `include/Analysis.h` and `src/Analysis.cpp` (speed analysis, moved out of
  `main.cpp`), `Makefile`.

Test system: cloud virtual machine, Intel Xeon 2.30 GHz (2 cores), 8 GB RAM,
Ubuntu 24.04, g++ 13.3, `-O2`. Final points by average. Every container and
strategy was started as a separate process 3 times, and the run with the median
total time is shown. The times cannot be compared with the v0.2 and v0.25 tables
below, which were measured on another computer.

### Split time by container and strategy (s)

| Container | Strategy | 1 000 | 10 000 | 100 000 | 1 000 000 | 10 000 000 |
|---|---|---:|---:|---:|---:|---:|
| std::vector | 1 | 0.0001 | 0.0011 | 0.0206 | 0.2304 | 3.7934 |
| std::vector | 2 | 0.0006 | 0.0640 | 8.3179 | - | - |
| std::vector | 2 + partition | 0.0000 | 0.0002 | 0.0018 | 0.0225 | 0.3521 |
| std::list | 1 | 0.0001 | 0.0020 | 0.0374 | 0.5170 | 4.3709 |
| std::list | 2 | 0.0000 | 0.0004 | 0.0231 | 0.2575 | 3.1018 |
| std::list | 2 + partition | 0.0000 | 0.0001 | 0.0286 | 0.4078 | 3.6557 |
| std::deque | 1 | 0.0001 | 0.0009 | 0.0197 | 0.2317 | 2.9181 |
| std::deque | 2 | 0.0006 | 0.0875 | 11.0667 | - | - |
| std::deque | 2 + partition | 0.0000 | 0.0003 | 0.0048 | 0.0699 | 0.6842 |

"-": not measured. Erasing one by one from `std::vector` and `std::deque` is
O(n^2): 10 times more students took about 130 times longer, so 1 000 000 records
would take many minutes. The program skips these files.

- **Strategy 1** takes a similar time with all three containers, because every
  student is copied once.
- **Strategy 2 depends on the container.** `list::erase()` only relinks two nodes,
  so for `std::list` strategy 2 is faster than strategy 1. `std::vector` and
  `std::deque` have to move all the following students after every `erase()`, which
  makes them about 400-560 times slower than with strategy 1 at 100 000 records.
- **Strategy 2 with `std::partition`** first moves all failed students to the end
  and then removes them with a single `erase()`. The work becomes O(n), and
  `std::vector` becomes the fastest container.

### All steps, 10 000 000 records

| Container | Strategy | Read (s) | Sort (s) | Split (s) | Write (s) | Total (s) |
|---|---|---:|---:|---:|---:|---:|
| std::vector | 1 | 6.15 | 3.56 | 3.79 | 1.88 | 15.38 |
| std::vector | 2 + partition | 5.97 | 3.47 | 0.35 | 1.48 | 11.27 |
| std::list | 1 | 5.90 | 21.94 | 4.37 | 1.53 | 33.74 |
| std::list | 2 | 4.62 | 25.38 | 3.10 | 4.86 | 37.97 |
| std::list | 2 + partition | 5.25 | 24.46 | 3.66 | 5.00 | 38.36 |
| std::deque | 1 | 4.29 | 4.64 | 2.92 | 2.03 | 13.88 |
| std::deque | 2 + partition | 4.63 | 4.71 | 0.68 | 1.72 | 11.74 |

- The fastest combination is **`std::vector` with optimized strategy 2**. Compared
  with strategy 1 its split is about 11 times faster and the whole program takes
  27 % less time.
- `std::deque` is only 4 % behind in total, which is within the variation between
  runs. `std::vector` is chosen because it sorts and splits faster.
- `std::list` is about 3 times slower in total, because of sorting. Strategy 2 does
  not help it overall: the split is faster, but writing is slower. After sorting,
  neighbouring students are scattered in memory, while strategy 1 creates new nodes
  in the sorted order.

<details>
<summary>All measurements</summary>

| Container | Strategy | Records | Read (s) | Sort (s) | Split (s) | Write (s) | Total (s) | Memory (MB) |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| std::vector | 1 | 1 000 | 0.0006 | 0.0001 | 0.0001 | 0.0007 | 0.0014 | 0.3 |
| std::vector | 1 | 10 000 | 0.0049 | 0.0014 | 0.0011 | 0.0021 | 0.0095 | 3.6 |
| std::vector | 1 | 100 000 | 0.0467 | 0.0179 | 0.0206 | 0.0163 | 0.1015 | 33.3 |
| std::vector | 1 | 1 000 000 | 0.4358 | 0.2626 | 0.2304 | 0.1743 | 1.1032 | 333.4 |
| std::vector | 1 | 10 000 000 | 6.1508 | 3.5582 | 3.7934 | 1.8801 | 15.3827 | 3670.1 |
| std::vector | 2 | 1 000 | 0.0008 | 0.0001 | 0.0006 | 0.0006 | 0.0020 | 0.2 |
| std::vector | 2 | 10 000 | 0.0053 | 0.0013 | 0.0640 | 0.0023 | 0.0729 | 2.5 |
| std::vector | 2 | 100 000 | 0.0568 | 0.0187 | 8.3179 | 0.0236 | 8.4170 | 23.7 |
| std::vector | 2 + partition | 1 000 | 0.0006 | 0.0002 | 0.0000 | 0.0009 | 0.0018 | 0.2 |
| std::vector | 2 + partition | 10 000 | 0.0061 | 0.0019 | 0.0002 | 0.0028 | 0.0110 | 2.5 |
| std::vector | 2 + partition | 100 000 | 0.0532 | 0.0173 | 0.0018 | 0.0176 | 0.0899 | 21.1 |
| std::vector | 2 + partition | 1 000 000 | 0.5830 | 0.2545 | 0.0225 | 0.1937 | 1.0538 | 182.9 |
| std::vector | 2 + partition | 10 000 000 | 5.9663 | 3.4735 | 0.3521 | 1.4825 | 11.2744 | 2501.4 |
| std::list | 1 | 1 000 | 0.0006 | 0.0001 | 0.0001 | 0.0008 | 0.0017 | 0.3 |
| std::list | 1 | 10 000 | 0.0054 | 0.0018 | 0.0020 | 0.0027 | 0.0118 | 3.0 |
| std::list | 1 | 100 000 | 0.0477 | 0.0748 | 0.0374 | 0.0176 | 0.1775 | 29.8 |
| std::list | 1 | 1 000 000 | 0.4453 | 1.4157 | 0.5170 | 0.2249 | 2.6029 | 297.5 |
| std::list | 1 | 10 000 000 | 5.8954 | 21.9423 | 4.3709 | 1.5272 | 33.7358 | 2975.5 |
| std::list | 2 | 1 000 | 0.0007 | 0.0001 | 0.0000 | 0.0007 | 0.0015 | 0.1 |
| std::list | 2 | 10 000 | 0.0065 | 0.0021 | 0.0004 | 0.0038 | 0.0128 | 1.5 |
| std::list | 2 | 100 000 | 0.0464 | 0.0745 | 0.0231 | 0.0417 | 0.1858 | 14.9 |
| std::list | 2 | 1 000 000 | 0.5861 | 1.2314 | 0.2575 | 0.4974 | 2.5725 | 148.8 |
| std::list | 2 | 10 000 000 | 4.6221 | 25.3817 | 3.1018 | 4.8610 | 37.9666 | 1487.7 |
| std::list | 2 + partition | 1 000 | 0.0011 | 0.0001 | 0.0000 | 0.0008 | 0.0020 | 0.1 |
| std::list | 2 + partition | 10 000 | 0.0059 | 0.0012 | 0.0001 | 0.0053 | 0.0125 | 1.5 |
| std::list | 2 + partition | 100 000 | 0.0463 | 0.0678 | 0.0286 | 0.0440 | 0.1867 | 14.9 |
| std::list | 2 + partition | 1 000 000 | 0.6924 | 1.3117 | 0.4078 | 0.5120 | 2.9239 | 148.8 |
| std::list | 2 + partition | 10 000 000 | 5.2507 | 24.4603 | 3.6557 | 4.9960 | 38.3626 | 1487.7 |
| std::deque | 1 | 1 000 | 0.0007 | 0.0001 | 0.0001 | 0.0007 | 0.0016 | 0.3 |
| std::deque | 1 | 10 000 | 0.0051 | 0.0016 | 0.0009 | 0.0024 | 0.0101 | 2.7 |
| std::deque | 1 | 100 000 | 0.0465 | 0.0248 | 0.0197 | 0.0180 | 0.1089 | 26.7 |
| std::deque | 1 | 1 000 000 | 0.5060 | 0.3452 | 0.2317 | 0.1875 | 1.2703 | 267.0 |
| std::deque | 1 | 10 000 000 | 4.2887 | 4.6447 | 2.9181 | 2.0324 | 13.8840 | 2670.3 |
| std::deque | 2 | 1 000 | 0.0008 | 0.0002 | 0.0006 | 0.0007 | 0.0022 | 0.1 |
| std::deque | 2 | 10 000 | 0.0050 | 0.0016 | 0.0875 | 0.0034 | 0.0974 | 1.3 |
| std::deque | 2 | 100 000 | 0.0646 | 0.0288 | 11.0667 | 0.0256 | 11.1857 | 13.4 |
| std::deque | 2 + partition | 1 000 | 0.0007 | 0.0001 | 0.0000 | 0.0006 | 0.0015 | 0.1 |
| std::deque | 2 + partition | 10 000 | 0.0049 | 0.0016 | 0.0003 | 0.0028 | 0.0096 | 1.3 |
| std::deque | 2 + partition | 100 000 | 0.0525 | 0.0236 | 0.0048 | 0.0177 | 0.0985 | 13.4 |
| std::deque | 2 + partition | 1 000 000 | 0.4449 | 0.3784 | 0.0699 | 0.1657 | 1.0588 | 133.5 |
| std::deque | 2 + partition | 10 000 000 | 4.6316 | 4.7066 | 0.6842 | 1.7209 | 11.7433 | 1335.1 |

</details>

### Memory, 10 000 000 records

| Container | Strategy | Students after the split (MB) | Peak memory of the process (MB) |
|---|---|---:|---:|
| std::vector | 1 | 3670 | 3058 |
| std::vector | 2 + partition | 2501 | 2180 |
| std::list | 1 | 2976 | 3668 |
| std::list | 2 | 1488 | 1837 |
| std::list | 2 + partition | 1488 | 1837 |
| std::deque | 1 | 2670 | 3173 |
| std::deque | 2 + partition | 1335 | 2055 |

"Students after the split" is calculated by the program (elements, unused
`std::vector` capacity, list pointers and homework results). "Peak memory" was
measured by the operating system. For `std::vector` it is lower than the calculated
value, because unused capacity that was never written to takes no physical memory.

The assumption that strategy 1 is inefficient is **correct**: every student is
stored twice, so `std::list` and `std::deque` need exactly 2 times more memory for
the students, and `std::vector` about 1.5 times more. The difference is smaller for
`std::vector` because `erase()` reduces its size but not its capacity.

### Using the `<algorithm>` library

Split time in seconds, `std::vector`, best of 3 runs. "File order" means the split
is done before sorting; the program itself splits sorted students.

| Strategy | Implementation | 100 000, file order | 100 000, sorted | 10 000 000, file order | 10 000 000, sorted |
|---|---|---:|---:|---:|---:|
| 1 | loop + push_back | 0.0064 | 0.0089 | 1.5121 | 1.5553 |
| 1 | `std::remove_copy_if` x2 | 0.0085 | 0.0091 | 1.9431 | 1.5702 |
| 1 | `std::find_if` + `std::copy` | - | 0.0078 | - | 1.5104 |
| 2 | loop + erase | 17.5733 | 8.4589 | - | - |
| 2 | `std::remove_copy_if` + `std::remove_if` | 0.0060 | 0.0064 | 1.1661 | 0.7226 |
| 2 | `std::stable_partition` | 0.0065 | 0.0036 | 1.2841 | 0.7421 |
| 2 | `std::partition` | 0.0026 | 0.0028 | 0.5619 | 0.3516 |
| 2 | `std::find_if` | - | 0.0021 | - | 0.3391 |

- Replacing `loop + erase` with any of the algorithms has the largest effect: at
  100 000 records the time drops from seconds to milliseconds, because students are
  removed with one `erase()` instead of thousands.
- `std::remove_copy_if` in strategy 1 does not help. It copies the same students, and
  has to go through the container twice.
- `std::remove_copy_if` + `std::remove_if` copies failed students instead of moving
  them, so it is about 2 times slower than `std::partition`.
- `std::stable_partition` keeps the order of students, but needs a temporary buffer
  and is also about 2 times slower than `std::partition`.
- `std::find_if` is as fast as `std::partition`, but works only when students are
  already sorted by final points.
- **`std::partition` was chosen**: it is the fastest version that works for students
  in any order. It can change the order of unsorted students, but sorted students
  stay sorted.

`std::find`, `std::search` and `std::transform` were not used: they look for an exact
value, look for a sequence, and change every element, and the split needs none of
these.

### Conclusions

- The container matters less than the algorithm: the same strategy 2 on the same
  `std::vector` takes 8.3 s or 0.002 s for 100 000 students.
- Strategy 2 uses less memory than strategy 1, but it is only fast when students are
  not erased one by one (or when the container is `std::list`).
- v1.0 with `std::vector` and `std::partition` is both faster and uses less memory
  than the v0.25 way of splitting (strategy 1).

## v0.25

### Changes

- Reading, sorting, splitting and writing are now function templates, so the
  same code works with `std::vector`, `std::list` and `std::deque`:
  - `include/FileIO.h` - `readStudents<Container>()`, `writeStudents<Container>()`;
  - `include/Processing.h` - `sortByFinal`, `sortByName`, `sortBySurname`,
    `splitStudents` (`src/Processing.cpp` was removed - template code lives in
    the header).
- `std::list` has no random access iterators, so `std::sort` cannot be used;
  `sortStudents()` calls `list::sort()` for lists (`if constexpr` + an `IsList`
  type trait) and `std::sort` for the other containers.
- Menu option `5` asks which container to test: `std::vector`, `std::list`,
  `std::deque` or all three.

### Speed analysis (`std::vector` vs `std::list` vs `std::deque`)

Test system: AMD Ryzen 5 5600X (6 cores), 16 GB RAM, NVMe SSD, Windows 11,
g++ 16.2 (MinGW-w64), `-O2`. Final points by average. Same five data files.

| Container | Records | Read (s) | Sort (s) | Split (s) | Write failed (s) | Write passed (s) | Total (s) |
|---|---:|---:|---:|---:|---:|---:|---:|
| std::vector | 1 000 | 0.0010 | 0.0003 | 0.0001 | 0.0007 | 0.0008 | 0.0029 |
| std::vector | 10 000 | 0.0058 | 0.0014 | 0.0010 | 0.0033 | 0.0039 | 0.0155 |
| std::vector | 100 000 | 0.0589 | 0.0172 | 0.0195 | 0.0270 | 0.0378 | 0.1603 |
| std::vector | 1 000 000 | 0.5609 | 0.2183 | 0.2153 | 0.2562 | 0.3490 | 1.5997 |
| std::vector | 10 000 000 | 5.4425 | 2.5708 | 2.2089 | 2.5109 | 3.4711 | 16.2042 |
| std::list | 1 000 | 0.0014 | 0.0001 | 0.0002 | 0.0009 | 0.0009 | 0.0034 |
| std::list | 10 000 | 0.0087 | 0.0017 | 0.0022 | 0.0043 | 0.0053 | 0.0221 |
| std::list | 100 000 | 0.0818 | 0.0192 | 0.0210 | 0.0266 | 0.0377 | 0.1862 |
| std::list | 1 000 000 | 0.5445 | 0.4780 | 0.2312 | 0.2621 | 0.3712 | 1.8871 |
| std::list | 10 000 000 | 5.3634 | 8.9626 | 2.7285 | 2.6552 | 3.8574 | 23.5672 |
| std::deque | 1 000 | 0.0007 | 0.0001 | 0.0001 | 0.0008 | 0.0006 | 0.0024 |
| std::deque | 10 000 | 0.0049 | 0.0015 | 0.0010 | 0.0030 | 0.0040 | 0.0143 |
| std::deque | 100 000 | 0.0513 | 0.0191 | 0.0170 | 0.0267 | 0.0365 | 0.1506 |
| std::deque | 1 000 000 | 0.5255 | 0.3182 | 0.2081 | 0.2614 | 0.3695 | 1.6826 |
| std::deque | 10 000 000 | 5.1920 | 3.5937 | 2.1472 | 2.5873 | 3.6131 | 17.1332 |

### Conclusions

- **Reading** takes about the same time with all three containers - most of
  the time is spent parsing lines and creating `Person` objects. `std::vector`
  also has to move all elements when it grows; `std::list` and `std::deque`
  never move existing elements.
- **Sorting** is where the containers differ most. `std::vector` is fastest:
  elements are stored contiguously, which suits the CPU cache. `std::deque`
  is about 1.4x slower (its elements are stored in blocks, so iterators do
  more work). `std::list::sort()` is about 3.5x slower on 10 000 000 records:
  the nodes are scattered in memory, so almost every comparison is a cache miss.
- **Splitting** and **writing** take about the same time with all three
  containers, because they only go through the elements once from start to end.
- Overall `std::vector` is the best choice for this task, `std::deque` is
  close behind, and `std::list` is the slowest.

## v0.2

### Changes

- Code split into several header and source files:

  | File | Contents |
  |---|---|
  | `include/Person.h`, `src/Person.cpp` | `Person` class (rule of three + move operations), `operator>>`, `operator<<` |
  | `include/Grades.h`, `src/Grades.cpp` | `Method`, `average`, `median`, random result generation |
  | `include/Input.h`, `src/Input.cpp` | Validated console input |
  | `include/FileIO.h`, `src/FileIO.cpp` | Generating, reading and writing student files |
  | `include/Processing.h`, `src/Processing.cpp` | Sorting and splitting students |
  | `include/Timer.h` | `Timer` class (`std::chrono`) |
  | `src/main.cpp` | Menu and speed analysis |

- Exception handling:
  - a file that cannot be opened or created throws `std::runtime_error`;
  - a line with missing data throws `std::invalid_argument`, a result outside
    1-10 throws `std::out_of_range`; such lines are skipped and counted;
  - average/median of an empty list throws `std::domain_error`;
  - console input uses `std::stoi` and catches `std::invalid_argument` /
    `std::out_of_range`;
  - `main` catches `std::bad_alloc` and any other `std::exception`.
- Generation of five test files with 1 000, 10 000, 100 000, 1 000 000 and
  10 000 000 students (`Name1 Surname1`, `Name2 Surname2`, ...; 7 homework
  results and an exam result each) into the `data/` folder.
- Students are sorted by final points and split into two new containers:
  - **failed** - final points < 5.0,
  - **passed** - final points >= 5.0,

  which are written to `data/studentsN_failed.txt` and `data/studentsN_passed.txt`.
- Speed analysis: the time of each step is measured with `Timer`.

`Person` also has a move constructor and move assignment operator. Without
them every element move inside `std::vector` growth and `std::sort` would be a
deep copy (a new heap allocation for the homework vector).

### Speed analysis (`std::vector`)

Test system: AMD Ryzen 5 5600X (6 cores), 16 GB RAM, NVMe SSD, Windows 11,
g++ 16.2 (MinGW-w64), `-O2`. Final points by average.

| Records | Read (s) | Sort (s) | Split (s) | Write failed (s) | Write passed (s) | Total (s) |
|---:|---:|---:|---:|---:|---:|---:|
| 1 000 | 0.0008 | 0.0002 | 0.0001 | 0.0007 | 0.0006 | 0.0024 |
| 10 000 | 0.0058 | 0.0016 | 0.0014 | 0.0033 | 0.0048 | 0.0169 |
| 100 000 | 0.0517 | 0.0155 | 0.0182 | 0.0243 | 0.0353 | 0.1451 |
| 1 000 000 | 0.5508 | 0.2090 | 0.2145 | 0.2453 | 0.3603 | 1.5800 |
| 10 000 000 | 5.6280 | 2.7404 | 2.3234 | 2.6443 | 3.6774 | 17.0135 |

File generation time:

| Records | Generation (s) |
|---:|---:|
| 1 000 | 0.0020 |
| 10 000 | 0.0144 |
| 100 000 | 0.1319 |
| 1 000 000 | 1.3062 |
| 10 000 000 | 12.7887 |

All steps grow roughly linearly with the number of records (sorting is
O(n log n)). Reading the file is the slowest step: every line is parsed and a
`Person` with its own homework vector is created.

## v0.1

### Features

- `Person` class holding the first name, surname, homework results, exam result
  and final points, implementing the rule of three (copy constructor, copy
  assignment operator, destructor).
- Overloaded `operator>>` (data input) and `operator<<` (data output).
- Final points calculated by average or median (user's choice).
- The number of homework results is not known in advance; the user enters `0`
  when all results are entered. Results are stored in `std::vector`.
- Homework and exam results can be generated randomly (`<random>` + `<chrono>`).
- Data can be read from `Students.txt`; output shows both average and median
  final points, sorted by name or surname.

### `Students.txt` format

```
Name        Surname       HW1   HW2   HW3   HW4   HW5   Exam
Jonas       Jonaitis        8     9    10     6    10      9
Petras      Petraitis       7    10     8     5     4      6
...
```

The first line is a header. Each line has a name, a surname, any number of
homework results and the exam result as the last number.

### Example output (mode 3, sorted by surname)

```
Name           Surname          Final (Avg.) | Final (Med.)
-----------------------------------------------------------
Eva            Adomaityte               8.48 |         8.40
Dovydas        Balciunas                3.40 |         3.40
Greta          Butkute                  4.76 |         4.60
Jonas          Jonaitis                 8.84 |         9.00
Ana            Karenina                 9.44 |         9.60
...
```
