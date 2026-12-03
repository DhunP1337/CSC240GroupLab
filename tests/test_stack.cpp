// Standalone MoveStack + MoveHistory driver. Uses the real GameState, Monster and Player.
// Build: g++ -std=c++17 -Wall -Wextra -g -fsanitize=address tests/test_stack.cpp src/MoveStack.cpp src/GameState.cpp src/Monster.cpp src/Player.cpp -o test_stack
// Author: Dhun Patel
#include "../src/MoveStack.h"
#include <iostream>
#include <string>

int failures = 0;

void check(bool condition, const std::string& label) {
    std::cout << (condition ? "PASS  " : "FAIL  ") << label << std::endl;
    if (!condition)
        failures++;
}

// Three 30-HP Mono monsters per side, each with Hit (10) and Hex (corrupt 3 x 2).
Player* makeSide(const std::string& name) {
    Player* side = new Player(name);
    for (int i = 1; i <= 3; i++) {
        Monster* m = new Monster(name + std::to_string(i), 30, 10 * i);
        m->addMove(Move{"Hit", 10});
        m->addMove(Move{"Hex", 0, MoveEffect::APPLY_CORRUPT, 3, 2});
        side->addMonster(m);
    }
    return side;
}

// What main.cpp does for one action: capture, act, capture, record.
void attackAndRecord(GameState& game, MoveHistory& history, bool byComputer, int moveIndex) {
    MoveRecord record;
    record.byComputer = byComputer;
    record.before = captureBattle(game);
    Monster* attacker = byComputer ? game.getActiveComputerMonster() : game.getActivePlayerMonster();
    Monster* target = byComputer ? game.getActivePlayerMonster() : game.getActiveComputerMonster();
    record.description = attacker->getName() + " used " + attacker->getMove(moveIndex).name;
    attacker->attack(moveIndex, *target);
    game.setTurn(!byComputer);
    record.after = captureBattle(game);
    history.record(record);
}

void switchAndRecord(GameState& game, MoveHistory& history, bool byComputer, int slot) {
    MoveRecord record;
    record.byComputer = byComputer;
    record.before = captureBattle(game);
    record.description = std::string(byComputer ? "Computer" : "Player") + " switched to slot " + std::to_string(slot);
    game.setActiveMonster(byComputer, slot);
    record.after = captureBattle(game);
    history.record(record);
}

MoveRecord labelled(const std::string& label, bool byComputer) {
    MoveRecord record;
    record.description = label;
    record.byComputer = byComputer;
    return record;
}

// ---------- MoveStack ----------

void testNewStackIsEmpty() {
    MoveStack stack;
    check(stack.isEmpty() && stack.size() == 0, "new stack is empty");
}

void testPushPopIsLIFO() {
    MoveStack stack;
    stack.push(labelled("first", false));
    stack.push(labelled("second", true));
    stack.push(labelled("third", false));
    check(stack.size() == 3, "three pushes -> size 3");
    check(stack.peek().description == "third", "peek shows most recent");
    check(stack.size() == 3, "peek doesn't remove");
    check(stack.pop().description == "third", "pop 1 -> third (most recent first)");
    check(stack.pop().description == "second", "pop 2 -> second");
    check(stack.pop().description == "first", "pop 3 -> first");
    check(stack.isEmpty(), "empty after popping everything");
}

void testPopEmptyIsSafe() {
    MoveStack stack;
    MoveRecord record = stack.pop();
    check(stack.isEmpty() && stack.size() == 0 && record.description.empty(), "pop on empty changes nothing");
}

void testClear() {
    MoveStack stack;
    for (int i = 0; i < 5; i++)
        stack.push(labelled("r" + std::to_string(i), false));
    stack.clear();
    check(stack.isEmpty() && stack.size() == 0, "clear empties the stack");
    stack.push(labelled("after", false));
    check(stack.peek().description == "after", "stack usable after clear");
}

void testDestructorFreesNodes() {
    // Under ASan a missing delete shows as a leak at exit.
    MoveStack* stack = new MoveStack();
    for (int i = 0; i < 10; i++)
        stack->push(labelled("r", false));
    delete stack;
    check(true, "MoveStack with 10 nodes destroyed without crashing");
}

// ---------- capture / restore ----------

