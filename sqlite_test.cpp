#include <sqlite3.h>
#include <iostream>

int main() {
    sqlite3* db;
    if (sqlite3_open("test.db", &db)) {
        std::cerr << "Failed to open DB\n";
    } else {
        std::cout << "SQLite working ✅\n";
    }
    sqlite3_close(db);
    return 0;
}
