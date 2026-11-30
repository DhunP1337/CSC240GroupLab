#ifndef PLAYER_H
#define PLAYER_H
// Player: one side of the battle. Owns up to MAX_MONSTERS Monsters.
// Agreed interface from feature-headers; Dhun owns Player.cpp.
#include "Monster.h"
#include <string>

const int MAX_MONSTERS = 3;

class Player {
  public:
    Player(const std::string& name);
    // Post: Player has the given name and no monsters.
    ~Player();
    // Post: Every Monster this Player owns is deleted.
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    std::string getName() const;
    // Post: Function value = player's name.
    bool addMonster(Monster* monster);
    // Pre:  monster was allocated with new. On success the Player owns it.
    // Post: If fewer than MAX_MONSTERS, monster is added and returns true; else false.
    Monster* getMonster(int slot);
    // Pre:  0 <= slot < getMonsterCount().
    // Post: Function value = the monster in slot (KO'd monsters are still returned).
    int getMonsterCount() const;
    // Post: Function value = number of monsters owned.
    bool allKO() const;
    // Post: Function value = (every owned monster is KO'd).

  private:
    std::string name;
    Monster* monsters[MAX_MONSTERS];
    int monsterCount;
};

#endif
