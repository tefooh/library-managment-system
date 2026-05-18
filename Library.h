#ifndef LIBRARY_H
#define LIBRARY_H

#include <iostream>
#include <string>

#include "Models.h"
#include "BookArray.h"
#include "MemberArray.h"
#include "BorrowLinkedList.h"
#include "ActionStack.h"

// High-level application logic that ties data structures together.
// This class handles user actions and coordinates Books, Members, Borrows, and Actions.
class Library {
private:
    BookArray books;
    MemberArray members;
    BorrowLinkedList borrows;
    ActionStack undoStack;
    ActionStack redoStack;

    void clearInputLine();
    bool readIntSafely(int& value);
    Date readDate();
    void printOverdueRecursive(BorrowNode* node, const Date& today, bool& found) const;

public:
    void addBook();
    void deleteBook();
    void searchBook();
    void listBooks() const;

    void addMember();

    void borrowBook();
    void returnBook();
    void showBorrowRecords() const;

    void findOverdueRecursive();

    void undo();
    void redo();
};

#endif
