// testsheet.cpp — Phase 6 test sheet. Runs each case through the whole pipeline and prints a table.
#include <iostream>
#include "Input.h"
#include "Postfix.h"
#include "ExpressionTree.h"
#include "VariableTable.h"
using namespace std;

struct Case { const char *kind; const char *input; const char *expected; };

string run(const string &expr, const VariableTable &vars) {
    string err = checkExpression(expr);
    if (!err.empty()) return err;
    try {
        ExpressionTree t;
        t.buildTree(infixToPostfix(expr));
        return t.evaluate(vars).toString();
    } catch (const exception &e) {
        return e.what();
    }
}

int main() {
    VariableTable vars;
    vars.insert("x", Value(5));
    vars.insert("y", Value(2));

    const Case cases[] = {
        {"Normal",       "3 + 5",                         "8"},
        {"Normal",       "10 - 4",                        "6"},
        {"Normal",       "6 / 3",                         "2"},
        {"Normal",       "2.5 * 4",                       "10"},
        {"Normal",       "7",                             "7"},
        {"Precedence",   "2 + 3 * 4",                     "14"},
        {"Precedence",   "10 - 4 - 3",                    "3"},
        {"Precedence",   "100 / 10 / 5",                  "2"},
        {"Brackets",     "(3 + 5) * 2",                   "16"},
        {"Brackets",     "((2 + 3) * (4 - 1))",           "15"},
        {"Divide by 0",  "5 / 0",                         "Error: Division by zero."},
        {"Divide by 0",  "(2 + 3) / (4 - 4)",             "Error: Division by zero."},
        {"Wrong input",  "",                              "Error: Expression is empty."},
        {"Wrong input",  "3 $ 4",                         "Error: Invalid character '$'."},
        {"Wrong input",  "(3 + 5",                        "Error: Opening bracket '(' has no matching ')'."},
        {"Wrong input",  "3 ++ 5",                        "Error: Two operators in a row: '++'."},
        {"Wrong input",  "2 3",                           "Error: Missing operator between '2' and '3'."},
        {"Variable",     "x + 3",                         "8"},
        {"Variable",     "x * y - 1",                     "9"},
        {"Variable",     "z + 1",                         "Error: Variable 'z' is not defined."},
        {"Big",          "(1 + 2) * (3 + 4) - (5 + 6) * (7 - 8) / (9 + 10) + 11 * 12", "153.5789474"},
    };

    int pass = 0, total = 0;
    cout << "| # | Type | Input | Expected | Actual | Result |\n|---|---|---|---|---|---|\n";
    for (const Case &c : cases) {
        string actual = run(c.input, vars);
        bool ok = actual == c.expected;
        ++total;
        if (ok) ++pass;
        string in = c.input[0] ? c.input : "(empty)";
        cout << "| " << total << " | " << c.kind << " | `" << in << "` | " << c.expected << " | " << actual
             << " | " << (ok ? "PASS" : "FAIL") << " |\n";
    }
    cout << "\n" << pass << " of " << total << " passed.\n";
    return pass == total ? 0 : 1;
}
