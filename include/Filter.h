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

    vector<RouterRecord> matchWithAddress(vector<RouterRecord> records, string &ip, uint32_t prefix);
    vector<RouterRecord> matchWithAddress(vector<RouterRecord> records, string &ip);
    vector<RouterRecord> matchLifetime(vector<RouterRecord> records, chrono::seconds maxSeconds, chrono::minutes maxMinutes, chrono::hours maxHours, chrono::seconds minSeconds, chrono::minutes minMinutes, chrono::hours minHours);
    vector<RouterRecord> matchNextHop(vector<RouterRecord> records, string &nextHop);
};