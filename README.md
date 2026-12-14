# Library Management System — C++ OOP Project

A complete, menu-driven console application written in C++ for an
**Object-Oriented Programming (OOP)** course. It manages a library's
books and members, issues and returns books, calculates overdue fines,
and saves everything to text files so the data persists between runs.

## Features

- Add, display, search and remove books (ISBN, title, author, category,
  number of copies)
- Add, display and remove members (Student or Faculty)
- Issue books with real library rules:
  - a book can only be issued if a copy is available
  - students may borrow **3** books, faculty members **5**
  - the same member cannot borrow the same book twice
- Return books with automatic overdue fine calculation
  (14-day loan period, Rs. 10 per overdue day)
- View exactly which books a member currently has
- Library statistics: titles, copies available/issued, member counts
- Built-in sample data (6 classic CS books, 3 members) to try instantly
- Data persistence in `books.txt` and `members.txt`
- Input validation throughout

## OOP concepts demonstrated

| Concept | Where it is used |
| --- | --- |
| Classes & objects | `Book`, `Member`, `Librarian`, `Library` |
| Encapsulation | private data members, access only via member functions |
| Constructors | parameterised constructors; `Book` also uses a delegating constructor |
| Inheritance | `Member` and `Librarian` inherit from `Person` |
| Abstraction | `Person` is abstract — `role()` is a pure virtual function |
| Polymorphism | virtual `role()` / `display()`; staff shown through `Person*` pointers |
| Composition | `Library` contains `Book` and `Member` objects |
| Operator-free clean design | each class in its own header/source pair |
| File handling | `Library::save()` / `Library::load()` |

## Class diagram (text form)

```text
                 +------------------+
                 |      Person      |   (abstract)
                 +------------------+
                 | id, name, email  |
                 | role() = 0       |
                 | display()        |
                 +--------+---------+
                          ^
              +-----------+-----------+
              |                       |
      +-------+--------+     +--------+-------+
      |     Member     |     |   Librarian    |
      +----------------+     +----------------+
      | membershipType |     | shift          |
      | borrowedIsbns  |     +----------------+
      | borrowingLimit |
      +----------------+

      +----------------+     contains     +----------------+
      |    Library     | o--------------> |      Book      |
      +----------------+                  +----------------+
      | books, members |                  | isbn, title,   |
      | issue / return |                  | author, copies |
      | fines, files   |                  | issue / return |
      +----------------+                  +----------------+
```

## How to compile and run

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude -o library_management src/*.cpp
./library_management
```

Or simply:

```bash
make
./library_management
```

On Windows with MinGW:

```bat
g++ -std=c++17 -Iinclude -o library_management.exe src\*.cpp
library_management.exe
```

## How to use

1. Run the program and choose **13** to load sample data.
2. Try issuing a book: option **6**, member ID `1`,
   ISBN `9780321563842` (*The C++ Programming Language*).
3. Return it with option **7** — say it was kept 20 days to see the
   overdue fine being calculated.
4. Choose **0** to exit. Data is saved automatically and reloaded next run.

## Project structure

```text
.
├── include/
│   ├── Person.h    # abstract base class
│   ├── Book.h
│   ├── Member.h    # Member + Librarian
│   └── Library.h
├── src/
│   ├── Person.cpp
│   ├── Book.cpp
│   ├── Member.cpp
│   ├── Library.cpp # business rules + file handling
│   └── main.cpp    # menu / user interface
├── Makefile
└── README.md
```

## Author

Muhammad Saad Afzal — [github.com/muhammadsaadafzal1-code](https://github.com/muhammadsaadafzal1-code)
