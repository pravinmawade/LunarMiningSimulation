#include <iostream>
#include "MiningSite.h"
#include "Logger.h"

using namespace std;

void MiningSite::RegisterTruck(int truckNo)
{
    ostringstream oss;
    miningTrucks.insert(truckNo);
}

void MiningSite::UnregisterTruck(int truckNo)
{
    ostringstream oss;
    miningTrucks.erase(truckNo);
}
