// Standalone Monster + Player driver.
// Build: g++ -std=c++17 -Wall -Wextra -g -fsanitize=address tests/test_monster.cpp src/Monster.cpp src/Player.cpp -o test_monster
// Author: Dhun Patel
#include "../src/Player.h"
#include <iostream>
#include <string>

int failures = 0;

void check(bool condition, const std::string& label) {
    std::cout << (condition ? "PASS  " : "FAIL  ") << label << std::endl;
    if (!condition)
        failures++;
}

// ---------- Monster ----------

void testNewMonster() {
    Monster m("Embercat", 60, 12, MonsterType::CRYPTO);
    check(m.getName() == "Embercat", "name stored");
    check(m.getHP() == 60 && m.getMaxHP() == 60, "starts at full HP");
    check(m.getSpeed() == 12, "speed stored");
    check(m.getType() == MonsterType::CRYPTO, "type stored");
    check(!m.isKO(), "starts not KO'd");
    check(m.getMoveCount() == 0, "starts with no moves");
    check(m.getCorruptTurns() == 0 && m.getCorruptDamage() == 0, "starts with no corrupt");
}

void testDefaultTypeIsMono() {
    Monster m("Plain", 10, 1);
    check(m.getType() == MonsterType::MONO, "3-argument constructor defaults to Mono");
}

void testTakeDamageAndKO() {
    Monster m("Tank", 30, 5);
    m.takeDamage(10);
    check(m.getHP() == 20 && !m.isKO(), "10 damage: 20 HP, not KO'd");
    m.takeDamage(-5);
    check(m.getHP() == 20, "negative damage ignored");
    m.takeDamage(50);
    check(m.getHP() == 0, "overkill floors HP at 0");
    check(m.isKO(), "HP 0 -> KO'd");
}

void testHeal() {
    Monster m("Healer", 40, 5);
    m.takeDamage(25);
    m.heal(10);
    check(m.getHP() == 25, "heal 10 from 15 -> 25");
    m.heal(100);
    check(m.getHP() == 40, "heal is capped at max HP");
    m.takeDamage(40);
    m.heal(20);
    check(m.getHP() == 0 && m.isKO(), "a KO'd monster can't be healed");
}

void testAddMoveLimit() {
    Monster m("Mover", 10, 1);
    for (int i = 0; i < MAX_MOVES; i++)
        check(m.addMove(Move{"Move" + std::to_string(i), 1}), "add move " + std::to_string(i + 1));
    check(!m.addMove(Move{"Extra", 1}), "fifth move rejected");
    check(m.getMoveCount() == MAX_MOVES, "move count stays at MAX_MOVES");
    check(m.getMove(2).name == "Move2", "getMove returns the right move");
}

void testTypeTriangle() {
    Move hit{"Hit", 20};
    check(Monster::damageAgainst(hit, MonsterType::CRYPTO, MonsterType::MYTHOS) == 25, "Crypto beats Mythos: 20 -> 25");
    check(Monster::damageAgainst(hit, MonsterType::MYTHOS, MonsterType::MONO) == 25, "Mythos beats Mono: 20 -> 25");
    check(Monster::damageAgainst(hit, MonsterType::MONO, MonsterType::CRYPTO) == 25, "Mono beats Crypto: 20 -> 25");
    check(Monster::damageAgainst(hit, MonsterType::MYTHOS, MonsterType::CRYPTO) == 20, "Mythos vs Crypto: no bonus");
    check(Monster::damageAgainst(hit, MonsterType::MONO, MonsterType::MONO) == 20, "same type: no bonus");
}

void testAttackDealsTypedDamage() {
    Monster attacker("Byte", 50, 10, MonsterType::CRYPTO);
    Monster target("Golem", 50, 10, MonsterType::MYTHOS);
    attacker.addMove(Move{"Hash Slash", 20});
    attacker.attack(0, target);
    check(target.getHP() == 25, "Crypto attack on Mythos deals 25");
    check(attacker.getHP() == 50, "attacker unharmed");
}

void testAttackRejectsBadInput() {
    Monster attacker("A", 50, 10);
    Monster target("T", 50, 10);
    attacker.addMove(Move{"Tap", 10});
    attacker.attack(1, target);
    attacker.attack(-1, target);
    check(target.getHP() == 50, "out-of-range move index does nothing");
    target.takeDamage(50);
    attacker.attack(0, target);
    check(target.getHP() == 0, "attacking a KO'd target does nothing");
    Monster down("Down", 10, 1);
    down.addMove(Move{"Tap", 10});
    down.takeDamage(10);
    Monster other("Other", 30, 1);
    down.attack(0, other);
    check(other.getHP() == 30, "a KO'd attacker can't attack");
}

void testCorruptEffect() {
    Monster attacker("Hexer", 50, 10);
    Monster target("Victim", 50, 10);
    attacker.addMove(Move{"Corrupt", 5, MoveEffect::APPLY_CORRUPT, 4, 2});
    attacker.attack(0, target);
    check(target.getHP() == 45, "corrupt move hits for 5");
    check(target.getCorruptDamage() == 4 && target.getCorruptTurns() == 2, "target corrupted 4 x 2 rounds");
    target.tickCorrupt();
    check(target.getHP() == 41 && target.getCorruptTurns() == 1, "tick 1: -4 HP, 1 round left");
    target.tickCorrupt();
    check(target.getHP() == 37 && target.getCorruptTurns() == 0, "tick 2: -4 HP, corrupt over");
    check(target.getCorruptDamage() == 0, "corrupt damage cleared when it ends");
    target.tickCorrupt();
    check(target.getHP() == 37, "no more ticks after corrupt ends");
}

