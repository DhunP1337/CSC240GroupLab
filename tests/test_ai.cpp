// Author: Kazim
#include <cassert>
#include <iostream>
#include "../src/AIDecisionTree.h"
#include "../src/GameState.h"
#include "../src/Monster.h"
#include "../src/Player.h"

void testTakesGuaranteedKO()
{
    Player *human = new Player("Player");
    Player *cpu = new Player("Computer");

    Monster *pMon = new Monster("Sonos", 100, 50, MonsterType::MONO);
    pMon->takeDamage(85); // 15 HP remaining
    pMon->addMove({"Sonic Wave", 20, MoveEffect::NONE, 0, 0});
    human->addMonster(pMon);

    Monster *cMon = new Monster("Glitch", 100, 80, MonsterType::CRYPTO);
    cMon->addMove({"Bit Decay", 10, MoveEffect::APPLY_CORRUPT, 10, 3}); // Not lethal upfront
    cMon->addMove({"Overload", 30, MoveEffect::NONE, 0, 0});            // Guaranteed KO
    cpu->addMonster(cMon);

    GameState state(human, cpu);
    state.setTurn(true);

    AIDecisionTree ai(3);
    AIAction best = ai.chooseBestAction(state);

    assert(!best.isSwitch);
    assert(best.index == 1); // Picks Overload to secure the KO
    std::cout << "[PASS] testTakesGuaranteedKO (chosen move index: " << best.index
              << ", score: " << best.score << ")\n";
}

void testSwitchesOutOfBadMatchup()
{
    Player *human = new Player("Player");
    Player *cpu = new Player("Computer");

    // Human leads with Mono (beats Crypto, loses to Mythos)
    Monster *pMon = new Monster("Sonos", 100, 100, MonsterType::MONO);
    pMon->addMove({"Bass Drop", 28, MoveEffect::NONE, 0, 0});
    human->addMonster(pMon);

    // CPU leads with Crypto (weak to Mono) and has Mythos (strong vs Mono) on bench
    Monster *cLead = new Monster("Glitch", 100, 70, MonsterType::CRYPTO);
    cLead->addMove({"Packet Spike", 24, MoveEffect::NONE, 0, 0});

    Monster *cBench = new Monster("Chronos", 135, 40, MonsterType::MYTHOS);
    cBench->addMove({"Eldritch Nova", 35, MoveEffect::NONE, 0, 0});

    cpu->addMonster(cLead);
    cpu->addMonster(cBench);

    GameState state(human, cpu);
    state.setTurn(true);

    AIDecisionTree ai(3);
    AIAction best = ai.chooseBestAction(state);

    assert(best.isSwitch);
    assert(best.index == 1); // Switches to Chronos (Mythos) for type advantage
    std::cout << "[PASS] testSwitchesOutOfBadMatchup (switched to slot: " << best.index
              << ", score: " << best.score << ")\n";
}

void testAppliesCorruptAgainstHealthyTank()
{
    Player *human = new Player("Player");
    Player *cpu = new Player("Computer");

    Monster *pTank = new Monster("Aether", 140, 30, MonsterType::MYTHOS);
    pTank->addMove({"Runic Slam", 20, MoveEffect::NONE, 0, 0});
    human->addMonster(pTank);

    Monster *cMon = new Monster("Glitch", 100, 80, MonsterType::CRYPTO);
    cMon->addMove({"Bit Decay", 14, MoveEffect::APPLY_CORRUPT, 10, 3}); // 44 total damage over 3 turns
    cMon->addMove({"Packet Spike", 24, MoveEffect::NONE, 0, 0});
    cpu->addMonster(cMon);

    GameState state(human, cpu);
    state.setTurn(true);

    AIDecisionTree ai(3);
    AIAction best = ai.chooseBestAction(state);

    assert(!best.isSwitch);
    assert(best.index == 0); // Applies Corrupt DoT early against high-HP target
    std::cout << "[PASS] testAppliesCorruptAgainstHealthyTank (chosen move index: " << best.index
              << ", score: " << best.score << ")\n";
}

void testHealsWhenSurvivingLethal()
{
    Player *human = new Player("Player");
    Player *cpu = new Player("Computer");

    Monster *pMon = new Monster("Vex", 100, 50, MonsterType::CRYPTO);
    pMon->addMove({"Corrupt Surge", 25, MoveEffect::NONE, 0, 0});
    human->addMonster(pMon);

    // Faster CPU monster at 20 HP: healing +30 puts it at 50 HP so it survives Vex's 25-dmg hit
    Monster *cMon = new Monster("Pulse", 100, 95, MonsterType::MONO);
    cMon->takeDamage(80); // 20 HP left
    cMon->addMove({"Echo Strike", 20, MoveEffect::NONE, 0, 0});
    cMon->addMove({"Resonance", 0, MoveEffect::HEAL_SELF, 30, 0});
    cpu->addMonster(cMon);

    GameState state(human, cpu);
    state.setTurn(true);

    AIDecisionTree ai(3);
    AIAction best = ai.chooseBestAction(state);

    assert(!best.isSwitch);
    assert(best.index == 1); // Heals to avoid losing the +60 survival bonus
    std::cout << "[PASS] testHealsWhenSurvivingLethal (chosen move index: " << best.index
              << ", score: " << best.score << ")\n";
}

int main()
{
    testTakesGuaranteedKO();
    testSwitchesOutOfBadMatchup();
    testAppliesCorruptAgainstHealthyTank();
    testHealsWhenSurvivingLethal();
    std::cout << "All AIDecisionTree unit tests passed!\n";
    return 0;
}

// g++ -std=c++17 -Wall tests/test_ai.cpp src/AIDecisionTree.cpp src/GameState.cpp src/Monster.cpp src/Player.cpp src/TurnHeap.cpp -o test_ai && ./test_ai