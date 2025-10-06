
#include <vector>
#include <random>
#include "MiningSiteIf.h"
#include "SiteManager.h"
#include "MiningSite.h"
#include "Logger.h"

using namespace std;

shared_ptr<MiningSiteIf> SiteManager::GetSite()
{
    ostringstream oss;

    int min = 1;                        //1
    int max = siteList.size()-1;          //noOfSite-1

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distrib(min, max);

    // Generate random number in the range [min, max]
    int site = distrib(gen);
  
    return siteList[site]; 
}

shared_ptr<MiningSiteIf> SiteManager::AddSite(int siteNo)
{
    shared_ptr<MiningSiteIf> site = make_shared<MiningSite>(siteNo);
    siteList.push_back(site);
    return site;
}

bool SiteManager::RemoveSite(int siteNo)
{
    shared_ptr<MiningSiteIf> site = siteList[siteNo];
    if(site)
    {
        site.reset();
        return true;
    }
    return false;
}

