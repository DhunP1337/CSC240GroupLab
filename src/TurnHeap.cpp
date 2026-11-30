// TurnHeap: array-based max-heap. Children of index i sit at 2i+1 and 2i+2.
// Author: Adrian Frimpong
#include "TurnHeap.h"

TurnHeap::TurnHeap(int capacity) {
    this->capacity = capacity;
    count = 0;
    items = new TurnEntry[capacity];
}

TurnHeap::~TurnHeap() { delete[] items; }

bool TurnHeap::insert(Monster* monster, bool isComputer) {
    if (monster->isKO() || count == capacity)
        return false;
    items[count] = TurnEntry{monster, isComputer};
    reheapUp(count);
    count++;
    return true;
}

TurnEntry TurnHeap::extractMax() {
    TurnEntry next = items[0];
    count--;
    items[0] = items[count];
    reheapDown(0);
    return next;
}

TurnEntry TurnHeap::peek() const { return items[0]; }

void TurnHeap::rebuild(Player* player, Player* computer) {
    clear();
    for (int i = 0; i < player->getMonsterCount(); i++)
        insert(player->getMonster(i), false);
    for (int i = 0; i < computer->getMonsterCount(); i++)
        insert(computer->getMonster(i), true);
}

void TurnHeap::clear() { count = 0; }

bool TurnHeap::isEmpty() const { return count == 0; }

int TurnHeap::size() const { return count; }

bool TurnHeap::isValidHeap() const {
    for (int child = 1; child < count; child++)
        if (movesBefore(items[child], items[(child - 1) / 2]))
            return false;
    return true;
}

bool TurnHeap::movesBefore(const TurnEntry& a, const TurnEntry& b) const {
    int speedA = a.monster->getSpeed();
    int speedB = b.monster->getSpeed();
    if (speedA != speedB)
        return speedA > speedB;
    return !a.isComputer && b.isComputer;
}

void TurnHeap::reheapUp(int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (!movesBefore(items[index], items[parent]))
            return;
        TurnEntry temp = items[index];
        items[index] = items[parent];
        items[parent] = temp;
        index = parent;
    }
}

void TurnHeap::reheapDown(int index) {
    while (true) {
        int left = 2 * index + 1;
        int right = left + 1;
        int first = index;
        if (left < count && movesBefore(items[left], items[first]))
            first = left;
        if (right < count && movesBefore(items[right], items[first]))
            first = right;
        if (first == index)
            return;
        TurnEntry temp = items[index];
        items[index] = items[first];
        items[first] = temp;
        index = first;
    }
}
