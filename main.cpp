#include <iostream>
#include "Library.h"

using namespace std;

void printMenu() {
    cout << "\n============================================\n";
    cout << " Library Management System\n";
    cout << "============================================\n";
    cout << "1. Add Book\n";
    cout << "2. Delete Book\n";
    cout << "3. Search Book\n";
    cout << "4. List All Books\n";
    cout << "5. Add Member\n";
    cout << "6. Borrow Book\n";
    cout << "7. Return Book\n";
    cout << "8. Show Borrow Records (Linked List)\n";
    cout << "9. Find Overdue Books (Recursive)\n";
    cout << "10. Undo\n";
    cout << "11. Redo\n";
    cout << "0. Exit\n";
    cout << "Choose an option: ";
}

int main() {
    Library library;

    // Welcome message for users running this project
    cout << "Welcome to our Library .\n";

    while (true) {
        printMenu();

        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            char c;
            while (cin.get(c) && c != '\n') {
            }
            cout << "Please enter a valid menu number.\n";
            continue;
        }

        if (choice == 1) library.addBook();
        else if (choice == 2) library.deleteBook();
        else if (choice == 3) library.searchBook();
        else if (choice == 4) library.listBooks();
        else if (choice == 5) library.addMember();
        else if (choice == 6) library.borrowBook();
        else if (choice == 7) library.returnBook();
        else if (choice == 8) library.showBorrowRecords();
        else if (choice == 9) library.findOverdueRecursive();
        else if (choice == 10) library.undo();
        else if (choice == 11) library.redo();
        else if (choice == 0) {
            cout << "Goodbye and good luck with your submission.\n";
            break;
        } else {
            cout << "Option not in menu. Try again.\n";
        }
    }

    return 0;
}
