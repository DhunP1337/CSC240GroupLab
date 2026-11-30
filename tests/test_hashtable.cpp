// Standalone HashTable driver; int* values stand in for Player* so it runs alone.
// Build: g++ -std=c++17 -Wall -Wextra -g -fsanitize=address tests/test_hashtable.cpp -o test_hashtable
#include "../src/HashTable.h"
#include <iostream>
#include <string>

int failures = 0;

void check(bool condition, const std::string& label) {
    std::cout << (condition ? "PASS  " : "FAIL  ") << label << std::endl;
    if (!condition)
        failures++;
}

void testNewTableIsEmpty() {
    HashTable<int*> table(7);
    int* found = nullptr;
    check(table.size() == 0, "new table: size is 0");
    check(table.getCapacity() == 7, "new table: capacity is 7");
    check(!table.lookup("player", found), "new table: lookup(\"player\") misses");
}

void testInsertThenLookupReturnsSamePointer() {
    HashTable<int*> table(7);
    int playerSide = 1;
    int* found = nullptr;
    check(table.insert("player", &playerSide), "insert(\"player\") reports a new key");
    check(table.lookup("player", found), "lookup(\"player\") hits");
    check(found == &playerSide, "lookup(\"player\") returns the same address");
    check(table.size() == 1, "size is 1 after one insert");
}

void testEachKeyGetsItsOwnValue() {
    HashTable<int*> table(7);
    int playerSide = 1;
    int computerSide = 2;
    int moves = 3;
    int* found = nullptr;
    table.insert("player", &playerSide);
    table.insert("computer", &computerSide);
    table.insert("moves", &moves);
    check(table.size() == 3, "three keys: size is 3");
    check(table.lookup("player", found) && found == &playerSide, "three keys: player -> its own value");
    check(table.lookup("computer", found) && found == &computerSide, "three keys: computer -> its own value");
    check(table.lookup("moves", found) && found == &moves, "three keys: moves -> its own value");
}

void testInsertSameKeyOverwrites() {
    HashTable<int*> table(7);
    int first = 1;
    int second = 2;
    int* found = nullptr;
    table.insert("player", &first);
    check(!table.insert("player", &second), "second insert of same key reports overwrite");
    check(table.size() == 1, "overwrite: size stays 1");
    check(table.lookup("player", found) && found == &second, "overwrite: lookup returns the newer value");
}

void testCollisionsInOneBucket() {
    // Capacity 1 puts every key in bucket 0, so every insert after the first collides.
    HashTable<int*> table(1);
    int playerSide = 1;
    int computerSide = 2;
    int moves = 3;
    int* found = nullptr;
    table.insert("player", &playerSide);
    table.insert("computer", &computerSide);
    table.insert("moves", &moves);
    check(table.bucketOf("player") == 0 && table.bucketOf("computer") == 0, "capacity 1: both keys in bucket 0");
    check(table.size() == 3, "collisions: size is 3");
    check(table.lookup("player", found) && found == &playerSide, "collisions: player still found");
    check(table.lookup("computer", found) && found == &computerSide, "collisions: computer still found");
    check(table.lookup("moves", found) && found == &moves, "collisions: moves still found");
}

void testRemoveOneOfCollidingKeys() {
    HashTable<int*> table(1);
    int playerSide = 1;
    int computerSide = 2;
    int moves = 3;
    int* found = nullptr;
    table.insert("player", &playerSide);
    table.insert("computer", &computerSide);
    table.insert("moves", &moves);
    check(table.remove("computer"), "remove middle of chain returns true");
    check(!table.lookup("computer", found), "removed key is gone");
    check(table.lookup("player", found) && found == &playerSide, "after remove: key before it still found");
    check(table.lookup("moves", found) && found == &moves, "after remove: key after it still found");
    check(table.size() == 2, "after remove: size is 2");
    check(table.remove("moves") && table.remove("player"), "remove the rest of the chain");
    check(table.size() == 0, "chain emptied: size is 0");
}

