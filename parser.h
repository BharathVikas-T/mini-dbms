#pragma once
#include <string>
#include <sstream>
#include "database.h"

class QueryParser {
public:
    Database& db;
    QueryParser(Database& database) : db(database) {}
    void execute(const string& query);

private:
    void handleCreate(stringstream& ss);
    void handleInsert(stringstream& ss);
    void handleSelect(stringstream& ss);
    void handleUpdate(stringstream& ss);
    void handleDelete(stringstream& ss);
    void handleJoin(stringstream& ss);
    void handleSave(stringstream& ss);
    void handleLoad(stringstream& ss);
};