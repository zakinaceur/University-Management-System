# UNIDORMS

A desktop app to manage university dormitories and their restaurants. It is an OOP project, written in C++17 with Qt Widgets.

**To try it, sign in with `admin@ensia.edu.dz` / `admin123`**, or create your own
account from the login screen. the demo account comes with a ready dataset for testing

## What you can do

| Screen | What it does |
| --- | --- |
| Login | Sign in or create a staff account |
| Dashboard | See the totals, how full each dormitory is and the latest changes |
| Students | Search, add, edit and delete students |
| Dormitories | Manage dormitories and their blocks |
| Rooms | Put students in rooms, remove them, close a room for repairs |
| Restaurant | Edit and publish the menu of each dormitory |

The first time you start the app, it creates sample data for you to play with.

Also:

* The app contains three languages **English, French and Arabic**. Pick one from the list at the
  top of the login screen or the main window.
* **Family names are written in capitals** (Yasmine BENALI), so they are easy to
  spot.
* For **dates**, type the digits or pick a day in the calendar.
* **No scrolling:** every page fits the screen, and long lists have page
  buttons. A meal holds up to 9 dishes.

## Screenshots

The data you see here is the sample data.

![Dashboard](docs/screenshots/dashboard.png)

| Login | Students |
| --- | --- |
| ![Login](docs/screenshots/login.png) | ![Students](docs/screenshots/students.png) |

| Rooms | Restaurant |
| --- | --- |
| ![Rooms](docs/screenshots/rooms.png) | ![Restaurant](docs/screenshots/restaurant.png) |

## How to run it

You need **Qt 6.5 or newer** (with the Svg module
and Qt Linguist tools), which comes with a compiler
and CMake.

1. Open **Qt Creator**.
2. Open the file `CMakeLists.txt`.
3. Choose a kit (for example *Desktop Qt MinGW 64-bit*).
4. Press **Run**.

If you start the `.exe` yourself on Windows and it crashes or says a DLL is
missing, run it from Qt Creator instead. It is usually the wrong DLL being
loaded, not a bug in the code.

## Folders

```
UNIDORMS/
├── backend/        The classes of the app, in plain C++ (no Qt)
│   ├── include/    Header files (.h)
│   └── src/        Source files (.cpp)
├── ui/             The windows you see, made with Qt
│   ├── pages/      One class for each screen
│   ├── dialogs/    Pop-up forms and confirmations
│   ├── panels/     Details shown on the right side
│   ├── widgets/    Small parts used in many places
│   └── services/   DataService and the sample data
├── resources/      Style sheet, fonts, icons and translations
├── tests/          Automatic tests
└── libs/           json.hpp, used to save the data
```

## The main classes

```
Person (abstract)
├── Student
└── Employee

University
├── Students
├── Employees
└── Dormitories
    ├── Blocks
    │   └── Rooms
    └── Restaurant
        └── Menu

AccountManager
└── Accounts        (the staff who can sign in)
```

The OOP ideas used:

* **Inheritance:** `Student` and `Employee` are both a `Person`.
* **Polymorphism:** `Person` has a pure virtual function, `displayInfo()`, and
  each child class writes its own version.
* **Encapsulation:** data is private. For example, a `Room` will not accept more
  students than it has beds.
* **Composition:** a dormitory *has* blocks, and a block *has* rooms.

## How a change works

For example, adding a student:

1. The form (in `ui/`) sends what you typed to `DataService`.
2. `DataService` checks it, for example that the email is valid.
3. The `backend` classes make the change.
4. `DataService` saves the file and the screen updates.

The screens never change the data directly. This keeps all the checks in one
place.

## Saved data

Everything is saved in one JSON file. On Windows it is here:

```
%APPDATA%\ENSIA\UNIDORMS\unidorms_data.json
```

Delete this file to start again with fresh sample data.

Passwords are not saved as plain text, only as a salted hash. This is fine for a
school project, but a real product should use a stronger method.

## Translations

The French and Arabic texts are in `resources/i18n/`. In the code, put every text
the user reads inside `tr()`. Then collect the new texts with:

```
lupdate ui -ts resources/i18n/unidorms_fr.ts resources/i18n/unidorms_ar.ts
```

Translate them in **Qt Linguist** and build again.

## Rules for new accounts

* The full name has at least 3 characters.
* The email is complete (like `name@ensia.edu.dz`) and not already used.
* The password has at least 8 characters, with a capital letter, a small letter
  and a digit.

The demo account is the only exception to the password rule.

## Not done yet

* Changing your password from the app.
* A screen for employees.
* Limiting who can create an account (now anyone who opens the app can).
* The meal statistics are example numbers. The app does not count meals.

## Working on the project

The project uses three branches: `main` (the stable version), `backend`
(classes and data) and `ui` (screens). Work on the branch that matches your
change, then merge into `main` when it works.

* Class names look like `ThisOne`.
* Do not use Qt inside `backend/`.
* When you add a file, add it to `CMakeLists.txt` too.
