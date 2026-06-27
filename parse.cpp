#include "parser.h"
#include <iostream>

void QueryParser::execute(const string& query){
    stringstream ss(query);
    string command;
    ss >> command;
    if      (command == "CREATE") handleCreate(ss);
    else if (command == "INSERT") handleInsert(ss);
    else if (command == "SELECT") handleSelect(ss);
    else if (command == "UPDATE") handleUpdate(ss);
    else if (command == "DELETE") handleDelete(ss);
    else if (command == "JOIN")   handleJoin(ss);
    else if (command == "SAVE")   handleSave(ss);
    else if (command == "LOAD")   handleLoad(ss);
    else cout << "Unknown command: " << command << endl;
}

void QueryParser::handleCreate(stringstream& ss){
    string keyword, tableName;
    ss >> keyword >> tableName;
    vector<Column> cols;
    string token;
    while (ss >> token){
        int colon = token.find(':');
        string colName  = token.substr(0, colon);
        string typeName = token.substr(colon + 1);
        DataType type = (typeName == "INT") ? DataType::INT : DataType::VARCHAR;
        cols.push_back(Column(colName, type));
    }
    db.createTable(tableName, cols);
}

void QueryParser::handleInsert(stringstream& ss){
    string into, tableName, values;
    ss >> into >> tableName >> values;
    Table* t = db.getTable(tableName);
    if (!t) return;
    vector<string> vals;
    string val;
    while (ss >> val) vals.push_back(val);
    if (t->insertRow(Row(vals)))
        cout << "1 row inserted." << endl;
}

void QueryParser::handleSelect(stringstream& ss){
    string star, from, tableName;
    ss >> star >> from >> tableName;
    Table* t = db.getTable(tableName);
    if (!t) return;
    string maybeWhere;
    if (ss >> maybeWhere && maybeWhere == "WHERE"){
        Condition cond;
        ss >> cond.columnName >> cond.op >> cond.value;
        t->printRows(t->selectRows(true, cond));
    } else {
        t->printRows(t->selectRows());
    }
}

void QueryParser::handleUpdate(stringstream& ss){
    string tableName, set, colName, eq, newValue;
    ss >> tableName >> set >> colName >> eq >> newValue;
    Table* t = db.getTable(tableName);
    if (!t) return;
    string maybeWhere;
    if (ss >> maybeWhere && maybeWhere == "WHERE"){
        Condition cond;
        ss >> cond.columnName >> cond.op >> cond.value;
        t->updateRows(colName, newValue, true, cond);
    } else {
        t->updateRows(colName, newValue);
    }
}

void QueryParser::handleDelete(stringstream& ss){
    string from, tableName;
    ss >> from >> tableName;
    Table* t = db.getTable(tableName);
    if (!t) return;
    string maybeWhere;
    if (ss >> maybeWhere && maybeWhere == "WHERE"){
        Condition cond;
        ss >> cond.columnName >> cond.op >> cond.value;
        t->deleteRows(true, cond);
    } else {
        t->deleteRows();
    }
}

void QueryParser::handleJoin(stringstream& ss){
    string tableA, and_, tableB, on_, colA, eq_, colB;
    ss >> tableA >> and_ >> tableB >> on_ >> colA >> eq_ >> colB;
    Table* a = db.getTable(tableA);
    Table* b = db.getTable(tableB);
    if (!a || !b) return;
    a->joinWith(*b, colA, colB);
}

void QueryParser::handleSave(stringstream& ss){
    string tableName;
    ss >> tableName;
    Table* t = db.getTable(tableName);
    if (t) t->save();
}

void QueryParser::handleLoad(stringstream& ss){
    string tableName;
    ss >> tableName;
    Table* t = db.getTable(tableName);
    if (t) t->load();
}