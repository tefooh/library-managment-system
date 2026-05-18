#ifndef ACTION_STACK_H
#define ACTION_STACK_H

#include "Models.h"

// Simple stack implementation for storing Action items (used for undo/redo).
// Implemented with a dynamic array for simplicity and performance.
class ActionStack {
private:
    Action* data;  
    /* struct Action {
    ActionType type;
    BorrowRecord record;
    };                */
    int count;
    int capacity;

    void ensureCapacity();

public:
    ActionStack();
    ~ActionStack();

    bool isEmpty() const; //to check if the stack is empty or not we use bool
    void push(const Action& action); //adding new element to the stack 
    bool pop(Action& outAction); //removing element from the stack 
    void clear(); //clearing the whole stack 
};

#endif
