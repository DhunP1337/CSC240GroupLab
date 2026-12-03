// Author: Kazim
#include "AIDecisionTree.h"

const int INF_SCORE = 1000000;

AIDecisionTree::AIDecisionTree(int maxDepth)
{
    this->maxDepth = (maxDepth < 1) ? 1 : maxDepth;
}

AIDecisionTree::~AIDecisionTree() {}

AIAction AIDecisionTree::chooseBestAction(const GameState &state)
{
    DecisionNode *root = new DecisionNode();
    root->state = captureState(state);
    root->state.aiTurn = true;
    root->actionFromParent = {false, 0, 0};
    root->childCount = 0;

    buildAndEvaluate(root, maxDepth);

    AIAction best = {false, 0, -INF_SCORE};
    if (root->childCount > 0)
    {
        best = root->children[0]->actionFromParent;
        best.score = root->children[0]->score;
        for (int i = 1; i < root->childCount; i++)
        {
            if (root->children[i]->score > best.score)
            {
                best = root->children[i]->actionFromParent;
                best.score = root->children[i]->score;
            }
        }
    }

    destroyTree(root);
    return best;
}

AIDecisionTree::SimState AIDecisionTree::captureState(const GameState &state) const
{
    SimState sim{};
    Player *human = state.getPlayer();
    Player *comp = state.getComputer();

    sim.playerCount = human->getMonsterCount();
    sim.playerActive = 0;
    for (int i = 0; i < sim.playerCount; i++)
    {
        Monster *m = human->getMonster(i);
        sim.playerTeam[i] = snapshotMonster(m);
        if (m == state.getActivePlayerMonster())
            sim.playerActive = i;
    }

    sim.aiCount = comp->getMonsterCount();
    sim.aiActive = 0;
    for (int i = 0; i < sim.aiCount; i++)
    {
        Monster *m = comp->getMonster(i);
        sim.aiTeam[i] = snapshotMonster(m);
        if (m == state.getActiveComputerMonster())
            sim.aiActive = i;
    }

    sim.aiTurn = state.isComputerTurn();
    return sim;
}

AIDecisionTree::SimMonster AIDecisionTree::snapshotMonster(const Monster *m) const
{
    SimMonster sm{};
    sm.type = m->getType();
    sm.hp = m->getHP();
    sm.maxHP = m->getMaxHP();
    sm.speed = m->getSpeed();
    sm.ko = m->isKO();
    sm.corruptDamage = m->getCorruptDamage();
    sm.corruptTurns = m->getCorruptTurns();
    sm.moveCount = m->getMoveCount();
    for (int i = 0; i < sm.moveCount; i++)
        sm.moves[i] = m->getMove(i);
    return sm;
}

int AIDecisionTree::buildAndEvaluate(DecisionNode *node, int depth)
{
    if (depth == 0 || isSimOver(node->state))
    {
        node->score = evaluateLeaf(node->state);
        return node->score;
    }

    SimMonster *team = node->state.aiTurn ? node->state.aiTeam : node->state.playerTeam;
    int teamCount = node->state.aiTurn ? node->state.aiCount : node->state.playerCount;
    int activeIdx = node->state.aiTurn ? node->state.aiActive : node->state.playerActive;

    // 1. Expand all legal attack moves for the active monster
    if (!team[activeIdx].ko)
    {
        for (int m = 0; m < team[activeIdx].moveCount; m++)
        {
            DecisionNode *child = new DecisionNode();
            child->state = node->state;
            child->actionFromParent = {false, m, 0};
            child->childCount = 0;

            simulateMove(child->state, m);
            child->state.aiTurn = !node->state.aiTurn;
            node->children[node->childCount++] = child;
        }
    }

    // 2. Expand all legal switches to healthy bench monsters
    for (int slot = 0; slot < teamCount; slot++)
    {
        if (slot != activeIdx && !team[slot].ko)
        {
            DecisionNode *child = new DecisionNode();
            child->state = node->state;
            child->actionFromParent = {true, slot, 0};
            child->childCount = 0;

            if (child->state.aiTurn)
                child->state.aiActive = slot;
            else
                child->state.playerActive = slot;

            tickSimCorrupt(child->state.aiTurn ? child->state.aiTeam[slot]
                                               : child->state.playerTeam[slot]);
            child->state.aiTurn = !node->state.aiTurn;
            node->children[node->childCount++] = child;
        }
    }

    if (node->childCount == 0)
    {
        node->score = evaluateLeaf(node->state);
        return node->score;
    }

    // 3. Minimax recursion: AI maximizes, human minimizes
    int bestScore = node->state.aiTurn ? -INF_SCORE : INF_SCORE;
    for (int i = 0; i < node->childCount; i++)
    {
        int childScore = buildAndEvaluate(node->children[i], depth - 1);
        if (node->state.aiTurn)
        {
            if (childScore > bestScore)
                bestScore = childScore;
        }
        else
        {
            if (childScore < bestScore)
                bestScore = childScore;
        }
    }

    node->score = bestScore;
    return bestScore;
}

