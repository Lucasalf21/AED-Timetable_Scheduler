# Timetable Scheduler

A C++ console application for querying and managing university timetables, course units, classes and student enrolments from CSV data. Developed for the Algorithms and Data Structures (AED) course, 2023–2024.

## Key features

- **Timetable queries:** display individual student or class schedules, sorted by lesson day and start time.
- **Student queries:** list enrolled students by academic year, course unit or class.
- **Enrolment changes:** add, switch or remove class enrolments, with checks for maximum course load, capacity, overlapping lessons and class balance when applicable.
- **Change logging:** records accepted changes in a local text file.

The application models students, classes, course units and lessons as related C++ objects, with sets and maps for enrolment data.

## Build and run

Requires a C++17 compiler and CMake 3.26 or newer. Doxygen is optional.

```bash
cmake -S . -B build -DCMAKE_DISABLE_FIND_PACKAGE_Doxygen=TRUE
cmake --build build
cd build
./projetoaed2324
```

Launch from the build directory so the application can read the CSVs under `../files/`. The menu is in Portuguese. Choose **Consultar horários** to query a timetable, or **Consultar estudantes** to list enrolments.

Use authorised or synthetic student records for any demonstration. The app changes enrolments in memory and writes to `files/changes.txt`; it does not persist those changes back into the input CSVs. Use a disposable copy when experimenting.

## Implementation

- [CSV ingestion](src/LerFicheiros.cpp)
- [Enrolment validation](src/Dados.cpp) and [schedule conflict checks](src/Horario.cpp)
- [Interactive menu](src/Menu.cpp) and [change logging](src/Changelog.cpp)
- [Generated Doxygen documentation](docs/output/html/index.html)

Source headers credit Lucas Alfonsi and Gonçalo Carvalho among the contributors. This is a coursework prototype, not an administrative scheduling system; the validation and build/run instructions have not been tested during this documentation review, and no automated tests are included.
