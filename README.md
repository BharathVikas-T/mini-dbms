# Mini DBMS

A mini database management system built from scratch in C++.

## Features
- CREATE, INSERT, SELECT, UPDATE, DELETE, JOIN via SQL-like queries
- Persistent binary storage (save/load tables to disk)
- WHERE clause filtering with numeric and string comparisons
- INT / VARCHAR type validation
- Interactive REPL shell

## Build & Run
```bash
g++ -std=c++17 main.cpp table.cpp parser.cpp -o dbms
./dbms
```

## Example
```
db> CREATE TABLE users name:VARCHAR age:INT
db> INSERT INTO users VALUES Alice 30
db> SELECT * FROM users WHERE age > 20
db> SAVE users
db> EXIT
```
