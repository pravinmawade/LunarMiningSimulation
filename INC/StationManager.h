
#include <string>
#include <unordered_map>
#include <queue>
#include <mutex>
#include <vector>
#include <memory>

#include "UnloadStationIf.h"

#pragma once

using namespace std;

//this is database of all the unload stations. its ordered based on the min waiting time 
class StationWaitingDB {

private:
    using StationItem = pair<int, int>;     //time,resource

    priority_queue<StationItem, vector<StationItem>, greater<StationItem>> minHeap;
    unordered_map<int, int> resourceMap;   //resource(unload station),time

    mutable mutex mtx; // protects all shared data

    void cleanMin();
    void update(int resource, int newTime);

public:
    void insert(int resource, int time);
    void remove(int resource);
    void increase(int resource, int newTime);
    void decrease(int resource, int newTime);
    int queryMin();
    bool empty();
};

//this represents the manager object for all the stations
class StationManager {


private:
    unordered_map<int, shared_ptr<UnloadStationIf>> stations;
    StationWaitingDB  stationDb;
    bool isStationValid(int stationNo) {
        if (stationNo > 0)  return true;
        else return false;
    }
    StationManager() {};
    ~StationManager() {};

    mutable mutex mgrMutex; // protects all shared data
    
public:

    static StationManager& GetStationManager() {
        static StationManager instance;
        return instance;
    }
    StationManager(const StationManager&) = delete;
    StationManager& operator=(const StationManager&) = delete;
    StationManager(StationManager&&) = delete;
    StationManager& operator=(StationManager&&) = delete;

    
    int getNextStationNo(int truckNo);
    shared_ptr<UnloadStationIf> AddStation(int stationNo);
    shared_ptr<UnloadStationIf> GetStation(int stationNo) { return stations[stationNo]; }
    vector<shared_ptr<UnloadStationIf>> GetAllStations();

    bool RemoveStation(int stationNo);
    void StationUnloadCompleted(int stationNo);
    int NoOfStations() { return stations.size(); }
    void StopStations();
};
