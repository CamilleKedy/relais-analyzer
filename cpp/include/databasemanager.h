#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <string>
#include <vector>

#include "sqlite3.h"

/**
 * @brief The Antenna class
 * @param operatorName Mobile or Network operator name
 * @param technology Protocol used (2G, 3G, 4G, 5G)
 * @param latitude Antenna latitude in degrees
 * @param longitude Antenna longitude in degrees
 * @param cellId Cell tower or Base station Id
 */
struct Antenna
{
    std::string operatorName;
    std::string technology;
    double latitude;
    double longitude;
    int cellId;
};

/**
 * @brief The SqliteStmtDeleter class
 * @details Implement custom deleter for std::unique_ptr<sqlite3_stmt>
 */
struct SqliteStmtDeleter
{
    void operator()(sqlite3_stmt* stmt) const
    {
        sqlite3_finalize(stmt);
    }
};

/**
 * @brief The DatabaseManager class
 * @details Handle sql queries to antennas database
 */
class DatabaseManager
{
    sqlite3* db = nullptr;

public:
    DatabaseManager(const std::string& dbPath);
    ~DatabaseManager();

    std::vector<Antenna> getAntennasByOperator(std::string_view operatorName) const;

    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;
};

#endif // DATABASEMANAGER_H
