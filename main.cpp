// Expression Calculator — Phase 1 (console, input) + Phase 2 (postfix). SFML window returns in Phase 5.
#include <iostream>
#include <string>
#include "Input.h"
#include "Postfix.h"

void showHelp() {
    std::cout << "\n--- Help ---\n"
              << "Type an expression using numbers, + - * / and brackets ( ).\n"
              << "Example: (3 + 5) * 2\n"
              << "Rules: no empty input, no letters or symbols, brackets must match,\n"
              << "and operators need a number on both sides.\n\n";
}

int main() {
    while (true) {
        std::cout << "=== Expression Calculator ===\n"
                  << "1. Enter expression\n"
                  << "2. Help\n"
                  << "3. Exit\n"
                  << "Choice: ";
        std::string choice;
        if (!std::getline(std::cin, choice)) break;

        if (choice == "1") {
            std::cout << "Expression: ";
            std::string expr;
            std::getline(std::cin, expr);
            std::string err = checkExpression(expr);
            if (!err.empty()) { std::cout << err << "\n\n"; continue; }
            std::cout << "Valid expression.\nPostfix: ";
            for (const std::string& t : infixToPostfix(expr)) std::cout << t << ' ';
            std::cout << "\n\n";
        } else if (choice == "2") {
            showHelp();
        } else if (choice == "3") {
            std::cout << "Goodbye.\n";
            break;
        } else {
            std::cout << "Error: Choose 1, 2 or 3.\n\n";
        }
    }
    return 0;
}
