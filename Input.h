#pragma once
// Input.h — expression checking (Phase 1). Returns "" if valid, else the exact error message.
#include <string>
#include <cctype>
#include "Postfix.h"

inline std::string checkExpression(const std::string& expr) {
    // 1. Empty
    bool blank = true;
    for (char c : expr) if (!std::isspace(static_cast<unsigned char>(c))) { blank = false; break; }
    if (blank) return "Error: Expression is empty.";

    // 2. Bad characters
    for (char c : expr) {
        if (!(std::isdigit(static_cast<unsigned char>(c)) || c == '.' || isOperator(c) ||
              c == '(' || c == ')' || std::isspace(static_cast<unsigned char>(c))))
            return std::string("Error: Invalid character '") + c + "'.";
    }

    // 3. Brackets
    int depth = 0;
    for (char c : expr) {
        if (c == '(') ++depth;
        else if (c == ')') {
            if (--depth < 0) return "Error: Closing bracket ')' has no matching '('.";
        }
    }
    if (depth > 0) return "Error: Opening bracket '(' has no matching ')'.";

    // 4. Operators (and number/bracket placement)
    std::string s;
    for (char c : expr) if (!std::isspace(static_cast<unsigned char>(c))) s += c;

    if (isOperator(s.front())) return std::string("Error: Expression cannot start with operator '") + s.front() + "'.";
    if (isOperator(s.back()))  return std::string("Error: Expression cannot end with operator '") + s.back() + "'.";
    for (size_t i = 0; i + 1 < s.size(); ++i) {
        char a = s[i], b = s[i + 1];
        if (isOperator(a) && isOperator(b)) return std::string("Error: Two operators in a row: '") + a + b + "'.";
        if (a == '(' && b == ')') return "Error: Empty brackets '()'.";
        if (a == '(' && isOperator(b)) return std::string("Error: Operator '") + b + "' right after '('.";
        if (isOperator(a) && b == ')') return std::string("Error: Operator '") + a + "' right before ')'.";
        if ((std::isdigit(static_cast<unsigned char>(a)) || a == '.' || a == ')') && b == '(')
            return "Error: Missing operator before '('.";
        if (a == ')' && (std::isdigit(static_cast<unsigned char>(b)) || b == '.'))
            return "Error: Missing operator after ')'.";
    }
    return "";
}
