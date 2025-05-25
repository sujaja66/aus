#include "../include/RouterRecord.h"

RouterRecord::RouterRecord(uint32_t ipAdd, uint8_t prefix, uint32_t nextHop, chrono::seconds seconds, chrono::minutes minutes, chrono::hours hours)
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

const uint32_t RouterRecord::getIpAdd() const
{
    return this->ipAdd;
}

const uint32_t RouterRecord::getPrefix() const
{
    return this->prefix;
}

const uint32_t RouterRecord::getNextHop() const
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

 chrono::seconds RouterRecord::getLifetime() const
{
    return this->hours + this->minutes + this->seconds;
}

string RouterRecord::toString()
{
    return to_string(this->ipAdd) + "/" + to_string(this->prefix) + " " + to_string(this->nextHop) + " " + to_string(this->seconds.count()) + " " + to_string(this->minutes.count()) + " " + to_string(this->hours.count());
}
