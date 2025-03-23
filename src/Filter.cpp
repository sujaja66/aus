#include "../include/Filter.h"

#include <algorithm>

Filter::~Filter()
{
}

vector<RouterRecord> Filter::matchWithAddress(vector<RouterRecord> records, string &ip, uint32_t prefix)
{
    // vector<RouterRecord> matchedRecords;
    // uint32_t networkIp = util.getNetwork(util.strToIP(ip), prefix);
    // for (RouterRecord record : records)
    // {
    //     if (util.getNetwork(record.getIpAdd(), prefix) == networkIp)
    //     {
    //         matchedRecords.push_back(record);
    //     }
    // }
    // return matchedRecords;

    vector<RouterRecord> matchedRecords;
    uint32_t networkIp = util.getNetwork(util.strToIP(ip), prefix);

    auto filterLambda = [&](RouterRecord &record)
    {
        return util.getNetwork(record.getIpAdd(), prefix) == networkIp;
    };

    copy_if(records.begin(), records.end(), back_inserter(matchedRecords), filterLambda);
    return matchedRecords;
}

vector<RouterRecord> Filter::matchWithAddress(vector<RouterRecord> records, string &ip)
{
    uint32_t prefix = 32;
    vector<RouterRecord> matchedRecords;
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

vector<RouterRecord> Filter::matchLifetime(vector<RouterRecord> records, chrono::seconds maxSeconds, chrono::minutes maxMinutes, chrono::hours maxHours, chrono::seconds minSeconds, chrono::minutes minMinutes, chrono::hours minHours)
{
    vector<RouterRecord> matchedRecords;
    for (RouterRecord record : records)
    {
        if (record.getLifetime() >= minSeconds + minMinutes + minHours && record.getLifetime() <= maxSeconds + maxMinutes + maxHours)
        {
            matchedRecords.push_back(record);
        }
    }
    return matchedRecords;
}

vector<RouterRecord> Filter::matchNextHop(vector<RouterRecord> records, string &nextHop)
{
    vector<RouterRecord> matchedRecords;
    for (RouterRecord record : records)
    {
        if (record.getNextHop() == util.strToIP(nextHop))
        {
            matchedRecords.push_back(record);
        }
    }
    return matchedRecords;
}
