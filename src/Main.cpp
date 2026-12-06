// Author: Kazim
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include "AIDecisionTree.h"
#include "GameState.h"
#include "Monster.h"
#include "Player.h"
#include "TurnHeap.h"

std::string typeToString(MonsterType type)
{
    switch (type)
    {
    case MonsterType::CRYPTO:
        return "Crypto";
    case MonsterType::MYTHOS:
        return "Mythos";
    case MonsterType::MONO:
        return "Mono";
    }
    return "Unknown";
}

std::string makeHPBar(int hp, int maxHP, int width = 14)
{
    if (maxHP <= 0)
        return "[" + std::string(width, '-') + "]";
    int filled = (hp * width) / maxHP;
    if (hp > 0 && filled == 0)
        filled = 1;
    return "[" + std::string(filled, '#') + std::string(width - filled, '-') + "]";
}

std::string makeRosterDots(Player *side)
{
    std::string dots = "[";
    for (int i = 0; i < side->getMonsterCount(); i++)
    {
        dots += side->getMonster(i)->isKO() ? "X" : "O";
        if (i + 1 < side->getMonsterCount())
            dots += " ";
    }
    dots += "]";
    return dots;
}

std::vector<std::string> getMonsterArt(MonsterType type, bool isPlayerSide)
{
    // Strictly 5 lines tall and 15 characters wide per line
    if (isPlayerSide)
    {
        switch (type)
        {
        case MonsterType::CRYPTO:
            return {
                "   /\\_/\\  ~#   ",
                "  ( >_< )//    ",
                "  /|###|\\      ",
                "   |#|#|  ~>   ",
                "  _/   \\_      "};
        case MonsterType::MYTHOS:
            return {
                "  \\  ^  /      ",
                "  ( O_O )==*   ",
                "  /[===]\\      ",
                "  | === |      ",
                "  d=====b      "};
        case MonsterType::MONO:
            return {
                "    .---.      ",
                "   ( [o] ) ))  ",
                "   /|===|\\ ))  ",
                "    |___|      ",
                "    d   b      "};
        }
    }
    else
    {
        switch (type)
        {
        case MonsterType::CRYPTO:
            return {
                "   #~  /\\_/\\   ",
                "    \\\\( >_< )  ",
                "      /|###|\\  ",
                "   <~  |#|#|   ",
                "      _/   \\_  "};
        case MonsterType::MYTHOS:
            return {
                "      \\  ^  /  ",
                "   *==( O_O )  ",
                "      /[===]\\  ",
                "      | === |  ",
                "      d=====b  "};
        case MonsterType::MONO:
            return {
                "      .---.    ",
                "  (( ( [o] )   ",
                "  (( /|===|\\   ",
                "      |___|    ",
                "      d   b    "};
        }
    }
    return {
        "               ",
        "    ( ?_? )    ",
        "    /|   |\\    ",
        "     |___|     ",
        "     d   b     "};
}

