#ifndef MONSTER_H
#define MONSTER_H
// Monster: HP, speed, type, up to MAX_MOVES moves, KO and corrupt state. Owned by its Player.
// Agreed interface from feature-headers, extended with types and move effects.
// Author: Dhun Patel
#include "Move.h"
#include <string>

const int MAX_MOVES = 4;
const double TYPE_ADVANTAGE = 1.25;

// Type triangle: CRYPTO beats MYTHOS, MYTHOS beats MONO, MONO beats CRYPTO.
enum class MonsterType { CRYPTO, MYTHOS, MONO };

std::string typeName(MonsterType type);
// Post: Function value = "Crypto", "Mythos" or "Mono".

class Monster {
  public:
    Monster(const std::string& name, int hp, int speed, MonsterType type = MonsterType::MONO);
    // Pre:  hp > 0, speed >= 0.
    // Post: Monster has full HP (maxHP == hp), no moves, no corrupt, and is not KO'd.
    std::string getName() const;
    // Post: Function value = monster's name.
    MonsterType getType() const;
    // Post: Function value = monster's type.
    int getHP() const;
    // Post: Function value = current HP (0 when KO'd).
    int getMaxHP() const;
    // Post: Function value = HP the monster started with.
    int getSpeed() const;
    // Post: Function value = speed; higher moves first in TurnHeap.
    bool isKO() const;
    // Post: Function value = (monster is knocked out).

    void takeDamage(int amount);
    // Pre:  amount >= 0 (a negative amount is ignored).
    // Post: HP drops by amount, floored at 0; isKO() is true once HP reaches 0.
    void heal(int amount);
    // Pre:  amount >= 0 (a negative amount is ignored).
    // Post: If not KO'd, HP rises by amount, capped at getMaxHP(). A KO'd monster is unchanged.
    void attack(int moveIndex, Monster& target);
    // Pre:  0 <= moveIndex < getMoveCount(), this monster and target are not KO'd.
    // Post: target takes the move's damage, times TYPE_ADVANTAGE if this type beats target's.
    //       Then the move's effect applies: APPLY_CORRUPT on a target that survived,
    //       HEAL_SELF on this monster. If the precondition fails, nothing changes.
    static int damageAgainst(const Move& move, MonsterType attacker, MonsterType defender);
    // Post: Function value = move.damage after the type multiplier (what attack() deals).

    void applyCorrupt(int damagePerTurn, int turns);
    // Pre:  damagePerTurn >= 0, turns > 0 (otherwise ignored).
    // Post: Corrupt is set to damagePerTurn for turns rounds, replacing any earlier corrupt.
    void tickCorrupt();
    // Post: If corrupted and not KO'd, takes getCorruptDamage() and getCorruptTurns() drops by 1.
    //       Called once per round, at the end, for every active monster.
    int getCorruptDamage() const;
    // Post: Function value = damage per round from corrupt (0 when not corrupted).
    int getCorruptTurns() const;
    // Post: Function value = rounds of corrupt left (0 when not corrupted).

    void setHP(int hp);
    // Post: HP = hp, clamped to [0, getMaxHP()]. Used by undo; does not change KO state.
    void setKO(bool ko);
    // Post: KO state = ko. Used by undo.
    void setCorruptState(int damagePerTurn, int turns);
    // Post: Corrupt damage and turns are set exactly. Used by undo.

    bool addMove(const Move& move);
    // Post: If fewer than MAX_MOVES moves, move is added and returns true; else false.
    const Move& getMove(int index) const;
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
