#include <iostream>
#include <string>
#include <vector>
#include <fstream>

using namespace std;

enum class DataType { INT, VARCHAR };

class Column {
public:
    string name;
    DataType type;
    Column(string n, DataType t) : name(n), type(t) {}
};

class Row {
public:
    vector<string> values;
    Row(vector<string> v) : values(v) {}
};

void writeString(ofstream& f, const string& s) {
    int len = s.size();
    f.write((char*)&len, sizeof(int));
    f.write(s.c_str(), len);
}
string readString(ifstream& f) {
    int len;
    f.read((char*)&len, sizeof(int));
    string s(len, ' ');
    f.read(&s[0], len);
    return s;
}

class Table {
public:
    string name;
    vector<Column> columns;
    vector<Row> rows;

    Table(string n) : name(n) {}

    void addColumn(Column col) {
        columns.push_back(col);
    }

    void insertRow(Row row) {
        rows.push_back(row);
    }

    void print() {
        cout << "Table: " << name << endl;
        for (Column& col : columns) {
            cout << col.name << "\t";
        }
        cout << endl;
        for (Row& row : rows) {
            for (string& val : row.values) {
                cout << val << "\t";
            }
            cout << endl;
        }
    }
    void save() {
        string filename = name + ".bin";
        ofstream f(filename, ios::binary);

        writeString(f, name);

        int numCols = columns.size();
        f.write((char*)&numCols, sizeof(int));
        for (Column& col : columns) {
            writeString(f, col.name);
            f.write((char*)&col.type, sizeof(DataType));
        }

        int numRows = rows.size();
        f.write((char*)&numRows, sizeof(int));
        for (Row& row : rows) {
            for (string& val : row.values) {
                writeString(f, val);
            }
        }

        cout << "Saved to " << filename << endl;
    }

    void load() {
        string filename = name + ".bin";
        ifstream f(filename, ios::binary);

        if (!f) {
            cout << "No saved file found for table: " << name << endl;
            return;
        }

        columns.clear();
        rows.clear();

        name = readString(f);

        int numCols;
        f.read((char*)&numCols, sizeof(int));
        for (int i = 0; i < numCols; i++) {
            string colName = readString(f);
            DataType type;
            f.read((char*)&type, sizeof(DataType));
            columns.push_back(Column(colName, type));
        }

        int numRows;
        f.read((char*)&numRows, sizeof(int));
        for (int i = 0; i < numRows; i++) {
            vector<string> values;
            for (int j = 0; j < numCols; j++) {
                values.push_back(readString(f));
            }
            rows.push_back(Row(values));
        }

        cout << "Loaded from " << filename << endl;
    }
};

int main() {
    Table users("users");
    users.addColumn(Column("name", DataType::VARCHAR));
    users.addColumn(Column("age",  DataType::INT));
    users.insertRow(Row({"Alice", "30"}));
    users.insertRow(Row({"Bob",   "25"}));
    users.insertRow(Row({"Carol", "35"}));
    users.save();

    Table loaded("users");
    loaded.load();
    loaded.print();

    return 0;
}