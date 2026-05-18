# Library Management System

A console-based library management system implemented in C++ that demonstrates fundamental data structures and algorithms.

## Features

- Add, delete, and search books
- Register library members
- Borrow and return books with due date tracking
- Track borrowing records using linked lists
- Find overdue books using recursive algorithms
- Undo/Redo functionality for borrow and return operations
- Dynamic array implementation for books and members
- Stack-based action history

## Data Structures Used

- Dynamic Arrays: For managing books and members collections
- Linked Lists: For storing borrow records
- Stacks: For implementing undo/redo functionality

## Project Structure

- `main.cpp`: Entry point with menu-driven interface
- `Library.h/cpp`: Main library management logic
- `Models.h`: Data structures (Book, Member, BorrowRecord, Date)
- `BookArray.h/cpp`: Dynamic array implementation for books
- `MemberArray.h/cpp`: Dynamic array implementation for members
- `BorrowLinkedList.h/cpp`: Linked list for borrow records
- `ActionStack.h/cpp`: Stack for undo/redo operations
- `DateUtils.h/cpp`: Date manipulation utilities

## Compilation

To compile the project, use a C++ compiler:

```bash
g++ -o library_app main.cpp Library.cpp BookArray.cpp MemberArray.cpp BorrowLinkedList.cpp ActionStack.cpp DateUtils.cpp
```

## Usage

Run the compiled executable:

```bash
./library_app
```

Follow the on-screen menu to:
1. Add Book
2. Delete Book
3. Search Book
4. List All Books
5. Add Member
6. Borrow Book
7. Return Book
8. Show Borrow Records
9. Find Overdue Books
10. Undo
11. Redo
0. Exit

## Requirements

- C++ compiler with C++11 support or later
- Standard C++ libraries
