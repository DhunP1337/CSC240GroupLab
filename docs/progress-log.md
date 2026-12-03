# Progress Log: Monster Battle Game

Milestones and every change from the proposal. Spec section 7 draws from this file.
Maintained by Adrian. `TODO(group)` marks facts only the group can fill in.

## Milestones

| Date | Milestone | Who | Evidence |
|---|---|---|---|
| 2026-11-07 | Week 12 plan & divide meeting (iMessage, ~60 min) | Adrian, Kazim | Week 12 group logs |
| 2026-11-07 | Proposal drafted; repo created | Kazim (submitted), Adrian (answers) | `docs/GroupLab_Proposal.md` |
| 2026-11-08 | Planning docs merged | Adrian (author), Kazim (merged) | PR #1 |
| TODO(group) | Dhun joins the group | | |
| TODO(group) | Work split three ways (Dhun / Adrian / Kazim); battle-only scope | All | |
| 2026-11-29 | HashTable PR, test driver passing | Adrian | PR #2 |
| 2026-11-29 | Shared headers (Move, Monster, Player) drafted | Adrian (draft), Dhun (owner) | PR #3 |
| 2026-11-29 | TurnHeap, the Creative Final Feature, test driver passing | Adrian | PR #4 |
| 2026-11-29 | GameState PR, test driver passing | Adrian | PR #5 |
| TODO | Monster/Player/MoveStack implemented | Dhun | |
| 2026-30-29 | AIDecisionTree and `main.cpp` | Kazim | PR #6 |
| 2026-30-29 | Implement Monster and Player | Kazim and Dhun | PR #7 |
| 2026-30-29 | Add MoveStack and MoveHistory undo/redo | Frimmy and Dhun | PR #8 |
| 2026-30-29 | Adjustments to Main, AIDecisionTree, Monster, Move | Kazim | PR #9 |
| 2026-30-29 | Final Team Code Review | Dhun, Frimmy, Kazim |


| TODO | Week 15 integrate & test meeting | All | |

## Changes from the proposal

| Proposal said | Now | Why |
|---|---|---|
| Queue for undo/redo | Stack (MoveStack) | Undo has to return the most recent move first (LIFO) |
| Two classes (GameState, Player) | Added Monster and Move | A Player's roster needs its own object with HP, moves and KO state |
| 2D array for an explorable map (stretch) | Cut | Scope narrowed to the battle so every structure serves it |
| Priority heap for turn order (stretch) | Built as the Creative Final Feature (TurnHeap) | Speed decides who moves first, and the player wins ties |
| Hash table keyed `player`, `computer`, `moves` | `HashTable<Player*>` with `player` and `computer` only; MoveStack is a plain GameState member | One table can't hold two value types without a template, so we templated it and kept it to the Players |
| Monster had no speed | `Monster::getSpeed()` added | TurnHeap needs a key to order by |
| Group of 2 (Adrian, Kazim) | Group of 3 with Dhun | TODO(group) |

## Decisions (2026-11-29)

1. HashTable is a template with separate chaining, and GameState uses `HashTable<Player*>`.
2. Monster gets `int getSpeed() const`.
3. The player moves first on round 1. After that the faster monster moves first, and ties go to the player.
4. After a KO, the active-monster getters return `nullptr` until a new pick. The KO'd monster stays in its Player's array, so undo can restore it.
