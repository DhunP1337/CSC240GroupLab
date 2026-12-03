// Author: Dhun Patel
#include "Monster.h"

std::string typeName(MonsterType type) {
    switch (type) {
    case MonsterType::CRYPTO:
        return "Crypto";
    case MonsterType::MYTHOS:
        return "Mythos";
    default:
        return "Mono";
    }
}

Monster::Monster(const std::string& name, int hp, int speed, MonsterType type)
    : name(name), type(type), maxHP(hp), hp(hp), speed(speed), ko(hp <= 0), corruptDamage(0),
      corruptTurns(0), moveCount(0) {}

std::string Monster::getName() const { return name; }

MonsterType Monster::getType() const { return type; }

int Monster::getHP() const { return hp; }

int Monster::getMaxHP() const { return maxHP; }

int Monster::getSpeed() const { return speed; }

bool Monster::isKO() const { return ko; }

void Monster::takeDamage(int amount) {
    if (amount < 0)
        return;
    hp -= amount;
    if (hp <= 0) {
        hp = 0;
        ko = true;
    }
}

void Monster::heal(int amount) {
    if (ko || amount < 0)
        return;
    hp += amount;
    if (hp > maxHP)
        hp = maxHP;
}

int Monster::damageAgainst(const Move& move, MonsterType attacker, MonsterType defender) {
    bool advantage = (attacker == MonsterType::CRYPTO && defender == MonsterType::MYTHOS) ||
                     (attacker == MonsterType::MYTHOS && defender == MonsterType::MONO) ||
                     (attacker == MonsterType::MONO && defender == MonsterType::CRYPTO);
    double multiplier = advantage ? TYPE_ADVANTAGE : 1.0;
    return static_cast<int>(move.damage * multiplier);
}

void Monster::attack(int moveIndex, Monster& target) {
    if (moveIndex < 0 || moveIndex >= moveCount || ko || target.isKO())
        return;
    const Move& move = moves[moveIndex];

    target.takeDamage(damageAgainst(move, type, target.getType()));

    if (move.effect == MoveEffect::APPLY_CORRUPT && !target.isKO())
        target.applyCorrupt(move.effectValue, move.effectTurns);
    else if (move.effect == MoveEffect::HEAL_SELF)
        heal(move.effectValue);
}

void Monster::applyCorrupt(int damagePerTurn, int turns) {
    if (damagePerTurn < 0 || turns <= 0)
        return;
    corruptDamage = damagePerTurn;
    corruptTurns = turns;
}

void Monster::tickCorrupt() {
    if (ko || corruptTurns <= 0)
        return;
    takeDamage(corruptDamage);
    corruptTurns--;
    if (corruptTurns == 0)
        corruptDamage = 0;
}

int Monster::getCorruptDamage() const { return corruptDamage; }

int Monster::getCorruptTurns() const { return corruptTurns; }

void Monster::setHP(int newHP) {
    if (newHP < 0)
        newHP = 0;
    if (newHP > maxHP)
        newHP = maxHP;
    hp = newHP;
}

void Monster::setKO(bool newKO) { ko = newKO; }

void Monster::setCorruptState(int damagePerTurn, int turns) {
    corruptDamage = damagePerTurn;
    corruptTurns = turns;
}

bool Monster::addMove(const Move& move) {
    if (moveCount >= MAX_MOVES)
        return false;
    moves[moveCount++] = move;
    return true;
}

const Move& Monster::getMove(int index) const { return moves[index]; }

int Monster::getMoveCount() const { return moveCount; }
