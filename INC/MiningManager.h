#include <iostream>
#include <string>
#include "MiningTruck.h"
#include "MiningSite.h"
#include "StationManager.h"
#include "TruckFleet.h"
#include "UnloadStation.h"

#pragma once

//the mining manager class which controls the overall mining system
class MiningManager {

public:
    ~MiningManager();
    void Start();
    void Stop();
    void ShowMetrics();
};
