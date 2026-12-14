#pragma once
// ExpressionTree.h — builds and evaluates the expression tree (Phase 3: Tree and evaluation).
#include <vector>
#include <string>
#include <cstdlib>
#include "Node.h"
#include "Stack.h"
#include "Postfix.h"
#include "Value.h"
#include "VariableTable.h"
using namespace std;

class ExpressionTree {
    Node *root = nullptr;

    static void destroy(Node *n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    static Value eval(const Node *n, const VariableTable &vars) {
        if (!n->left && !n->right) {            // leaf: number or variable
            char c = n->value[0];
            if (isNameStart(c)) {
                Value found;
                if (!vars.lookup(n->value, found))
                    throw runtime_error("Error: Variable '" + n->value + "' is not defined.");
                return found;
            }
            return Value(atof(n->value.c_str()));
        }
        Value l = eval(n->left, vars);
        Value r = eval(n->right, vars);
        switch (n->value[0]) {
            case '+': return l + r;
            case '-': return l - r;
            case '*': return l * r;
            default:  return l / r;             // '/' (throws on zero)
        }
    }

    // Brackets only where precedence needs them, so inorder prints the expression back.
    static string inorderText(const Node *n) {
        if (!n->left && !n->right) return n->value;
        char op = n->value[0];
        string l = inorderText(n->left);
        string r = inorderText(n->right);
        if (n->left->left && precedence(n->left->value[0]) < precedence(op))
            l = "(" + l + ")";
        if (n->right->left && (precedence(n->right->value[0]) < precedence(op) ||
                               (precedence(n->right->value[0]) == precedence(op) && (op == '-' || op == '/'))))
            r = "(" + r + ")";
        return l + " " + op + " " + r;
    }

    static void preorderText(const Node *n, string &out) {
        if (!n) return;
        out += n->value + " ";
        preorderText(n->left, out);
        preorderText(n->right, out);
    }

    static void postorderText(const Node *n, string &out) {
        if (!n) return;
        postorderText(n->left, out);
        postorderText(n->right, out);
        out += n->value + " ";
    }

public:
    ExpressionTree() = default;
    ExpressionTree(const ExpressionTree &) = delete;
    ExpressionTree &operator=(const ExpressionTree &) = delete;
    ~ExpressionTree() { destroy(root); }

    void buildTree(const vector<string> &postfix) {
        destroy(root);
        root = nullptr;
        Stack<Node *> st;
        try {
            for (const string &t : postfix) {
                Node *n = new Node(t);
                if (!isOperandToken(t)) {
                    if (st.size() < 2) { delete n; throw runtime_error("Error: Operator '" + t + "' is missing a number."); }
                    n->right = st.pop();
                    n->left = st.pop();
                }
                st.push(n);
            }
            if (st.size() != 1) throw runtime_error("Error: Expression could not be built.");
        } catch (...) {
            while (!st.isEmpty()) destroy(st.pop());
            throw;
        }
        root = st.pop();
    }

    Value evaluate(const VariableTable &vars) const {
        if (!root) throw runtime_error("Error: No expression.");
        return eval(root, vars);
    }

    const Node *getRoot() const { return root; }

    string inorder() const    { return root ? inorderText(root) : ""; }
    string preorder() const   { string s; preorderText(root, s); return s; }
    string postorder() const  { string s; postorderText(root, s); return s; }
};
