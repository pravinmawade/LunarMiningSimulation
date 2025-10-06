#include <string>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>

#include "MiningTruck.h"
#include "StationManager.h"

#pragma once

using namespace std;

struct TruckData {
    int truckNo;
    int waitingStartTime;
};

//unload station object
class UnloadStation: public UnloadStationIf {

private:
    int stationNo;
    int unloadTime;
    
    queue<int> travelQue;       //can take it as total trucks in queue. 
    int travelWaitingTime;      //this is waiting time of trucks traveling to this station
    int  lastTravelWaitingTimeStamp;
    mutex travelMtx;

    queue<TruckData> waitQue;
    mutex waitMtx;
    condition_variable cv;
    bool stationRunning;
    std::thread stationThread;
    
    int totalTrucksUnloaded = 0;
    int averageWaitingTime = 0;
    int maxWaitingTime = 0;
    int maxTrucksInWaiting = 0;

    bool UnloadTruck(TruckData &data);
    TruckData  GetNextTruck();
    void updateAverateWaitingTime(int waitingTime);

    void UnloadStationRun();
public:

    ~UnloadStation();
    UnloadStation(int stationno, int unloadtime):stationNo(stationno), unloadTime(unloadtime) {}
    virtual int getUnloadTime() {return unloadTime;}
    virtual int getStationNo() {return stationNo;}
    virtual bool RegisterTruck(int truckNo);
    virtual bool UnregisterTruck(int truckNo);
    virtual void UnloadStationStart();
    
    virtual void UnloadStationStop();    
    virtual int getTravelWaitingTime();

    virtual void addtoTravelQueue(int truckNo, int travelTime);
    virtual void removeFromTravelQueue(int truckNo);

    virtual int getAverageWaitingTime() {return averageWaitingTime;}
    virtual int getMaxWaitingTime() {return maxWaitingTime;}
    virtual int getMaxTrucksInWaiting() {return maxTrucksInWaiting;}
    virtual int getTotalTrucksUnloaded() {return totalTrucksUnloaded;}
};