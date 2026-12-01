// Author: Adrian Frimpong
#include "GameState.h"

const int PLAYER_SIDE = 0;
const int COMPUTER_SIDE = 1;

GameState::GameState(Player* player, Player* computer) : players(7) {
    players.insert("player", player);
    players.insert("computer", computer);
    activeSlot[PLAYER_SIDE] = 0;
    activeSlot[COMPUTER_SIDE] = 0;
    computerTurn = false;
}

GameState::~GameState() {
    delete getPlayer();
    delete getComputer();
}

Player* GameState::getPlayer() const { return side(false); }

Player* GameState::getComputer() const { return side(true); }

Monster* GameState::getActivePlayerMonster() const { return activeMonster(false); }

Monster* GameState::getActiveComputerMonster() const { return activeMonster(true); }

int GameState::getActiveSlot(bool isComputer) const {
    return activeSlot[isComputer ? COMPUTER_SIDE : PLAYER_SIDE];
}

void GameState::setActiveMonster(bool isComputer, int slot) {
    Player* owner = side(isComputer);
    if (slot < 0 || slot >= owner->getMonsterCount() || owner->getMonster(slot)->isKO())
        return;
    activeSlot[isComputer ? COMPUTER_SIDE : PLAYER_SIDE] = slot;
}

bool GameState::isComputerTurn() const { return computerTurn; }

void GameState::setTurn(bool computerTurn) { this->computerTurn = computerTurn; }

bool GameState::isOver() const { return getPlayer()->allKO() || getComputer()->allKO(); }

Player* GameState::side(bool isComputer) const {
    Player* found = nullptr;
    players.lookup(isComputer ? "computer" : "player", found);
    return found;
}

Monster* GameState::activeMonster(bool isComputer) const {
    // Checked on every call rather than cleared on KO, so undo's setKO(false) brings it back.
    Monster* active = side(isComputer)->getMonster(activeSlot[isComputer ? COMPUTER_SIDE : PLAYER_SIDE]);
    return active->isKO() ? nullptr : active;
}
