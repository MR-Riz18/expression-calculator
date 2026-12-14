# Report updates (Phases 5 and 6)

## Corrections to make in the report
- Library: **SFML 3**, not 2.6.1 (window code uses `sf::VideoMode({1000, 700})`, `pollEvent()` returning `std::optional`, `font.openFromFile`).
- Editor: **VS Code**, not Visual Studio (build with Ctrl+Shift+B using MSYS2 g++).
- DLLs next to `main.exe` must be the SFML 3 ones (`sfml-graphics-3.dll`, `sfml-window-3.dll`, `sfml-system-3.dll`). Your folder still has the `-2` DLLs.

## Screenshots
- Console: take a fresh screenshot of the demo run below (`demo-console.txt` is the text of it).
- SFML window: `screenshots/tree-3+5x2.png` and `screenshots/tree-variables.png`. These were drawn on Linux with a different font, so retake them on your Windows machine (option 7) for the report.

## Test table (testsheet.cpp, variables x = 5, y = 2)

| # | Type | Input | Expected | Actual | Result |
|---|---|---|---|---|---|
| 1 | Normal | `3 + 5` | 8 | 8 | PASS |
| 2 | Normal | `10 - 4` | 6 | 6 | PASS |
| 3 | Normal | `6 / 3` | 2 | 2 | PASS |
| 4 | Normal | `2.5 * 4` | 10 | 10 | PASS |
| 5 | Normal | `7` | 7 | 7 | PASS |
| 6 | Precedence | `2 + 3 * 4` | 14 | 14 | PASS |
| 7 | Precedence | `10 - 4 - 3` | 3 | 3 | PASS |
| 8 | Precedence | `100 / 10 / 5` | 2 | 2 | PASS |
| 9 | Brackets | `(3 + 5) * 2` | 16 | 16 | PASS |
| 10 | Brackets | `((2 + 3) * (4 - 1))` | 15 | 15 | PASS |
| 11 | Divide by 0 | `5 / 0` | Error: Division by zero. | Error: Division by zero. | PASS |
| 12 | Divide by 0 | `(2 + 3) / (4 - 4)` | Error: Division by zero. | Error: Division by zero. | PASS |
| 13 | Wrong input | `(empty)` | Error: Expression is empty. | Error: Expression is empty. | PASS |
| 14 | Wrong input | `3 $ 4` | Error: Invalid character '$'. | Error: Invalid character '$'. | PASS |
| 15 | Wrong input | `(3 + 5` | Error: Opening bracket '(' has no matching ')'. | Error: Opening bracket '(' has no matching ')'. | PASS |
| 16 | Wrong input | `3 ++ 5` | Error: Two operators in a row: '++'. | Error: Two operators in a row: '++'. | PASS |
| 17 | Wrong input | `2 3` | Error: Missing operator between '2' and '3'. | Error: Missing operator between '2' and '3'. | PASS |
| 18 | Variable | `x + 3` | 8 | 8 | PASS |
| 19 | Variable | `x * y - 1` | 9 | 9 | PASS |
| 20 | Variable | `z + 1` | Error: Variable 'z' is not defined. | Error: Variable 'z' is not defined. | PASS |
| 21 | Big | `(1 + 2) * (3 + 4) - (5 + 6) * (7 - 8) / (9 + 10) + 11 * 12` | 153.5789474 | 153.5789474 | PASS |

21 of 21 passed.

## Big O

| Operation | Time | Why |
|---|---|---|
| Stack push | O(1) | Adds one node at the top |
| Stack pop | O(1) | Removes one node from the top |
| Infix to postfix | O(n) | Each token is read once and pushed and popped at most once |
| Build tree | O(n) | Each postfix token creates one node and one push/pop step |
| Evaluate | O(n) | Visits every node once (plus a hash lookup per variable) |
| Variable lookup | O(1) average | Hash picks the bucket; chains stay short. O(k) worst case if k names share a bucket |

n is the number of tokens in the expression.

## Demo order
1. Option 1: `(3+5)*2` gives 16
2. Option 1: `2+3*4` gives 14 (not 20)
3. Option 1: `5/0` gives `Error: Division by zero.`
4. Option 4: `x = 5`, then option 1: `x+3` gives 8
5. Option 7: tree window for `x+3`. For the layout check, run `(3+5)*2` first: * on top, + and 2 below, 3 and 5 at the bottom.
