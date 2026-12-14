#include <iostream>
#include "Stack.h"
#include "Input.h"
#include "Postfix.h"
#include "ExpressionTree.h"
#include "History.h"
#include "TreeLayout.h"
using namespace std;

int fails = 0;
void expect(bool ok, const string &name)
{
    cout << (ok ? "PASS " : "FAIL ") << name << "\n";
    if (!ok)
        ++fails;
}
string pf(const string &e)
{
    string r;
    auto v = infixToPostfix(e);
    for (size_t i = 0; i < v.size(); ++i)
        r += (i ? " " : "") + v[i];
    return r;
}
int main()
{
    Stack<int> s;
    expect(s.isEmpty(), "new stack empty");
    s.push(1);
    s.push(2);
    expect(s.peek() == 2 && s.size() == 2, "push/peek");
    expect(s.pop() == 2 && s.pop() == 1 && s.isEmpty(), "pop order");
    bool threw = false;
    try
    {
        s.pop();
    }
    catch (...)
    {
        threw = true;
    }
    expect(threw, "pop on empty throws");

    expect(pf("(3+5)*2") == "3 5 + 2 *", "(3+5)*2");
    expect(pf("3+5*2") == "3 5 2 * +", "3+5*2");
    expect(pf("10-4-3") == "10 4 - 3 -", "left assoc");
    expect(pf("2*(3+4)/7") == "2 3 4 + * 7 /", "mixed");

    expect(checkExpression("(3 + 5) * 2").empty(), "valid");
    expect(checkExpression("   ").find("empty") != string::npos, "empty");
    expect(checkExpression("3 + @").find("Invalid character") != string::npos, "bad char");
    expect(checkExpression("(3+5").find("no matching ')'") != string::npos, "open bracket");
    expect(checkExpression("3+5)").find("no matching '('") != string::npos, "close bracket");
    expect(checkExpression("3++5").find("Two operators") != string::npos, "double op");
    expect(checkExpression("*3").find("start") != string::npos, "starts op");
    expect(checkExpression("3+").find("end") != string::npos, "ends op");

    // Phase 3
    auto ev = [&](const string &e, const VariableTable &v) {
        ExpressionTree t;
        t.buildTree(infixToPostfix(e));
        return t.evaluate(v).toString();
    };
    VariableTable none;
    expect(ev("(3+5)*2", none) == "16", "(3+5)*2 = 16");
    expect(ev("2+3*4", none) == "14", "2+3*4 = 14");
    expect(ev("7", none) == "7", "7 = 7");
    bool dz = false;
    try { ev("5/0", none); } catch (const runtime_error &) { dz = true; }
    expect(dz, "5/0 throws");
    {
        ExpressionTree t;
        t.buildTree(infixToPostfix("(3+5)*2"));
        expect(t.inorder() == "(3 + 5) * 2", "inorder prints expression back");
        expect(t.preorder() == "* + 3 5 2 ", "preorder");
        expect(t.postorder() == "3 5 + 2 * ", "postorder");
        ExpressionTree u;
        u.buildTree(infixToPostfix("10-(4-3)"));
        expect(u.inorder() == "10 - (4 - 3)", "inorder keeps needed brackets");
    }

    // Phase 4
    VariableTable vt;
    vt.insert("x", Value(5));
    vt.insert("y", Value(2));
    expect(ev("x+3", vt) == "8", "x=5, x+3 = 8");
    expect(ev("x*y", vt) == "10", "x*y = 10");
    vt.insert("x", Value(9));
    expect(ev("x", vt) == "9", "insert updates existing");
    vt.insert("ab", Value(1));
    vt.insert("ba", Value(2));   // same hash as "ab"
    expect(ev("ab+ba", vt) == "3", "hash collision handled");
    bool undef = false;
    try { ev("q+1", vt); } catch (const runtime_error &) { undef = true; }
    expect(undef, "undefined variable throws");
    expect(checkExpression("x + 3").empty(), "letters allowed");
    expect(checkExpression("2x").find("Missing operator") != string::npos, "2x rejected");
    expect(checkExpression("3 4").find("Missing operator") != string::npos, "3 4 rejected");
    expect(checkExpression("3 $ 4").find("Invalid character") != string::npos, "symbol rejected");
    {
        History h("/tmp/h_test.txt", "/tmp/v_test.txt");
        remove("/tmp/h_test.txt"); remove("/tmp/v_test.txt");
        h.saveVariables(vt);
        h.add("x+3", Value(12));
        VariableTable v2; History h2("/tmp/h_test.txt", "/tmp/v_test.txt");
        h2.load(v2);
        Value got;
        expect(v2.lookup("x", got) && got == Value(9), "variable survives reload");
        expect(v2.count() == vt.count(), "all variables reload");
    }

    // Phase 5 layout (no SFML needed)
    {
        ExpressionTree t;
        t.buildTree(infixToPostfix("(3+5)*2"));
        TreeLayout L = computeLayout(t.getRoot(), 1000.f, 700.f);
        auto find = [&](const string &s) { for (auto &p : L.nodes) if (p.text == s) return p; return L.nodes[0]; };
        PlacedNode mul = find("*"), plus = find("+"), two = find("2"), three = find("3"), five = find("5");
        expect(mul.y < plus.y && mul.y < two.y, "* is at the top");
        expect(plus.y == two.y && plus.y < three.y && three.y == five.y, "+ and 2 in the middle, 3 and 5 at the bottom");
        expect(three.x < plus.x && plus.x < five.x && five.x < mul.x && mul.x < two.x, "inorder left to right");
        bool overlap = false;
        for (size_t i = 0; i < L.nodes.size(); ++i)
            for (size_t j = i + 1; j < L.nodes.size(); ++j) {
                float dx = L.nodes[i].x - L.nodes[j].x, dy = L.nodes[i].y - L.nodes[j].y;
                if (dx * dx + dy * dy < 4 * L.radius * L.radius) overlap = true;
            }
        expect(!overlap, "no circles overlap");
        ExpressionTree big;
        big.buildTree(infixToPostfix("(1+2)*(3+4)*(5+6)*(7+8)*(9+10)*(11+12)"));
        TreeLayout B = computeLayout(big.getRoot(), 1000.f, 700.f);
        bool inside = true, ov2 = false;
        for (auto &p : B.nodes) if (p.x - B.radius < 0 || p.x + B.radius > 1000 || p.y + B.radius > 700) inside = false;
        for (size_t i = 0; i < B.nodes.size(); ++i)
            for (size_t j = i + 1; j < B.nodes.size(); ++j) {
                float dx = B.nodes[i].x - B.nodes[j].x, dy = B.nodes[i].y - B.nodes[j].y;
                if (dx * dx + dy * dy < 4 * B.radius * B.radius) ov2 = true;
            }
        expect(inside && !ov2, "big tree fits window, no overlap");
    }
    return fails;
}
