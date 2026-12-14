# Expression Calculator

End-semester project by Rizwan Arshad (2025F-BS-SE-127) and Rana Ali Hassan (2025F-BS-SE-001), BS Software Engineering 3rd Semester, The University of Faisalabad.

A C++ calculator that reads an expression such as `(3 + 5) * 2`, shows its postfix form, builds an expression tree, evaluates it step by step, and draws the tree in an SFML window. It also supports variables and saves history and variables to files.

## Phases

| Phase | Dates | Work |
|---|---|---|
| 0. Setup | 25 Nov 2026 | VS Code project, SFML setup, GitHub repo, file list |
| 1. Console and input | 26–28 Nov 2026 | Menu, input checking, error messages, help |
| 2. Stack and postfix | 29 Nov–1 Dec 2026 | Own stack class, precedence, infix to postfix |
| 3. Tree and evaluation | 2–5 Dec 2026 | Node classes, tree building, traversals, recursive evaluation |
| 4. Variables and files | 6–8 Dec 2026 | Hash table, Value class, history and variable files |
| 5. SFML drawing | 9–12 Dec 2026 | Node positions, lines, circles, step mode, colours |
| 6. Testing and demo | 13–15 Dec 2026 | Test table, Big O table, report, demo rehearsal |

## Build

1. Install MSYS2, then install SFML 3 with `pacman -S mingw-w64-ucrt-x86_64-sfml` (check with `pacman -Si mingw-w64-ucrt-x86_64-sfml` that the version starts with 3).
2. Open this folder in VS Code.
3. Press Ctrl+Shift+B to build, then run `.\main.exe`. The `libsfml-*-3.dll` files must sit next to `main.exe`.
4. The tree window loads `C:\Windows\Fonts\arial.ttf`. If the numbers do not show, check that path first.

## Tests

- `g++ -std=c++17 test.cpp -o test.exe` then `.\test.exe`: unit tests (stack, postfix, tree, variables, files, layout).
- `g++ -std=c++17 testsheet.cpp -o testsheet.exe` then `.\testsheet.exe`: the 21-case test table for the report.