void testRemoveMissingKey() {
    HashTable<int*> table(7);
    int playerSide = 1;
    table.insert("player", &playerSide);
    check(!table.remove("computer"), "remove missing key returns false");
    check(table.size() == 1, "remove missing key: size unchanged");
}

void testLookupMissLeavesOutUnchanged() {
    HashTable<int*> table(7);
    int sentinel = 99;
    int* found = &sentinel;
    check(!table.lookup("nobody", found) && found == &sentinel, "lookup miss leaves out unchanged");
}

void testHashIsDeterministicAndInRange() {
    HashTable<int*> table(7);
    bool allInRange = true;
    bool allRepeatable = true;
    for (int i = 0; i < 200; i++) {
        std::string key = "monster" + std::to_string(i);
        int bucket = table.bucketOf(key);
        if (bucket < 0 || bucket >= table.getCapacity())
            allInRange = false;
        if (bucket != table.bucketOf(key))
            allRepeatable = false;
    }
    check(allInRange, "hash: 200 keys all land in [0, capacity)");
    check(allRepeatable, "hash: same key gives same bucket");
    check(table.bucketOf("") >= 0 && table.bucketOf("") < 7, "hash: empty string is in range");
}

void testHashSpreadsKeys() {
    // A hash that piles keys into one bucket turns lookups into list scans.
    HashTable<int*> table(7);
    bool used[7] = {false};
    int distinct = 0;
    for (int i = 0; i < 50; i++) {
        int bucket = table.bucketOf("monster" + std::to_string(i));
        if (bucket >= 0 && bucket < 7 && !used[bucket]) {
            used[bucket] = true;
            distinct++;
        }
    }
    check(distinct >= 5, "hash: 50 keys spread over at least 5 of 7 buckets");
}

void testTableDoesNotOwnValues() {
    // Under ASan, a destructor that deleted values makes these reads/deletes fail.
    int* playerSide = new int(1);
    int* computerSide = new int(2);
    {
        HashTable<int*> table(7);
        table.insert("player", playerSide);
        table.insert("computer", computerSide);
    }
    check(*playerSide == 1 && *computerSide == 2, "values still usable after table is destroyed");
    delete playerSide;
    delete computerSide;
}

void testManyInsertsThenRemoves() {
    HashTable<int*> table(3);
    int values[40];
    int* found = nullptr;
    for (int i = 0; i < 40; i++) {
        values[i] = i;
        table.insert("key" + std::to_string(i), &values[i]);
    }
    check(table.size() == 40, "40 inserts into 3 buckets: size is 40");
    bool allFound = true;
    for (int i = 0; i < 40; i++)
        if (!table.lookup("key" + std::to_string(i), found) || found != &values[i])
            allFound = false;
    check(allFound, "40 inserts: every key returns its own value");
    for (int i = 0; i < 40; i += 2)
        table.remove("key" + std::to_string(i));
    bool oddsRemain = true;
    bool evensGone = true;
    for (int i = 0; i < 40; i++) {
        bool hit = table.lookup("key" + std::to_string(i), found);
        if (i % 2 == 0 && hit)
            evensGone = false;
        if (i % 2 == 1 && (!hit || found != &values[i]))
            oddsRemain = false;
    }
    check(evensGone, "removed every even key");
    check(oddsRemain, "every odd key still found");
    check(table.size() == 20, "size is 20 after 20 removes");
}

int main() {
    testNewTableIsEmpty();
    testInsertThenLookupReturnsSamePointer();
    testEachKeyGetsItsOwnValue();
    testInsertSameKeyOverwrites();
    testCollisionsInOneBucket();
    testRemoveOneOfCollidingKeys();
    testRemoveMissingKey();
    testLookupMissLeavesOutUnchanged();
    testHashIsDeterministicAndInRange();
    testHashSpreadsKeys();
    testTableDoesNotOwnValues();
    testManyInsertsThenRemoves();

    std::cout << std::endl << (failures == 0 ? "ALL PASSED" : std::to_string(failures) + " FAILED") << std::endl;
    return failures == 0 ? 0 : 1;
}
