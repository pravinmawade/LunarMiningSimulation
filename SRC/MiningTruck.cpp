#include <iostream>
#include <string>
#include <random>
#include <time.h>       
#include <thread>
#include "SiteManager.h"
#include "MiningTruck.h"
#include "MiningConfig.h"
#include "Logger.h"

using namespace std;

//------------------------ State functions -------------------------------------

class IdleState : public TruckState
{
    MiningTruck *truck;
public:
    IdleState(MiningTruck *truck) {
        this->truck = truck;
    }
    virtual void initMining() {
        ostringstream oss;
        oss << "Truck " << truck->getTruckNo() << " Initializing.";
        Logger::Log().log(oss);
        truck->setState(truck->getMiningState());
    }
};

class MiningState : public TruckState
{
    MiningTruck *truck;
public:
    MiningState(MiningTruck *truck) {
        this->truck = truck;
    }
    virtual void startMining() override {
        ostringstream oss;

        //start the mining work
        int mineTime = truck->getMiningTime();

        SiteManager &siteMgr = SiteManager::GetSiteManager();

        shared_ptr<MiningSiteIf> site  = siteMgr.GetSite();

        site->RegisterTruck(truck->getTruckNo());

        if( mineTime >= 60 )
            oss << "Truck " << truck->getTruckNo() << " start mining at " << site->getSiteNo() << " for " << (mineTime/60) << " minutes.";
        else
            oss << "Truck " << truck->getTruckNo() << " start mining at " << site->getSiteNo() << " for " << mineTime << " seconds.";

        Logger::Log().log(oss);
        
        //wait for mining time
        std::this_thread::sleep_for(std::chrono::seconds(mineTime));
        truck->updateTotalMiningTime(mineTime);
    }
    virtual void miningCompleted() override {

        shared_ptr<MiningSiteIf> site  = SiteManager::GetSiteManager().GetSite();
        site->UnregisterTruck(truck->getTruckNo());
        ostringstream oss;

        int stationNo = StationManager::GetStationManager().getNextStationNo(truck->getTruckNo());

        oss << "Truck " << truck->getTruckNo() << " mining completed. " << "Assigned to unload station " << stationNo;
        Logger::Log().log(oss);

        truck->setUnloadStation(stationNo);

        //set next state
        truck->setState(truck->getTravellingToStationState());
    }
};

class TravellingToStationState : public TruckState
{
    MiningTruck *truck;
public:
    TravellingToStationState(MiningTruck *truck) {
        this->truck = truck;
    }
    virtual void travelingToUnloadStation() override {

        //truck is traveling from mining site to unload station
        std::this_thread::sleep_for(std::chrono::seconds(MiningConfig::Config().getTravelTimeToStation()));
    }
    virtual void reachedToUnloadStation() override {

        truck->updateTotalTravelTime(MiningConfig::Config().getTravelTimeToStation());
        ostringstream oss;
        oss << "Truck " << truck->getTruckNo() << " reached to Unload Station " << truck->getUnloadStation();       
        Logger::Log().log(oss);
        truck->setState(truck->getWaitingForUnloadState());
    }
};

class WaitingForUnloadState : public TruckState
{
    MiningTruck *truck;
public:
    WaitingForUnloadState(MiningTruck *truck) {
        this->truck = truck;
    }
    virtual void waitingForUnload() override {
        ostringstream oss;
        oss << "Truck " << truck->getTruckNo() << " is waiting at unload station " << truck->getUnloadStation();
        Logger::Log().log(oss);
        shared_ptr<UnloadStationIf> station = StationManager::GetStationManager().GetStation(truck->getUnloadStation());
        station->RegisterTruck(truck->getTruckNo());

        int start = time(0);

        //wait in the queue. it will be notified by Unload station
        truck->WaitingForUnloading();

        int waitTime = time(0) - start;
        
        truck->updateTotalWaitingTime(waitTime);

        if( waitTime >= 60 )
            oss << "Truck " << truck->getTruckNo() << " waiting completed. wait time " << (waitTime/60) <<  " minutes.";
        else    
            oss << "Truck " << truck->getTruckNo() << " waiting completed. wait time " << waitTime <<  " seconds.";
        Logger::Log().log(oss);

        truck->setState(truck->getUnloadingState());
    }
};

class UnloadingState : public TruckState
{
    MiningTruck *truck;
public:
    UnloadingState(MiningTruck *truck) {
        this->truck = truck;
    }
    virtual void unloadingStarted() override {
        ostringstream oss;
        oss << "Truck " << truck->getTruckNo() << " unload starting at station " << truck->getUnloadStation() << ".";
        Logger::Log().log(oss);

        //truck is unloading now. it will be notified by Unload station
        truck->UnloadingTruck();
    }
    virtual void unloadingCompleted() override { 
        shared_ptr<UnloadStationIf> station = StationManager::GetStationManager().GetStation(truck->getUnloadStation());
        station->UnregisterTruck(truck->getTruckNo());

        ostringstream oss;
        oss << "Truck " << truck->getTruckNo() << " unload completed. Now moving to site.";
        Logger::Log().log(oss);

        truck->setState(truck->getTravellingToSiteState());

        truck->updateTotalTrips();
    }
};

