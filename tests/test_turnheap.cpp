// Standalone TurnHeap driver.
// Build: g++ -std=c++17 -Wall -Wextra -g -fsanitize=address tests/test_turnheap.cpp src/TurnHeap.cpp tests/support/TestMonsterPlayer.cpp -o test_turnheap
#include "../src/TurnHeap.h"
#include <iostream>
#include <string>

int failures = 0;

void check(bool condition, const std::string& label) {
    std::cout << (condition ? "PASS  " : "FAIL  ") << label << std::endl;
    if (!condition)
        failures++;
}

void testNewHeapIsEmpty() {
    TurnHeap heap(6);
    check(heap.isEmpty(), "new heap: isEmpty");
    check(heap.size() == 0, "new heap: size is 0");
}

void testExtractsFastestFirst() {
    TurnHeap heap(6);
    Monster slow("Slow", 10, 5);
    Monster fast("Fast", 10, 30);
    Monster medium("Medium", 10, 15);
    heap.insert(&slow, false);
    heap.insert(&fast, true);
    heap.insert(&medium, false);
    check(heap.size() == 3, "three inserts: size is 3");
    check(heap.peek().monster == &fast, "peek shows fastest without removing");
    check(heap.size() == 3, "peek leaves size at 3");
    check(heap.extractMax().monster == &fast, "1st out: speed 30");
    check(heap.extractMax().monster == &medium, "2nd out: speed 15");
    check(heap.extractMax().monster == &slow, "3rd out: speed 5");
    check(heap.isEmpty(), "empty after extracting all");
}

void testExtractKeepsSideFlag() {
    TurnHeap heap(6);
    Monster computerMonster("Comp", 10, 20);
    heap.insert(&computerMonster, true);
    TurnEntry entry = heap.extractMax();
    check(entry.monster == &computerMonster && entry.isComputer, "entry keeps its isComputer flag");
}

void testInvariantHoldsAfterEveryOperation() {
    TurnHeap heap(6);
    Monster a("A", 10, 12);
    Monster b("B", 10, 40);
    Monster c("C", 10, 7);
    Monster d("D", 10, 25);
    Monster e("E", 10, 33);
    Monster f("F", 10, 1);
    Monster* all[6] = {&a, &b, &c, &d, &e, &f};
    bool validAfterInserts = true;
    for (int i = 0; i < 6; i++) {
        heap.insert(all[i], i % 2 == 1);
        if (!heap.isValidHeap())
            validAfterInserts = false;
    }
    check(validAfterInserts, "heap invariant holds after each of 6 inserts");
    bool validAfterExtracts = true;
    bool descending = true;
    int lastSpeed = 1000;
    while (!heap.isEmpty()) {
        int speed = heap.extractMax().monster->getSpeed();
        if (speed > lastSpeed)
            descending = false;
        lastSpeed = speed;
        if (!heap.isValidHeap())
            validAfterExtracts = false;
    }
    check(validAfterExtracts, "heap invariant holds after each extract");
    check(descending, "6 extracts come out in descending speed");
}

void testKnockedOutMonsterIsRejected() {
    TurnHeap heap(6);
    Monster fainted("Fainted", 10, 50);
    fainted.setKO(true);
    check(!heap.insert(&fainted, false), "insert of KO'd monster returns false");
    check(heap.isEmpty(), "KO'd monster not queued");
}

void testFullHeapRejectsInsert() {
    TurnHeap heap(2);
    Monster a("A", 10, 1);
    Monster b("B", 10, 2);
    Monster c("C", 10, 3);
    heap.insert(&a, false);
    heap.insert(&b, true);
    check(!heap.insert(&c, false), "insert into full heap returns false");
    check(heap.size() == 2, "full heap: size stays 2");
}

void testTieGoesToPlayerWhenPlayerInsertedFirst() {
    TurnHeap heap(6);
    Monster playerMonster("Mine", 10, 20);
    Monster computerMonster("Theirs", 10, 20);
    heap.insert(&playerMonster, false);
    heap.insert(&computerMonster, true);
    check(!heap.extractMax().isComputer, "tie, player inserted first: player moves first");
}

void testTieGoesToPlayerWhenComputerInsertedFirst() {
    TurnHeap heap(6);
    Monster playerMonster("Mine", 10, 20);
    Monster computerMonster("Theirs", 10, 20);
    heap.insert(&computerMonster, true);
    heap.insert(&playerMonster, false);
    check(!heap.extractMax().isComputer, "tie, computer inserted first: player still moves first");
}

void testRebuildSkipsKnockedOut() {
    Player player("Player");
    Player computer("Computer");
    player.addMonster(new Monster("P1", 10, 10));
    player.addMonster(new Monster("P2", 10, 35));
    player.addMonster(new Monster("P3", 10, 20));
    computer.addMonster(new Monster("C1", 10, 30));
    computer.addMonster(new Monster("C2", 10, 5));
    computer.addMonster(new Monster("C3", 10, 25));
    player.getMonster(1)->setKO(true);
    computer.getMonster(2)->setKO(true);
    TurnHeap heap;
    heap.rebuild(&player, &computer);
    check(heap.size() == 4, "rebuild: 6 monsters, 2 KO'd -> size 4");
    check(heap.extractMax().monster == computer.getMonster(0), "rebuild: C1 (30) first");
    check(heap.extractMax().monster == player.getMonster(2), "rebuild: P3 (20) second");
    check(heap.extractMax().monster == player.getMonster(0), "rebuild: P1 (10) third");
    check(heap.extractMax().monster == computer.getMonster(1), "rebuild: C2 (5) last");
}

void testRebuildReplacesOldContents() {
    Player player("Player");
    Player computer("Computer");
    player.addMonster(new Monster("P1", 10, 10));
    computer.addMonster(new Monster("C1", 10, 30));
    TurnHeap heap;
    heap.rebuild(&player, &computer);
    heap.rebuild(&player, &computer);
    check(heap.size() == 2, "rebuild twice: size is 2, not 4");
    player.getMonster(0)->setKO(true);
    heap.rebuild(&player, &computer);
    check(heap.size() == 1, "rebuild after a KO: size drops to 1");
}

void testClear() {
    TurnHeap heap(6);
    Monster a("A", 10, 1);
    heap.insert(&a, false);
    heap.clear();
    check(heap.isEmpty(), "clear empties the heap");
}

int main() {
    testNewHeapIsEmpty();
    testExtractsFastestFirst();
    testExtractKeepsSideFlag();
    testInvariantHoldsAfterEveryOperation();
    testKnockedOutMonsterIsRejected();
    testFullHeapRejectsInsert();
    testTieGoesToPlayerWhenPlayerInsertedFirst();
    testTieGoesToPlayerWhenComputerInsertedFirst();
    testRebuildSkipsKnockedOut();
    testRebuildReplacesOldContents();
    testClear();

    std::cout << std::endl << (failures == 0 ? "ALL PASSED" : std::to_string(failures) + " FAILED") << std::endl;
    return failures == 0 ? 0 : 1;
}
