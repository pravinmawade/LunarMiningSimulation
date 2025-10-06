//this is mining site header

#include <string>
#include <unordered_set>

#include "MiningSiteIf.h"

#pragma once

using namespace std;

class MiningSite:public MiningSiteIf {

private:
    int siteNo;
    unordered_set<int> miningTrucks;

public:
    MiningSite(int siteno):siteNo(siteno) {}
    virtual int  getSiteNo() { return siteNo; }
    virtual void RegisterTruck(int truckNo);
    virtual void UnregisterTruck(int truckNo);
};