
# GymPro — Gym Membership & Workout Tracker

GymPro is an interactive, menu-driven console application written in standard C++ that manages a real gym: member registration on different membership plans, personal trainers, workout logging, membership renewal, bill generation with GST and progress comparison between members. It is built using core Object-Oriented Programming (OOP) principles and avoids STL containers (`vector`, `string`) so that arrays of objects, raw pointers, `new`/`delete`, inheritance and run-time polymorphism are clearly visible in the code.

Developed as the OOP Lab assignment (LCIT103 — Object-Oriented Programming using C++), B.Tech IT, 3rd Semester, Guru Nanak Dev Engineering College (GNDEC), Ludhiana.

---

## Problem Definition

Small gyms often keep member details, fees and workout progress in registers or loose spreadsheets. This makes it hard to know who has paid, when a membership ends, what each plan costs and whether a member is actually improving. GymPro solves this with a single program that:

- stores every member permanently in a file,
- calculates the correct fee automatically for each plan type,
- records workouts and tracks each member's best lift and total volume,
- prints a GST bill, and
- never crashes on wrong input — it shows a clear error message instead.

---

## Key Features

- **Four Membership Plans:** Basic (Rs. 1000/month), Student (30% off, age 25 and below), Premium (Rs. 1500/month with steam room and diet plan) and Premium + Personal Trainer (premium fee + Rs. 300 per trainer session).
- **Polymorphic Fee Calculation:** Every plan computes its own fee through the pure virtual function `calculateFee()`, called at run time through `Member*` base-class pointers.
- **Workout Logging:** Strength workouts are built exercise by exercise using the overloaded `+=` operator; quick cardio sessions use an overloaded version of `addWorkout()`.
- **Progress Tracking:** Each member's best lift and total training volume are kept as private data and compared using a friend function.
- **Coupon Renewals:** `renew()` is overloaded — renew normally, or renew with a coupon code (`NEWYEAR` gives 1 free month).
- **Bills with GST:** Generates `bill_<id>.txt` with fee, 18% GST (a static data member) and total, then reads the file back and prints it.
- **Permanent Storage:** All members are saved to `members.txt` and loaded automatically when the program starts again. Workouts are appended to `workout_log.txt`.
- **Crash-Proof Input:** Letters typed instead of numbers, out-of-range values, wrong IDs, invalid plans and full capacity are all handled with a custom `GymException` class and `try`/`catch`/`throw`.

---

## Class Architecture & Inheritance Hierarchy

![Class Diagram](docs/class_diagram.png)

```text
                         +----------------------------+
                         |          Member            |   (Abstract Base Class)
                         |  # id, name, age, months   |
                         |  - totalWorkouts, bestLift |
                         |  + calculateFee() = 0      |
                         +-------------+--------------+
                                       |
             +-------------------------+-------------------------+
             |                         |                         |
             v                         v                         v
   +-------------------+     +-------------------+     +-------------------+
   |    BasicMember    |     |   StudentMember   |     |   PremiumMember   |
   |   Rs.1000/month   |     |    30% discount   |     |   Rs.1500/month   |
   +-------------------+     +-------------------+     +---------+---------+
                                                                 |
                                         +-----------------------+   +-------------------+
                                         |                           |     Coaching      |
                                         |                           |  trainer, sessions|
                                         |                           +---------+---------+
                                         |                                     |
                                         +------------------+------------------+
                                                            |
                                                            v
                                              +---------------------------+
                                              |         PTMember          |
                                              |  Premium + Personal       |
                                              |  Trainer (multiple +      |
                                              |  multilevel inheritance)  |
                                              +---------------------------+
```

