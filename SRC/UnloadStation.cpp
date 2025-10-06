#include <iostream>
#include <time.h>
#include <algorithm>

#include "TruckFleet.h"
#include "UnloadStation.h"
#include "StationManager.h"
#include "Logger.h"

using namespace std;

UnloadStation::~UnloadStation()
{
    stationThread.join();
}

bool UnloadStation::RegisterTruck(int truckNo)
{
    TruckData data;
    data.truckNo = truckNo;
    data.waitingStartTime = time(0);
    ostringstream oss;
    oss << "Registering truck " << truckNo << " at Unload station " << stationNo;
    Logger::Log().log(oss);
    {
        lock_guard<mutex> lock(waitMtx);
        waitQue.push(data);
        maxTrucksInWaiting = max(maxTrucksInWaiting, static_cast<int>(waitQue.size()));
        removeFromTravelQueue(truckNo);
    }
    cv.notify_one();
    return true;
}

bool UnloadStation::UnregisterTruck(int truckNo)
{
    ostringstream oss;
    oss << "Unregistering truck " << truckNo;
    Logger::Log().log(oss);
    return true;
}

bool UnloadStation::UnloadTruck(TruckData &data)
{
    shared_ptr<MiningTruckIf> truck = TruckFleet::GetTruckFleet().getTruck(data.truckNo);

    truck->NotifyUnloadingStarted();

    ostringstream oss;
    oss << "Unload station " << stationNo << ". Unloading started for truck " << data.truckNo;
    Logger::Log().log(oss);

    //wait for unload time
    std::this_thread::sleep_for(std::chrono::seconds(unloadTime));

    oss << "Unload station " << stationNo << ". Unloading completed for truck " << data.truckNo;
    Logger::Log().log(oss);

    truck->NotifyUnloadingCompleted();
    
    StationManager::GetStationManager().StationUnloadCompleted(stationNo);
    totalTrucksUnloaded += 1;
    int waitTime = time(0) - data.waitingStartTime;
    maxWaitingTime = max(maxWaitingTime, waitTime);
    return true;
}

TruckData UnloadStation::GetNextTruck()
{
    unique_lock<mutex> lock(waitMtx);
    cv.wait(lock, [this] () { return !waitQue.empty();});
    TruckData data = waitQue.front();
    waitQue.pop();
    return data;
}

void UnloadStation::addtoTravelQueue(int truckNo, int travelTime)
{
    lock_guard<mutex> lock(travelMtx);
    travelQue.push(truckNo);
    travelWaitingTime += travelTime;
}

void UnloadStation::removeFromTravelQueue(int truckNo)
{
    lock_guard<mutex> lock(travelMtx);
    int qTruckNo = travelQue.front();
    travelQue.pop();

    if( truckNo != qTruckNo ) {
        ostringstream oss;
        oss << "Error: truckNo from queue is not matching with arg truckNo " << truckNo << " " << qTruckNo;
        Logger::Log().log(oss);
    }

    if( travelQue.size() == 0 ) {
        travelWaitingTime = 0;    
    }
    else {
        int timediff = time(0) - lastTravelWaitingTimeStamp;
        lastTravelWaitingTimeStamp = time(0);
        travelWaitingTime -= timediff;
    }
}

int UnloadStation::getTravelWaitingTime()
{
    lock_guard<mutex> lock(travelMtx);
    if( travelQue.size() == 0 ) {
        travelWaitingTime = 0;
    }
    
    const auto timediff = time(0) - lastTravelWaitingTimeStamp;
    lastTravelWaitingTimeStamp = time(0);
    travelWaitingTime -= static_cast<int>(travelQue.size())*timediff;
    return travelWaitingTime;
}

void UnloadStation::updateAverateWaitingTime(int waitingTime)
{
    averageWaitingTime += (waitingTime-averageWaitingTime) / totalTrucksUnloaded;
}

void UnloadStation::UnloadStationStart()
{
    stationRunning = true;
    stationThread = thread(UnloadStation::UnloadStationRun, this);
}

void UnloadStation::UnloadStationRun(void)
{
    ostringstream oss;
    oss << "Station " + to_string(stationNo) + " is running.";
    Logger::Log().log(oss);

    while(stationRunning)
    {
        TruckData data = GetNextTruck();
        UnloadTruck(data);
        updateAverateWaitingTime(time(0)-data.waitingStartTime);
    }
     oss << "Station " + to_string(stationNo) + " is stopped.";
}

void UnloadStation::UnloadStationStop()
{
    stationRunning = false;
}
