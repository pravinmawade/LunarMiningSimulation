#include <vector>
#include <iostream>

#include "MetricsMgr.h"
#include "TruckFleet.h"
#include "StationManager.h"
#include "MiningTruckIf.h"
#include "UnloadStationIf.h"
#include "Logger.h"

using namespace std;

void MetricsMgr::ShowTruckMetrics()
{
    vector<shared_ptr<MiningTruckIf>> vTrucks = TruckFleet::GetTruckFleet().GetAllTrucks();
    int totalTrucks = 0, totalTrips = 0, totalMineTime = 0, totalTravelTime = 0, totalWaitingTime = 0;
    int maxTotalTrips = 0;
    int mostEfficientTruck;

    ostringstream oss;
    oss << "------------------------------------------------------------------------------";
    Logger::Log().log(oss);

    oss << "Truck No.\t" << "Trips\t" << "Mining Time\t" << "Travel Time\t" << "Waiting Time";
    Logger::Log().log(oss);
    oss << "------------------------------------------------------------------------------";
    Logger::Log().log(oss);

    for( auto truck : vTrucks )
    {
        oss << truck->getTruckNo() << "\t\t" << truck->getTotalTrips() << "\t\t" << truck->getTotalMiningTime() 
                            << "\t\t" << truck->getTotalTravelTime() << "\t\t" << truck->getTotalWaitingTime();
        Logger::Log().log(oss);

        totalTrucks += 1;
        totalTrips += truck->getTotalTrips();
        totalMineTime += truck->getTotalMiningTime();
        totalTravelTime += truck->getTotalTravelTime();
        totalWaitingTime += truck->getTotalWaitingTime();

        if( truck->getTotalTrips() > maxTotalTrips ) {
            maxTotalTrips = truck->getTotalTrips();
            mostEfficientTruck = truck->getTruckNo();
        }
    }
    oss << "--------------------------------------------------------------------------------------------";
    Logger::Log().log(oss);
    oss << "\nTotal Trucks\t" << "Total Trips\t" << "Total Mining Time\t" << "Total Travel Time\t" << "Total Waiting Time";
    Logger::Log().log(oss);
    oss << "--------------------------------------------------------------------------------------------";
    Logger::Log().log(oss);
    oss << totalTrucks << "\t\t" << totalTrips << "\t\t" << totalMineTime << "\t\t\t" << totalTravelTime << "\t\t\t" << totalWaitingTime;
    Logger::Log().log(oss);

    //get most efficient truck
    oss << "\n***** Most Efficient Truck " << mostEfficientTruck << " with trips " << maxTotalTrips << " *****\n\n";
    Logger::Log().log(oss);
}

void MetricsMgr::ShowUnloadStationMetrics()
{
    //get most efficient station
    vector<shared_ptr<UnloadStationIf>> stations = StationManager::GetStationManager().GetAllStations();
    int totalStations = 0, totalTrucksUnloaded = 0;
    int maxTrucksUnloaded = 0;
    int mostEfficientStation;

    ostringstream oss;
    oss << "-------------------------------------------------------------------------------------------------------";
    Logger::Log().log(oss);
    oss << "Station No.\t" << "Trucks Unloaded\t\t" << "Max Waiting Time\t" << "Max Trucks in Waiting\t" << "Average Waiting Time";
    Logger::Log().log(oss);
    oss << "-------------------------------------------------------------------------------------------------------";
    Logger::Log().log(oss);
    for( auto station: stations )
    {
        oss << station->getStationNo() << "\t\t\t" << station->getTotalTrucksUnloaded() << "\t\t\t" << station->getMaxWaitingTime() 
                << "\t\t\t" << station->getMaxTrucksInWaiting() << "\t\t\t" << station->getAverageWaitingTime();
        Logger::Log().log(oss);

        totalStations += 1;
        totalTrucksUnloaded += station->getTotalTrucksUnloaded();

        if( station->getTotalTrucksUnloaded() > maxTrucksUnloaded ) {
            maxTrucksUnloaded = station->getTotalTrucksUnloaded();
            mostEfficientStation = station->getStationNo();
        }
    }

    oss << "\nTotal Trucks Unloaded " << totalTrucksUnloaded;
    Logger::Log().log(oss);
    oss << "\n***** Most Efficient Station " << mostEfficientStation << " with trucks unloaded " << maxTrucksUnloaded << " *****";
    Logger::Log().log(oss);
}

void MetricsMgr::ShowMetrics()
{
    ShowTruckMetrics();
    ShowUnloadStationMetrics();
}
