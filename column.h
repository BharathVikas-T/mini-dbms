#pragma once
#include <string>
#include "types.h"

using namespace std;

class Column {
public:
    string name;
    DataType type;

    Column(){}
    
    Column(string n, DataType t) : name(n), type(t){}
};