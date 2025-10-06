#include <iostream>
#include <string>

#include "MiningConfig.h"
#include "MiningSiteIf.h"
#include "MiningTruckIf.h"
#include "UnloadStationIf.h"
#include "SiteManager.h"
#include "StationManager.h"
#include "TruckFleet.h"
#include "MiningManager.h"
#include "MetricsMgr.h"

using namespace std;

MiningManager::~MiningManager()
{
    MiningConfig &config = MiningConfig::Config();
    TruckFleet &truckFleet = TruckFleet::GetTruckFleet();
    StationManager &stationManager = StationManager::GetStationManager();

    for( int i = 1; i <= config.getNoOfUnloadStations(); i++ )
        stationManager.RemoveStation(i);

    for( int i = 1; i <= config.getNoOfTruck(); i++ )
        truckFleet.RemoveTruck(i);

    cout << "Stopped the Mining manager\n";
}

void MiningManager::Start()
{
    MiningConfig &config = MiningConfig::Config();
    TruckFleet &truckFleet = TruckFleet::GetTruckFleet();
    StationManager &stationManager = StationManager::GetStationManager();
    SiteManager &siteManager = SiteManager::GetSiteManager();

    //add the sites
    for( int i = 1; i <= config.getNoOfMiningSites(); i++ )
    {
        shared_ptr<MiningSiteIf> site = siteManager.AddSite(i);
    }

    //add all the upload stations
    for( int i = 1; i <= config.getNoOfUnloadStations(); i++ )
    {
        shared_ptr<UnloadStationIf> station = stationManager.AddStation(i);
        station->UnloadStationStart();
    }

    //add trucks
    for( int i = 1; i <= config.getNoOfTruck(); i++ )
    {
        truckFleet.AddTruck(i);
    }

    //start the mining
    truckFleet.StartTrucks();
}

void MiningManager::Stop()
{
    TruckFleet &truckFleet = TruckFleet::GetTruckFleet();
    truckFleet.StopTrucks();

    StationManager &stationManager = StationManager::GetStationManager();
    stationManager.StopStations();
}

void MiningManager::ShowMetrics()
{
    MetricsMgr  metricsMgr;
    metricsMgr.ShowMetrics();
}
