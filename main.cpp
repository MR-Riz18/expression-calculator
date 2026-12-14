// Expression Calculator — Phases 1-5 (console, postfix, tree, variables, SFML 3 tree window).
#include <iostream>
#include <string>
#include <cstdlib>
#include <cmath>
#include "Input.h"
#include "Postfix.h"
#include "ExpressionTree.h"
#include "VariableTable.h"
#include "History.h"
#include "TreeDrawer.h"
using namespace std;

void showHelp() {
    cout << "\n--- Help ---\n"
         << "Type an expression using numbers, variables, + - * / and brackets ( ).\n"
         << "Example: (3 + 5) * 2\n"
         << "Rules: no empty input, no symbols other than + - * / ( ), brackets must match,\n"
         << "and operators need a number or variable on both sides.\n"
         << "Variables: choose option 4 and type e.g. x = 5, then use x in an expression.\n\n";
}

string trim(const string &s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

void enterExpression(VariableTable &vars, History &history, vector<string> &lastPostfix, string &lastExpr) {
    cout << "Expression: ";
    string expr;
    getline(cin, expr);
    string err = checkExpression(expr);
    if (!err.empty()) { cout << err << "\n\n"; return; }

    vector<string> postfix = infixToPostfix(expr);
    cout << "Valid expression.\nPostfix: ";
    for (const string &t : postfix) cout << t << ' ';
    cout << "\n";

    try {
        ExpressionTree tree;
        tree.buildTree(postfix);
        Value result = tree.evaluate(vars);
        cout << "Result: " << result << "\n";
        cout << "Inorder:   " << tree.inorder() << "\n";
        cout << "Preorder:  " << tree.preorder() << "\n";
        cout << "Postorder: " << tree.postorder() << "\n";
        history.add(trim(expr), result);
        lastPostfix = postfix;
        lastExpr = trim(expr);
    } catch (const exception &e) {
        cout << e.what() << "\n";
    }
    cout << "\n";
}

void setVariable(VariableTable &vars, History &history) {
    cout << "Set variable (e.g. x = 5): ";
    string line;
    getline(cin, line);
    size_t eq = line.find('=');
    if (eq == string::npos) { cout << "Error: Use the form name = number.\n\n"; return; }

    string name = trim(line.substr(0, eq));
    string num = trim(line.substr(eq + 1));
    bool nameOk = !name.empty() && isNameStart(name[0]);
    for (char c : name)
        if (!(isalnum(static_cast<unsigned char>(c)) || c == '_')) nameOk = false;
    if (!nameOk) { cout << "Error: Invalid variable name '" << name << "'.\n\n"; return; }

    char *end = nullptr;
    double v = strtod(num.c_str(), &end);
    if (num.empty() || *end != '\0' || !isfinite(v)) { cout << "Error: '" << num << "' is not a valid number.\n\n"; return; }

    vars.insert(name, Value(v));
    history.saveVariables(vars);
    cout << name << " = " << Value(v) << "\n\n";
}

void showLastTree(const vector<string> &lastPostfix, const string &lastExpr) {
    if (lastPostfix.empty()) { cout << "Error: No expression yet. Use option 1 first.\n\n"; return; }
    ExpressionTree tree;
    tree.buildTree(lastPostfix);
    cout << "Showing tree for: " << lastExpr << " (close the window or press Esc to continue)\n\n";
    showTree(tree, lastExpr);
}

int main() {
    VariableTable vars;
    vector<string> lastPostfix;
    string lastExpr;
    History history;
    history.load(vars);

    while (true) {
        cout << "=== Expression Calculator ===\n"
             << "1. Enter expression\n"
             << "2. Help\n"
             << "3. Exit\n"
             << "4. Set variable\n"
             << "5. Show history\n"
             << "6. Show variables\n"
             << "7. Show tree for last expression\n"
             << "Choice: ";
        string choice;
        if (!getline(cin, choice)) break;

        if (choice == "1") {
            enterExpression(vars, history, lastPostfix, lastExpr);
        } else if (choice == "2") {
            showHelp();
        } else if (choice == "3") {
            cout << "Goodbye.\n";
            break;
        } else if (choice == "4") {
            setVariable(vars, history);
        } else if (choice == "5") {
            history.print();
            cout << "\n";
        } else if (choice == "6") {
            vars.print();
            cout << "\n";
        } else if (choice == "7") {
            showLastTree(lastPostfix, lastExpr);
        } else {
            cout << "Error: Choose 1 to 7.\n\n";
        }
    }
    return 0;
}
