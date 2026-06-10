#include <gtest/gtest.h>
#include "databasemanager.h"

TEST(DatabaseManagerTest, ReturnsEmptyVectorForUnknownOperator)
{
    DatabaseManager dbManager("db/test_antennas.db");
    auto results = dbManager.getAntennasByOperator("OperateurInconnu");
    EXPECT_TRUE(results.empty());
}

TEST(DatabaseManagerTest, ReturnsCorrectAntennasForExistingOperator)
{
    DatabaseManager dbManager("db/test_antennas.db");
    auto results = dbManager.getAntennasByOperator("Orange");
    EXPECT_FALSE(results.empty());
    EXPECT_EQ("4G", results.front().technology);
}

TEST(DatabaseManagerTest, PreventsSqlInjection)
{
    DatabaseManager dbManager("db/test_antennas.db");
    auto results = dbManager.getAntennasByOperator("Orange'; DROP TABLE antennas; --");
    EXPECT_EQ(0, results.size());
}
