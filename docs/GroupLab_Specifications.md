# CSC 240 Group Lab: Project Specifications

**Project:** Terminal Monster Battle Arena (Topic 3: Gaming)

**Course:** CSC-240-0C1, C++ Data Structures (Oakton College)

**Team:** Adrian Frimpong, Dhun Patel, Kazim Zaidi

**Repository:** https://github.com/KokaKolaBeans/CSC240GroupLab

---

## 1. Purpose of the Project

Terminal Monster Battle Arena is a turn-based C++17 combat game that shows how several course data structures work together in one program. It combines a separate-chaining `HashTable`, a speed-ordered `TurnHeap` max-heap (our Creative Final Feature), a LIFO `MoveStack` undo/redo system, and a 3-ply minimax `AIDecisionTree`, built around the `Player`, `Monster`, and `Move` classes. Together they give single-owner memory safety, speed-based turn order, and AI lookahead that never touches the live game.

## 2. Expected Input and Output

**Input.** The game reads from `std::cin` and needs no input files. Each round, the player enters `1` to Attack (then picks move 1–3) or `2` to Switch Monster when a healthy bench monster exists (then picks slot 1–3). Invalid input, such as letters, out-of-range numbers, or a knocked-out or already-active slot, is cleared and the player is asked again.

**Output.** Each round, `std::cout` shows:

- the round number and each team's survival markers (e.g. `[O O X]`)
- each active monster's name, type (Crypto, Mythos, Mono), speed, side-by-side ASCII art, HP bar, and Corrupt counter
- a speed-ordered combat log of what happened

The game ends with a `VICTORY` or `DEFEAT` banner.

## 3. Overall Program Behavior

1. `Main.cpp` builds two 3-monster `Player` rosters ("Player" and "Computer") covering all three types, with damage, Corrupt (damage over time), and self-heal moves. It then gives ownership of both to `GameState`, which stores them in a `HashTable`.
2. Each round, the player chooses an attack or a switch.
3. `AIDecisionTree::chooseBestAction` copies the board into value-type `SimState` structs, searches 3 plies ahead with minimax, frees its tree nodes, and returns the computer's best action.
4. Switches happen first. Then the `TurnHeap` hands out the remaining attackers from fastest to slowest (ties go to the player) and skips any monster knocked out earlier in the round.
5. Attacks apply a 1.25x type bonus (Crypto beats Mythos, Mythos beats Mono, Mono beats Crypto), plus any Corrupt or heal effect.
6. At the end of the round, Corrupt damage ticks and knocked-out monsters are replaced from the bench.
7. Play repeats until `GameState::isOver` finds a team with no monsters left.

`MoveStack` and `MoveHistory` implement full value-snapshot undo and redo across `GameState`. They are verified by `tests/test_stack.cpp` but are not yet offered in the game menu.

## 4. Data Structure Justification

**Ownership.** `GameState` owns both `Player` pointers, and each `Player` owns its `Monster` pointers. The data structures hold only non-owning pointers or value snapshots, so nothing is freed twice or left dangling. Knocked-out monsters are never deleted; they stay in their roster slot.

| Structure | Used for | Why it fits | Alternative rejected |
| --- | --- | --- | --- |
| `HashTable` (separate chaining, base-33 polynomial hash) | Looking up each side by key in `GameState` | O(1) expected lookup by string key | A tree (O(log n) string comparisons) or an array scan (O(n)) |
| `TurnHeap` (array-backed max-heap) | Turn order by speed each round | O(log k) insert and extract, O(1) peek | Sorting the attackers every round (O(k log k)), or hard-coded two-actor if/else |
| `MoveStack` (linked LIFO stack, inside `MoveHistory`) | Undo/redo | O(1) push and pop of the most recent action | Our proposed FIFO queue: undo needs the newest turn, not Round 1 |
| `AIDecisionTree` (minimax tree + recursion) | Choosing the computer's action | Evaluates 3 plies of attacks, Corrupt ticks, heals, and switches | A 1-ply greedy scan, which misses next-turn counter-knockouts |
| Array (`Monster* monsters[3]` in `Player`) | Each team's roster | O(1) access by slot; the team size is fixed | A linked list (O(k) to reach slot k) |

