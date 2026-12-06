# AI Disclosure

Every AI-assisted piece of the project. Each member can explain every file listed.

| Date | Member | Tool | What was asked | Files | What we did with it |
|---|---|---|---|---|---|

| 2026-11-26 | Kazim | Gemini | Template and General Ideas on AI Decision Tree implementation ||
| 2026-11-29 | Kazim | Gemini | Review of AI Decision Tree and Main implementations ||
| 2026-11-29 | Adrian | Claude Code | Write a failing test driver and a stub header for the HashTable | `tests/test_hashtable.cpp`, `src/HashTable.h` (declarations and pre/postconditions; bodies are stubs) | |
| 2026-11-29 | Adrian | Claude Code | Implement HashTable (separate chaining, polynomial hash) until the driver passes | `src/HashTable.h` | |
| 2026-11-29 | Adrian | Claude Code | Draft the shared headers from the agreed signatures (adds `Monster::getSpeed`), plus test-only stand-in bodies | `src/Move.h`, `src/Monster.h`, `src/Player.h`, `tests/support/TestMonsterPlayer.cpp` | |
| 2026-11-29 | Adrian | Claude Code | Test-first TurnHeap (speed max-heap, ties to player) | `src/TurnHeap.h`, `src/TurnHeap.cpp`, `tests/test_turnheap.cpp` | |
| 2026-11-29 | Adrian | Claude Code | Test-first GameState (Players in `HashTable<Player*>`, KO'd active returns nullptr) | `src/GameState.h`, `src/GameState.cpp`, `tests/test_gamestate.cpp` | |
| 2026-11-30 | Dhun | Claude | Finish my started Monster.cpp/Player.cpp to match the shared headers; add types and move effects (corrupt, heal) to Move.h/Monster.h; reformat to the repo's style | `src/Move.h`, `src/Monster.h`, `src/Monster.cpp`, `src/Player.h`, `src/Player.cpp`, `tests/test_monster.cpp` | |
| 2026-11-30 | Dhun | Claude | Debug pointer/memory handling in my MoveStack and MoveHistory undo/redo implementation; help hook up `GameState::getActiveSlot` for slot restoration and expand `test_stack.cpp` | `src/MoveStack.h`, `src/MoveStack.cpp`, `src/GameState.h/.cpp` (one getter), `tests/test_stack.cpp` | |
| 2026-12-06 | Adrian | Claude Code | Wire `TurnHeap::rebuild()` into the battle loop (only this round's attackers act); checked against recorded battle output from before the change | `src/Main.cpp` (attack-order block) | |
| 2026-12-06 | Adrian | Claude Code | Draft the four Feature Documentation answers for the TurnHeap CFF | `docs/GroupLab_FeatureDocumentation.md` | |
