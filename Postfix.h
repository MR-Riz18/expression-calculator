#pragma once
#include <string>
#include <vector>
#include <cctype>
#include "Stack.h"
using namespace std;

inline bool isOperator(char c) { 
    return c == '+' || c == '-' || c == '*' || c == '/'; 
}

inline bool isNumberStart(char c) { return isdigit(static_cast<unsigned char>(c)) || c == '.'; }
inline bool isNameStart(char c) { return isalpha(static_cast<unsigned char>(c)) || c == '_'; }
inline bool isOperandToken(const string &t) { return isNumberStart(t[0]) || isNameStart(t[0]); }

inline int precedence(char c){
    if (c == '*' || c == '/')
        return 2;
    if (c == '+' || c == '-')
        return 1;
    return 0; 
}

inline vector<string> tokenize(const string &expr){
    vector<string> tokens;
    for (size_t i = 0; i < expr.size();){
        char c = expr[i];
        if (isspace(static_cast<unsigned char>(c))){
            ++i;
            continue;
        }
        if (isdigit(static_cast<unsigned char>(c)) || c == '.'){
            size_t j = i;
            while (j < expr.size() && (isdigit(static_cast<unsigned char>(expr[j])) || expr[j] == '.'))
                ++j;
            tokens.push_back(expr.substr(i, j - i));
            i = j;
        }
        else if (isNameStart(c)){
            size_t j = i;
            while (j < expr.size() && (isalnum(static_cast<unsigned char>(expr[j])) || expr[j] == '_'))
                ++j;
            tokens.push_back(expr.substr(i, j - i));
            i = j;
        }
        else{
            tokens.push_back(string(1, c));
            ++i;
        }
    }
    return tokens;
}

inline vector<string> infixToPostfix(const string &expr){
    vector<string> output;
    Stack<char> ops;
    for (const string &t : tokenize(expr)){
        char c = t[0];
        if (isOperandToken(t)){
            output.push_back(t);
        }
        else if (c == '('){
            ops.push(c);
        }
        else if (c == ')'){
            while (!ops.isEmpty() && ops.peek() != '(')
                output.push_back(string(1, ops.pop()));
            if (!ops.isEmpty())
                ops.pop(); // discard '('
        }
        else{
            while (!ops.isEmpty() && precedence(ops.peek()) >= precedence(c))
                output.push_back(string(1, ops.pop()));
            ops.push(c);
        }
    }
    while (!ops.isEmpty())
        output.push_back(string(1, ops.pop()));
    return output;
}
