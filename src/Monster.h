#ifndef MONSTER_H
#define MONSTER_H
// Monster: HP, speed, up to MAX_MOVES moves, KO state. Owned by its Player.
// Agreed interface from feature-headers; Dhun owns Monster.cpp.
#include "Move.h"
#include <string>

const int MAX_MOVES = 4;

class Monster {
  public:
    Monster(const std::string& name, int hp, int speed);
    // Pre:  hp > 0, speed >= 0.
    // Post: Monster has full HP, no moves, and is not KO'd.
    std::string getName() const;
    // Post: Function value = monster's name.
    int getHP() const;
    // Post: Function value = current HP (0 when KO'd).
    int getSpeed() const;
    // Post: Function value = speed; higher moves first in TurnHeap.
    bool isKO() const;
    // Post: Function value = (monster is knocked out).
    void takeDamage(int amount);
    // Pre:  amount >= 0.
    // Post: HP drops by amount, floored at 0; isKO() is true once HP reaches 0.
    void setHP(int hp);
    // Post: HP = hp. Used by undo.
    void setKO(bool ko);
    // Post: KO state = ko. Used by undo.
    bool addMove(const Move& move);
    // Post: If fewer than MAX_MOVES moves, move is added and returns true; else false.
    const Move& getMove(int index) const;
    // Pre:  0 <= index < getMoveCount().
    // Post: Function value = the move at index.
    int getMoveCount() const;
    // Post: Function value = number of moves.

  private:
    std::string name;
    int hp;
    int speed;
    bool ko;
    Move moves[MAX_MOVES];
    int moveCount;
};

#endif