void printBattlefield(const GameState &state, int round)
{
    Player *human = state.getPlayer();
    Player *cpu = state.getComputer();
    Monster *pMon = state.getActivePlayerMonster();
    Monster *cMon = state.getActiveComputerMonster();

    if (pMon == nullptr || cMon == nullptr)
        return;

    std::vector<std::string> leftArt = getMonsterArt(pMon->getType(), true);
    std::vector<std::string> rightArt = getMonsterArt(cMon->getType(), false);

    std::string pHeader = "YOU " + makeRosterDots(human);
    std::string cHeader = "CPU " + makeRosterDots(cpu);

    std::string pTitle = pMon->getName() + " [" + typeToString(pMon->getType()) +
                         "] SPD:" + std::to_string(pMon->getSpeed());
    std::string cTitle = cMon->getName() + " [" + typeToString(cMon->getType()) +
                         "] SPD:" + std::to_string(cMon->getSpeed());

    std::string pBar = makeHPBar(pMon->getHP(), pMon->getMaxHP(), 14) + " " +
                       std::to_string(pMon->getHP()) + "/" + std::to_string(pMon->getMaxHP()) + " HP";
    std::string cBar = makeHPBar(cMon->getHP(), cMon->getMaxHP(), 14) + " " +
                       std::to_string(cMon->getHP()) + "/" + std::to_string(cMon->getMaxHP()) + " HP";

    std::string pStatus = (pMon->getCorruptTurns() > 0)
                              ? ("CORRUPT: -" + std::to_string(pMon->getCorruptDamage()) + " HP (" + std::to_string(pMon->getCorruptTurns()) + "t)")
                              : "Status: Normal";
    std::string cStatus = (cMon->getCorruptTurns() > 0)
                              ? ("CORRUPT: -" + std::to_string(cMon->getCorruptDamage()) + " HP (" + std::to_string(cMon->getCorruptTurns()) + "t)")
                              : "Status: Normal";

    std::cout << "\n+--------------------------------------------------------------------+\n";
    std::cout << "| ROUND " << std::left << std::setw(60) << round << " |\n";
    std::cout << "+----------------------------------+---------------------------------+\n";
    std::cout << "| " << std::left << std::setw(32) << pHeader
              << " | " << std::left << std::setw(31) << cHeader << " |\n";
    std::cout << "| " << std::left << std::setw(32) << pTitle
              << " | " << std::left << std::setw(31) << cTitle << " |\n";
    std::cout << "|                                  |                                 |\n";

    for (int line = 0; line < 5; line++)
    {
        if (line == 2)
        {
            std::cout << "|         " << leftArt[line] << "         VS         "
                      << rightArt[line] << "         |\n";
        }
        else
        {
            std::cout << "|         " << leftArt[line] << "          |         "
                      << rightArt[line] << "         |\n";
        }
    }

    std::cout << "|                                  |                                 |\n";
    std::cout << "| " << std::left << std::setw(32) << pBar
              << " | " << std::left << std::setw(31) << cBar << " |\n";
    std::cout << "| " << std::left << std::setw(32) << pStatus
              << " | " << std::left << std::setw(31) << cStatus << " |\n";
    std::cout << "+----------------------------------+---------------------------------+\n";
}

std::string describeMove(const Move &mv)
{
    std::string desc = mv.name + " (DMG: " + std::to_string(mv.damage);
    if (mv.effect == MoveEffect::APPLY_CORRUPT)
        desc += ", Corrupt: " + std::to_string(mv.effectValue) + "/t for " + std::to_string(mv.effectTurns) + "t";
    else if (mv.effect == MoveEffect::HEAL_SELF)
        desc += ", Heal: +" + std::to_string(mv.effectValue) + " HP";
    desc += ")";
    return desc;
}

int promptSwitchSlot(Player *side, int currentSlot = -1)
{
    std::cout << "\nSelect a monster to send out:\n";
    for (int i = 0; i < side->getMonsterCount(); i++)
    {
        Monster *m = side->getMonster(i);
        std::cout << "  " << (i + 1) << ". " << std::left << std::setw(8) << m->getName()
                  << " [" << std::setw(6) << typeToString(m->getType()) << "] ";
        if (m->isKO())
            std::cout << "KO\n";
        else if (i == currentSlot)
            std::cout << makeHPBar(m->getHP(), m->getMaxHP(), 10) << " "
                      << m->getHP() << "/" << m->getMaxHP() << " (Active)\n";
        else
            std::cout << makeHPBar(m->getHP(), m->getMaxHP(), 10) << " "
                      << m->getHP() << "/" << m->getMaxHP() << "\n";
    }

    int choice = 0;
    while (true)
    {
        std::cout << "> ";
        if (std::cin >> choice && choice >= 1 && choice <= side->getMonsterCount())
        {
            int slot = choice - 1;
            if (!side->getMonster(slot)->isKO() && slot != currentSlot)
                return slot;
        }
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid choice. Pick a healthy bench monster.\n";
    }
}

bool hasHealthyBench(Player *side, int currentSlot)
{
    for (int i = 0; i < side->getMonsterCount(); i++)
        if (i != currentSlot && !side->getMonster(i)->isKO())
            return true;
    return false;
}

int findActiveSlot(Player *side, Monster *active)
{
    for (int i = 0; i < side->getMonsterCount(); i++)
        if (side->getMonster(i) == active)
            return i;
    return 0;
}