### Supporting Classes
- **`GymException`**: Inherits from `std::exception` and overrides `what()` to give our own error messages.
- **`Exercise`**: One exercise (name, sets, reps, weight). Has a default and a parameterized constructor; the parameterized one throws on invalid values.
- **`Workout`**: One workout session holding an array of `Exercise` objects (`Exercise list[10]`) and overloading `operator+=`.
- **`Coaching`**: Personal trainer details; the second parent class of `PTMember`.
- **`Gym`**: Manages all members through an array of pointers (`Member* members[50]`), creates them with `new`, deletes them in its destructor and handles all file reading and writing.

**Total: 10 classes.**

---

## OOP Concepts Coverage

| # | Concept | Where it is used in GymPro |
| :- | :--- | :--- |
| 1 | Classes and Objects | 10 classes; objects such as `Workout w(date)`, `Exercise(...)`, `Gym` |
| 2 | Data Members & Member Functions | e.g. `Member::months`, `Member::renew()`, `Workout::totalVolume()` |
| 3 | Access Specifiers | `private` progress data in `Member`; `protected` id/name/age/months used by child classes; `public` interface |
| 4 | Constructors & Destructors | Constructors in every class; `~Member()` and `~Gym()` destructors |
| 5 | Default & Parameterized Constructors | `Exercise()` (used by the `Exercise list[10]` array) and `Exercise(name, sets, reps, weight)` |
| 6 | Static Data Members & Functions | `Member::totalMembers`, `Member::nextId`, `Member::gstRate`, `Member::getTotalMembers()` |
| 7 | Friend Function | `compareProgress(const Member&, const Member&)` reads private progress data; `operator<<` |
| 8 | Inheritance — Hierarchical | `BasicMember`, `StudentMember`, `PremiumMember` all inherit `Member` |
| 8 | Inheritance — Multilevel | `Member` → `PremiumMember` → `PTMember` |
| 8 | Inheritance — Multiple | `PTMember` inherits `PremiumMember` **and** `Coaching` |
| 8 | Inheritance — Single | `GymException` inherits `std::exception` |
| 9 | Function Overloading | `addWorkout(const Workout&)` / `addWorkout(int)`; `renew(int)` / `renew(int, const char*)` |
| 10 | Operator Overloading | `Workout::operator+=`, `Member::operator==`, friend `operator<<` |
| 11 | Function Overriding | `calculateFee()`, `display()`, `saveRecord()` redefined in child classes |
| 12 | Compile-Time Polymorphism | Function and operator overloading (resolved by the compiler) |
| 13 | Run-Time Polymorphism | `members[i]->calculateFee()` through `Member*` pointers in `Gym::showStatistics()` |
| 14 | Virtual Functions | `display()`, `saveRecord()`, virtual destructor `~Member()` |
| 15 | Abstract Class & Pure Virtual Functions | `Member` with `calculateFee() = 0`, `getPlanName() = 0`, `getPlanCode() = 0` |
| 16 | Pointers to Objects | `Member* m`, `Gym* gym`, `Member* members[50]`, `this` pointer |
| 17 | Dynamic Memory (`new` / `delete`) | `new PTMember(...)` when registering/loading; `delete` in `removeMember()` and `~Gym()` |
| 18 | File Handling | `ofstream`/`ifstream` for `members.txt`, `workout_log.txt` (`ios::app`) and `bill_<id>.txt` |
| 19 | Exception Handling | `GymException` thrown by input helpers, constructors and `Gym`; caught in `main()` with `catch (GymException&)` and `catch (...)` |

---

## Prerequisites & Compilation

### Requirements
- Any standard C++ compiler (GCC / `g++`, Clang, MSVC, Code::Blocks, Dev-C++) supporting C++98 or newer.
- Standard headers only: `<iostream>`, `<fstream>`, `<iomanip>`, `<cstring>`, `<cstdio>`, `<exception>`.

### Build and Run

```bash
g++ -Wall GymPro.cpp -o GymPro
./GymPro
```

On Windows (Command Prompt / PowerShell):

```bash
g++ -Wall GymPro.cpp -o GymPro.exe
GymPro.exe
```

