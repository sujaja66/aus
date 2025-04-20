#pragma once

#include "../RouterRecord.h"
#include "Utility.h"

#include <iostream>
#include <string>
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

    myArray<RouterRecord> matchWithAddress(myArray<RouterRecord> records, string &ip, uint32_t prefix);
    myArray<RouterRecord> matchWithAddress(myArray<RouterRecord> records, string &ip);
    myArray<RouterRecord> matchWithAddress(myArray<RouterRecord> records, int ip, int prefix); // todo
    myArray<RouterRecord> matchLifetime(myArray<RouterRecord> records, chrono::seconds maxSeconds, chrono::minutes maxMinutes, chrono::hours maxHours, chrono::seconds minSeconds, chrono::minutes minMinutes, chrono::hours minHours);
    myArray<RouterRecord> matchNextHop(myArray<RouterRecord> records, string &nextHop);
};