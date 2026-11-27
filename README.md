# C++ Simple Expense Tracker

A beginner-friendly Personal Expense Tracking System in C++ demonstrating core Data Structures and Object-Oriented Programming (OOP) concepts with a local SQLite database.

## 🚀 Features & Data Structures Demonstrated

- **OOP (Object-Oriented Programming)**:
  - `Expense` class with encapsulated private fields (`id`, `amount`, `category`, `date`, `description`).
  - **Constructor Overloading**: Default constructor and parameterized constructor.
  - **Method Overloading**: Overloaded search by ID and search by category.
- **Singly Linked List (SLL)**:
  - `CategoryList` with `SLLNode` dynamically managing unique categories.
- **Doubly Linked List (DLL)**:
  - `ExpenseDLL` with `DLLNode` (`prev` and `next` pointers) holding transactions.
  - Supports **forward traversal** (oldest first) and **backward traversal** (newest first).
- **Stack (LIFO)**:
  - `ExpenseStack` with `StackNode` implementing an **Undo Last Added Expense** feature.
- **File I/O (`<fstream>`)**:
  - CSV export and import.
- **SQLite Database**:
  - Local database storage using prepared statements for user accounts, transactions, and monthly budget limits.

## 📦 Minimal Standard Libraries
- `<iostream>`
- `<fstream>`
- `<string>`
- `<cstdlib>`
- `<ctime>`
- `"sqlite3.h"`

## 🛠️ How to Build and Run

### Prerequisites
- GCC / MinGW C++ compiler (`g++`)

### Build
Run the build script:
```cmd
build.bat
```
Or compile manually:
```cmd
g++ -O2 -std=c++17 -static -static-libgcc -static-libstdc++ main.cpp sqlite3.o -o expense_tracker.exe
```

### Run
```cmd
.\expense_tracker.exe
```