void buildRosters(Player *human, Player *cpu)
{
    // Human Roster: Sonos (Mono), Vex (Crypto), Aether (Mythos)
    Monster *sonos = new Monster("Sonos", 90, 100, MonsterType::MONO);
    sonos->addMove({"Sonic Wave", 22, MoveEffect::NONE, 0, 0});
    sonos->addMove({"Bass Drop", 28, MoveEffect::NONE, 0, 0});
    sonos->addMove({"Harmonic Mend", 0, MoveEffect::HEAL_SELF, 25, 0});

    Monster *vex = new Monster("Vex", 100, 70, MonsterType::CRYPTO);
    vex->addMove({"Data Rot", 14, MoveEffect::APPLY_CORRUPT, 10, 3});
    vex->addMove({"Corrupt Surge", 22, MoveEffect::NONE, 0, 0});
    vex->addMove({"System Crash", 30, MoveEffect::NONE, 0, 0});

    Monster *aether = new Monster("Aether", 135, 35, MonsterType::MYTHOS);
    aether->addMove({"Arcane Blast", 34, MoveEffect::NONE, 0, 0});
    aether->addMove({"Runic Slam", 26, MoveEffect::NONE, 0, 0});
    aether->addMove({"Astral Ward", 0, MoveEffect::HEAL_SELF, 30, 0});

    human->addMonster(sonos);
    human->addMonster(vex);
    human->addMonster(aether);

    // CPU Roster: Glitch (Crypto), Chronos (Mythos), Pulse (Mono)
    Monster *glitch = new Monster("Glitch", 100, 72, MonsterType::CRYPTO);
    glitch->addMove({"Bit Decay", 14, MoveEffect::APPLY_CORRUPT, 10, 3});
    glitch->addMove({"Packet Spike", 24, MoveEffect::NONE, 0, 0});
    glitch->addMove({"Overload", 30, MoveEffect::NONE, 0, 0});

    Monster *chronos = new Monster("Chronos", 135, 32, MonsterType::MYTHOS);
    chronos->addMove({"Eldritch Nova", 35, MoveEffect::NONE, 0, 0});
    chronos->addMove({"Void Crush", 27, MoveEffect::NONE, 0, 0});
    chronos->addMove({"Mana Siphon", 0, MoveEffect::HEAL_SELF, 28, 0});

    Monster *pulse = new Monster("Pulse", 90, 98, MonsterType::MONO);
    pulse->addMove({"Echo Strike", 23, MoveEffect::NONE, 0, 0});
    pulse->addMove({"Subwoofer", 29, MoveEffect::NONE, 0, 0});
    pulse->addMove({"Resonance", 0, MoveEffect::HEAL_SELF, 22, 0});

    cpu->addMonster(glitch);
    cpu->addMonster(chronos);
    cpu->addMonster(pulse);
}

