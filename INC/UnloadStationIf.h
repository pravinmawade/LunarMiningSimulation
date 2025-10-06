
#pragma once

using namespace std;

//unload station interface
class UnloadStationIf {

public:

    virtual ~UnloadStationIf() {}
    virtual bool RegisterTruck(int truckNo) = 0;
    virtual bool UnregisterTruck(int truckNo) = 0;
    virtual void addtoTravelQueue(int truckNo, int travelTime) = 0;
    virtual void removeFromTravelQueue(int truckNo) = 0;
    virtual void UnloadStationStart() = 0;
    virtual void UnloadStationStop() = 0; 
    virtual int getUnloadTime() = 0;
    virtual int getStationNo() = 0;
    virtual int getAverageWaitingTime() = 0;
    virtual int getTravelWaitingTime() = 0;
    virtual int getTotalTrucksUnloaded() = 0;
    virtual int getMaxTrucksInWaiting() = 0;
    virtual int getMaxWaitingTime() = 0;
};