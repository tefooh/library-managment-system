#include "Library.h"
#include "DateUtils.h"

using namespace std;

// Library: glue code connecting data structures to user input.
// Functions below are intentionally written in a straightforward style
// so beginners can trace program flow easily.

void Library::clearInputLine() {
    char c;
    while (cin.get(c) && c != '\n') {
    }
}

bool Library::readIntSafely(int& value) {
    cin >> value;
    if (cin.fail()) {
        cin.clear();
        clearInputLine();
        return false;
    }
    return true;
}

Date Library::readDate() {
    Date d;
    while (true) {
        cout << "Enter date (YYYY MM DD): ";
        if (!readIntSafely(d.year)) {
            cout << "Invalid year input.\n";
            continue;
        }
        if (!readIntSafely(d.month)) {
            cout << "Invalid month input.\n";
            continue;
        }
        if (!readIntSafely(d.day)) {
            cout << "Invalid day input.\n";
            continue;
        }

        if (!isValidDate(d)) {
            cout << "That date is not valid. Please try again.\n";
            continue;
        }

        return d;
    }
}

void Library::addBook() {
    Book b;
    b.isBorrowed = false;

    cout << "Enter new book ID: ";
    if (!readIntSafely(b.id)) {
        cout << "Invalid book ID.\n";
        return;
    }

    if (books.findById(b.id) != nullptr) {
        cout << "Book ID already exists.\n";
        return;
    }

    clearInputLine();
    cout << "Enter title: ";
    getline(cin, b.title);
    cout << "Enter author: ";
    getline(cin, b.author);

    books.add(b);
    cout << "Book added successfully.\n";
}

void Library::deleteBook() {
    int id;
    cout << "Enter book ID to delete: ";
    if (!readIntSafely(id)) {
        cout << "Invalid ID.\n";
        return;
    }

    Book* b = books.findById(id);
    if (b == nullptr) {
        cout << "Book not found.\n";
        return;
    }

    if (b->isBorrowed) {
        cout << "Cannot delete. Book is currently borrowed.\n";
        return;
    }

    books.removeById(id);
    cout << "Book deleted.\n";
}

void Library::searchBook() {
    if (books.size() == 0) {
        cout << "No books in catalog.\n";
        return;
    }

    int mode;
    cout << "Search by 1) ID or 2) Title keyword: ";
    if (!readIntSafely(mode)) {
        cout << "Invalid choice.\n";
        return;
    }

    if (mode == 1) {
        int id;
        cout << "Enter book ID: ";
        if (!readIntSafely(id)) {
            cout << "Invalid ID.\n";
            return;
        }

        const Book* b = books.findById(id);
        if (b == nullptr) {
            cout << "No book found with that ID.\n";
            return;
        }

        cout << "Found: [" << b->id << "] " << b->title << " by " << b->author
             << " | " << (b->isBorrowed ? "Borrowed" : "Available") << "\n";
        return;
    }

    if (mode == 2) {
        clearInputLine();
        string key;
        cout << "Enter title keyword: ";
        getline(cin, key);

        bool found = false;
        for (int i = 0; i < books.size(); i++) {
            const Book* b = books.at(i);
            if (b != nullptr && b->title.find(key) != string::npos) {
                found = true;
                cout << "- [" << b->id << "] " << b->title << " by " << b->author
                     << " | " << (b->isBorrowed ? "Borrowed" : "Available") << "\n";
            }
        }

        if (!found) {
            cout << "No matching book titles found.\n";
        }
        return;
    }

    cout << "Invalid option.\n";
}

void Library::listBooks() const {
    if (books.size() == 0) {
        cout << "Catalog is empty.\n";
        return;
    }

    cout << "\nBook Catalog:\n";
    for (int i = 0; i < books.size(); i++) {
        const Book* b = books.at(i);
        if (b != nullptr) {
            cout << "- [" << b->id << "] " << b->title << " by " << b->author
                 << " | " << (b->isBorrowed ? "Borrowed" : "Available") << "\n";
        }
    }
}

void Library::addMember() {
    Member m;

    cout << "Enter new member ID: ";
    if (!readIntSafely(m.id)) {
        cout << "Invalid member ID.\n";
        return;
    }

    if (members.findById(m.id) != 0) {
        cout << "Member ID already exists.\n";
        return;
    }

    clearInputLine();
    cout << "Enter member name: ";
    getline(cin, m.name);

    members.add(m);
    cout << "Member added successfully.\n";
}