void testCaptureRestoreRoundTrip() {
    GameState game(makeSide("P"), makeSide("C"));
    BattleState start = captureBattle(game);
    game.getPlayer()->getMonster(0)->takeDamage(12);
    game.getComputer()->getMonster(1)->applyCorrupt(3, 2);
    game.setActiveMonster(true, 2);
    game.setTurn(true);
    restoreBattle(game, start);
    check(game.getPlayer()->getMonster(0)->getHP() == 30, "restore: HP back");
    check(game.getComputer()->getMonster(1)->getCorruptTurns() == 0, "restore: corrupt removed");
    check(game.getActiveSlot(true) == 0, "restore: computer back on slot 0");
    check(!game.isComputerTurn(), "restore: player's turn again");
}

void testRestoreOntoKnockedOutSlot() {
    GameState game(makeSide("P"), makeSide("C"));
    game.getComputer()->getMonster(0)->takeDamage(30); // KO'd, slot 0 still active
    BattleState justAfterKO = captureBattle(game);
    game.setActiveMonster(true, 1);                     // computer switches away
    restoreBattle(game, justAfterKO);
    check(game.getActiveSlot(true) == 0, "restore puts back a KO'd active slot");
    check(game.getComputer()->getMonster(0)->isKO(), "that monster is still KO'd");
    check(game.getActiveComputerMonster() == nullptr, "getter still returns nullptr for it");
}

// ---------- MoveHistory ----------

void testNothingToUndoOrRedo() {
    GameState game(makeSide("P"), makeSide("C"));
    MoveHistory history;
    check(!history.canUndo() && !history.undo(game), "fresh history: undo returns false");
    check(!history.canRedo() && !history.redo(game), "fresh history: redo returns false");
}

void testUndoOneRound() {
    GameState game(makeSide("P"), makeSide("C"));
    MoveHistory history;
    attackAndRecord(game, history, false, 0); // player hits computer for 10
    attackAndRecord(game, history, true, 0);  // computer hits player for 10
    check(game.getActiveComputerMonster()->getHP() == 20 && game.getActivePlayerMonster()->getHP() == 20,
          "both took 10 before undo");
    check(history.undo(game), "undo returns true");
    check(game.getActiveComputerMonster()->getHP() == 30, "undo restores computer's HP");
    check(game.getActivePlayerMonster()->getHP() == 30, "undo also reverts the computer's reply");
    check(!game.isComputerTurn(), "player's turn again after undo");
    check(history.undoCount() == 0 && history.redoCount() == 2, "both records moved to redo");
    check(history.lastUndone() == "P1 used Hit", "lastUndone names the player's action");
}

void testUndoIsMostRecentFirst() {
    GameState game(makeSide("P"), makeSide("C"));
    MoveHistory history;
    attackAndRecord(game, history, false, 0); // round 1: computer 30 -> 20
    attackAndRecord(game, history, true, 0);
    attackAndRecord(game, history, false, 0); // round 2: computer 20 -> 10
    attackAndRecord(game, history, true, 0);
    history.undo(game);
    check(game.getActiveComputerMonster()->getHP() == 20, "first undo rewinds round 2 only");
    history.undo(game);
    check(game.getActiveComputerMonster()->getHP() == 30, "second undo rewinds round 1");
    check(!history.canUndo(), "nothing left to undo");
}

void testRedoReplaysRound() {
    GameState game(makeSide("P"), makeSide("C"));
    MoveHistory history;
    attackAndRecord(game, history, false, 0);
    attackAndRecord(game, history, true, 0);
    BattleState afterRound = captureBattle(game);
    history.undo(game);
    check(history.redo(game), "redo returns true");
    BattleState now = captureBattle(game);
    check(now.monsters[COMPUTER_INDEX][0].hp == afterRound.monsters[COMPUTER_INDEX][0].hp &&
              now.monsters[PLAYER_INDEX][0].hp == afterRound.monsters[PLAYER_INDEX][0].hp,
          "redo restores both sides' HP from after the round");
    check(history.undoCount() == 2 && history.redoCount() == 0, "both records back on undo");
}

void testUndoTwiceRedoTwice() {
    GameState game(makeSide("P"), makeSide("C"));
    MoveHistory history;
    attackAndRecord(game, history, false, 0);
    attackAndRecord(game, history, true, 0);
    attackAndRecord(game, history, false, 0);
    attackAndRecord(game, history, true, 0);
    history.undo(game);
    history.undo(game);
    history.redo(game);
    check(game.getActiveComputerMonster()->getHP() == 20, "redo 1 replays round 1 only");
    history.redo(game);
    check(game.getActiveComputerMonster()->getHP() == 10, "redo 2 replays round 2");
    check(!history.canRedo(), "redo stack empty");
}

