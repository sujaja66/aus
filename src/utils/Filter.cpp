#include "../include/utils/Filter.h"
#include "../include/dataStructures/TreeNode.h"
#include <functional>
#include <iostream>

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

void Filter::searchByIP(TreeNode<RouterRecord> *startNode, int ip, int prefix)
{
    std::cout << "Searching by IP from " << (startNode->getLevel() == 0 ? "root" : "current") << " node:" << std::endl;

    myArray<int> octets;
    for (size_t i = 0; i < 4; i++)
    {
        octets.push_back(util.getOctet(ip, i));
    }

    myArray<TreeNode<RouterRecord> *> oldMatch;
    oldMatch.push_back(startNode);
    myArray<TreeNode<RouterRecord> *> newMatch;

    int startLevel = startNode->getLevel();
    int prefix_ = prefix - startLevel * 8;
    if (prefix_ < 0)
        prefix_ = 0;
    if (prefix_ > 8)
        prefix_ = 8;

    for (int i = startLevel; i < 4; i++)
    {
        for (auto node : oldMatch)
        {
            const auto &children = node->getChilds();
            for (const auto &child : children)
            {
                if (util.compareOctets(child->getOctet(), octets[i], prefix_))
                {
                    newMatch.push_back(child.get());
                }
            }
        }

        oldMatch.clear();
        oldMatch = newMatch;
        if (i != 3)
        {
            newMatch.clear();
        }

        prefix_ = prefix - (i + 1) * 8;
        if (prefix_ < 0)
        {
            prefix_ = 0;
        }
        else if (prefix_ > 8)
        {
            prefix_ = 8;
        }
    }

    if (newMatch.empty())
    {
        std::cout << "No matching records found." << std::endl;
        return;
    }

    std::cout << "Found " << newMatch.size() << " matching record(s):" << std::endl;
    for (auto node : newMatch)
    {
        RouterRecord record = node->getData();
        std::cout << util.IPintToString(record.getIpAdd());
        std::cout << "/" << record.getPrefix() << " " << util.IPintToString(record.getNextHop()) << std::endl;
    }
}

myArray<RouterRecord> Filter::searchByPrefix(TreeNode<RouterRecord> *startNode, int prefix)
{
    myArray<RouterRecord> results;

    if (!startNode)
    {
        return results;
    }

    if (startNode->isLeaf() && startNode->getLevel() == 4)
    {
        if (startNode->getData().getPrefix() == prefix)
        {
            results.push_back(startNode->getData());
        }
        return results;
    }

    const auto &children = startNode->getChilds();
    for (const auto &child : children)
    {
        myArray<RouterRecord> childResults = searchByPrefix(child.get(), prefix);

        for (size_t i = 0; i < childResults.size(); i++)
        {
            results.push_back(childResults[i]);
        }
    }

    return results;
}

void Filter::displayPrefixSearchResults(TreeNode<RouterRecord> *startNode, int prefix)
{
    std::cout << "Searching for records with prefix: " << prefix
              << " from " << (startNode->getLevel() == 0 ? "root" : "current") << " node" << std::endl;

    myArray<RouterRecord> results = searchByPrefix(startNode, prefix);

    if (results.empty())
    {
        std::cout << "No records found with prefix " << prefix << std::endl;
    }
    else
    {
        std::cout << "Found " << results.size() << " records with prefix " << prefix << ":" << std::endl;

        for (size_t i = 0; i < results.size(); i++)
        {
            RouterRecord record = results[i];
            std::cout << i + 1 << ". "
                      << util.getOctet(record.getIpAdd(), 0) << "."
                      << util.getOctet(record.getIpAdd(), 1) << "."
                      << util.getOctet(record.getIpAdd(), 2) << "."
                      << util.getOctet(record.getIpAdd(), 3)
                      << "/" << record.getPrefix() << std::endl;
        }
    }
}

void Filter::searchByNextHop(TreeNode<RouterRecord> *startNode, int nextHop)
{
    bool found = false;

    std::cout << "Searching for records with next hop: " << nextHop
              << " from " << (startNode->getLevel() == 0 ? "root" : "current") << " node" << std::endl;

    std::function<void(TreeNode<RouterRecord> *)> traverseTree =
        [&](TreeNode<RouterRecord> *node)
    {
        if (!node)
            return;

        if (node->isLeaf() && node->getLevel() == 4)
        {
            if (node->getData().getNextHop() == nextHop)
            {
                if (!found)
                {
                    std::cout << "Records with specified next hop found:" << std::endl;
                    found = true;
                }
                std::cout << util.IPintToString(node->getData().getIpAdd());
                std::cout << "/" << node->getData().getPrefix() << " " << util.IPintToString(node->getData().getNextHop()) << std::endl;
            }
        }

        const auto &children = node->getChilds();
        for (const auto &child : children)
        {
            traverseTree(child.get());
        }
    };

    traverseTree(startNode);

    if (!found)
    {
        std::cout << "No records with the specified next hop found." << std::endl;
    }
}

void Filter::searchByLifetime(TreeNode<RouterRecord> *startNode,
                              hours maxH, minutes maxM, seconds maxS,
                              hours minH, minutes minM, seconds minS)
{
    bool found = false;

    std::cout << "Searching for records with lifetime in specified range"
              << " from " << (startNode->getLevel() == 0 ? "root" : "current") << " node" << std::endl;

    int64_t minTotalSeconds =
        std::chrono::duration_cast<std::chrono::seconds>(minH).count() +
        std::chrono::duration_cast<std::chrono::seconds>(minM).count() +
        minS.count();

    int64_t maxTotalSeconds =
        std::chrono::duration_cast<std::chrono::seconds>(maxH).count() +
        std::chrono::duration_cast<std::chrono::seconds>(maxM).count() +
        maxS.count();

    std::function<void(TreeNode<RouterRecord> *)> traverseTree =
        [&](TreeNode<RouterRecord> *node)
    {
        if (!node)
            return;

        if (node->isLeaf() && node->getLevel() == 4)
        {
            int64_t recordTotalSeconds =
                std::chrono::duration_cast<std::chrono::seconds>(node->getData().getHours()).count() +
                std::chrono::duration_cast<std::chrono::seconds>(node->getData().getMinutes()).count() +
                node->getData().getLifetime().count();

            if (recordTotalSeconds >= minTotalSeconds && recordTotalSeconds <= maxTotalSeconds)
            {
                if (!found)
                {
                    std::cout << "Records with lifetime in specified range found:" << std::endl;
                    found = true;
                }
                std::cout << util.IPintToString(node->getData().getIpAdd());
                std::cout << "/" << node->getData().getPrefix() << " " << util.IPintToString(node->getData().getNextHop()) << std::endl;
                std::cout << " Lifetime: " << recordTotalSeconds << "s" << std::endl;
                std::cout << " Lifetime: " << node->getData().getHours().count() << "h "
                          << node->getData().getMinutes().count() << "m "
                          << node->getData().getLifetime().count() << "s" << std::endl;
                std::cout << std::endl;
            }
        }

        const auto &children = node->getChilds();
        for (const auto &child : children)
        {
            traverseTree(child.get());
        }
    };

    traverseTree(startNode);

    if (!found)
    {
        std::cout << "No records with lifetime in the specified range found." << std::endl;
    }
}