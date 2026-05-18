#include "BookArray.h"

// Implementation notes:
// We use a raw array to keep the implementation simple for learning.
// When the array is full, we allocate a new larger array and copy items.
BookArray::BookArray() { //constructor def.
    capacity = 8; //size of the dynamic array
    count = 0; //number of the current elements
    data = new Book[capacity]; //created a dynamic array 
}

BookArray::~BookArray() { //destructor def.
    delete[] data; //delete the data
}

void BookArray::ensureCapacity() { 
    // Double capacity when full — amortized O(1) for adds.
    if (count < capacity) return; //if the count is less than the capacity simply return nothing and close this function.
    //if not then do the following:

    int newCapacity = capacity * 2;
    Book* nextData = new Book[newCapacity];

    for (int i = 0; i < count; i++) {
        nextData[i] = data[i];
    }

    delete[] data;
    data = nextData;
    capacity = newCapacity;
}

int BookArray::size() const {
    // Number of elements currently stored
    return count;
}

bool BookArray::add(const Book& book) {
    // Prevent duplicates by id
    if (findById(book.id) != 0) return false;
    ensureCapacity();
    data[count] = book;
    count += 1;
    return true;
}

Book* BookArray::findById(int id) {
    // Linear search — O(n). Easy to understand for beginners.
    for (int i = 0; i < count; i++) {
        if (data[i].id == id) return &data[i];
    }
    return nullptr;
}

const Book* BookArray::findById(int id) const {
    for (int i = 0; i < count; i++) {
        if (data[i].id == id) return &data[i];
    }
    return nullptr;
}

bool BookArray::removeById(int id) { //and here it inputs the id of book so we search with it
    // Find position and shift left to keep array dense.
    int pos = -1; //create a variable to remeber the position of the book we want to delete, -1 becuase is is not a valid
    //index array.
    for (int i = 0; i < count; i++) { //linear search casually
        if (data[i].id == id) {
            pos = i; //we store the position of the book we wanna delete
            break;
        }
    }

    if (pos == -1) return false; //if we didnt find it return false

    for (int i = pos; i < count - 1; i++) { //here we shift, we start looping from the pos, and count-1 becuase its array 
        data[i] = data[i + 1]; //et7ark one place to the right
    }
    count -= 1; //decrease element 3ady 
    return true;
}

Book* BookArray::at(int index) { //beydawr 3ala book mo3ayan 
    if (index < 0 || index >= count) return nullptr; 
    return &data[index];
}

const Book* BookArray::at(int index) const { //da read only
    if (index < 0 || index >= count) return nullptr;
    return &data[index];
}
