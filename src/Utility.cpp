#include "../include/Utility.h"

#include <iostream>
#include <string>
#include <vector>
#include <sstream>

Utility::Utility()
{
}

Utility::~Utility()
{
}

uint32_t Utility::getIPAdd(string &ip)
{
    return strToIP(ip);
}

uint32_t Utility::getPrefix(string &prefix)
{
    if (prefix == "")
    {
        return 32;
    }
    int tryPrefix = stoi(prefix);
    if (tryPrefix < 0 || tryPrefix > 32)
    {
        std::cerr << "Error: Invalid prefix length. Defaulting to 32." << std::endl;
        return 32;
    }
    return tryPrefix;
}

uint32_t Utility::getNextHop(string &nextHop)
{
    string nextHopStr = nextHop.erase(0, 4);
    return strToIP(nextHopStr);
}

chrono::seconds Utility::getSeconds(string &time)
{
    string field;
    stringstream ss(time);
    for (int i = 0; i <= 2; i++)
    {
        getline(ss, field, ':');
    }
    return chrono::seconds(stoi(field));
}

chrono::minutes Utility::getMinutes(string &time)
{
    string field;
    stringstream ss(time);
    for (int i = 0; i <= 1; i++)
    {
        getline(ss, field, ':');
    }
    return chrono::minutes(stoi(field));
}

chrono::hours Utility::getHours(string &time)
{
    string field;
    stringstream ss(time);
    getline(ss, field, ':');
    return chrono::hours(stoi(field));
}

uint32_t Utility::getNetwork(uint32_t ip, uint32_t prefix)
{
    auto maskLambda = [](uint32_t prefix)
    { return 0xFFFFFFFF << (32 - prefix); };
    return ip & maskLambda(prefix);
}

uint32_t Utility::strToIP(string &ip)
{
    vector<string> octets;
    string octet;
    stringstream ss(ip);
    while (getline(ss, octet, '.'))
    {
        octets.push_back(octet);
    }
    return (stoi(octets[0]) << 24) + (stoi(octets[1]) << 16) + (stoi(octets[2]) << 8) + stoi(octets[3]);
}

bool Utility::isIP(string &ip)
{
    vector<string> octets;
    string octet;
    stringstream ss(ip);
    while (getline(ss, octet, '.'))
    {
        octets.push_back(octet);
    }
    if (octets.size() != 4)
    {
        return false;
    }
    for (string octet : octets)
    {
        if (stoi(octet) < 0 || stoi(octet) > 255)
        {
            return false;
        }
    }
    return true;
}