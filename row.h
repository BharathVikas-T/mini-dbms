#pragma once
#include <string>
#include <vector>

using namespace std;

class Row {
public:
    vector<string> values;

    Row(){}
    
    Row(vector<string> v){
        this->values = v;
    }
};