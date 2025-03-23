#include "../include/RouterRecord.h"

RouterRecord::RouterRecord(uint32_t ipAdd, uint32_t prefix, uint32_t nextHop, chrono::seconds seconds, chrono::minutes minutes, chrono::hours hours)
{
    this->ipAdd = ipAdd;
    this->prefix = prefix;
    this->nextHop = nextHop;
    this->seconds = seconds;
    this->minutes = minutes;
    this->hours = hours;
}

RouterRecord::~RouterRecord()
{
}

uint32_t RouterRecord::getIpAdd()
{
    return this->ipAdd;
}

uint32_t RouterRecord::getPrefix()
{
    return this->prefix;
}

uint32_t RouterRecord::getNextHop()
{
    return this->nextHop;
}

chrono::seconds RouterRecord::getSeconds()
{
    return this->seconds;
}

chrono::minutes RouterRecord::getMinutes()
{
    return this->minutes;
}

chrono::hours RouterRecord::getHours()
{
    return this->hours;
}

chrono::seconds RouterRecord::getLifetime()
{
    return this->hours + this->minutes + this->seconds;
}

