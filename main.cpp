#include <iostream>
#include <string>
#include <vector>

enum class DataType { INT, VARCHAR };

class Column {
public:
    std::string name;
    DataType type;
    Column(std::string n, DataType t) : name(n), type(t) {}
};

class Row {
public:
    std::vector<std::string> values;
    Row(std::vector<std::string> v) : values(v) {}
};

class Table {
public:
    std::string name;
    std::vector<Column> columns;
    std::vector<Row> rows;

    Table(std::string n) : name(n) {}

    void addColumn(Column col) {
        columns.push_back(col);
    }

    void insertRow(Row row) {
        rows.push_back(row);
    }
    
    void print() {
        std::cout << "Table: " << name << std::endl;
        for (Column& col : columns) {
            std::cout << col.name << "\t";
        }
        std::cout << std::endl;
        for (Row& row : rows) {
            for (std::string& val : row.values) {
                std::cout << val << "\t";
            }
            std::cout << std::endl;
        }
    }
};

int main() {
    // Create a table
    Table users("users");

    // Define the schema
    users.addColumn(Column("name", DataType::VARCHAR));
    users.addColumn(Column("age",  DataType::INT));

    // Insert some rows
    users.insertRow(Row({"Alice", "30", "1"}));
    users.insertRow(Row({"Bob",   "25"}));
    users.insertRow(Row({"Carol", "35"}));

    // Print it
    users.print();

    return 0;
}