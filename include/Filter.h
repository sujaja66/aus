#pragma once

#include "RouterRecord.h"
#include "Utility.h"

#include <iostream>
#include <string>
#include <vector>
#include <chrono>

using namespace std;

class Filter
{
    Utility util;
public:
    Filter() {
        util = Utility();
    };
    ~Filter();

    virtual vector<RouterRecord> matchWithAddress(vector<RouterRecord> records, string &ip, uint32_t prefix);
    virtual vector<RouterRecord> matchWithAddress(vector<RouterRecord> records, string &ip);
    virtual vector<RouterRecord> matchLifetime(vector<RouterRecord> records, chrono::seconds maxSeconds, chrono::minutes maxMinutes, chrono::hours maxHours, chrono::seconds minSeconds, chrono::minutes minMinutes, chrono::hours minHours);
    virtual vector<RouterRecord> matchNextHop(vector<RouterRecord> records, string &nextHop);
};