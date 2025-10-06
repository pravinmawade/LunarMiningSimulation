
#include <vector>
#include <memory>
#include "MiningSiteIf.h"

#pragma once

using namespace std;

//mining site object
class SiteManager {

private:
    std::vector<shared_ptr<MiningSiteIf>>  siteList;

    SiteManager() { };
    ~SiteManager() { };
    
public:
    static SiteManager& GetSiteManager() {
        static SiteManager instance;
        return instance;
    }
    SiteManager(const SiteManager&) = delete;
    SiteManager& operator=(const SiteManager&) = delete;
    SiteManager(SiteManager&&) = delete;
    SiteManager& operator=(SiteManager&&) = delete;

    shared_ptr<MiningSiteIf> AddSite(int siteNo);
    bool RemoveSite(int siteNo);
    shared_ptr<MiningSiteIf> GetSite();
};