#include "db_manager.hpp"
#include <sqlite3.h>
#include <iostream>

void storeFlightsToDB(const std::vector<FlightData>& flights) {
    sqlite3* db;
    sqlite3_open("flights.db", &db);

    const char* createTableQuery = 
        "CREATE TABLE IF NOT EXISTS Flights ("
        "Airline TEXT, Source TEXT, Destination TEXT, Type TEXT, "
        "Layover TEXT, Duration INT, Price INT);";
    sqlite3_exec(db, createTableQuery, 0, 0, 0);

    sqlite3_exec(db, "DELETE FROM Flights;", 0, 0, 0);

    sqlite3_stmt* stmt;
    std::string insertQuery = 
        "INSERT INTO Flights (Airline, Source, Destination, Type, Layover, Duration, Price) "
        "VALUES (?, ?, ?, ?, ?, ?, ?);";

    sqlite3_prepare_v2(db, insertQuery.c_str(), -1, &stmt, 0);

    for (const auto& f : flights) {
        sqlite3_bind_text(stmt, 1, f.airline.c_str(), -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 2, f.source.c_str(), -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 3, f.destination.c_str(), -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 4, f.type.c_str(), -1, SQLITE_STATIC);
        sqlite3_bind_text(stmt, 5, f.layover.c_str(), -1, SQLITE_STATIC);
        sqlite3_bind_int(stmt, 6, f.duration);
        sqlite3_bind_int(stmt, 7, f.price);
        sqlite3_step(stmt);
        sqlite3_reset(stmt);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
}

void displayFlightsFromDB(const std::string& src, const std::string& dst) {
    sqlite3* db;
    sqlite3_open("flights.db", &db);

    std::string query = "SELECT * FROM Flights WHERE Source = '" + src + "' AND Destination = '" + dst + "';";
    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, 0);

    std::cout << "\n===== Direct Flights =====\n";
    bool hasDirect = false;
    bool hasIndirect = false;

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        std::string airline = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        std::string source = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        std::string dest = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        std::string type = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        std::string layover = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        int duration = sqlite3_column_int(stmt, 5);
        int price = sqlite3_column_int(stmt, 6);

        if (type == "Direct") {
            hasDirect = true;
            std::cout << "  Airline: " << airline
                      << " | " << source << " -> " << dest
                      << " | Duration: " << duration << " min"
                      << " | Price: INR Rs. " << price << "\n";
        } else {
            hasIndirect = true;
        }
    }

    if (!hasDirect) std::cout << "  No direct flights found.\n";

    sqlite3_reset(stmt);

    std::cout << "\n===== Indirect Flights =====\n";
    while (sqlite3_step(stmt) == SQLITE_ROW) {
        std::string airline = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        std::string source = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        std::string dest = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2));
        std::string type = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3));
        std::string layover = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4));
        int duration = sqlite3_column_int(stmt, 5);
        int price = sqlite3_column_int(stmt, 6);

        if (type == "Indirect") {
            std::cout << "  Airline: " << airline
                      << " | " << source << " -> " << layover << " -> " << dest
                      << " | Duration: " << duration << " min"
                      << " | Price: INR Rs. " << price << "\n";
        }
    }

    if (!hasIndirect) std::cout << "  No indirect flights found.\n";

    sqlite3_finalize(stmt);
    sqlite3_close(db);
}
