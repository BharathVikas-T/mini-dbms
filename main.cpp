#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>

using namespace std;

enum class DataType { INT, VARCHAR };

class Column {
public:
    string name;
    DataType type;
    Column(string n, DataType t) : name(n), type(t){}
};

class Row {
public:
    vector<string> values;
    Row(vector<string> v) : values(v){}
};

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

    Table(string n) : name(n){}

    void addColumn(Column col){
        columns.push_back(col);
    }

    bool insertRow(Row row){
        if (row.values.size() != columns.size()){
            cout << "Error: expected " << columns.size()
                    << " values, got " << row.values.size() << endl;
            return false;
        }
        rows.push_back(row);
        return true;
    }

    vector<Row> selectRows(bool useCondition = false,
                                Condition cond = {}){
        vector<Row> result;
        for (Row& row : rows){
            if (!useCondition || matchesCondition(row, cond)){
                result.push_back(row);
            }
        }
        return result;
    }

    void printRows(const vector<Row>& result){
        for (const Column& col : columns){
            cout << col.name << "\t";
        }
        cout << endl;
        for (const Row& row : result){
            for (const string& val : row.values){
                cout << val << "\t";
            }
            cout << endl;
        }
    }

    int updateRows(const string& targetColumn,
                const string& newValue,
                bool useCondition = false,
                Condition cond = {}){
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

    int deleteRows(bool useCondition = false, Condition cond = {}){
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

    void save(){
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
        for (Row& row : rows){
            for (string& val : row.values){
                writeString(f, val);
            }
        }

        cout << "Saved to " << filename << endl;
    }

    void load(){
        string filename = name + ".bin";
        ifstream f(filename, ios::binary);

        if (!f){
            cout << "No saved file found for table: " << name << endl;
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
            for (int j = 0; j < numCols; j++){
                values.push_back(readString(f));
            }
            rows.push_back(Row(values));
        }

        cout << "Loaded from " << filename << endl;
    }

private:
    int getColumnIndex(const string& colName){
        for (int i = 0; i < columns.size(); i++){
            if (columns[i].name == colName) return i;
        }
        return -1;
    }

    bool matchesCondition(const Row& row, const Condition& cond){
        int idx = getColumnIndex(cond.columnName);
        if (idx == -1) return false;

        string cellValue = row.values[idx];

        try {
            int cellInt  = stoi(cellValue);
            int condInt  = stoi(cond.value);
            if (cond.op == "=")  return cellInt == condInt;
            if (cond.op == ">")  return cellInt >  condInt;
            if (cond.op == "<")  return cellInt <  condInt;
            if (cond.op == ">=") return cellInt >= condInt;
            if (cond.op == "<=") return cellInt <= condInt;
        } catch (...){
        }

        if (cond.op == "=") return cellValue == cond.value;
        return false;
    }
};

int main(){
    Table users("users");
    users.addColumn(Column("name", DataType::VARCHAR));
    users.addColumn(Column("age",  DataType::INT));

    users.insertRow(Row({"Alice", "30"}));
    users.insertRow(Row({"Bob",   "25"}));
    users.insertRow(Row({"Carol", "35"}));
    users.insertRow(Row({"Dave",  "20"}));

    users.insertRow(Row({"TooMany", "99", "extra"}));

    cout << "\n-- SELECT * --" << endl;
    users.printRows(users.selectRows());

    cout << "\n-- SELECT WHERE age > 25 --" << endl;
    users.printRows(users.selectRows(true, {"age", ">", "25"}));

    cout << "\n-- UPDATE age WHERE name = Bob --" << endl;
    users.updateRows("age", "28", true, {"name", "=", "Bob"});
    users.printRows(users.selectRows());

    cout << "\n-- DELETE WHERE age < 25 --" << endl;
    users.deleteRows(true, {"age", "<", "25"});
    users.printRows(users.selectRows());

    return 0;
}