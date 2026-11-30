// Stand-in Monster/Player bodies so GameState and TurnHeap tests link before
// Dhun's Monster.cpp/Player.cpp land. Delete this file once they do.
#include "../../src/Player.h"

Monster::Monster(const std::string& name, int hp, int speed)
    : name(name), hp(hp), speed(speed), ko(false), moveCount(0) {}
std::string Monster::getName() const { return name; }
int Monster::getHP() const { return hp; }
int Monster::getSpeed() const { return speed; }
bool Monster::isKO() const { return ko; }
void Monster::takeDamage(int amount) {
    hp = amount >= hp ? 0 : hp - amount;
    if (hp == 0)
        ko = true;
}
void Monster::setHP(int newHP) { hp = newHP; }
void Monster::setKO(bool newKO) { ko = newKO; }
bool Monster::addMove(const Move& move) {
    if (moveCount == MAX_MOVES)
        return false;
    moves[moveCount++] = move;
    return true;
}
const Move& Monster::getMove(int index) const { return moves[index]; }
int Monster::getMoveCount() const { return moveCount; }

Player::Player(const std::string& name) : name(name), monsterCount(0) {}
Player::~Player() {
    for (int i = 0; i < monsterCount; i++)
        delete monsters[i];
}
std::string Player::getName() const { return name; }
bool Player::addMonster(Monster* monster) {
    if (monsterCount == MAX_MONSTERS)
        return false;
    monsters[monsterCount++] = monster;
    return true;
}
Monster* Player::getMonster(int slot) { return monsters[slot]; }
int Player::getMonsterCount() const { return monsterCount; }
bool Player::allKO() const {
    for (int i = 0; i < monsterCount; i++)
        if (!monsters[i]->isKO())
            return false;
    return true;
}
