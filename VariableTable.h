#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Value.h"
using namespace std;

class VariableTable {
    static const int SIZE = 17;

    struct Entry {
        string name;
        Value value;
    };
    vector<Entry> buckets[SIZE];

    static int hashOf(const string &name) {
        int sum = 0;
        for (char c : name) sum += static_cast<unsigned char>(c);
        return sum % SIZE;
    }

public:
    void insert(const string &name, const Value &value) {
        vector<Entry> &b = buckets[hashOf(name)];
        for (Entry &e : b)
            if (e.name == name) { e.value = value; return; }   // update existing
        b.push_back({name, value});
    }

    bool lookup(const string &name, Value &out) const {
        for (const Entry &e : buckets[hashOf(name)])
            if (e.name == name) { out = e.value; return true; }
        return false;
    }

    int count() const {
        int n = 0;
        for (int i = 0; i < SIZE; ++i) n += static_cast<int>(buckets[i].size());
        return n;
    }

    void print() const {
        for (int i = 0; i < SIZE; ++i) {
            cout << "[" << i << "]";
            for (const Entry &e : buckets[i]) cout << " " << e.name << "=" << e.value;
            cout << "\n";
        }
    }

    template <typename F>
    void forEach(F f) const {
        for (int i = 0; i < SIZE; ++i)
            for (const Entry &e : buckets[i]) f(e.name, e.value);
    }
};
