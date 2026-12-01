#ifndef PLAYER_H
#define PLAYER_H
// Player: one side of the battle. Owns up to MAX_MONSTERS Monsters.
// Agreed interface from feature-headers. Author: Dhun Patel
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
    // Pre:  monster was allocated with new.
    // Post: If monster != nullptr and fewer than MAX_MONSTERS, the Player owns it and returns
    //       true. Otherwise returns false and the caller still owns (and must delete) monster.
    Monster* getMonster(int slot);
    // Pre:  0 <= slot < getMonsterCount().
    // Post: Function value = the monster in slot (KO'd monsters are still returned),
    //       or nullptr if slot is out of range.
    int getMonsterCount() const;
    // Post: Function value = number of monsters owned.
    bool allKO() const;
    // Post: Function value = (every owned monster is KO'd).
    int firstAvailableSlot() const;
    // Post: Function value = lowest slot whose monster is not KO'd, or -1 if every one is.

  private:
    std::string name;
    Monster* monsters[MAX_MONSTERS];
    int monsterCount;
};

#endif