int AIDecisionTree::evaluateLeaf(const SimState &s) const
{
    int score = 0;

    // Reward AI HP & alive monsters; penalize player HP & alive monsters
    for (int i = 0; i < s.aiCount; i++)
    {
        if (!s.aiTeam[i].ko)
        {
            score += s.aiTeam[i].hp + 60;
            score -= s.aiTeam[i].corruptTurns * s.aiTeam[i].corruptDamage;
        }
    }
    for (int i = 0; i < s.playerCount; i++)
    {
        if (!s.playerTeam[i].ko)
        {
            score -= (s.playerTeam[i].hp + 60);
            score += s.playerTeam[i].corruptTurns * s.playerTeam[i].corruptDamage;
        }
    }

    // Bonus for favorable type matchup on the currently active pair
    const SimMonster &aiAct = s.aiTeam[s.aiActive];
    const SimMonster &plAct = s.playerTeam[s.playerActive];
    if (!aiAct.ko && !plAct.ko)
    {
        if (typeMultiplier(aiAct.type, plAct.type) > 1.0)
            score += 20;
        if (typeMultiplier(plAct.type, aiAct.type) > 1.0)
            score -= 20;
    }

    return score;
}

void AIDecisionTree::simulateMove(SimState &s, int moveIndex) const
{
    SimMonster &attacker = s.aiTurn ? s.aiTeam[s.aiActive] : s.playerTeam[s.playerActive];
    SimMonster &defender = s.aiTurn ? s.playerTeam[s.playerActive] : s.aiTeam[s.aiActive];
    const Move &mv = attacker.moves[moveIndex];

    int dmg = static_cast<int>(mv.damage * typeMultiplier(attacker.type, defender.type));
    defender.hp -= dmg;
    if (defender.hp <= 0)
    {
        defender.hp = 0;
        defender.ko = true;
    }

    if (mv.effect == MoveEffect::APPLY_CORRUPT && !defender.ko)
    {
        defender.corruptDamage = mv.effectValue;
        defender.corruptTurns = mv.effectTurns;
    }
    else if (mv.effect == MoveEffect::HEAL_SELF && !attacker.ko)
    {
        attacker.hp += mv.effectValue;
        if (attacker.hp > attacker.maxHP)
            attacker.hp = attacker.maxHP;
    }

    tickSimCorrupt(attacker);
}

void AIDecisionTree::tickSimCorrupt(SimMonster &m) const
{
    if (m.ko || m.corruptTurns <= 0)
        return;
    m.hp -= m.corruptDamage;
    m.corruptTurns--;
    if (m.hp <= 0)
    {
        m.hp = 0;
        m.ko = true;
    }
}

double AIDecisionTree::typeMultiplier(MonsterType attacker, MonsterType defender) const
{
    if ((attacker == MonsterType::CRYPTO && defender == MonsterType::MYTHOS) ||
        (attacker == MonsterType::MYTHOS && defender == MonsterType::MONO) ||
        (attacker == MonsterType::MONO && defender == MonsterType::CRYPTO))
    {
        return 1.25;
    }
    return 1.0;
}

bool AIDecisionTree::isSimOver(const SimState &s) const
{
    bool aiAllKO = true;
    for (int i = 0; i < s.aiCount; i++)
        if (!s.aiTeam[i].ko)
            aiAllKO = false;

    bool plAllKO = true;
    for (int i = 0; i < s.playerCount; i++)
        if (!s.playerTeam[i].ko)
            plAllKO = false;

    return aiAllKO || plAllKO;
}

void AIDecisionTree::destroyTree(DecisionNode *node)
{
    if (node == nullptr)
        return;
    for (int i = 0; i < node->childCount; i++)
        destroyTree(node->children[i]);
    delete node;
}