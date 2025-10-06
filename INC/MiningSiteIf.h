//interface for mining site 

#include <string>

#pragma once

using namespace std;

class MiningSiteIf {

public:
    virtual ~MiningSiteIf() {}
    
    virtual int  getSiteNo() = 0;
    virtual void RegisterTruck(int truckNo) = 0;
    virtual void UnregisterTruck(int truckNo) = 0;
};