void testCorruptCanKO() {
    Monster m("Fragile", 5, 1);
    m.applyCorrupt(10, 3);
    m.tickCorrupt();
    check(m.isKO() && m.getHP() == 0, "corrupt tick can KO");
    m.tickCorrupt();
    check(m.getCorruptTurns() == 2, "a KO'd monster stops ticking");
}

void testCorruptNotAppliedToKOdTarget() {
    Monster attacker("Hexer", 50, 10);
    Monster target("Weak", 5, 10);
    attacker.addMove(Move{"Corrupt", 5, MoveEffect::APPLY_CORRUPT, 4, 2});
    attacker.attack(0, target);
    check(target.isKO() && target.getCorruptTurns() == 0, "a move that KOs doesn't corrupt");
}

void testHealSelfEffect() {
    Monster attacker("Medic", 50, 10);
    Monster target("Dummy", 50, 10);
    attacker.addMove(Move{"Drain", 10, MoveEffect::HEAL_SELF, 8});
    attacker.takeDamage(20);
    attacker.attack(0, target);
    check(target.getHP() == 40, "drain hits for 10");
    check(attacker.getHP() == 38, "drain heals attacker 8 (30 -> 38)");
}

void testUndoSetters() {
    Monster m("Undo", 40, 1);
    m.takeDamage(40);
    m.setHP(25);
    m.setKO(false);
    check(m.getHP() == 25 && !m.isKO(), "setHP/setKO revive for undo");
    m.setHP(999);
    check(m.getHP() == 40, "setHP clamps to max HP");
    m.setHP(-3);
    check(m.getHP() == 0, "setHP clamps to 0");
    m.setCorruptState(3, 2);
    check(m.getCorruptDamage() == 3 && m.getCorruptTurns() == 2, "setCorruptState sets both");
}

void testTypeName() {
    check(typeName(MonsterType::CRYPTO) == "Crypto" && typeName(MonsterType::MYTHOS) == "Mythos" &&
              typeName(MonsterType::MONO) == "Mono",
          "typeName gives display names");
}

// ---------- Player ----------

void testNewPlayer() {
    Player p("Dhun");
    check(p.getName() == "Dhun", "player name stored");
    check(p.getMonsterCount() == 0, "starts with no monsters");
    check(p.firstAvailableSlot() == -1, "no monsters: no available slot");
}

void testAddMonsterLimit() {
    Player p("P");
    for (int i = 0; i < MAX_MONSTERS; i++)
        check(p.addMonster(new Monster("M" + std::to_string(i), 10, i)), "add monster " + std::to_string(i + 1));
    Monster* extra = new Monster("Extra", 10, 1);
    check(!p.addMonster(extra), "fourth monster rejected");
    delete extra; // rejected, so still ours to delete
    check(!p.addMonster(nullptr), "nullptr rejected");
    check(p.getMonsterCount() == MAX_MONSTERS, "count stays at MAX_MONSTERS");
}

void testGetMonsterSlots() {
    Player p("P");
    Monster* a = new Monster("A", 10, 1);
    Monster* b = new Monster("B", 10, 1);
    p.addMonster(a);
    p.addMonster(b);
    check(p.getMonster(0) == a && p.getMonster(1) == b, "slots keep insertion order");
    check(p.getMonster(2) == nullptr && p.getMonster(-1) == nullptr, "out-of-range slot -> nullptr");
}

void testAllKOAndFirstAvailable() {
    Player p("P");
    p.addMonster(new Monster("A", 10, 1));
    p.addMonster(new Monster("B", 10, 1));
    p.addMonster(new Monster("C", 10, 1));
    check(!p.allKO() && p.firstAvailableSlot() == 0, "fresh roster: not all KO'd, slot 0 free");
    p.getMonster(0)->takeDamage(10);
    check(p.firstAvailableSlot() == 1, "slot 0 KO'd -> slot 1 is first available");
    check(p.getMonster(0)->isKO() && p.getMonster(0)->getName() == "A", "KO'd monster still in its slot");
    p.getMonster(1)->takeDamage(10);
    p.getMonster(2)->takeDamage(10);
    check(p.allKO(), "all three KO'd -> allKO");
    check(p.firstAvailableSlot() == -1, "all KO'd -> no available slot");
}

void testDestructorFreesMonsters() {
    // Under ASan a double delete crashes here; a missing delete shows as a leak at exit.
    Player* p = new Player("P");
    p->addMonster(new Monster("A", 10, 1));
    p->addMonster(new Monster("B", 10, 1));
    delete p;
    check(true, "Player destroyed without crashing");
}

int main() {
    testNewMonster();
    testDefaultTypeIsMono();
    testTakeDamageAndKO();
    testHeal();
    testAddMoveLimit();
    testTypeTriangle();
    testAttackDealsTypedDamage();
    testAttackRejectsBadInput();
    testCorruptEffect();
    testCorruptCanKO();
    testCorruptNotAppliedToKOdTarget();
    testHealSelfEffect();
    testUndoSetters();
    testTypeName();

    testNewPlayer();
    testAddMonsterLimit();
    testGetMonsterSlots();
    testAllKOAndFirstAvailable();
    testDestructorFreesMonsters();

    std::cout << std::endl << (failures == 0 ? "ALL PASSED" : std::to_string(failures) + " FAILED") << std::endl;
    return failures == 0 ? 0 : 1;
}
