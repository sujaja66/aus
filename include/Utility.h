#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <chrono>

using namespace std;

class Utility
{
public:
    Utility();
    virtual ~Utility();
    virtual uint32_t getIPAdd(string &ip);
    virtual uint32_t getPrefix(string &prefix);
    virtual uint32_t getNextHop(string &nextHop);
    virtual chrono::seconds getSeconds(string &time);
    virtual chrono::minutes getMinutes(string &time);
    virtual chrono::hours getHours(string &time);
    virtual uint32_t getNetwork(uint32_t ip, uint32_t prefix);
    virtual uint32_t strToIP(string &ip);
    virtual bool isIP(string &ip);

};