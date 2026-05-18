#ifndef MODELS_H
#define MODELS_H

#include <string>

// Simple data models used across the project.
// These are plain structs so beginners can read and modify them easily.
struct Date {
    int year;
    int month;
    int day;
};

struct Book {
    int id;                 // unique book identifier
    std::string title;      // book title text
    std::string author;     // author name
    bool isBorrowed;        // true if currently lent out
};

struct Member {
    int id;                 // unique member identifier
    std::string name;       // full name of member
};

struct BorrowRecord {
    int bookId;             // id of borrowed book
    int memberId;           // id of borrower
    Date borrowedOn;        // when borrowed
    Date dueOn;             // due date
};

enum ActionType {
    ACTION_BORROW = 1,
    ACTION_RETURN = 2
};

struct Action {
    ActionType type;
    BorrowRecord record;
};

#endif
