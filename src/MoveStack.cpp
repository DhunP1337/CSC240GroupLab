// Author: Dhun Patel
#include "MoveStack.h"

// ---------- capture / restore ----------

static Player* sideOf(const GameState& game, int side) {
    return side == COMPUTER_INDEX ? game.getComputer() : game.getPlayer();
}

BattleState captureBattle(const GameState& game) {
    BattleState state;
    for (int side = 0; side < 2; side++) {
        Player* owner = sideOf(game, side);
        for (int slot = 0; slot < owner->getMonsterCount(); slot++) {
            Monster* monster = owner->getMonster(slot);
            state.monsters[side][slot].hp = monster->getHP();
            state.monsters[side][slot].ko = monster->isKO();
            state.monsters[side][slot].corruptDamage = monster->getCorruptDamage();
            state.monsters[side][slot].corruptTurns = monster->getCorruptTurns();
        }
        state.activeSlot[side] = game.getActiveSlot(side == COMPUTER_INDEX);
    }
    state.computerTurn = game.isComputerTurn();
    return state;
}

void restoreBattle(GameState& game, const BattleState& state) {
    // 1. HP and corrupt, with every monster temporarily not KO'd, because
    //    GameState::setActiveMonster refuses a KO'd slot and the saved slot may be one.
    for (int side = 0; side < 2; side++) {
        Player* owner = sideOf(game, side);
        for (int slot = 0; slot < owner->getMonsterCount(); slot++) {
            const MonsterState& saved = state.monsters[side][slot];
            Monster* monster = owner->getMonster(slot);
            monster->setHP(saved.hp);
            monster->setCorruptState(saved.corruptDamage, saved.corruptTurns);
            monster->setKO(false);
        }
    }
    // 2. Active slots, while nothing is KO'd.
    game.setActiveMonster(false, state.activeSlot[PLAYER_INDEX]);
    game.setActiveMonster(true, state.activeSlot[COMPUTER_INDEX]);
    // 3. The real KO flags.
    for (int side = 0; side < 2; side++) {
        Player* owner = sideOf(game, side);
        for (int slot = 0; slot < owner->getMonsterCount(); slot++)
            owner->getMonster(slot)->setKO(state.monsters[side][slot].ko);
    }
    game.setTurn(state.computerTurn);
}

// ---------- MoveStack ----------

MoveStack::MoveStack() : topNode(nullptr), count(0) {}

MoveStack::~MoveStack() { clear(); }

void MoveStack::push(const MoveRecord& record) {
    topNode = new Node{record, topNode};
    count++;
}

MoveRecord MoveStack::pop() {
    if (topNode == nullptr)
        return MoveRecord();
    Node* old = topNode;
    MoveRecord record = old->record;
    topNode = old->next;
    delete old;
    count--;
    return record;
}

const MoveRecord& MoveStack::peek() const { return topNode->record; }

bool MoveStack::isEmpty() const { return topNode == nullptr; }

int MoveStack::size() const { return count; }

void MoveStack::clear() {
    while (topNode != nullptr) {
        Node* next = topNode->next;
        delete topNode;
        topNode = next;
    }
    count = 0;
}

// ---------- MoveHistory ----------

void MoveHistory::record(const MoveRecord& record) {
    undoStack.push(record);
    if (!record.byComputer)
        playerActionsToUndo++;
    redoStack.clear();
}

bool MoveHistory::undo(GameState& game) {
    if (playerActionsToUndo == 0)
        return false;
    // Pop computer actions until we reach the player's most recent action.
    MoveRecord popped;
    do {
        popped = undoStack.pop();
        redoStack.push(popped);
    } while (popped.byComputer);
    playerActionsToUndo--;
    restoreBattle(game, popped.before);
    return true;
}

bool MoveHistory::redo(GameState& game) {
    if (redoStack.isEmpty())
        return false;
    // Top of redo is the player action undo stopped at; replay it and the computer actions after it.
    MoveRecord popped = redoStack.pop();
    undoStack.push(popped);
    if (!popped.byComputer)
        playerActionsToUndo++;
    while (!redoStack.isEmpty() && redoStack.peek().byComputer) {
        popped = redoStack.pop();
        undoStack.push(popped);
    }
    restoreBattle(game, popped.after);
    return true;
}

bool MoveHistory::canUndo() const { return playerActionsToUndo > 0; }

bool MoveHistory::canRedo() const { return !redoStack.isEmpty(); }

std::string MoveHistory::lastUndone() const {
    return redoStack.isEmpty() ? "" : redoStack.peek().description;
}

int MoveHistory::undoCount() const { return undoStack.size(); }

int MoveHistory::redoCount() const { return redoStack.size(); }

void MoveHistory::clear() {
    undoStack.clear();
    redoStack.clear();
    playerActionsToUndo = 0;
}
