#ifndef MEMBER_ARRAY_H
#define MEMBER_ARRAY_H

#include "Models.h"

// Simple dynamic array for storing Member records.
// Mirrors BookArray but uses Member type.
class MemberArray {
private:
    Member* data;
    int count;
    int capacity;

    void ensureCapacity();

public:
    MemberArray();
    ~MemberArray();

    int size() const;
    bool add(const Member& member);
    Member* findById(int id);
    const Member* findById(int id) const;  
    Member* at(int index);
    const Member* at(int index) const;
};

#endif