int main()
{
    Player *human = new Player("Player");
    Player *cpu = new Player("Computer");
    buildRosters(human, cpu);

    GameState state(human, cpu);
    AIDecisionTree ai(3);
    TurnHeap turnOrder;

    std::cout << "======================================================================\n";
    std::cout << "            MONSTER BATTLE:  CRYPTO   |   MYTHOS   |   MONO           \n";
    std::cout << "       Type Advantage: Crypto > Mythos > Mono > Crypto (1.25x)        \n";
    std::cout << "======================================================================\n";

    int round = 1;
    while (!state.isOver())
    {
        printBattlefield(state, round++);

        Monster *pActive = state.getActivePlayerMonster();
        int pSlot = findActiveSlot(human, pActive);
        bool playerSwitches = false;
        int playerChoiceIndex = 0;

        bool canSwitch = hasHealthyBench(human, pSlot);
        std::cout << "Actions:  [1] Attack" << (canSwitch ? "   [2] Switch Monster" : "") << "\n";
        int menuChoice = 1;
        while (true)
        {
            std::cout << "> ";
            if (std::cin >> menuChoice && (menuChoice == 1 || (menuChoice == 2 && canSwitch)))
                break;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Enter 1" << (canSwitch ? " or 2" : "") << ".\n";
        }

        if (menuChoice == 2)
        {
            playerSwitches = true;
            playerChoiceIndex = promptSwitchSlot(human, pSlot);
        }
        else
        {
            std::cout << "\nMoves for " << pActive->getName() << ":\n";
            for (int i = 0; i < pActive->getMoveCount(); i++)
                std::cout << "  " << (i + 1) << ". " << describeMove(pActive->getMove(i)) << "\n";

            while (true)
            {
                std::cout << "> ";
                if (std::cin >> playerChoiceIndex &&
                    playerChoiceIndex >= 1 && playerChoiceIndex <= pActive->getMoveCount())
                {
                    playerChoiceIndex--;
                    break;
                }
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Pick a move number (1-" << pActive->getMoveCount() << ").\n";
            }
        }

        // AI evaluates the board using AIDecisionTree
        state.setTurn(true);
        AIAction cpuAction = ai.chooseBestAction(state);

        std::cout << "\n--- Turn Resolution ---\n";

        // Switches resolve before attacks
        if (playerSwitches)
        {
            state.setActiveMonster(false, playerChoiceIndex);
            std::cout << "-> You recalled " << pActive->getName()
                      << " and sent out " << state.getActivePlayerMonster()->getName() << "!\n";
        }
        if (cpuAction.isSwitch)
        {
            std::string oldCpu = state.getActiveComputerMonster()->getName();
            state.setActiveMonster(true, cpuAction.index);
            std::cout << "-> CPU recalled " << oldCpu
                      << " and sent out " << state.getActiveComputerMonster()->getName()
                      << "! [AI Score: " << cpuAction.score << "]\n";
        }

        // Heap holds every live monster; only this round's attackers (captured before a mid-round KO) act.
        Monster *playerAttacker = playerSwitches ? nullptr : state.getActivePlayerMonster();
        Monster *cpuAttacker = cpuAction.isSwitch ? nullptr : state.getActiveComputerMonster();
        turnOrder.rebuild(human, cpu);

        while (!turnOrder.isEmpty() && !state.isOver())
        {
            TurnEntry next = turnOrder.extractMax();
            if (next.monster->isKO())
                continue;
            if (next.monster != (next.isComputer ? cpuAttacker : playerAttacker))
                continue;

            if (!next.isComputer)
            {
                Monster *target = state.getActiveComputerMonster();
                int hpBefore = target->getHP();
                std::cout << "-> [SPD " << next.monster->getSpeed() << "] Your "
                          << next.monster->getName() << " uses "
                          << next.monster->getMove(playerChoiceIndex).name << "!";
                next.monster->attack(playerChoiceIndex, *target);
                int dealt = hpBefore - target->getHP();
                if (dealt > 0)
                    std::cout << " (-" << dealt << " HP)";
                std::cout << "\n";
            }
            else
            {
                Monster *target = state.getActivePlayerMonster();
                int hpBefore = target->getHP();
                std::cout << "-> [SPD " << next.monster->getSpeed() << "] CPU "
                          << next.monster->getName() << " uses "
                          << next.monster->getMove(cpuAction.index).name
                          << "! [AI Score: " << cpuAction.score << "]";
                next.monster->attack(cpuAction.index, *target);
                int dealt = hpBefore - target->getHP();
                if (dealt > 0)
                    std::cout << " (-" << dealt << " HP)";
                std::cout << "\n";
            }
        }

        // End-of-round Corruption DoT ticks
        Monster *endPlayer = state.getActivePlayerMonster();
        Monster *endCpu = state.getActiveComputerMonster();
        if (endPlayer != nullptr && !endPlayer->isKO() && endPlayer->getCorruptTurns() > 0)
        {
            std::cout << "-> Corruption deals " << endPlayer->getCorruptDamage()
                      << " damage to your " << endPlayer->getName() << "!\n";
            endPlayer->tickCorrupt();
        }
        if (endCpu != nullptr && !endCpu->isKO() && endCpu->getCorruptTurns() > 0)
        {
            std::cout << "-> Corruption deals " << endCpu->getCorruptDamage()
                      << " damage to CPU " << endCpu->getName() << "!\n";
            endCpu->tickCorrupt();
        }

        // Force replacement on KO
        if (!state.isOver() && state.getActivePlayerMonster() == nullptr)
        {
            std::cout << "\nYour active monster was KO'd!\n";
            int nextSlot = promptSwitchSlot(human);
            state.setActiveMonster(false, nextSlot);
            std::cout << "You sent out " << state.getActivePlayerMonster()->getName() << "!\n";
        }
        if (!state.isOver() && state.getActiveComputerMonster() == nullptr)
        {
            std::cout << "\nCPU's active monster was KO'd!\n";
            for (int i = 0; i < cpu->getMonsterCount(); i++)
            {
                if (!cpu->getMonster(i)->isKO())
                {
                    state.setActiveMonster(true, i);
                    std::cout << "CPU sent out " << cpu->getMonster(i)->getName() << "!\n";
                    break;
                }
            }
        }
    }

    std::cout << "\n======================================================================\n";
    std::cout << (cpu->allKO() ? "                  VICTORY! YOU DEFEATED THE CPU!                      \n"
                               : "                  DEFEAT! THE CPU WIPED YOUR TEAM.                    \n");
    std::cout << "======================================================================\n";

    return 0;
}