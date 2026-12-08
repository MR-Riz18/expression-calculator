#pragma once
// Postfix.h — precedence and infix to postfix (Phase 2). Assumes input already passed Phase 1 checks.
#include <string>
#include <vector>
#include <cctype>
#include "Stack.h"

inline bool isOperator(char c) { return c == '+' || c == '-' || c == '*' || c == '/'; }

inline int precedence(char c) {
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0; // '('
}

// Splits "(3+5)*2" into "(", "3", "+", "5", ")", "*", "2"
inline std::vector<std::string> tokenize(const std::string& expr) {
    std::vector<std::string> tokens;
    for (size_t i = 0; i < expr.size();) {
        char c = expr[i];
        if (std::isspace(static_cast<unsigned char>(c))) { ++i; continue; }
        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
            size_t j = i;
            while (j < expr.size() && (std::isdigit(static_cast<unsigned char>(expr[j])) || expr[j] == '.')) ++j;
            tokens.push_back(expr.substr(i, j - i));
            i = j;
        } else {
            tokens.push_back(std::string(1, c));
            ++i;
        }
    }
    return tokens;
}

inline std::vector<std::string> infixToPostfix(const std::string& expr) {
    std::vector<std::string> output;
    Stack<char> ops;
    for (const std::string& t : tokenize(expr)) {
        char c = t[0];
        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
            output.push_back(t);
        } else if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            while (!ops.isEmpty() && ops.peek() != '(') output.push_back(std::string(1, ops.pop()));
            if (!ops.isEmpty()) ops.pop(); // discard '('
        } else {
            while (!ops.isEmpty() && precedence(ops.peek()) >= precedence(c))
                output.push_back(std::string(1, ops.pop()));
            ops.push(c);
        }
    }
    while (!ops.isEmpty()) output.push_back(std::string(1, ops.pop()));
    return output;
}
