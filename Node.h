#pragma once
#include <string>
using namespace std;

class Node {
public:
    string value;
    Node *left;
    Node *right;

    Node(const string &v) : value(v), left(nullptr), right(nullptr) {}
};
