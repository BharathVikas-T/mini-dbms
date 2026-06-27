#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include <algorithm>
#include "column.h"
#include "row.h"

using namespace std;

struct Condition {
    string columnName;
    string op;
    string value;
};

class Table {
public:
    string name;
    vector<Column> columns;
    vector<Row> rows;

    Table();
    Table(string n);

    void addColumn(Column col);
    bool insertRow(Row row);
    vector<Row> selectRows(bool useCondition = false, Condition cond = {});
    int updateRows(const string& targetColumn, const string& newValue,
                   bool useCondition = false, Condition cond = {});
    int deleteRows(bool useCondition = false, Condition cond = {});
    void joinWith(Table& other, const string& thisCol, const string& otherCol);
    void print();
    void printRows(const vector<Row>& result);
    void save();
    void load();
    int getColumnIndex(const string& colName);

private:
    bool matchesCondition(const Row& row, const Condition& cond);
};