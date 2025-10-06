#include <string>
#include <vector>
#include <memory>
#include "TruckFleet.h"
#include "MiningTruckIf.h"
#include "MiningTruck.h"

using namespace std;

shared_ptr<MiningTruckIf> TruckFleet::AddTruck(int truckNo)
{
    shared_ptr<MiningTruckIf> truck = make_shared<MiningTruck>(truckNo);
    trucks[truckNo] = truck;
    return truck;
}

bool TruckFleet::RemoveTruck(int truckNo)
{
    shared_ptr<MiningTruckIf> truck = trucks[truckNo];
    if(truck)
    {
        truck.reset();
        return true;
    }
    return false;
}

shared_ptr<MiningTruckIf> TruckFleet::getTruck(int truckNo)
{
    shared_ptr<MiningTruckIf> truck = trucks[truckNo];
    if(truck)
    {
        return truck;
    }
    return nullptr;
}

void TruckFleet::StopTrucks()
{
    for( auto truck : trucks)
    {
        truck.second->TruckStop();
    }
}

void TruckFleet::StartTrucks()
{
    for( auto truck : trucks)
    {
        truck.second->TruckStart();
    }
}

vector<shared_ptr<MiningTruckIf>> TruckFleet::GetAllTrucks() 
{ 
    vector<shared_ptr<MiningTruckIf>> vTrucks;

    for( auto truck : trucks)
    {
        vTrucks.push_back(truck.second);
    }
    
    return vTrucks;
}
