// Standalone GameState driver.
// Build: g++ -std=c++17 -Wall -Wextra -g -fsanitize=address tests/test_gamestate.cpp src/GameState.cpp tests/support/TestMonsterPlayer.cpp -o test_gamestate
#include "../src/GameState.h"
#include <iostream>
#include <string>

int failures = 0;

void check(bool condition, const std::string& label) {
    std::cout << (condition ? "PASS  " : "FAIL  ") << label << std::endl;
    if (!condition)
        failures++;
}

Player* makeSide(const std::string& name) {
    Player* side = new Player(name);
    side->addMonster(new Monster(name + "1", 30, 10));
    side->addMonster(new Monster(name + "2", 30, 20));
    side->addMonster(new Monster(name + "3", 30, 30));
    return side;
}

void testNewGameStartsOnSlotZeroPlayerTurn() {
    Player* player = makeSide("P");
    Player* computer = makeSide("C");
    GameState game(player, computer);
    check(game.getPlayer() == player, "getPlayer returns the player passed in");
    check(game.getComputer() == computer, "getComputer returns the computer passed in");
    check(game.getActivePlayerMonster() == player->getMonster(0), "player starts on slot 0");
    check(game.getActiveComputerMonster() == computer->getMonster(0), "computer starts on slot 0");
    check(!game.isComputerTurn(), "player moves first");
    check(!game.isOver(), "new game is not over");
}

void testSetActiveMonsterSwitchesEachSide() {
    Player* player = makeSide("P");
    Player* computer = makeSide("C");
    GameState game(player, computer);
    game.setActiveMonster(false, 2);
    game.setActiveMonster(true, 1);
    check(game.getActivePlayerMonster() == player->getMonster(2), "player switch to slot 2");
    check(game.getActiveComputerMonster() == computer->getMonster(1), "computer switch to slot 1");
}

void testSetActiveMonsterRejectsBadSlot() {
    Player* player = makeSide("P");
    Player* computer = makeSide("C");
    GameState game(player, computer);
    game.setActiveMonster(false, 1);
    game.setActiveMonster(false, -1);
    check(game.getActivePlayerMonster() == player->getMonster(1), "slot -1 rejected, active unchanged");
    game.setActiveMonster(false, 3);
    check(game.getActivePlayerMonster() == player->getMonster(1), "slot 3 (past end) rejected, active unchanged");
}

void testSetActiveMonsterRejectsKnockedOut() {
    Player* player = makeSide("P");
    Player* computer = makeSide("C");
    GameState game(player, computer);
    player->getMonster(2)->setKO(true);
    game.setActiveMonster(false, 2);
    check(game.getActivePlayerMonster() == player->getMonster(0), "switch onto KO'd monster rejected");
}

void testKnockedOutActiveReturnsNullButIsKept() {
    Player* player = makeSide("P");
    Player* computer = makeSide("C");
    GameState game(player, computer);
    Monster* first = computer->getMonster(0);
    first->takeDamage(100);
    check(game.getActiveComputerMonster() == nullptr, "active KO'd -> getter returns nullptr");
    check(computer->getMonster(0) == first && first->isKO(), "KO'd monster still owned by its Player");
    check(game.getActivePlayerMonster() == player->getMonster(0), "other side unaffected");
    game.setActiveMonster(true, 1);
    check(game.getActiveComputerMonster() == computer->getMonster(1), "new pick after KO is active");
}

void testUndoOfKnockOutRestoresActive() {
    Player* player = makeSide("P");
    Player* computer = makeSide("C");
    GameState game(player, computer);
    Monster* first = player->getMonster(0);
    first->takeDamage(100);
    check(game.getActivePlayerMonster() == nullptr, "before undo: KO'd active is nullptr");
    first->setHP(30);
    first->setKO(false);
    check(game.getActivePlayerMonster() == first, "after undo (setHP/setKO): monster is active again");
}

void testSetTurnToggles() {
    Player* player = makeSide("P");
    Player* computer = makeSide("C");
    GameState game(player, computer);
    game.setTurn(true);
    check(game.isComputerTurn(), "setTurn(true) -> computer's turn");
    game.setTurn(false);
    check(!game.isComputerTurn(), "setTurn(false) -> player's turn");
}

void testGameOverWhenOneSideAllKnockedOut() {
    Player* player = makeSide("P");
    Player* computer = makeSide("C");
    GameState game(player, computer);
    computer->getMonster(0)->setKO(true);
    computer->getMonster(1)->setKO(true);
    check(!game.isOver(), "2 of 3 computer monsters KO'd: not over");
    computer->getMonster(2)->setKO(true);
    check(game.isOver(), "all computer monsters KO'd: over");
    check(computer->allKO() && !player->allKO(), "player is the winner");
}

void testGameOverWhenPlayerAllKnockedOut() {
    Player* player = makeSide("P");
    Player* computer = makeSide("C");
    GameState game(player, computer);
    for (int i = 0; i < player->getMonsterCount(); i++)
        player->getMonster(i)->setKO(true);
    check(game.isOver(), "all player monsters KO'd: over");
}

void testDestructorFreesPlayersOnce() {
    // Under ASan a double delete crashes here; `leaks --atExit` catches a missing one.
    GameState* game = new GameState(makeSide("P"), makeSide("C"));
    delete game;
    check(true, "GameState destroyed without crashing");
}

int main() {
    testNewGameStartsOnSlotZeroPlayerTurn();
    testSetActiveMonsterSwitchesEachSide();
    testSetActiveMonsterRejectsBadSlot();
    testSetActiveMonsterRejectsKnockedOut();
    testKnockedOutActiveReturnsNullButIsKept();
    testUndoOfKnockOutRestoresActive();
    testSetTurnToggles();
    testGameOverWhenOneSideAllKnockedOut();
    testGameOverWhenPlayerAllKnockedOut();
    testDestructorFreesPlayersOnce();

    std::cout << std::endl << (failures == 0 ? "ALL PASSED" : std::to_string(failures) + " FAILED") << std::endl;
    return failures == 0 ? 0 : 1;
}