The code compiles with zero warnings using `g++ -std=c++98 -Wall -Wextra -pedantic` and was checked with Valgrind (no memory leaks).

---

## Interactive Menu Guide

| Option | Operation | What to try |
| :- | :--- | :--- |
| 1 | **Register new member** | Choose a plan 1–4. Try Student plan with age 30, or type letters for age, to see exception handling. |
| 2 | **View all members** | Table printed using the overloaded `<<` operator. |
| 3 | **Search member by ID** | Calls the correct overridden `display()` for that plan. |
| 4 | **Log a workout** | Strength (exercises added with `+=`) or cardio only (overloaded `addWorkout(int)`). |
| 5 | **View workout history** | Reads `workout_log.txt` and shows that member's workouts. |
| 6 | **Renew membership** | Normal renewal or with coupon `NEWYEAR` (overloaded `renew()`). |
| 7 | **Generate bill** | Writes `bill_<id>.txt` with 18% GST and reads it back. |
| 8 | **Compare progress** | Friend function compares two members' private progress data. Same ID twice gives an error. |
| 9 | **Remove member** | Frees the object's memory with `delete`. |
| 10 | **Gym statistics** | Static member count and total revenue using run-time polymorphism. |
| 11 | **Save records to file** | Writes all members to `members.txt`. |
| 0 | **Save and exit** | Saves, then `delete gym` runs the destructor which frees every member. |

---

## Sample Input & Output

A complete recorded session (with every input shown) is in [`sample_output/sample_run.txt`](sample_output/sample_run.txt). The files the program created during that run are also in [`sample_output/`](sample_output).

```text
  Enter your choice: 2

  ID    Name                Plan            Months  Fee
  ------------------------------------------------------------
  101   Parneet Singh       Student         10      Rs. 7000.00
  102   Aarav Mehta         Premium + PT    3       Rs. 6900.00
  103   Simran Kaur         Premium         12      Rs. 18000.00

  Enter your choice: 8

  Enter first member ID: 101
  Enter second member ID: 102

  Progress        Parneet Singh   Aarav Mehta
  ------------------------------------------------
  Workouts        1               1
  Best lift (kg)  80              70
  Volume (kg)     4320            2880

  Parneet Singh is ahead in total volume!

  Enter your choice: 1

  Enter name: Aarav Mehta
  Enter age (14-80): 30
  Choose plan (1-4): 2
  Error: Student plan is only for age 25 and below.
```

---

## Runtime Generated Files

- **`members.txt`**: One line per member, fields separated by `|` (`plan|id|name|age|months|workouts|bestLift|volume|trainer|sessions`). Read back automatically at start-up.
- **`workout_log.txt`**: Every strength workout appended with `ios::app`.
- **`bill_<id>.txt`**: Bill for one member with fee, GST and total.

---

## Project Structure

```text
GymPro-Cpp-Mini-Project/
├── GymPro.cpp                 # complete source code (single file)
├── README.md
├── docs/
│   ├── class_diagram.png      # class diagram
│   └── class_diagram.dot      # Graphviz source of the diagram
└── sample_output/
    ├── sample_run.txt         # full recorded session with inputs
    ├── members.txt            # files created by that session
    ├── workout_log.txt
    └── bill_102.txt
```

---

## Conclusion & Learning Outcomes

Building GymPro as one connected application, instead of separate small programs, showed how OOP concepts depend on each other: the abstract class only becomes useful with inheritance, inheritance only shows its power through virtual functions and base-class pointers, and dynamic memory needs destructors (and a virtual destructor) to stay leak-free. Through this project I learned to:

- design a class hierarchy from a real-life problem,
- choose the right access level for each data member,
- use run-time polymorphism to add new plans without changing the code that uses them,
- store and reload objects with file handling, and
- make a program robust with custom exceptions.

---

**Author:** Parneet Singh — B.Tech IT, 3rd Semester, GNDEC Ludhiana
