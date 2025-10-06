#include <string>
#include <vector>
#include <unordered_map>
#include <memory>

#include "MiningTruckIf.h"

#pragma once

using namespace std;

//this represents the manager object for all the trucks
class TruckFleet {

private:
    unordered_map<int, shared_ptr<MiningTruckIf>> trucks;

    TruckFleet(){};
    ~TruckFleet(){};

public:

    static TruckFleet& GetTruckFleet() {
        static TruckFleet instance;
        return instance;
    }
    TruckFleet(const TruckFleet&) = delete;
    TruckFleet& operator=(const TruckFleet&) = delete;
    TruckFleet(TruckFleet&&) = delete;
    TruckFleet& operator=(TruckFleet&&) = delete;

    shared_ptr<MiningTruckIf> AddTruck(int turckNo);
    bool RemoveTruck(int truckNo);
    shared_ptr<MiningTruckIf> getTruck(int truckNo);
    int getNoOfTrucks() { return trucks.size(); }
    vector<shared_ptr<MiningTruckIf>> GetAllTrucks();

    void StopTrucks();
    void StartTrucks();
};