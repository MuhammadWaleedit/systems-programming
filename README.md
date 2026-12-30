# Student Final Points - Windows application

A Windows Forms application, written in C++ (C++/CLI), with a graphical user
interface for the console program *Student Final Points Calculator* v1.0. It reads
students' homework and exam results from a file, calculates final points and splits
students into passed and failed.

```
Final points = 0.4 * (Average of HW | Median of HW) + 0.6 * Exam
```

Students with 5.00 or more final points have passed.

## Installation

1. Download `StudentPoints_Setup.exe` from the **Releases** page of this repository.
2. Run it. The program is installed to `C:\Program Files\VVK\Name_Surname\`.
3. Start **Student Final Points** from the desktop or the Start menu.

Needs 64-bit Windows 10 (version 1803 or newer) or Windows 11. The installer is not
digitally signed, so Windows may show a warning: choose *More info > Run anyway*.
To remove the program, use *Settings > Apps*.

## Usage

| Menu | Item | What it does |
|---|---|---|
| File | Open data file (Ctrl+O) | Reads students from a text file |
| | Choose result file | Chooses the file where results are saved |
| | Save results (Ctrl+S) | Saves the students that are shown to the result file |
| | Save passed and failed to separate files | Creates `results_passed.txt` and `results_failed.txt` |
| View | Final points by average / median | Changes the calculation method |
| | Sort by name / surname / final points | Changes the order |
| | Show all / passed / failed students | Chooses which students are shown and saved |
| Tools | Add student | Adds one student by hand, results can be random |
| | Generate data file | Creates a file with random students for testing |
| | Compare containers and strategies | Measures the splitting strategies of v1.0 with `std::vector`, `std::list` and `std::deque` |
| Program | About | Information about the program and its creator |
| | Exit | Closes the program |

The window shows at most 10 000 students, saved files contain all of them. The
program does not encrypt files, so there is no menu for entering a key.

### Data file format

```
Name        Surname       HW1   HW2   HW3   HW4   HW5   Exam
Jonas       Jonaitis        8     9    10     6    10      9
Petras      Petraitis       7    10     8     5     4      6
```

The first line is a header. The last number of each line is the exam result. All
results are from 1 to 10; lines with invalid data are skipped. Files must be saved
as UTF-8 if names have letters like "ž". `Students.txt` is an example and is
installed together with the program.

## Building

1. Write your name and surname in `author.h`. The About window, the `.exe`
   properties and the installer take them from there.
2. Install Visual Studio 2022 with **Desktop development with C++** and the
   individual component **C++/CLI support**.
3. Open `StudentPoints.sln` and press F5.

To build the installer too, install [NSIS](https://nsis.sourceforge.io) and
double-click `build_installer.bat`. The result is `dist\StudentPoints_Setup.exe`.

GitHub builds the installer as well (`.github/workflows/build.yml`): after every push
it is attached to the run in the **Actions** tab, and pushing a tag like `v1.0`
creates a release with the installer.

## Project structure

| Folder | Contents |
|---|---|
| `core/` | Standard C++17 code of v1.0: `Person`, reading and writing files, sorting, splitting. `Engine` is the interface used by the forms |
| `gui/` | Windows Forms: `MainForm` and dialogs. `StudentList` connects .NET with `Engine` |
| `installer/` | Installer script and the script that builds it |

## Releases

- **v1.0** - first version with a graphical user interface and an installer.
