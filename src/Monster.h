#ifndef MONSTER_H
#define MONSTER_H
// Monster: HP, speed, type, status effects, up to MAX_MOVES moves, KO state. Owned by its Player.
// Agreed interface from feature-headers; Dhun owns Monster.cpp.
#include "Move.h"
#include <string>

const int MAX_MOVES = 4;

enum class MonsterType
{
  CRYPTO,
  MYTHOS,
  MONO
};

class Monster
{
public:
  Monster(const std::string &name, int hp, int speed, MonsterType type = MonsterType::MONO);
  // Pre:  hp > 0, speed >= 0.
  // Post: Monster has full HP, no moves, no active status effects, and is not KO'd.
  std::string getName() const;
  // Post: Function value = monster's name.
  MonsterType getType() const;
  // Post: Function value = monster's elemental archetype (CRYPTO, MYTHOS, or MONO).
  int getHP() const;
  // Post: Function value = current HP (0 when KO'd).
  int getMaxHP() const;
  // Post: Function value = starting max HP.
  int getSpeed() const;
  // Post: Function value = speed; higher moves first in TurnHeap.
  bool isKO() const;
  // Post: Function value = (monster is knocked out).
  void takeDamage(int amount);
  // Pre:  amount >= 0.
  // Post: HP drops by amount, floored at 0; isKO() is true once HP reaches 0.
  void heal(int amount);
  // Pre:  amount >= 0.
  // Post: If not KO'd, HP increases by amount, capped at getMaxHP().
  void attack(int moveIndex, Monster &target);
  // Pre:  0 <= moveIndex < getMoveCount(), !isKO(), !target.isKO().
  // Post: Applies move damage (with type advantage) and any secondary MoveEffect to target or self.
  void applyCorrupt(int damagePerTurn, int turns);
  // Pre:  damagePerTurn >= 0, turns > 0.
  // Post: Sets active Corruption DoT damage and remaining turns on this monster.
  void tickCorrupt();
  // Post: If corruptTurns > 0 and !isKO(), takes corruptDamage and decrements corruptTurns.
  int getCorruptDamage() const;
  // Post: Function value = active Corruption damage per turn (0 if none).
  int getCorruptTurns() const;
  // Post: Function value = remaining Corruption turns (0 if none).
  void setHP(int hp);
  // Post: HP = hp. Used by undo.
  void setKO(bool ko);
  // Post: KO state = ko. Used by undo.
  void setCorruptState(int damagePerTurn, int turns);
  // Post: corruptDamage = damagePerTurn, corruptTurns = turns. Used by undo.
  bool addMove(const Move &move);
  // Post: If fewer than MAX_MOVES moves, move is added and returns true; else false.
  const Move &getMove(int index) const;
  // Pre:  0 <= index < getMoveCount().
  // Post: Function value = the move at index.
  int getMoveCount() const;
  // Post: Function value = number of moves.

private:
  std::string name;
  MonsterType type;
  int maxHP;
  int hp;
  int speed;
  bool ko;
  int corruptDamage;
  int corruptTurns;
  Move moves[MAX_MOVES];
  int moveCount;
};

#endif