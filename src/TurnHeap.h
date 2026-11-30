#ifndef TURNHEAP_H
#define TURNHEAP_H
// TurnHeap: max-heap of monsters by speed, rebuilt each round. Ties go to the player.
// Never owns the monsters. Author: Adrian Frimpong
#include "Player.h"

struct TurnEntry {
    Monster* monster;
    bool isComputer;
};

class TurnHeap {
  public:
    TurnHeap(int capacity = 2 * MAX_MONSTERS);
    // Pre:  capacity > 0.
    // Post: Empty heap that holds up to capacity entries.
    ~TurnHeap();
    // Post: Heap storage is freed; monsters are not deleted.
    TurnHeap(const TurnHeap&) = delete;
    TurnHeap& operator=(const TurnHeap&) = delete;

    bool insert(Monster* monster, bool isComputer);
    // Pre:  monster != nullptr.
    // Post: If monster isn't KO'd and the heap isn't full, it is queued and returns true; else false.
    TurnEntry extractMax();
    // Pre:  !isEmpty().
    // Post: Removes and returns the entry that moves next (fastest; ties go to the player).
    TurnEntry peek() const;
    // Pre:  !isEmpty().
    // Post: Function value = the entry extractMax() would return; heap unchanged.
    void rebuild(Player* player, Player* computer);
    // Pre:  player and computer are not nullptr.
    // Post: Heap holds exactly the non-KO'd monsters of both sides.
    void clear();
    // Post: isEmpty() is true.
    bool isEmpty() const;
    // Post: Function value = (size() == 0).
    int size() const;
    // Post: Function value = number of queued entries.
    bool isValidHeap() const;
    // Post: Function value = (every parent moves no later than its children).

  private:
    bool movesBefore(const TurnEntry& a, const TurnEntry& b) const;
    void reheapUp(int index);
    void reheapDown(int index);
    TurnEntry* items;
    int capacity;
    int count;
};

#endif
