#include "table.h"
#include <sstream>

using namespace std;

void writeString(ofstream& f, const string& s){
    int len = s.size();
    f.write((char*)&len, sizeof(int));
    f.write(s.c_str(), len);
}

string readString(ifstream& f){
    int len;
    f.read((char*)&len, sizeof(int));
    string s(len, ' ');
    f.read(&s[0], len);
    return s;
}

Table::Table(){}
Table::Table(string n) : name(n){}

void Table::addColumn(Column col){ columns.push_back(col); }

int Table::getColumnIndex(const string& colName){
    for (int i = 0; i < columns.size(); i++)
        if (columns[i].name == colName) return i;
    return -1;
}

bool Table::matchesCondition(const Row& row, const Condition& cond){
    int idx = getColumnIndex(cond.columnName);
    if (idx == -1) return false;
    string cellValue = row.values[idx];
    try {
        int cellInt = stoi(cellValue);
        int condInt = stoi(cond.value);
        if (cond.op == "=")  return cellInt == condInt;
        if (cond.op == ">")  return cellInt >  condInt;
        if (cond.op == "<")  return cellInt <  condInt;
        if (cond.op == ">=") return cellInt >= condInt;
        if (cond.op == "<=") return cellInt <= condInt;
    } catch (...){}
    if (cond.op == "=") return cellValue == cond.value;
    return false;
}

bool Table::insertRow(Row row){
    if (row.values.size() != columns.size()){
        cout << "Error: expected " << columns.size()
                  << " values, got " << row.values.size() << endl;
        return false;
    }
    for (int i = 0; i < columns.size(); i++){
        if (columns[i].type == DataType::INT){
            try { stoi(row.values[i]); }
            catch (...){
                cout << "Error: column '" << columns[i].name
                          << "' expects INT, got '" << row.values[i] << "'" << endl;
                return false;
            }
        }
    }
    rows.push_back(row);
    return true;
}

vector<Row> Table::selectRows(bool useCondition, Condition cond){
    vector<Row> result;
    for (Row& row : rows)
        if (!useCondition || matchesCondition(row, cond))
            result.push_back(row);
    return result;
}

int Table::updateRows(const string& targetColumn, const string& newValue,
                      bool useCondition, Condition cond){
    int targetIdx = getColumnIndex(targetColumn);
    if (targetIdx == -1){
        cout << "Error: column not found: " << targetColumn << endl;
        return 0;
    }
    int count = 0;
    for (Row& row : rows){
        if (!useCondition || matchesCondition(row, cond)){
            row.values[targetIdx] = newValue;
            count++;
        }
    }
    cout << count << " row(s) updated." << endl;
    return count;
}

int Table::deleteRows(bool useCondition, Condition cond){
    int before = rows.size();
    rows.erase(
        remove_if(rows.begin(), rows.end(),
            [&](const Row& row){
                return !useCondition || matchesCondition(row, cond);
            }),
        rows.end()
    );
    int deleted = before - rows.size();
    cout << deleted << " row(s) deleted." << endl;
    return deleted;
}

void Table::joinWith(Table& other, const string& thisCol,
                     const string& otherCol){
    int thisIdx  = getColumnIndex(thisCol);
    int otherIdx = other.getColumnIndex(otherCol);
    if (thisIdx == -1 || otherIdx == -1){
        cout << "Error: join column not found." << endl;
        return;
    }
    for (Column& col : columns)       cout << col.name << "\t";
    for (Column& col : other.columns) cout << col.name << "\t";
    cout << endl;
    for (Row& rowA : rows)
        for (Row& rowB : other.rows)
            if (rowA.values[thisIdx] == rowB.values[otherIdx]){
                for (string& val : rowA.values) cout << val << "\t";
                for (string& val : rowB.values) cout << val << "\t";
                cout << endl;
            }
}

void Table::print(){
    cout << "Table: " << name << endl;
    printRows(rows);
}

void Table::printRows(const vector<Row>& result){
    for (const Column& col : columns) cout << col.name << "\t";
    cout << endl;
    for (const Row& row : result){
        for (const string& val : row.values) cout << val << "\t";
        cout << endl;
    }
}

void Table::save(){
    string filename = name + ".bin";
    ofstream f(filename, ios::binary);
    writeString(f, name);
    int numCols = columns.size();
    f.write((char*)&numCols, sizeof(int));
    for (Column& col : columns){
        writeString(f, col.name);
        f.write((char*)&col.type, sizeof(DataType));
    }
    int numRows = rows.size();
    f.write((char*)&numRows, sizeof(int));
    for (Row& row : rows)
        for (string& val : row.values)
            writeString(f, val);
    cout << "Saved to " << filename << endl;
}

void Table::load(){
    string filename = name + ".bin";
    ifstream f(filename, ios::binary);
    if (!f){
        cout << "No saved file found for: " << name << endl;
        return;
    }
    columns.clear();
    rows.clear();
    name = readString(f);
    int numCols;
    f.read((char*)&numCols, sizeof(int));
    for (int i = 0; i < numCols; i++){
        string colName = readString(f);
        DataType type;
        f.read((char*)&type, sizeof(DataType));
        columns.push_back(Column(colName, type));
    }
    int numRows;
    f.read((char*)&numRows, sizeof(int));
    for (int i = 0; i < numRows; i++){
        vector<string> values;
        for (int j = 0; j < numCols; j++)
            values.push_back(readString(f));
        rows.push_back(Row(values));
    }
    cout << "Loaded from " << filename << endl;
}