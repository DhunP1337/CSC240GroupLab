#ifndef GAMESTATE_H
#define GAMESTATE_H
// GameState: owns both Players (stored in a HashTable under "player"/"computer"),
// tracks each side's active slot and whose turn it is. Author: Adrian Frimpong
#include "HashTable.h"
#include "Player.h"

class GameState {
  public:
    GameState(Player* player, Player* computer);
    // Pre:  Both allocated with new, each with at least one monster. GameState takes ownership.
    // Post: Slot 0 is active on both sides and it is the player's turn.
    ~GameState();
    // Post: Both Players, and so all their Monsters, are deleted.
    GameState(const GameState&) = delete;
    GameState& operator=(const GameState&) = delete;

    Player* getPlayer() const;
    // Post: Function value = the human side.
    Player* getComputer() const;
    // Post: Function value = the computer side.
    Monster* getActivePlayerMonster() const;
    // Post: Function value = player's active monster, or nullptr while it is KO'd.
    Monster* getActiveComputerMonster() const;
    // Post: Function value = computer's active monster, or nullptr while it is KO'd.
    int getActiveSlot(bool isComputer) const;
    // Post: Function value = that side's active slot, even while its monster is KO'd.
    //       Used by MoveStack to save and restore the battle for undo/redo.
    void setActiveMonster(bool isComputer, int slot);
    // Pre:  0 <= slot < that side's monster count, and that monster is not KO'd.
    // Post: That monster is active. If the precondition fails, nothing changes.
    bool isComputerTurn() const;
    // Post: Function value = (it is the computer's turn).
    void setTurn(bool computerTurn);
    // Post: isComputerTurn() == computerTurn.
    bool isOver() const;
    // Post: Function value = (either side has every monster KO'd).

  private:
    Player* side(bool isComputer) const;
    Monster* activeMonster(bool isComputer) const;
    HashTable<Player*> players;
    int activeSlot[2];
    bool computerTurn;
};

#endif
