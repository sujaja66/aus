#include "../include/utils/Filter.h"

#include <algorithm>

Filter::~Filter()
{
}

myArray<RouterRecord> Filter::matchWithAddress(myArray<RouterRecord> records, string &ip, uint32_t prefix)
{
    myArray<RouterRecord> matchedRecords;
    uint32_t networkIp = util.getNetwork(util.strToIP(ip), prefix);
    for (RouterRecord record : records)
    {
        if (util.getNetwork(record.getIpAdd(), prefix) == networkIp)
        {
            matchedRecords.push_back(record);
        }
    }
    return matchedRecords;

}

myArray<RouterRecord> Filter::matchWithAddress(myArray<RouterRecord> records, string &ip)
{
    uint32_t prefix = 32;
    myArray<RouterRecord> matchedRecords;
    for (RouterRecord record : records)
    {
        prefix = record.getPrefix();
        uint32_t networkIp = util.getNetwork(util.strToIP(ip), prefix);
        if (util.getNetwork(record.getIpAdd(), prefix) == networkIp)
        {
            matchedRecords.push_back(record);
        }
    }
    return matchedRecords;
}

myArray<RouterRecord> Filter::matchLifetime(myArray<RouterRecord> records, chrono::seconds maxSeconds, chrono::minutes maxMinutes, chrono::hours maxHours, chrono::seconds minSeconds, chrono::minutes minMinutes, chrono::hours minHours)
{
    myArray<RouterRecord> matchedRecords;
    for (RouterRecord record : records)
    {
        if (record.getLifetime() >= minSeconds + minMinutes + minHours && record.getLifetime() <= maxSeconds + maxMinutes + maxHours)
        {
            matchedRecords.push_back(record);
        }
    }
    return matchedRecords;
}

myArray<RouterRecord> Filter::matchNextHop(myArray<RouterRecord> records, string &nextHop)
{
    myArray<RouterRecord> matchedRecords;
    for (RouterRecord record : records)
    {
        if (record.getNextHop() == util.strToIP(nextHop))
        {
            matchedRecords.push_back(record);
        }
    }
    return matchedRecords;
}

myArray<RouterRecord> Filter::matchWithAddress(myArray<RouterRecord> records, int ip, int prefix)
{
    myArray<RouterRecord> matchedRecords;
    uint32_t networkIp = util.getNetwork(ip, prefix);
    for (RouterRecord record : records)
    {
        if (util.getNetwork(record.getIpAdd(), prefix) == networkIp)
        {
            matchedRecords.push_back(record);
        }
    }
    return matchedRecords;
}
