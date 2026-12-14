#pragma once
// Value.h — number class with operator overloading (Phase 4: Variables and files).
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
using namespace std;

class Value {
    double v;

public:
    Value(double x = 0) : v(x) {}

    double get() const { return v; }

    Value operator+(const Value &o) const { return Value(v + o.v); }
    Value operator-(const Value &o) const { return Value(v - o.v); }
    Value operator*(const Value &o) const { return Value(v * o.v); }
    Value operator/(const Value &o) const {
        if (o.v == 0)
            throw runtime_error("Error: Division by zero.");
        return Value(v / o.v);
    }
    bool operator==(const Value &o) const { return v == o.v; }

    string toString() const {
        ostringstream out;
        out.precision(10);
        out << v;
        return out.str();
    }

    friend ostream &operator<<(ostream &os, const Value &x) { return os << x.toString(); }
};
