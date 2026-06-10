#include "databasemanager.h"

#include <memory>
#include <stdexcept>

DatabaseManager::DatabaseManager(const std::string& dbPath)
{
    if (sqlite3_open(dbPath.c_str(), &db) != SQLITE_OK)
    {
        std::string errorMsg = "Can't open database : ";
        errorMsg += sqlite3_errmsg(db);
        sqlite3_close(db);
        db = nullptr;
        throw std::runtime_error(errorMsg);
    }
}

DatabaseManager::~DatabaseManager()
{
    if (db)
    {
        sqlite3_close(db);
    }
}

std::vector<Antenna> DatabaseManager::getAntennasByOperator(std::string_view operatorName) const
{
    std::vector<Antenna> antennas;
    const char* sql = "SELECT operator, technology, latitude, longitude, cell_id FROM antennas WHERE operator = ?;";

    std::unique_ptr<sqlite3_stmt, SqliteStmtDeleter> stmt;
    sqlite3_stmt* rawStmt = nullptr;

    if (sqlite3_prepare_v2(db, sql, -1, &rawStmt, nullptr) != SQLITE_OK)
    {
        throw std::runtime_error("SQL preparation error");
    }

    stmt.reset(rawStmt);
    sqlite3_bind_text(stmt.get(), 1, operatorName.data(), operatorName.size(), SQLITE_TRANSIENT);
    while (sqlite3_step(stmt.get()) == SQLITE_ROW)
    {
        Antenna antenna;
        antenna.operatorName = reinterpret_cast<const char*>(sqlite3_column_text(stmt.get(), 0));
        antenna.technology   = reinterpret_cast<const char*>(sqlite3_column_text(stmt.get(), 1));
        antenna.latitude     = sqlite3_column_double(stmt.get(), 2);
        antenna.longitude    = sqlite3_column_double(stmt.get(), 3);
        antenna.cellId       = sqlite3_column_int(stmt.get(), 4);

        antennas.push_back(antenna);
    }
    return antennas;
}
