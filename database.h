#pragma once
#include <map>
#include <string>
#include <vector>
#include <iostream>
#include "table.h"

class Database {
public:
    map<string, Table> tables;

    void createTable(const string& name, const vector<Column>& cols){
        if (tables.count(name)){
            cout << "Error: table " << name << " already exists." << endl;
            return;
        }
        Table t(name);
        for (const Column& col : cols) t.addColumn(col);
        tables[name] = t;
        cout << "Table " << name << " created." << endl;
    }

    Table* getTable(const string& name){
        if (tables.count(name)) return &tables[name];
        cout << "Error: table " << name << " not found." << endl;
        return nullptr;
    }
};