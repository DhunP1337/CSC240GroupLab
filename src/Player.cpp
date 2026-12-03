// Author: Dhun Patel
#include "Player.h"

Player::Player(const std::string& name) : name(name), monsterCount(0) {
    for (int i = 0; i < MAX_MONSTERS; i++)
        monsters[i] = nullptr;
}

Player::~Player() {
    for (int i = 0; i < monsterCount; i++)
        delete monsters[i];
}

std::string Player::getName() const { return name; }

bool Player::addMonster(Monster* monster) {
    if (monster == nullptr || monsterCount >= MAX_MONSTERS)
        return false;
    monsters[monsterCount++] = monster;
    return true;
}

Monster* Player::getMonster(int slot) {
    if (slot < 0 || slot >= monsterCount)
        return nullptr;
    return monsters[slot];
}

int Player::getMonsterCount() const { return monsterCount; }

bool Player::allKO() const {
    for (int i = 0; i < monsterCount; i++)
        if (!monsters[i]->isKO())
            return false;
    return true;
}

int Player::firstAvailableSlot() const {
    for (int i = 0; i < monsterCount; i++)
        if (!monsters[i]->isKO())
            return i;
    return -1;
}