## 5. Class Documentation

Every public function has `// Pre:` and `// Post:` comments in its header file. Summary:

### Move (`Move.h`)

A struct with `name`, `damage`, `effect` (`NONE`, `APPLY_CORRUPT`, `HEAL_SELF`), `effectValue`, and `effectTurns`.

### Monster (`Monster.h`, `Monster.cpp`)

**Data members:** `name`, `type` (`CRYPTO`, `MYTHOS`, `MONO`), `maxHP`, `hp`, `speed`, `ko`, `corruptDamage`, `corruptTurns`, `moves[4]`, `moveCount`. Free helper `typeName(type)` (Post: returns the type's name).

| Function | Pre | Post |
| --- | --- | --- |
| `Monster(name, hp, speed, type)` | `hp > 0`, `speed >= 0` | Full HP, no moves, not corrupted, not KO'd |
| `getName`, `getType`, `getHP`, `getMaxHP`, `getSpeed`, `isKO`, `getCorruptDamage`, `getCorruptTurns`, `getMoveCount` | None | Return the value; nothing changes |
| `getMove(index)` | `0 <= index < getMoveCount()` | Returns that move |
| `takeDamage(amount)` | `amount >= 0` | HP lowered, floored at 0; `ko = true` at 0 HP |
| `heal(amount)` | `amount >= 0` | HP raised, capped at `maxHP`; no effect if KO'd |
| `damageAgainst(move, attacker, defender)` (static) | None | Returns damage after the type bonus |
| `attack(moveIndex, target)` | Valid index; neither monster KO'd | Deals damage, then applies Corrupt to a surviving target or heals self |
| `applyCorrupt(damagePerTurn, turns)` | `damagePerTurn >= 0`, `turns > 0` | Corrupt set, replacing any earlier Corrupt |
| `tickCorrupt()` | None | Deals Corrupt damage and decrements turns |
| `addMove(move)` | None | Adds the move and returns true if fewer than 4; otherwise false |
| `setHP`, `setKO`, `setCorruptState` | None | Set state exactly (used by undo) |

### Player (`Player.h`, `Player.cpp`)

**Data members:** `name`, `monsters[3]`, `monsterCount`. Copying is disabled.

| Function | Pre | Post |
| --- | --- | --- |
| `Player(name)` | None | Empty roster |
| `~Player()` | None | Deletes every owned `Monster` |
| `addMonster(monster)` | `monster` allocated with `new` | Takes ownership and returns true if non-null and count < 3; otherwise returns false and the caller keeps ownership |
| `getMonster(slot)` | `0 <= slot < getMonsterCount()` | Returns the `Monster*`, or `nullptr` if out of range |
| `getName`, `getMonsterCount`, `allKO`, `firstAvailableSlot` | None | Report roster state |

### HashTable (`HashTable.h`)

**Data members:** `Node` buckets, `capacity`, `count`. Copying is disabled.

| Function | Pre | Post |
| --- | --- | --- |
| `HashTable(capacity = 7)` | `capacity > 0` | Empty table |
| `~HashTable()` | None | Frees nodes and buckets; does not delete the stored values |
| `insert(key, value)`, `lookup(key, out)`, `remove(key)` | Table initialized | Add or update, retrieve, or remove a key; return bool |
| `size`, `getCapacity`, `bucketOf(key)` | None | Report table state |

### GameState (`GameState.h`, `GameState.cpp`)

**Data members:** `players` (`HashTable<Player*>`), `activeSlot[2]`, `computerTurn`. Copying is disabled.

| Function | Pre | Post |
| --- | --- | --- |
| `GameState(player, computer)` | Both allocated with `new`, each with at least 1 monster | Takes ownership of both |
| `~GameState()` | None | Deletes both Players |
| `setActiveMonster(isComputer, slot)` | Valid slot that is not KO'd | That side's active slot is `slot` |
| `setTurn(computerTurn)` | None | Sets whose turn it is |
| `getPlayer`, `getComputer`, `getActivePlayerMonster`, `getActiveComputerMonster`, `getActiveSlot`, `isComputerTurn`, `isOver` | None | Report game state |

### TurnHeap (`TurnHeap.h`, `TurnHeap.cpp`)

**Data members:** `TurnEntry` items (`monster`, `isComputer`), `capacity`, `count`. Copying is disabled.

| Function | Pre | Post |
| --- | --- | --- |
| `TurnHeap(capacity = 6)` | `capacity > 0` | Empty heap |
| `~TurnHeap()` | None | Frees the item array; does not delete Monsters |
| `insert(monster, isComputer)` | `monster != nullptr` | Adds a non-KO'd monster if there is room; returns bool |
| `extractMax()`, `peek()` | `!isEmpty()` | Remove or return the fastest entry (ties go to the player) |
| `rebuild(player, computer)` | Non-null players | Heap holds both sides' active, non-KO'd monsters |
| `clear`, `isEmpty`, `size`, `isValidHeap` | None | Report or reset heap state |

### MoveStack and MoveHistory (`MoveStack.h`, `MoveStack.cpp`)

**Types:** `MonsterState`, `BattleState`, `MoveRecord`.

**Free functions:**

- `captureBattle(game)`. Post: returns a value snapshot of the whole battle.
- `restoreBattle(game, state)`. Pre: `state` was captured from this game. Post: the game matches the snapshot.

**`MoveStack`** stores `Node* topNode` and `count`. Copying is disabled.

| Function | Pre | Post |
| --- | --- | --- |
| Constructor, destructor, `push`, `clear`, `isEmpty`, `size` | None | Standard stack behavior; the destructor frees every node |
| `pop()`, `peek()` | `!isEmpty()` | Remove or return the top record |

**`MoveHistory`** stores `undoStack`, `redoStack`, `playerActionsToUndo`.

| Function | Pre | Post |
| --- | --- | --- |
| `record(record)` | Before/after snapshots taken around one action | Pushes onto undo and clears redo |
| `undo(game)`, `redo(game)` | None | Revert or replay a player action plus the computer actions after it; return bool |
| `canUndo`, `canRedo`, `lastUndone`, `undoCount`, `redoCount`, `clear` | None | Report or reset history state |

### AIDecisionTree (`AIDecisionTree.h`, `AIDecisionTree.cpp`)

**Types:** public `AIAction` (`isSwitch`, `index`, `score`); private `SimMonster`, `SimState`, `DecisionNode`. **Data member:** `maxDepth`. Copying is disabled.

| Function | Pre | Post |
| --- | --- | --- |
| `AIDecisionTree(maxDepth = 3)` | `maxDepth >= 1` | Ready to search |
| `~AIDecisionTree()` | None | Cleans up |
| `chooseBestAction(state)` | `!state.isOver()`; both active monsters non-null | Snapshots the state, runs minimax to `maxDepth`, frees all nodes, returns the best `AIAction` |

## 6. Team Members and Contributions

All three members contributed through feature branches, pull requests, reviews, and unit tests.

- **Adrian Frimpong** implemented `HashTable`, `TurnHeap` (Creative Final Feature), and `GameState`. He drafted the initial header stubs, maintained `progress-log.md`, and wrote `test_hashtable.cpp`, `test_turnheap.cpp`, and `test_gamestate.cpp`.
- **Dhun Patel and Kazim Zaidi** collaborated on `Move`, `Monster`, and `Player`. Kazim built the initial combat classes, type triangle, Corrupt, and heal mechanics alongside the AI engine. Dhun refined them to the repo's conventions, expanded the Pre/Post contracts and helpers, and wrote `test_monster.cpp`.
- **Dhun Patel** also built `MoveStack`/`MoveHistory` and `test_stack.cpp`.
- **Kazim Zaidi** also built `AIDecisionTree`, `Main.cpp`, and `test_ai.cpp`. He created the repository, submitted the proposal, and merged the pull requests.

## 7. Project Progress Log

| Date | Milestone |
| --- | --- |
| Week 12 (Nov 8) | Planning meeting (Adrian, Kazim); repository created; proposal submitted; PR #1 (planning docs) merged |
| Nov 29 | Dhun joined; work split into three areas. `HashTable`, shared header stubs, `TurnHeap`, `GameState` and the progress log merged (PRs #4, #5, #6) |
| Nov 29 | Group AI Learning Transcript completed |
| Nov 30 – Dec 2 | `Monster`, `Move`, `Player` and `test_monster.cpp` (PR #7); `MoveStack`/`MoveHistory` and `test_stack.cpp` (PR #8) |
| Dec 3 | Integration: `AIDecisionTree`, `Main.cpp` battle loop and header conflict resolution (PR #9); `test_ai.cpp` (PR #10) |
| Dec 4 | README written. These three commits were made directly on `main` by mistake rather than through a pull request; every other change went through a PR |

**Major changes from the proposal:**

- Replaced the FIFO queue with a LIFO `MoveStack` for undo.
- Added the `Monster` and `Move` classes alongside `Player` and `GameState`.
- Dropped the 2D-array explorable map to focus on terminal combat, with `TurnHeap` as our Creative Final Feature.
- Undo/redo is implemented and tested, but connecting it to the game menu was not finished.

## 8. Reflection

The project exceeded our initial structural goals while keeping the UI scope focused. Instead of basic HP math around one or two structures, we integrated five course structures (hash table, heap, stack, tree, and array), verified by six unit test suites in `tests/`. Sticking to an ASCII terminal UI instead of external graphics let us spend our time on ownership, invariants, and edge cases, and `main` builds cleanly with no warnings.

We fell short in one place: undo/redo works and is tested, but we ran out of time to add it to the game menu.

## 9. Critical Thinking Responses

**9.1 Structure justification.** `MoveStack` gives O(1) LIFO pop for undo. We rejected a FIFO queue, which would need O(n) rotation to reach the latest move. `TurnHeap` gives O(log k) speed extraction, which we chose over O(k log k) sorting every round. `HashTable` gives O(1) expected string lookup instead of O(log n) with a tree. `AIDecisionTree` captures 3-ply Corrupt, heal, and switch outcomes that a 1-ply greedy scan misses.

**9.2 Invariant and tradeoff.** Beyond keeping HP in `[0, maxHP]` and maintaining the heap-order invariant, `MoveStack` and `AIDecisionTree` keep a pointer-free snapshot invariant: neither one changes the live `GameState` during lookahead or when storing history. The tradeoff is copying full `SimState` and `BattleState` value structs for every tree node and history record, instead of changing live objects in place. That costs extra short-lived memory and copying, in exchange for no risk of dangling pointers.

**9.3 Complexity.** Our three most frequent operations:

| Operation | Cost |
| --- | --- |
| `GameState` side lookup (`HashTable::lookup`) | O(1) average |
| `TurnHeap::insert` / `extractMax` | O(log k) |
| `AIDecisionTree::chooseBestAction` | O(b^d · M) time and space |

Here b is the branching factor (at most 6: up to 4 moves plus up to 2 switches), d = 3 is the search depth, and M is the number of monsters copied per state. Minimax lookahead is our worst case. With b ≤ 6 and d = 3, the tree has at most 1 + 6 + 36 + 216 = 259 nodes, which runs in well under a millisecond. `MoveStack` push and pop are O(1).

**9.4 Scale.** At 100x scale (hundreds of monsters and moves, so b near 600, or hundreds of players), `AIDecisionTree` and our fixed capacities fail first:

- An unpruned 3-ply tree would have about 600³ ≈ 216 million nodes and exhaust memory.
- `MAX_MONSTERS` and `MAX_MOVES` are fixed-size arrays, so `addMonster` and `addMove` would refuse everything past 3 monsters and 4 moves.
- `HashTable`'s 7 buckets would degrade into O(n) chains.

Scaling would require alpha-beta pruning with depth-first make/unmake state updates, dynamic arrays, and rehashing based on load factor.

**9.5 Process.** If we started over, we would finalize and merge our shared `Move.h`, `Monster.h`, and `Player.h` changes together in one live session before opening parallel branches. That would have avoided the comment and formatting merge conflicts we hit in PR #9. We would also protect `main` with a branch rule so direct commits are impossible rather than just discouraged.
