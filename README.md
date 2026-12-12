# UNIDORMS

UNIDORMS is a university dormitory management application written in C++17 with a
Qt Widgets interface. It models students, employees, universities, dormitories,
blocks, rooms, restaurants and their menus. The project is currently a
work-in-progress: the domain model is in place, while most of the business logic
and the user interface are still being built.

## Tech stack

| Layer          | Technology                              |
| -------------- | --------------------------------------- |
| Language       | C++17                                   |
| GUI            | Qt 6 Widgets (Qt 5 compatible CMake)    |
| Build system   | CMake 3.16+ with Ninja                  |
| Serialization  | [nlohmann/json](https://github.com/nlohmann/json) (`libs/json.hpp`) |

## Project structure

```
UNIDORMS/
├── CMakeLists.txt          # Build definition and source lists
├── README.md               # This file
├── .gitignore              # Build output, IDE files and generated sources
│
├── backend/                # Application logic and domain model
│   ├── include/            # Public headers
│   │   ├── Person.h        # Abstract base class for people
│   │   ├── Student.h       # Student (derives from Person)
│   │   ├── Employee.h      # Employee (derives from Person)
│   │   ├── University.h    # University with students grouped by year
│   │   ├── Dormitory.h     # Dormitory owned by a university
│   │   ├── block.h         # Block inside a dormitory
│   │   ├── Room.h          # Room inside a block
│   │   ├── Restaurant.h    # Restaurant inside a dormitory
│   │   ├── RestaurantMenu.h
│   │   ├── DataManager.h   # Load/save helpers (JSON)
│   │   ├── account.h       # Account roles (student, admin, ...)
│   │   └── timeutil.h      # Date/time helper used by Person
│   └── src/                # Implementations, one .cpp per header
│       ├── Person.cpp
│       ├── Student.cpp
│       ├── Employee.cpp
│       ├── University.cpp
│       ├── Dormitory.cpp
│       ├── block.cpp
│       ├── Room.cpp
│       ├── Restaurant.cpp
│       ├── RestaurantMenu.cpp
│       ├── DataManager.cpp
│       ├── account.cpp
│       └── timeutil.cpp
│
├── ui/                     # Qt user interface
│   ├── main.cpp            # Application entry point
│   ├── mainwindow.h/.cpp   # Main window controller
│   └── mainwindow.ui       # Qt Designer form
│
└── libs/
    └── json.hpp            # Vendored nlohmann/json single header
```

Generated files (build tree, Qt Creator settings, `ui_*.h`, `moc_*.cpp`, object
files and autosave copies) are intentionally ignored by Git.

## Architecture

The code is split into two layers:

* **`backend/`** — pure C++ domain model and application logic. Headers live in
  `backend/include/` and implementations in `backend/src/`. It has no
  dependency on Qt, which makes it testable and reusable.
* **`ui/`** — Qt Widgets layer. `main.cpp` starts the application and
  `MainWindow` owns the user interface defined in `mainwindow.ui`.

`CMakeLists.txt` exposes `backend/include/` and `ui/` as include directories, so
headers can be included by name (for example `#include "Student.h"`).

### Class hierarchy

```
Person (abstract)
├── Student (final)
└── Employee (final)

University
└── Dormitory
    ├── Block
    │   └── Room
    └── Restaurant
        └── RestaurantMenu

Account
├── StudentAccount
├── AdminAccount
└── BelkacemAccount
```

### Responsibilities

* **Person** stores identity data (name, birth date, gender, nationality) and
  exposes `displayInfo()` as a pure virtual function.
* **Student** adds the student ID, university, dormitory, room/block assignment,
  year of study, email/password validation and dormitory status queries.
* **Employee** adds an employee ID, assigned dormitories and a role.
* **University** keeps students grouped by year in an array of vectors and in a
  sorted multiset, plus the list of school names.
* **Dormitory / Block / Room / Restaurant** describe the physical campus layout.
* **DataManager** is intended to persist the model to JSON using
  `libs/json.hpp`.
* **Time / BirthDate** provide the current date and age calculation used by
  `Person`.

## Building

Requirements:

* CMake 3.16 or newer
* A C++17 compiler
* Qt 6 (or Qt 5) with the Widgets module

Using a terminal:

```bash
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/gcc_64
cmake --build build
./build/UNIDORMS
```

On Windows with the official Qt installer, a typical configuration is:

```powershell
cmake -S . -B build -G Ninja `
  -DCMAKE_PREFIX_PATH=C:/Qt/6.10.2/mingw_64 `
  -DCMAKE_CXX_COMPILER=C:/Qt/Tools/mingw1310_64/bin/g++.exe
cmake --build build
```

The project can also be opened directly in Qt Creator (`CMakeLists.txt`) and
built with the standard kit.

## Current status and next steps

* The class skeletons and the basic data model are implemented.
* Most member functions of `Dormitory`, `Block`, `Room`, `Restaurant`,
  `RestaurantMenu`, `DataManager` and `Account` are still empty stubs.
* The main window currently shows an empty form; views for login, students,
  rooms, restaurants and administration still need to be designed.
* Planned work: implement JSON persistence, add the login flow, build the
  management screens and cover the model with tests.

## Branching

| Branch    | Purpose                                             |
| --------- | --------------------------------------------------- |
| `main`    | Stable, integrated code (both layers)               |
| `backend` | Domain model, persistence and data logic            |
| `ui`      | Qt Widgets screens, forms and interactions          |

`backend` and `ui` start from `main` and are long-lived development lines.
Both contain the complete, buildable project; they mark where work belongs so
the application keeps compiling while each layer evolves. Keep each branch
focused on its layer, merge `main` into it when the other layer changes, and
merge it back into `main` once the work is ready. Short-lived feature branches
can branch off `backend` or `ui` and be merged back into them.

## Conventions

* C++17, Qt naming for the UI layer, `PascalCase` for classes.
* One class per header/source pair: header in `backend/include/`, implementation
  in `backend/src/`, UI files in `ui/`.
* Keep `backend/` free of Qt dependencies.
* Add new source files to the matching list in `CMakeLists.txt`.