void testNewActionClearsRedo() {
    GameState game(makeSide("P"), makeSide("C"));
    MoveHistory history;
    attackAndRecord(game, history, false, 0);
    attackAndRecord(game, history, true, 0);
    history.undo(game);
    check(history.canRedo(), "redo available after undo");
    attackAndRecord(game, history, false, 1); // a different choice
    check(!history.canRedo() && history.redoCount() == 0, "new action clears redo");
}

void testUndoKnockOutRevivesMonster() {
    GameState game(makeSide("P"), makeSide("C"));
    MoveHistory history;
    game.getComputer()->getMonster(0)->setHP(5);
    attackAndRecord(game, history, false, 0); // 10 damage on 5 HP -> KO
    check(game.getActiveComputerMonster() == nullptr, "computer's active is KO'd");
    switchAndRecord(game, history, true, 1);   // computer sends in slot 1
    check(game.getActiveComputerMonster() == game.getComputer()->getMonster(1), "computer switched to slot 1");
    history.undo(game);
    Monster* revived = game.getComputer()->getMonster(0);
    check(!revived->isKO() && revived->getHP() == 5, "undo revives the KO'd monster at 5 HP");
    check(game.getActiveComputerMonster() == revived, "and makes it active again");
}

void testUndoPlayerSwitch() {
    GameState game(makeSide("P"), makeSide("C"));
    MoveHistory history;
    switchAndRecord(game, history, false, 2);
    check(game.getActiveSlot(false) == 2, "player switched to slot 2");
    history.undo(game);
    check(game.getActiveSlot(false) == 0, "undo switches back to slot 0");
    history.redo(game);
    check(game.getActiveSlot(false) == 2, "redo switches to slot 2 again");
}

void testUndoCorrupt() {
    GameState game(makeSide("P"), makeSide("C"));
    MoveHistory history;
    attackAndRecord(game, history, false, 1); // Hex: corrupt 3 x 2 on computer
    check(game.getActiveComputerMonster()->getCorruptTurns() == 2, "computer corrupted");
    history.undo(game);
    check(game.getActiveComputerMonster()->getCorruptTurns() == 0, "undo removes corrupt");
    history.redo(game);
    check(game.getActiveComputerMonster()->getCorruptTurns() == 2, "redo puts corrupt back");
}

void testUndoStopsAtPlayerAction() {
    // Computer moved first this round (faster), then the player acted.
    GameState game(makeSide("P"), makeSide("C"));
    MoveHistory history;
    attackAndRecord(game, history, true, 0);  // computer first: player 30 -> 20
    attackAndRecord(game, history, false, 0); // player: computer 30 -> 20
    history.undo(game);
    check(game.getActivePlayerMonster()->getHP() == 20, "computer's earlier move stays");
    check(game.getActiveComputerMonster()->getHP() == 30, "only the player's action is undone");
    check(!history.canUndo(), "a lone computer record isn't undoable on its own");
}

void testClearHistory() {
    GameState game(makeSide("P"), makeSide("C"));
    MoveHistory history;
    attackAndRecord(game, history, false, 0);
    attackAndRecord(game, history, false, 0);
    history.undo(game);
    history.clear();
    check(!history.canUndo() && !history.canRedo(), "clear empties both stacks");
}

int main() {
    testNewStackIsEmpty();
    testPushPopIsLIFO();
    testPopEmptyIsSafe();
    testClear();
    testDestructorFreesNodes();

    testCaptureRestoreRoundTrip();
    testRestoreOntoKnockedOutSlot();

    testNothingToUndoOrRedo();
    testUndoOneRound();
    testUndoIsMostRecentFirst();
    testRedoReplaysRound();
    testUndoTwiceRedoTwice();
    testNewActionClearsRedo();
    testUndoKnockOutRevivesMonster();
    testUndoPlayerSwitch();
    testUndoCorrupt();
    testUndoStopsAtPlayerAction();
    testClearHistory();

    std::cout << std::endl << (failures == 0 ? "ALL PASSED" : std::to_string(failures) + " FAILED") << std::endl;
    return failures == 0 ? 0 : 1;
}
