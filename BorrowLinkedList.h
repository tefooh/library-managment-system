#ifndef BORROW_LINKED_LIST_H
#define BORROW_LINKED_LIST_H

#include "Models.h"

// Singly linked list to store active borrow records.
// Nodes are allocated on the heap; this keeps insertion and removal logic explicit.
struct BorrowNode {
    BorrowRecord data;
    BorrowNode* next;
}; //created a datatype for a node used for the linked list, consists of two parts data and next 

class BorrowLinkedList {
private:
    BorrowNode* head; //created a node head

public:
    BorrowLinkedList(); //constructor
    ~BorrowLinkedList(); //destructor

    void clear(); //just clears everything

    void addFront(const BorrowRecord& rec); //adding in the front

    bool removeByBookId(int bookId, BorrowRecord* removedRecord); //remove by book id

    BorrowNode* findByBookId(int bookId) const; //linear searching the book by id
    
    BorrowNode* getHead() const;
};

#endif
