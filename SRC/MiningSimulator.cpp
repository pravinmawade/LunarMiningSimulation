#include <iostream>
#include <thread>
#include <chrono>
#include "MiningManager.h"
#include "MiningConfig.h"
#include "MiningSimulator.h"
#include "Logger.h"

using namespace std;

bool s_stopSimulator = false;

void StopSimulator() { 
    s_stopSimulator = true; 
}

static inline void updateVal(int &val, int percent) {
    val = (val * percent ) / 100;
}

void MiningSimulator::Run(int noOfTrucks, int noOfStations, int simSpeed)
{
    ConfigData data;

    data.noOfTrucks = noOfTrucks;
    data.noOfUnloadStations = noOfStations;
    data.noOfMiningSites = 100;

    data.unloadTime = 5*60;             //5 mins
    data.travelTimeToStation = 30*60;   //30 mins
    data.travelTimeToSite = 30*60;      //30 mins
    data.minMineTime = 60*60;           //1 hr
    data.maxMineTime = 5*60*60;         //5 hrs
    int simulatorRunTime = 72*60*60;    //72 hrs

    updateVal(data.unloadTime, simSpeed); 
    updateVal(data.travelTimeToStation, simSpeed); 
    updateVal(data.travelTimeToSite, simSpeed); 
    updateVal(data.minMineTime, simSpeed); 
    updateVal(data.maxMineTime, simSpeed); 
    updateVal(simulatorRunTime, simSpeed); 

    int elapsedRunTime = 0;

    MiningConfig::Config().setConfig(data);

    ostringstream oss;
    if( simulatorRunTime >= 3600 )
        oss << "Mining Simulator will be running for " << (simulatorRunTime/3600) << " hours.";
    else 
        oss << "Mining Simulator will be running for " << (simulatorRunTime/60) << " minutes.";
    Logger::Log().log(oss);
    
    MiningManager   manager;
    manager.Start();

    //run manager for 72hrs
    while(!s_stopSimulator)
    {
        this_thread::sleep_for(std::chrono::seconds(1));
        if( ++elapsedRunTime >= simulatorRunTime )
        {
            break;
        }
        if( !(elapsedRunTime % 10) ) {
            oss << "****** Mining Simulator running for " << elapsedRunTime << " seconds ******";
            Logger::Log().log(oss);
        }
    }

    manager.Stop();

    oss << "Mining Simulator stopped after " << (elapsedRunTime/60) << " minutes.";
    Logger::Log().log(oss);

    manager.ShowMetrics();
}
