#pragma once

#include <iostream>
#include <chrono>

using namespace std;

class RouterRecord
{
    uint32_t ipAdd;
    uint8_t prefix;
    uint32_t nextHop;
    chrono::seconds seconds;
    chrono::minutes minutes;
    chrono::hours hours;

public:
    RouterRecord(uint32_t ipAdd = 0, uint8_t prefix = 32, uint32_t nextHop = 0, chrono::seconds seconds = chrono::seconds(0), chrono::minutes minutes = chrono::minutes(0), chrono::hours hours = chrono::hours(0));
    ~RouterRecord();

    uint32_t getIpAdd();
    uint32_t getPrefix();
    uint32_t getNextHop();
    const uint32_t getIpAdd() const;
    const uint32_t getPrefix() const;
    const uint32_t getNextHop() const;
    chrono::seconds getSeconds();
    chrono::minutes getMinutes();
    chrono::hours getHours();
    chrono::seconds getLifetime();
    chrono::seconds getLifetime() const;

    string toString();
};