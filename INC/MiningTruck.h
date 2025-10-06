//mining truck header

#include <string>
#include <condition_variable>
#include <thread>
#include <iostream>

#include "StationManager.h"
#include "UnloadStationIf.h"
#include "MiningSiteIf.h"
#include "MiningTruckIf.h"
#include "Logger.h"

#pragma once

using namespace std;

//state machine for mining truck
class TruckState {
public:
    TruckState() {};
    virtual void initMining() {
        ostringstream oss;
        oss << "Invalid state.";
        Logger::Log().log(oss);
    }
    virtual void startMining() {
        ostringstream oss;
        oss << "Invalid state.";
        Logger::Log().log(oss);
    }
    virtual void miningCompleted() {
        ostringstream oss;
        oss << "Invalid state.";
        Logger::Log().log(oss);
    }
    virtual void travelingToUnloadStation() {
        ostringstream oss;
        oss << "Invalid state.";
        Logger::Log().log(oss);
    }
    virtual void reachedToUnloadStation() {
        ostringstream oss;
        oss << "Invalid state.";
        Logger::Log().log(oss);
    }
    virtual void waitingForUnload() {
        ostringstream oss;
        oss << "Invalid state.";
        Logger::Log().log(oss);
    }
    virtual void unloadingStarted() {
        ostringstream oss;
        oss << "Invalid state.";
        Logger::Log().log(oss);
    }
    virtual void unloadingCompleted() {
        ostringstream oss;
        oss << "Invalid state.";
        Logger::Log().log(oss);
    }
    virtual void travelingToSite() {
        ostringstream oss;
        oss << "Invalid state.";
        Logger::Log().log(oss);
    }
    virtual void reachedToSite() {
        ostringstream oss;
        oss << "Invalid state.";
        Logger::Log().log(oss);
    }
};

//main mining truck object which holds all the data related to truck
class MiningTruck:public MiningTruckIf {

private:
    //truck data
    int truckNo;
    int unloadStationNo;
    int siteNo;
    int travelTimeFromSiteToStation;
    int travelTimeFromStationToSite;
    pair<int,int> mineTimeRange;

    //state functions
    TruckState *pfnIdleState;
    TruckState *pfnMiningState;
    TruckState *pfnTravelingToStation;
    TruckState *pfnWaitingForUnload;
    TruckState *pfnUnloading;
    TruckState *pnfTravelingToSite;

    TruckState *myState = pfnIdleState;

    //metrics data
    int totalMiningTime = 0;
    int totalTravelTime = 0;
    int totalWaitingTime = 0;
    int totalTrips = 0;
    int minWaitingStation = 0;

    //thread running
    bool truckRunning;
    thread truckThread;

    //semaphores for unload stations
    std::condition_variable cv_WaitingForUnloading;
    std::mutex m_WaitingForUnloading;

    //semaphores for unloading 
    std::condition_variable cv_Unloading;
    std::mutex m_Unloading;
  
public:

    MiningTruck(int truckNo);
    ~MiningTruck();


    //state functions
    TruckState* getIdleState() { return pfnIdleState; }
    TruckState* getMiningState() { return pfnMiningState; }
    TruckState* getTravellingToStationState() { return pfnTravelingToStation; }
    TruckState* getWaitingForUnloadState() { return pfnWaitingForUnload; }
    TruckState* getUnloadingState() { return pfnUnloading; }
    TruckState* getTravellingToSiteState() { return pnfTravelingToSite; }

    void setState(TruckState *state) {myState = state;}

    void initMining();
    void startMining();
    void miningCompleted();
    void travelingToUnloadStation();
    void reachedToUnloadStation();
    void waitingForUnload();
    void unloadingStarted();
    void unloadingCompleted();
    void travelingToSite();
    void reachedToSite();
    void TruckThreadRun();

    int getMiningTime();
    void WaitingForUnloading();
    void UnloadingTruck();

    void updateTotalTrips() { ++totalTrips; }
    void updateTotalMiningTime(int minTime) { totalMiningTime += minTime; }
    void updateTotalTravelTime(int travelTime) { totalTravelTime += travelTime; }
    void updateTotalWaitingTime(int waitingTime) { totalWaitingTime += waitingTime; }

    int getUnloadStation() {return unloadStationNo; }
    void setUnloadStation(int unloadStationNo) { this->unloadStationNo = unloadStationNo; }

    virtual int getTruckNo() { return truckNo; }

    virtual void NotifyUnloadingStarted();
    virtual void NotifyUnloadingCompleted();

    virtual void TruckStart();
    virtual void TruckStop();

    virtual int getTotalTrips() { return totalTrips; }
    virtual int getTotalMiningTime() { return totalMiningTime; }
    virtual int getTotalTravelTime() { return totalTravelTime; }
    virtual int getTotalWaitingTime() { return totalWaitingTime; }

};
