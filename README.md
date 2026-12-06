# Monster Battle Game (CSC240 Group Lab)

A turn-based monster battle game in C++17, played in the terminal against the computer. Each side has three monsters. Win by knocking out (KO) every monster on the computer's team.

**Repository:** https://github.com/KokaKolaBeans/CSC240GroupLab

**Team:** Adrian Frimpong, Kazim Zaidi, Dhun Patel

## Build and run

Requires a C++17 compiler (`g++` or `clang++`). From the repository root:

```bash
g++ -std=c++17 -Wall -Wextra src/*.cpp -o battle
./battle
```

On Windows, run `battle.exe`.

## How to play

Each round, choose **[1] Attack** and pick a move, or **[2] Switch Monster**. Switches happen first, then the faster monster attacks first (ties go to you). Corrupt damage ticks at the end of the round, and a KO'd monster is replaced.

- **Types:** Crypto beats Mythos, Mythos beats Mono, Mono beats Crypto, for 1.25x damage.
- **Move effects:** damage, corrupt (damage over time for a few rounds), and heal self (capped at max HP).

## Project structure

```
src/     game source: Main.cpp plus all classes
tests/   standalone test drivers, one main() each
docs/    proposal, progress log, AI disclosure, group logs
```

## Data structures

| Structure | Where | Used for |
| --- | --- | --- |
| Hash table | `HashTable<Player*>` in `GameState` | Looking up each side by key (`"player"`, `"computer"`) |
| Array | `Monster* monsters[3]` in `Player` | Each team's roster, with O(1) access by slot |
| Tree + recursion | `AIDecisionTree` | Minimax search 3 moves ahead to choose the computer's action |
| Max-heap | `TurnHeap` | Turn order by speed each round |
| Stack | `MoveStack` / `MoveHistory` | Undo/redo, most recent action first |

## Running the tests

```bash
g++ -std=c++17 tests/test_hashtable.cpp -o test_hashtable && ./test_hashtable
g++ -std=c++17 tests/test_gamestate.cpp src/GameState.cpp src/Monster.cpp src/Player.cpp -o test_gamestate && ./test_gamestate
g++ -std=c++17 tests/test_turnheap.cpp src/TurnHeap.cpp src/Monster.cpp src/Player.cpp -o test_turnheap && ./test_turnheap
g++ -std=c++17 tests/test_monster.cpp src/Monster.cpp src/Player.cpp -o test_monster && ./test_monster
g++ -std=c++17 tests/test_stack.cpp src/MoveStack.cpp src/GameState.cpp src/Monster.cpp src/Player.cpp -o test_stack && ./test_stack
g++ -std=c++17 tests/test_ai.cpp src/AIDecisionTree.cpp src/GameState.cpp src/Monster.cpp src/Player.cpp -o test_ai && ./test_ai
```

Each test prints a pass/fail line for every check and a summary at the end.

## Creative Final Feature

Speed-based turn order: each round, `TurnHeap` (a max-heap keyed on speed) is rebuilt from every monster that isn't knocked out, and the faster of that round's attackers moves first. Ties go to the player.

## Known limitations

- Undo/redo (`MoveHistory`) is implemented and tested in `test_stack.cpp`, but not yet connected to the game menu.
- Rosters are fixed in `Main.cpp`: 3 monsters per side, up to 4 moves each.

## AI disclosure

AI tool use is listed in `docs/AIDisclosure.md`.
