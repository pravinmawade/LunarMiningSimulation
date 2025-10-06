
#pragma once

//configuration data
struct ConfigData {
    int noOfTrucks;
    int noOfUnloadStations;
    int noOfMiningSites;

    int unloadTime;
    int travelTimeToStation;
    int travelTimeToSite;

    int minMineTime;
    int maxMineTime;
};

class MiningConfig {

private:
    ConfigData data;

    MiningConfig() {}
    ~MiningConfig() {}

public:
    static MiningConfig& Config() {
        static MiningConfig instance;
        return instance;
    }
    MiningConfig(const MiningConfig&) = delete;
    MiningConfig& operator=(const MiningConfig&) = delete;
    MiningConfig(MiningConfig&&) = delete;
    MiningConfig& operator=(MiningConfig&&) = delete;

    void setConfig(ConfigData data)
    {
        this->data = data;
    }
    
    int getNoOfTruck() {return data.noOfTrucks;}
    int getNoOfUnloadStations() {return data.noOfUnloadStations;}
    int getNoOfMiningSites() {return data.noOfMiningSites;}

    int getUnloadTime(){return data.unloadTime;};
    int getTravelTimeToStation(){return data.travelTimeToStation;}
    int getTravelTimeToSite(){return data.travelTimeToSite;}
    
    int getMinMiningTime() {return data.minMineTime;}
    int getMaxMiningTime() {return data.maxMineTime;}
};