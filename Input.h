#pragma once
#include <string>
#include <cctype>
#include <vector>
#include "Postfix.h"
using namespace std;

inline string checkExpression(const string &expr){
    bool blank = true;
    for (char c : expr)
        if (!isspace(static_cast<unsigned char>(c))){
            blank = false;
            break;
        }
    if (blank)
        return "Error: Expression is empty.";

    for (char c : expr){
        if (!(isdigit(static_cast<unsigned char>(c)) || isalpha(static_cast<unsigned char>(c)) || c == '_' || c == '.' || isOperator(c) ||
              c == '(' || c == ')' || isspace(static_cast<unsigned char>(c))))
            return string("Error: Invalid character '") + c + "'.";
    }

    int depth = 0;
    for (char c : expr){
        if (c == '(')
            ++depth;
        else if (c == ')')
        {
            if (--depth < 0)
                return "Error: Closing bracket ')' has no matching '('.";
        }
    }
    if (depth > 0)
        return "Error: Opening bracket '(' has no matching ')'.";

    vector<string> t = tokenize(expr);

    for (const string &tok : t){
        if (isNumberStart(tok[0])){
            int dots = 0;
            for (char c : tok)
                if (c == '.')
                    ++dots;
            if (dots > 1 || tok == ".")
                return "Error: Invalid number '" + tok + "'.";
        }
    }

    const string &first = t.front();
    const string &last = t.back();
    if (first.size() == 1 && isOperator(first[0]))
        return "Error: Expression cannot start with operator '" + first + "'.";
    if (last.size() == 1 && isOperator(last[0]))
        return "Error: Expression cannot end with operator '" + last + "'.";

    for (size_t i = 0; i + 1 < t.size(); ++i){
        const string &a = t[i];
        const string &b = t[i + 1];
        bool aOp = isOperator(a[0]), bOp = isOperator(b[0]);
        bool aOperand = isOperandToken(a), bOperand = isOperandToken(b);
        if (aOp && bOp)
            return "Error: Two operators in a row: '" + a + b + "'.";
        if (a == "(" && b == ")")
            return "Error: Empty brackets '()'.";
        if (a == "(" && bOp)
            return "Error: Operator '" + b + "' right after '('.";
        if (aOp && b == ")")
            return "Error: Operator '" + a + "' right before ')'.";
        if ((aOperand || a == ")") && b == "(")
            return "Error: Missing operator before '('.";
        if (a == ")" && bOperand)
            return "Error: Missing operator after ')'.";
        if (aOperand && bOperand)
            return "Error: Missing operator between '" + a + "' and '" + b + "'.";
    }
    return "";
}
