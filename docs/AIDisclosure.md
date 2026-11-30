# AI Disclosure

Every AI-assisted piece of the project. Each member can explain every file listed.

| Date | Member | Tool | What was asked | Files | What we did with it |
|---|---|---|---|---|---|
| 2026-11-29 | Adrian | Claude Code | Write a failing test driver and a stub header for the HashTable | `tests/test_hashtable.cpp`, `src/HashTable.h` (declarations and pre/postconditions; bodies are stubs) | |
| 2026-11-29 | Adrian | Claude Code | Implement HashTable (separate chaining, polynomial hash) until the driver passes | `src/HashTable.h` | |
| 2026-11-29 | Adrian | Claude Code | Draft the shared headers from the agreed signatures (adds `Monster::getSpeed`), plus test-only stand-in bodies | `src/Move.h`, `src/Monster.h`, `src/Player.h`, `tests/support/TestMonsterPlayer.cpp` | |
| 2026-11-29 | Adrian | Claude Code | Test-first TurnHeap (speed max-heap, ties to player) | `src/TurnHeap.h`, `src/TurnHeap.cpp`, `tests/test_turnheap.cpp` | |
| 2026-11-29 | Adrian | Claude Code | Test-first GameState (Players in `HashTable<Player*>`, KO'd active returns nullptr) | `src/GameState.h`, `src/GameState.cpp`, `tests/test_gamestate.cpp` | |
