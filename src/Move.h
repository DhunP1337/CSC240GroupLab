#ifndef MOVE_H
#define MOVE_H
#include <string>

enum class MoveEffect
{
    NONE,
    APPLY_CORRUPT,
    HEAL_SELF
};

struct Move
{
    std::string name;
    int damage;
    MoveEffect effect = MoveEffect::NONE;
    int effectValue = 0; // DoT damage per turn (APPLY_CORRUPT) or HP restored (HEAL_SELF)
    int effectTurns = 0; // Duration in turns for APPLY_CORRUPT
};

#endif