#include <string>
#include <vector>
#include "MiningConfig.h"
#include "UnloadStation.h"
#include "StationManager.h"

using namespace std;

//this is database of all the unload stations. its ordered based on the min waiting time 
void StationWaitingDB::cleanMin() {
    while (!minHeap.empty()) {
        auto [time, resource] = minHeap.top();
        if ( resourceMap.count(resource) )
        {
            auto it = resourceMap.find(resource);
            if( it->second == time ) break;
        }
        minHeap.pop();
    }
}

void StationWaitingDB::update(int resource, int newTime) 
{
    resourceMap[resource] = newTime;
    minHeap.push({newTime, resource});
}

void StationWaitingDB::insert(int resource, int time) 
{
    lock_guard<mutex> lock(mtx);
    resourceMap[resource] = time;
    minHeap.push({time, resource});
}

void StationWaitingDB::remove(int resource)
{
    lock_guard<mutex> lock(mtx);
    resourceMap.erase(resource); // lazy delete
}

void StationWaitingDB::increase(int resource, int newTime) 
{
    lock_guard<mutex> lock(mtx);
    update(resource, resourceMap[resource] + newTime);
}

void StationWaitingDB::decrease(int resource, int newTime) 
{
    lock_guard<mutex> lock(mtx);
    int time = resourceMap[resource] - newTime;
    update(resource, time < 0 ? 0 : time );
}

bool StationWaitingDB::empty() {
    lock_guard<mutex> lock(mtx);
    return resourceMap.empty();
}

int StationWaitingDB::queryMin() 
{
    cleanMin();
    if (minHeap.empty()) return -1;
    return minHeap.top().second;
}

int StationManager::getNextStationNo(int truckNo)
{
    lock_guard<mutex> lock(mgrMutex);

    int stationNo = stationDb.queryMin();
    if( isStationValid(stationNo) )
    {
        shared_ptr<UnloadStationIf> station = stations[stationNo];
        int waitTime = station->getUnloadTime() + station->getTravelWaitingTime();
        stationDb.increase(stationNo, waitTime);
        station->addtoTravelQueue(truckNo, MiningConfig::Config().getTravelTimeToStation());
    }
    return stationNo;
}

shared_ptr<UnloadStationIf> StationManager::AddStation(int stationNo)
{
    MiningConfig &config = MiningConfig::Config();
    shared_ptr<UnloadStationIf> station = make_shared<UnloadStation>(stationNo, config.getUnloadTime());
    stations[stationNo] = station;
    stationDb.insert(stationNo, 0);
    return station;
}

bool StationManager::RemoveStation(int stationNo)
{
    shared_ptr<UnloadStationIf> station = stations[stationNo];
    if(station) {
        stationDb.remove(stationNo);
        station.reset();
        return true;
    }
    return false;
}

void StationManager::StationUnloadCompleted(int stationNo)
{
    shared_ptr<UnloadStationIf> station = stations[stationNo];
    if(station)
        stationDb.decrease(stationNo, station->getUnloadTime());
}

vector<shared_ptr<UnloadStationIf>> StationManager::GetAllStations()
{
    vector<shared_ptr<UnloadStationIf>> vStation;

    for( auto station : stations)
    {
        vStation.push_back(station.second);
    }
    
    return vStation;
}

void StationManager::StopStations()
{
    for( auto station : stations)
    {
        station.second->UnloadStationStop();
    }
}
