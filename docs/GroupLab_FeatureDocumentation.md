# Group Lab Feature Documentation: Speed-Based Turn Order (TurnHeap)

> DRAFT written by Claude Code for Adrian to edit (logged in `docs/AIDisclosure.md`). Rewrite it in your own words before you export `GroupLab_FeatureDocumentation.pdf`. Fill in the transcript citation in Q2 once the group AI transcript is in `docs/`.

## 1. What feature did you add?

A speed-based turn order. Each round, `TurnHeap` (`src/TurnHeap.h`, `src/TurnHeap.cpp`) is rebuilt from every monster on both teams that isn't knocked out. It's a max-heap keyed on each monster's speed. The battle loop in `src/Main.cpp` pulls entries with `extractMax()` and lets the fastest of that round's attackers move first. When two monsters have the same speed, the player's monster goes first. That rule lives in one comparison, `TurnHeap::movesBefore`.

This makes speed a real stat: a fast monster with a weaker move can knock out a slower opponent before it gets to attack. `tests/test_turnheap.cpp` covers insertion order, ties, skipping knocked-out monsters, `rebuild()`, and the heap property after each operation.

## 2. What concept from the AI conversation made it possible?

Rebuilding the heap every round instead of keeping one heap for the whole battle. <!-- TODO: cite the transcript section once it's in docs/ -->

Monsters' state changes between rounds: they get knocked out, get switched in or out, and take corruption damage. A heap built once would hold stale entries. Rebuilding from the current rosters each round costs O(n log n) for at most 2 × `MAX_MONSTERS` monsters. In return, the heap always matches the battlefield, and `rebuild()` never puts a knocked-out monster in it. The loop then skips any monster that isn't attacking this round (it's on the bench, or its side used the turn to switch). It compares against the attackers recorded at the start of the round, so a monster sent in to replace a knocked-out one can't attack in the round it arrives.

## 3. Why this feature over the alternatives?

Our proposal listed two stretch features: a priority heap for turn order and a 2D array for an explorable map (`docs/GroupLab_Proposal.md`).

- **It fits the game we built.** This is a turn-based battle game, and "who moves next?" is a priority-queue question every round. A map would need movement, collision and a new UI, none of which affects the battles.
- **It uses a course data structure where it belongs.** A heap gives the highest-priority item in O(log n) and keeps the tie-breaking rule in one function. A sorted array would need re-sorting after every change, and an unsorted array would need a linear scan for every turn.
- **It's small enough to test properly.** We could write the test driver first and check the heap property (`isValidHeap()`) after every insert and extract, instead of shipping a larger feature we couldn't fully test.

## 4. What would you add with two more weeks?

- **Connect undo/redo to the game.** `MoveHistory` saves the full battle before and after each action and passes `tests/test_stack.cpp`, but the menu has no Undo option yet (README, "Known limitations").
- **Alpha-beta pruning in `AIDecisionTree`.** The AI searches 3 plies with plain minimax. Pruning would let it look deeper in the same time.
- **Moves that change speed.** A "Haste" or "Slow" effect would change the turn order mid-battle, so a heap rebuilt every round would matter even more.
