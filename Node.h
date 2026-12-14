#pragma once
// Node.h — expression tree node class (Phase 3: Tree and evaluation).
#include <string>
using namespace std;

class Node {
public:
    string value;
    Node *left;
    Node *right;

    Node(const string &v) : value(v), left(nullptr), right(nullptr) {}
};
