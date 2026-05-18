#ifndef BOOK_ARRAY_H
#define BOOK_ARRAY_H

#include "Models.h"

// Simple dynamic array for storing Book records.
// Implements minimal operations: add, find, remove, and access by index.
class BookArray {
private:
    Book* data;
    int count;
    int capacity;

    void ensureCapacity();

public:
    BookArray();
    ~BookArray();

    int size() const; // the current number of books stored in the array

    bool add(const Book& book); // bool return true if added successfully
    // or false if failed to add
    // it takes reference from the object book to make sure the original 
    // book is not modified


    Book* findById(int id); 
    
    const Book* findById(int id) const;

    // both fns linear search the book by ID, but using pointers
    // it reuturns null ptr if no book found
    // however the constant is not changeable


    bool removeById(int id);
    // simply removes the book by ID

    
    Book* at(int index);

    
    const Book* at(int index) const;
};

#endif
