#include "MemberArray.h"

// MemberArray implementation follows the same clear pattern as BookArray.
MemberArray::MemberArray() {
    capacity = 8;
    count = 0;
    data = new Member[capacity];
}

MemberArray::~MemberArray() {
    delete[] data;
}

void MemberArray::ensureCapacity() {
    if (count < capacity) return;

    int newCapacity = capacity * 2;
    Member* nextData = new Member[newCapacity];

    for (int i = 0; i < count; i++) {
        nextData[i] = data[i];
    }

    delete[] data;
    data = nextData;
    capacity = newCapacity;
}

int MemberArray::size() const {
    // current number of members
    return count;
}

bool MemberArray::add(const Member& member) {
    if (findById(member.id) != nullptr) return false;
    ensureCapacity();
    data[count] = member;
    count += 1;
    return true;
}

Member* MemberArray::findById(int id) {
    for (int i = 0; i < count; i++) {
        if (data[i].id == id) return &data[i];
    }
    return nullptr;
}

const Member* MemberArray::findById(int id) const {
    for (int i = 0; i < count; i++) {
        if (data[i].id == id) return &data[i];
    }
    return nullptr;
}

Member* MemberArray::at(int index) {
    if (index < 0 || index >= count) return nullptr;
    return &data[index];
}

const Member* MemberArray::at(int index) const {
    if (index < 0 || index >= count) return nullptr;
    return &data[index];
}