void Library::borrowBook() {
    int bookId;
    int memberId;
    int loanDays;

    cout << "Enter book ID to borrow: ";
    if (!readIntSafely(bookId)) {
        cout << "Invalid book ID.\n";
        return;
    }

    cout << "Enter member ID: ";
    if (!readIntSafely(memberId)) {
        cout << "Invalid member ID.\n";
        return;
    }

    Book* b = books.findById(bookId);
    if (b == nullptr) {
        cout << "Book not found.\n";
        return;
    }

    if (b->isBorrowed) {
        cout << "Book is already borrowed.\n";
        return;
    }

    Member* m = members.findById(memberId);
    if (m == nullptr) {
        cout << "Member not found.\n";
        return;
    }

    cout << "Borrow date details:\n";
    Date borrowDate = readDate();

    cout << "Enter loan period (days): ";
    if (!readIntSafely(loanDays) || loanDays <= 0) {
        cout << "Loan period must be a positive integer.\n";
        return;
    }

    BorrowRecord rec;
    rec.bookId = bookId;
    rec.memberId = memberId;
    rec.borrowedOn = borrowDate;
    rec.dueOn = addDays(borrowDate, loanDays);

    borrows.addFront(rec);
    b->isBorrowed = true;

    Action a;
    a.type = ACTION_BORROW;
    a.record = rec;
    undoStack.push(a);
    redoStack.clear();

    cout << "Borrow successful. Due date: " << dateToString(rec.dueOn) << "\n";
}

void Library::returnBook() {
    int bookId;
    cout << "Enter book ID to return: ";
    if (!readIntSafely(bookId)) {
        cout << "Invalid book ID.\n";
        return;
    }

    Book* b = books.findById(bookId);
    if (b == nullptr) {
        cout << "Book not found.\n";
        return;
    }

    if (!b->isBorrowed) {
        cout << "This book is not currently borrowed.\n";
        return;
    }

    BorrowRecord removed;
    bool ok = borrows.removeByBookId(bookId, &removed);
    if (!ok) {
        cout << "Borrow record not found.\n";
        return;
    }

    b->isBorrowed = false;

    Action a;
    a.type = ACTION_RETURN;
    a.record = removed;
    undoStack.push(a);
    redoStack.clear();

    cout << "Return successful.\n";
}

void Library::showBorrowRecords() const {
    BorrowNode* cur = borrows.getHead();
    if (cur == nullptr) {
        cout << "No active borrow records.\n";
        return;
    }

    cout << "\nActive Borrow Records:\n";
    while (cur != nullptr) {
        const Book* b = books.findById(cur->data.bookId);
        const Member* m = members.findById(cur->data.memberId);

        cout << "- Book: " << (b ? b->title : "Unknown")
             << " (ID " << cur->data.bookId << ")"
             << ", Borrower: " << (m ? m->name : "Unknown")
             << " (ID " << cur->data.memberId << ")"
             << ", Borrowed: " << dateToString(cur->data.borrowedOn)
             << ", Due: " << dateToString(cur->data.dueOn)
             << "\n";

        cur = cur->next;
    }
}

void Library::printOverdueRecursive(BorrowNode* node, const Date& today, bool& found) const {
    if (node == nullptr) return;

    if (dateLess(node->data.dueOn, today)) {
        found = true;
        const Book* b = books.findById(node->data.bookId);
        const Member* m = members.findById(node->data.memberId);

        cout << "- Book: " << (b ? b->title : "Unknown")
             << " (ID " << node->data.bookId << ")"
             << ", Borrower: " << (m ? m->name : "Unknown")
             << " (ID " << node->data.memberId << ")"
             << ", Due: " << dateToString(node->data.dueOn)
             << "\n";
    }

    // Recurse to the next node — simple and readable for learners.
    printOverdueRecursive(node->next, today, found);
}

void Library::findOverdueRecursive() {
    if (borrows.getHead() == nullptr) {
        cout << "No active borrow records.\n";
        return;
    }

    cout << "Enter today's date to check overdue records:\n";
    Date today = readDate();

    bool found = false;
    cout << "\nOverdue Books:\n";
    printOverdueRecursive(borrows.getHead(), today, found);

    if (!found) {
        cout << "No overdue books found.\n";
    }
}

void Library::undo() {
    Action a;
    if (!undoStack.pop(a)) {
        cout << "Nothing to undo.\n";
        return;
    }

    if (a.type == ACTION_BORROW) {
        BorrowRecord removed;
        borrows.removeByBookId(a.record.bookId, &removed);
        Book* b = books.findById(a.record.bookId);
        if (b != 0) b->isBorrowed = false;
        cout << "Undo: borrow operation reverted.\n";
    } else {
        borrows.addFront(a.record);
        Book* b = books.findById(a.record.bookId);
        if (b != 0) b->isBorrowed = true;
        cout << "Undo: return operation reverted.\n";
    }

    redoStack.push(a);
}

void Library::redo() {
    Action a;
    if (!redoStack.pop(a)) {
        cout << "Nothing to redo.\n";
        return;
    }

    if (a.type == ACTION_BORROW) {
        borrows.addFront(a.record);
        Book* b = books.findById(a.record.bookId);
        if (b != 0) b->isBorrowed = true;
        cout << "Redo: borrow operation applied again.\n";
    } else {
        BorrowRecord removed;
        borrows.removeByBookId(a.record.bookId, &removed);
        Book* b = books.findById(a.record.bookId);
        if (b != 0) b->isBorrowed = false;
        cout << "Redo: return operation applied again.\n";
    }

    undoStack.push(a);
}
