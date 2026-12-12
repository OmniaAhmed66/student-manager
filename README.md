# Student Grades Manager

A small menu-driven program written in C that manages a list of students and their grades.
Built as a course project to practice pointers, structs, multi-file programs and Makefiles.

## Features

- Add a student (ID, name with spaces, 3 grades with 0-100 validation)
- Show all students
- Find a student by ID
- Sort students by average (highest first)
- Update a student's grades
- Delete a student
- Class statistics (highest, lowest and class average)

## Project structure

```
student-manager/
├── Makefile      # builds the program
├── student.h     # struct, constants, function prototypes
├── student.c     # implementation of all student functions
└── main.c        # the menu and main()
```

## Build and run

Requires `gcc` and `make`.

```bash
make        # build the program (creates ./students)
make run    # build (if needed) and run
make clean  # delete *.o files and the students executable
```

The code compiles with zero warnings using `-Wall -Wextra -std=c11 -g`.

## Example

```
===== Student Manager =====
1. Add student
2. Show all students
3. Find student by ID
4. Sort by average
5. Update student grades
6. Delete student
7. Class statistics
0. Exit
Choice: 1
ID: 1
Name: Omnia Ahmed
Grade 1: 80
Grade 2: 90
Grade 3: 70
Student added.
```

## Concepts practiced

- Structs and `typedef`, accessing fields with `.` and `->`
- Passing by pointer, returning pointers, pointer arithmetic
- Header files with include guards
- Splitting code into multiple files
- Makefile with variables, separate compilation and dependencies

## Rules followed

- Fixed-size array only (no `malloc` / `free`)
- No global variables
