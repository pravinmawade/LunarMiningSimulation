//mining truck header interface
#pragma once

using namespace std;

class MiningTruckIf {

public:
    virtual ~MiningTruckIf(){}

    virtual int getTruckNo() = 0;

    virtual void NotifyUnloadingStarted() = 0;
    virtual void NotifyUnloadingCompleted() = 0;

    virtual int getTotalTrips() = 0;
    virtual int getTotalMiningTime() = 0;
    virtual int getTotalTravelTime() = 0;
    virtual int getTotalWaitingTime() = 0;

    virtual void TruckStart() = 0;
    virtual void TruckStop() = 0;
};
