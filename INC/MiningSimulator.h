
#pragma once

void StopSimulator();

//the simulator class which calls the mining manager.
class MiningSimulator {
  
public:
    void Run(int noOfTrucks, int noOfStations, int simSpeed);
};
