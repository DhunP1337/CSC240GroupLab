#ifndef AIDECISIONTREE_H
#define AIDECISIONTREE_H
// AIDecisionTree: minimax decision tree that evaluates candidate moves and roster switches
// up to a given lookahead depth and returns the optimal AI action.
// Author: Kazim
#include "GameState.h"

struct AIAction
{
    bool isSwitch; // false = use move at index; true = switch to bench slot at index
    int index;     // move index [0..getMoveCount()-1] or monster slot [0..getMonsterCount()-1]
    int score;     // minimax evaluation score of the chosen branch
};

class AIDecisionTree
{
public:
    AIDecisionTree(int maxDepth = 3);
    // Pre:  maxDepth >= 1.
    // Post: Decision tree configured to search up to maxDepth plies ahead.
    ~AIDecisionTree();
    // Post: Any allocated tree nodes are freed.
    AIDecisionTree(const AIDecisionTree &) = delete;
    AIDecisionTree &operator=(const AIDecisionTree &) = delete;

    AIAction chooseBestAction(const GameState &state);
    // Pre:  !state.isOver(), state.getActiveComputerMonster() != nullptr,
    //       state.getActivePlayerMonster() != nullptr.
    // Post: Builds the decision tree from current state, evaluates branches via minimax,
    //       cleans up tree memory, and returns the highest-scoring AIAction.

private:
    struct SimMonster
    {
        MonsterType type;
        int hp;
        int maxHP;
        int speed;
        bool ko;
        int corruptDamage;
        int corruptTurns;
        int moveCount;
        Move moves[MAX_MOVES];
    };

    struct SimState
    {
        SimMonster playerTeam[MAX_MONSTERS];
        int playerCount;
        int playerActive;
        SimMonster aiTeam[MAX_MONSTERS];
        int aiCount;
        int aiActive;
        bool aiTurn;
    };

    struct DecisionNode
    {
        SimState state;
        AIAction actionFromParent;
        int score;
        DecisionNode *children[MAX_MOVES + MAX_MONSTERS];
        int childCount;
    };

    int maxDepth;

    SimState captureState(const GameState &state) const;
    SimMonster snapshotMonster(const Monster *m) const;
    int buildAndEvaluate(DecisionNode *node, int depth);
    int evaluateLeaf(const SimState &s) const;
    void simulateMove(SimState &s, int moveIndex) const;
    void tickSimCorrupt(SimMonster &m) const;
    double typeMultiplier(MonsterType attacker, MonsterType defender) const;
    bool isSimOver(const SimState &s) const;
    void destroyTree(DecisionNode *node);
};

#endif