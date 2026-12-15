# C++ Simple Expense Tracker

A beginner-friendly Personal Expense Tracking System in C++ demonstrating core Data Structures and Object-Oriented Programming (OOP) concepts with MySQL through MAMP and MariaDB Connector/C.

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
- **MySQL Database**:
  - MAMP MySQL storage through MariaDB Connector/C prepared statements for user accounts, expenses, and budgets.

## 📦 Minimal Standard Libraries
- `<iostream>`
- `<fstream>`
- `<string>`
- `<cstdlib>`
- `<ctime>`
- `mysql.h` from MariaDB Connector/C

## 🛠️ How to Build and Run

### Prerequisites
- GCC / MinGW C++ compiler (`g++`)

### Build
Prerequisites: MAMP MySQL running on port `8889`, and MariaDB Connector/C installed at `C:\Program Files\MariaDB\MariaDB Connector C 64-bit`.

Copy `.env.example` to `.env`, then set your database credentials there. The local `.env` is ignored by Git. Set `EXPENSE_DB_USER` and `EXPENSE_DB_PASSWORD`; the connection defaults to `localhost:8889` and database `expense_tracker`. You can also set `EXPENSE_DB_HOST`, `EXPENSE_DB_PORT`, and `EXPENSE_DB_NAME`.

Build and run using `run.bat`. It builds the program if needed, sets the Connector/C runtime path and local MAMP TLS compatibility setting, then starts the app:
```cmd
run.bat
```
To compile manually:
```cmd
g++ -O2 -std=c++17 main.cpp -I"C:\Program Files\MariaDB\MariaDB Connector C 64-bit\include" -L"C:\Program Files\MariaDB\MariaDB Connector C 64-bit\lib" -lmariadb -o expense_tracker.exe
```

Run the application with `run.bat` so Windows can find the MariaDB runtime DLL and apply the local MAMP TLS compatibility setting.
