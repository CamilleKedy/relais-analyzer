#include <iostream>

#include "databasemanager.h"

using namespace std;

int main()
{
    try
    {
        DatabaseManager dbManager("db/antennas.db");
        cout << "Seaching Orange operator antennas...\n";

        auto orangeAntennas = dbManager.getAntennasByOperator("Orange");
        cout << orangeAntennas.size() << " antenna(s) found.";

        for (const Antenna& a : orangeAntennas)
        {
            cout << "--- Antenna found ---" << "\n"
                 << "Technology : " << a.technology << "\n"
                 << "Cell ID    : " << a.cellId << "\n"
                 << "Coordinates: (" << a.latitude << ", " << a.longitude << ")\n\n";
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "An error occured : " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
