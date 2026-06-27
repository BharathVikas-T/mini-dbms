#include <iostream>
#include <string>
#include "parser.h"

using namespace std;

int main(){
    Database db;
    QueryParser parser(db);

    cout << "Mini DBMS. Type EXIT to quit." << endl;

    string line;
    while (true){
        cout << "db> ";
        getline(cin, line);
        if (line == "EXIT") break;
        if (line.empty()) continue;
        parser.execute(line);
    }
    return 0;
}