#pragma once
// History.h — saves and loads calculation history and variables (Phase 4: Variables and files).
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "VariableTable.h"
using namespace std;

class History {
    string historyFile;
    string variableFile;
    vector<string> lines;

public:
    History(const string &h = "history.txt", const string &v = "variables.txt")
        : historyFile(h), variableFile(v) {}

    // Reads both files; missing files are fine (first run).
    void load(VariableTable &vars) {
        lines.clear();
        ifstream hin(historyFile);
        string line;
        while (getline(hin, line)) {
            if (!line.empty() && line.back() == '\r') line.pop_back();
            if (!line.empty()) lines.push_back(line);
        }
        ifstream vin(variableFile);
        string name;
        double val;
        while (vin >> name >> val) vars.insert(name, Value(val));
    }

    // Appends "expression = result" to memory and file immediately.
    void add(const string &expr, const Value &result) {
        string line = expr + " = " + result.toString();
        lines.push_back(line);
        ofstream out(historyFile, ios::app);
        out << line << "\n";
    }

    // Rewrites variables.txt from the whole table.
    void saveVariables(const VariableTable &vars) const {
        ofstream out(variableFile);
        out.precision(17);
        vars.forEach([&](const string &n, const Value &v) { out << n << " " << v.get() << "\n"; });
    }

    void print() const {
        if (lines.empty()) { cout << "History is empty.\n"; return; }
        for (size_t i = 0; i < lines.size(); ++i) cout << i + 1 << ". " << lines[i] << "\n";
    }
};
