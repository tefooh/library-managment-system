#include "BorrowLinkedList.h"

BorrowLinkedList::BorrowLinkedList() { //def constructor, so the head is nullptr by default
    //head is the first node and tail is the last 
    head = nullptr;
}

BorrowLinkedList::~BorrowLinkedList() {
    clear(); //destructor to clear it is a function
}

void BorrowLinkedList::clear() {
    // Delete all nodes to avoid memory leaks
    BorrowNode* cur = head; //created a pointer cur (current) 3shan yeshawer 3ala el head (first node)
    while (cur != nullptr) { //tool ma el cur mesh nullptr (ya3ni fe value)
        BorrowNode* temp = cur; //hay3ml temp yo7ot feha el value de
        cur = cur->next; // w yo2om meshawr el cur 3ala el next 
        delete temp; //emsa7 el temp
    }
    head = nullptr; //be2e5tesar howa hemshy b loop 3ala kol el
    // nodes, kol node mesh b nullptr hay2om maskeha wakhedha 3ala temp
    // w ye2om meshawer el cur node 3ala el next ely ba3do
    // w yemsa7 el temp
    // keda howa mas7 el node, w fel akhr yo2om wakhed el head (first node) w meshawr 3ala nullptr
    // 3shan yerga3 clear
}

/*
C++
// 1. Start at the front of the train
BorrowNode* cur = head; 

  head (and cur)
   |
   v
[Book #99] ---> [Book #10] ---> nullptr

while (cur != nullptr) {
    // 2. Grab the current car with a 'temp' pointer so we don't lose it.
    BorrowNode* temp = cur; 
  temp (and cur)
   |
   v
[Book #99] ---> [Book #10] ---> nullptr

    // 3. Move 'cur' forward to the next car safely.
    cur = cur->next; 

  temp             cur
   |                |
   v                v
[Book #99] ---> [Book #10] ---> nullptr

    // 4. Destroy the 'temp' car left behind!
    delete temp; 

                   cur
                    |
                    v
 (Destroyed) ---> [Book #10] ---> nullptr

} // Loop repeats until 'cur' falls off the end (becomes nullptr)

// 5. The list is entirely gone. Set head to nullptr so the program knows it's empty.
head = nullptr; 

head ---> nullptr
*/

void BorrowLinkedList::addFront(const BorrowRecord& rec) {
    // Create a new node and insert it at the front (head)
    BorrowNode* node = new BorrowNode; //line of code to create a new node
    node->data = rec; //de value el data el 3ayzeen no7otaha
    node->next = head; //connect the next to the old head
    head = node; //and make the old head a nomral node
}



// 1. We start with a list that has one book (#25)
// head ---> [Book #25] ---> nullptr

// 2. Ask the computer to build a new empty car.
// BorrowNode* node = new BorrowNode;
/*
node (holding the new car)
   |
   v
[Empty]

  head
   |
   v
[Book #25] ---> nullptr

// 3. Put the cargo inside.
node->data = rec;

node 
   |
   v
[Book #99]

  head
   |
   v
[Book #25] ---> nullptr

// 4. Hook the new car's "next" pointer to wherever 'head' is pointing.
node->next = head;

node                     head
   |                        |
   v                        v
[Book #99] --------------> [Book #25] ---> nullptr

// 5. Move the 'head' signpost to our new car. It's now officially the front!
head = node;

head (and node)
   |
   v
[Book #99] ---> [Book #25] ---> nullptr

*/

bool BorrowLinkedList::removeByBookId(int bookId, BorrowRecord* removedRecord) {
    BorrowNode* cur = head;
    BorrowNode* prev = nullptr;

    while (cur != nullptr) {
        if (cur->data.bookId == bookId) {
            if (removedRecord != nullptr) {
                *removedRecord = cur->data;
            }

            if (prev == nullptr) {
                head = cur->next;
            } else {
                prev->next = cur->next;
            }

            delete cur;
            return true;
        }

        prev = cur;
        cur = cur->next;
    }

    return false;
}

/*
// We found it! 'cur' is pointing to Book #10, and 'prev' is pointing to the car behind it.
                 prev             cur
                  |                |
                  v                v
  head --->  [Book #99] ---> [Book #10] ---> [Book #25] ---> nullptr

  // 1. Detach the hook! Tell the previous car to point to the car AFTER the current one.
prev->next = cur->next;
     
                 prev             cur
                  |                |
                  v                v
  head --->  [Book #99] -------------------> [Book #25] ---> nullptr
                                   |
                               [Book #10] (Disconnected!)

                               // 2. Destroy the unhooked car to free up memory.
delete cur;
*/
/*
                 prev             
                  |                
                  v                
  head --->  [Book #99] ---> [Book #25] ---> nullptr
*/

BorrowNode* BorrowLinkedList::findByBookId(int bookId) const {
    BorrowNode* cur = head;
    while (cur != nullptr) {
        if (cur->data.bookId == bookId) return cur;
        cur = cur->next;
    }
    return nullptr;
}

BorrowNode* BorrowLinkedList::getHead() const {
    return head;
}
