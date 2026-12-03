#ifndef MOVESTACK_H
#define MOVESTACK_H
// MoveStack: linked-list stack of MoveRecords (LIFO), used twice by MoveHistory for undo/redo.
// A record stores the whole battle before and after one action, by value: undo restores
// "before", redo restores "after". No pointers are stored, so a record can never dangle.
// Author: Dhun Patel
#include "GameState.h"
#include <string>

const int PLAYER_INDEX = 0;
const int COMPUTER_INDEX = 1;

// Everything about a monster that a move can change.
struct MonsterState {
    int hp = 0;
    bool ko = false;
    int corruptDamage = 0;
    int corruptTurns = 0;
};

// The whole battle at one moment. monsters[side][slot]; side 0 = player, 1 = computer.
struct BattleState {
    MonsterState monsters[2][MAX_MONSTERS];
    int activeSlot[2] = {0, 0};
    bool computerTurn = false;
};

BattleState captureBattle(const GameState& game);
// Post: Function value = every monster's HP, KO and corrupt state, both active slots,
//       and whose turn it is. game is unchanged.
void restoreBattle(GameState& game, const BattleState& state);
// Pre:  state was captured from this game (same monsters in the same slots).
// Post: captureBattle(game) would now equal state.

struct MoveRecord {
    std::string description; // e.g. "Embercat used Flame Jab", shown when undoing
    bool byComputer = false;
    BattleState before;
    BattleState after;
};

class MoveStack {
  public:
    MoveStack();
    // Post: Empty stack; size() == 0.
    ~MoveStack();
    // Post: Every node is freed.
    MoveStack(const MoveStack&) = delete;
    MoveStack& operator=(const MoveStack&) = delete;

    void push(const MoveRecord& record);
    // Post: record is on top; size() is one larger.
    MoveRecord pop();
    // Pre:  !isEmpty().
    // Post: Removes and returns the top record; size() is one smaller.
    //       On an empty stack returns a default MoveRecord and changes nothing.
    const MoveRecord& peek() const;
    // Pre:  !isEmpty().
    // Post: Function value = the top record; stack unchanged.
    bool isEmpty() const;
    // Post: Function value = (size() == 0).
    int size() const;
    // Post: Function value = number of records.
    void clear();
    // Post: Every node is freed; isEmpty() is true.

  private:
    struct Node {
        MoveRecord record;
        Node* next;
    };
    Node* topNode;
    int count;
};

// MoveHistory: the undo stack and the redo stack together, so they can't get out of step.
class MoveHistory {
  public:
    void record(const MoveRecord& record);
    // Pre:  record.before / record.after were captured around one action.
    //       For the last action in a round, capture "after" after end-of-round corrupt ticks.
    // Post: record is on the undo stack; the redo stack is empty (a new action ends redo).
    bool undo(GameState& game);
    // Post: If there is no player action to undo, returns false and nothing changes.
    //       Otherwise pops records down to and including the player's most recent action,
    //       moves each to the redo stack, restores the battle to just before that action,
    //       and returns true. Any computer actions after it are undone with it.
    bool redo(GameState& game);
    // Post: If the redo stack is empty, returns false and nothing changes. Otherwise
    //       replays the most recently undone player action plus the computer actions that
    //       followed it, moves them back to the undo stack, and returns true.
    bool canUndo() const;
    // Post: Function value = (undo() would change the game).
    bool canRedo() const;
    // Post: Function value = (redo() would change the game).
    std::string lastUndone() const;
    // Post: Function value = description of the player action redo() would replay, or "".
    int undoCount() const;
    // Post: Function value = records on the undo stack.
    int redoCount() const;
    // Post: Function value = records on the redo stack.
    void clear();
    // Post: Both stacks are empty.

  private:
    MoveStack undoStack;
    MoveStack redoStack;
    int playerActionsToUndo = 0; // player records on undoStack, so canUndo() is O(1)
};

#endif