class TravellingToSiteState : public TruckState
{
    MiningTruck *truck;
public:
    TravellingToSiteState(MiningTruck *truck) {
        this->truck = truck;
    }
    virtual void travelingToSite() override {

        //truck is traveling from mining site to unload station
        std::this_thread::sleep_for(std::chrono::seconds(MiningConfig::Config().getTravelTimeToSite()));
    }
    virtual void reachedToSite() override {
        ostringstream oss;
        oss << "Truck " << truck->getTruckNo() << " reached to site. Starting mining.";
        Logger::Log().log(oss);
        truck->updateTotalTravelTime(MiningConfig::Config().getTravelTimeToStation());
        truck->setState(truck->getMiningState());
    }
};

//-------------------------- Internal Functions -----------------------------------

//return time in seconds
int MiningTruck::getMiningTime()
{
    // Define range
    int min = MiningConfig::Config().getMinMiningTime();            //1hr
    int max = MiningConfig::Config().getMaxMiningTime();            //5hrs

    // Initialize a random number generator
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distrib(min, max);

    // Generate random number in the range [min, max]
    int miningTime = distrib(gen);

    return miningTime;
}

//-------------------------- Main State Functions -----------------------------------

MiningTruck::MiningTruck(int truckNo) {
    this->truckNo = truckNo; 
    pfnIdleState = new IdleState(this);
    pfnMiningState = new MiningState(this);
    pfnTravelingToStation = new TravellingToStationState(this);
    pfnWaitingForUnload = new WaitingForUnloadState(this);
    pfnUnloading = new UnloadingState(this);
    pnfTravelingToSite = new TravellingToSiteState(this);

    myState = pfnIdleState;
};

MiningTruck::~MiningTruck() 
{
    truckThread.join();
}

void MiningTruck::initMining()
{
    ostringstream oss;
    oss << "Truck " << truckNo << " Init";
    Logger::Log().log(oss);
    myState->initMining();
}
void MiningTruck::startMining()
{
    myState->startMining();
}
void MiningTruck::miningCompleted()
{
    myState->miningCompleted();
}
void MiningTruck::travelingToUnloadStation()
{
    myState->travelingToUnloadStation();
}
void MiningTruck::reachedToUnloadStation()
{
    myState->reachedToUnloadStation();
}
void MiningTruck::waitingForUnload()
{
    myState->waitingForUnload();
}
void MiningTruck::unloadingStarted()
{
    myState->unloadingStarted();
}
void MiningTruck::unloadingCompleted()
{
    myState->unloadingCompleted();
}
void MiningTruck::travelingToSite()
{
    myState->travelingToSite();
}
void MiningTruck::reachedToSite()
{
    myState->reachedToSite();
}

void MiningTruck::WaitingForUnloading()
{
    std::unique_lock<std::mutex> lock(m_WaitingForUnloading);
    cv_WaitingForUnloading.wait(lock);
}

void MiningTruck::NotifyUnloadingStarted()
{
    {
        lock_guard<mutex> lock(m_WaitingForUnloading);
    }
    cv_WaitingForUnloading.notify_one();
}

void MiningTruck::UnloadingTruck()
{
    std::unique_lock<std::mutex> lock(m_Unloading);
    cv_Unloading.wait(lock);
}

void MiningTruck::NotifyUnloadingCompleted()
{
    {
        lock_guard<mutex> lock(m_Unloading);
    }
    cv_Unloading.notify_one();
}


//--------------------- Thread functions --------------------------------------

void MiningTruck::TruckThreadRun(void)
{
    ostringstream oss;
    oss << "Truck " << truckNo << " is running.";
    Logger::Log().log(oss);

    initMining();

    while(truckRunning)
    {  
        startMining();
        if( !truckRunning )
            break;

        miningCompleted();
        if( !truckRunning )
            break;

        travelingToUnloadStation();
        if( !truckRunning )
            break;

        reachedToUnloadStation();
        if( !truckRunning )
            break;

        waitingForUnload();
        if( !truckRunning )
            break;

        unloadingStarted();
        if( !truckRunning )
            break;

        unloadingCompleted();
        if( !truckRunning )
            break;

        travelingToSite();
        if( !truckRunning )
            break;

        reachedToSite();
    }
}

void MiningTruck::TruckStart()
{
    truckRunning = true;
    truckThread = thread(MiningTruck::TruckThreadRun, this);
}

void MiningTruck::TruckStop()
{
    ostringstream oss;
    oss << "Truck " << truckNo << " is stopping.";
    Logger::Log().log(oss);
    truckRunning = false;
}
