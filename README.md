# Timetable Scheduler

A C++ console application for exploring and managing university class schedules. It loads course units, classes, and student enrolments from CSV files.

## Key Features

- **Timetable queries** display schedules by student or class and show student lists and class occupancy.
- **Enrolment changes** support joining, leaving, and switching classes. The program checks for overlapping lessons and applies capacity and balance rules when evaluating requests.
- **Change history** records enrolment changes in a local text file. [Change log implementation](src/Changelog.cpp)

## Run locally

Use CMake 3.26 or newer and a C++17 compiler. Doxygen is optional.

```bash
cmake -S . -B build -DCMAKE_DISABLE_FIND_PACKAGE_Doxygen=TRUE
cmake --build build
cd build
./projetoaed2324
```

Launch from `build/` so the program can read the files in `../files/`. The menu is in Portuguese. Start with **Consultar horários** to look up a timetable. Enrolment changes can update [the local change log](files/changes.txt).
