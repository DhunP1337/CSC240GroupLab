#ifndef MOVE_H
#define MOVE_H
// Move: one attack a Monster can use. Plain data, copied into each Monster.
// Author: Dhun Patel
#include <string>

// What a move does after its damage lands.
enum class MoveEffect {
    NONE,          // damage only
    APPLY_CORRUPT, // target loses effectValue HP per round for effectTurns rounds
    HEAL_SELF      // attacker regains effectValue HP (capped at max HP)
};

struct Move {
    std::string name;
    int damage;                           // >= 0, before the type multiplier
    MoveEffect effect = MoveEffect::NONE;
    int effectValue = 0;                  // corrupt damage per round, or HP healed
    int effectTurns = 0;                  // rounds of corrupt; unused by other effects
};
// Move{"Bite", 10} still works: the effect fields default to "no effect".

#endif
