#include "ActionStack.h"

ActionStack::ActionStack() { //2olna constructor def.
    capacity = 8;
    count = 0;
    data = new Action[capacity]; //created array 
}

ActionStack::~ActionStack() { //destructor def.
    delete[] data;
}

void ActionStack::ensureCapacity() { //same as dynamic arrays
    if (count < capacity) return;

    int newCapacity = capacity * 2;
    Action* nextData = new Action[newCapacity];

    for (int i = 0; i < count; i++) {
        nextData[i] = data[i];
    }

    delete[] data;
    data = nextData;
    capacity = newCapacity;
}

bool ActionStack::isEmpty() const { //we can add the if condition directly in the return
    // it asks if the count = 0, then it is empty, and it returns true since it is bool
    // True when there are no actions stored
    return count == 0;
}

void ActionStack::push(const Action& action) { 
    // Append action to end; stack top is at the highest used index
    ensureCapacity();
    data[count] = action; //adding new action 3adyy
    count += 1;
}

bool ActionStack::pop(Action& outAction) {
    if (count == 0) return false; //if empty returns false
    count -= 1; // if not empty then decrement the count firstly
    outAction = data[count]; //then we pop the last element
    return true;
}

void ActionStack::clear() {
    // Do not delete backing array; just reset the count for simplicity
    count = 0; //easy
}
