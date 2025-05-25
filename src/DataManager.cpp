#include "../include/DataManager.h"
#include "../include/RouterRecord.h"
#include "../include/utils/Utility.h"
#include "../include/utils/Filter.h"
#include "../include/utils/Sorter.h"
#include "../include/dataStructures/Tree.h"
#include "../include/dataStructures/TreeNode.h"
#include "../include/dataStructures/hashMap.h"
#include "../include/utils/RouterRecordComparators.h"

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <functional>
#include <chrono>

myArray<RouterRecord> routerRecords;

DataManager::DataManager() {}

DataManager::~DataManager() {}

void DataManager::read(string &filePath)
{
    this->records = util.readFromFile(filePath);
}

void DataManager::createTree()
{
    if (tree.isEmpty())
    {
        tree = Tree<RouterRecord>();
    }

    for (auto &record : records)
    {
        myArray<int> octets;
        for (size_t i = 0; i < 4; i++)
        {
            octets.push_back(util.getOctet(record.getIpAdd(), i));
        }
        tree.addRecord(record, octets);
    }

    cout << "Tree created successfully!" << endl;
    cout << "Tree size: " << tree.getSize() << endl;
}

void DataManager::createHashMap()
{
    if (records.empty())
    {
        cout << "No records to create a hash map." << endl;
        return;
    }

    int i = 0;
    table.clear();

    for (auto &record : records)
    {
        uint32_t nextHop = record.getNextHop();

        if (table.contains(nextHop))
        {
            auto existingRecords = table.get(nextHop);

            bool recordExists = false;
            for (const auto &existingRecord : existingRecords)
            {
                if (existingRecord.getIpAdd() == record.getIpAdd() &&
                    existingRecord.getPrefix() == record.getPrefix())
                {
                    recordExists = true;
                    break;
                }
            }

            if (!recordExists)
            {
                existingRecords.push_back(record);
                table.add(nextHop, existingRecords);
            }
        }
        else
        {
            myArray<RouterRecord> newRecords;
            newRecords.push_back(record);
            table.add(nextHop, newRecords);
        }
    }

    cout << "Hash map created successfully!" << endl;
    cout << "Hash map size: " << table.size() << " unique next hops" << endl;
}

void DataManager::searchNextHopHashMap(uint32_t nextHop)
{
    if (table.empty())
    {
        cout << "Hash map is empty. Create a hash map first." << endl;
        return;
    }

    try
    {
        auto matchingRecords = table.get(nextHop);

        if (matchingRecords.empty())
        {
            cout << "No records found with next hop: " << nextHop << endl;
            return;
        }

        cout << "Found " << matchingRecords.size() << " records with next hop " << nextHop << ":" << endl;

        if (matchingRecords.size() < 10)
        {

            for (auto &record : matchingRecords)
            {
                cout << "  " << util.IPintToString(record.getIpAdd())
                     << "/" << record.getPrefix()
                     << " Next Hop: " << util.IPintToString(record.getNextHop())
                     << " Lifetime: " << record.getLifetime().count() << "s" << endl;
            }
        }
        else
        {
            cout << "   " << matchingRecords.size() << " records found with next hop " << nextHop << endl
                 << "    To see first 10 records press 1" << endl
                 << "    To see all records press 2" << endl
                 << "    To return to menu press 0" << endl;

            int choice;
            cin >> choice;

            switch (choice)
            {
            case 0:
                return;

            case 1:
                cout << "\nShowing first 10 records with next hop " << nextHop << ":" << endl;
                cout << "-----------------------------------------------------" << endl;

                for (int i = 0; i < 10; i++)
                {
                    cout << "  " << util.IPintToString(matchingRecords[i].getIpAdd())
                         << "/" << matchingRecords[i].getPrefix()
                         << " Next Hop: " << util.IPintToString(matchingRecords[i].getNextHop())
                         << " Lifetime: " << matchingRecords[i].getLifetime().count() << "s" << endl;
                }
                break;
            case 2:
                cout << "\nShowing all " << matchingRecords.size() << " records with next hop " << nextHop << ":" << endl;
                cout << "-----------------------------------------------------" << endl;

                for (auto &record : matchingRecords)
                {
                    cout << "  " << util.IPintToString(record.getIpAdd())
                         << "/" << record.getPrefix()
                         << " Next Hop: " << util.IPintToString(record.getNextHop())
                         << " Lifetime: " << record.getLifetime().count() << "s" << endl;
                }
                break;

            default:
                cout << "Invalid choice. Returning to menu." << endl;
                break;
            }

            cout << "\nPress Enter to continue...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    }
    catch (const std::out_of_range &e)
    {
        cout << "No records found with next hop: " << nextHop << endl;
    }
}

void DataManager::searchNextHopHashMap(string &nextHopStr)
{
    uint32_t nextHop = util.getIPAdd(nextHopStr);
    searchNextHopHashMap(nextHop);
}

void DataManager::searchByIPTree(int ip, int prefix)
{
    filter.searchByIP(tree.getRoot(), ip, prefix);
}

void DataManager::searchByPrefixTree(int prefix)
{
    filter.displayPrefixSearchResults(tree.getRoot(), prefix);
}

void DataManager::searchByNextHopTree(int nextHop)
{
    filter.searchByNextHop(tree.getRoot(), nextHop);
}

void DataManager::searchByLifetimeTree(hours maxH, minutes maxM, seconds maxS, hours minH, minutes minM, seconds minS)
{
    filter.searchByLifetime(tree.getRoot(), maxH, maxM, maxS, minH, minM, minS);
}

void DataManager::searchByIP(int ip, int prefix)
{
    auto match = filter.matchWithAddress(records, ip, prefix);
    cout << "Found " << match.size() << " address(es)." << endl;

    if (match.empty())
    {
        return;
    }

    for (auto record : match)
    {
        cout << "  " << util.getOctet(record.getIpAdd(), 0) << "."
             << util.getOctet(record.getIpAdd(), 1) << "."
             << util.getOctet(record.getIpAdd(), 2) << "."
             << util.getOctet(record.getIpAdd(), 3)
             << "/" << record.getPrefix() << endl;
    }
}

void DataManager::searchByPrefix(int prefix)
{
    bool found = false;

    for (auto &record : records)
    {
        if (record.getPrefix() == prefix)
        {
            if (!found)
            {
                cout << "Records with specified prefix found:" << endl;
                found = true;
            }
            cout << util.IPintToString(record.getIpAdd());
            cout << "/" << record.getPrefix() << " " << record.getNextHop() << endl;
        }
    }

    if (!found)
    {
        cout << "No records with the specified prefix found." << endl;
    }
}

void DataManager::searchByNextHop(int nextHop)
{
    bool found = false;

    for (auto &record : records)
    {
        if (record.getNextHop() == nextHop)
        {
            if (!found)
            {
                cout << "Records with specified next hop found:" << endl;
                found = true;
            }
            cout << util.IPintToString(record.getIpAdd());
            cout << "/" << record.getPrefix() << " " << record.getNextHop() << endl;
        }
    }

    if (!found)
    {
        cout << "No records with the specified next hop found." << endl;
    }
}

void DataManager::searchByLifetime(hours maxH, minutes maxM, seconds maxS, hours minH, minutes minM, seconds minS)
{
    bool found = false;

    auto maxTotalSeconds = std::chrono::duration_cast<seconds>(maxH + maxM + maxS).count();
    auto minTotalSeconds = std::chrono::duration_cast<seconds>(minH + minM + minS).count();

    for (auto &record : records)
    {
        auto recordLifetime = record.getLifetime().count();

        if (recordLifetime >= minTotalSeconds && recordLifetime <= maxTotalSeconds)
        {
            if (!found)
            {
                cout << "Records with lifetime in specified range found:" << endl;
                found = true;
            }
            cout << util.IPintToString(record.getIpAdd());
            cout << "/" << record.getPrefix() << " " << record.getNextHop() << endl;
        }
    }

    if (!found)
    {
        cout << "No records with lifetime in the specified range found." << endl;
    }
}

void DataManager::filterByIPFromNode(int ip, int prefix)
{
    filter.searchByIP(tree.getCurent(), ip, prefix);
}

void DataManager::filterByPrefixFromNode(int prefix)
{
    filter.displayPrefixSearchResults(tree.getCurent(), prefix);
}

void DataManager::filterByNextHopFromNode(int nextHop)
{
    filter.searchByNextHop(tree.getCurent(), nextHop);
}

void DataManager::filterByLifetimeFromNode(hours maxH, minutes maxM, seconds maxS, hours minH, minutes minM, seconds minS)
{
    filter.searchByLifetime(tree.getCurent(), maxH, maxM, maxS, minH, minM, minS);
}

void DataManager::printTreePreOrder()
{
    std::cout << "Pre-order traversal of the tree:" << std::endl;

    std::function<void(TreeNode<RouterRecord> *, int)> traverse =
        [&](TreeNode<RouterRecord> *node, int depth)
    {
        if (!node)
            return;

        for (int i = 0; i < depth; i++)
            std::cout << "  ";

        std::cout << "Level: " << node->getLevel() << ", Octet: " << node->getOctet();

        if (node->isLeaf() && node->getLevel() == 4)
        {
            std::cout << ", Data: " << endl
                      << "    ";
            cout << util.IPintToString(node->getData().getIpAdd());
            cout << "/" << node->getData().getPrefix() << " " << node->getData().getNextHop() << endl;
        }

        std::cout << std::endl;

        const auto &children = node->getChilds();
        for (const auto &child : children)
        {
            traverse(child.get(), depth + 1);
        }
    };

    traverse(tree.getRoot(), 0);
}

void DataManager::printChildInfo(int childIndex)
{
    auto current = tree.getCurent();
    const auto &children = current->getChilds();

    if (childIndex < 0 || childIndex >= children.size())
    {
        cout << "Invalid child index" << endl;
        return;
    }

    auto childNode = children[childIndex].get();

    cout << "Child Index: " << childIndex << ", Octet: " << childNode->getOctet()
         << ", Children: " << childNode->getChilds().size();

    if (childNode->isLeaf() && childNode->getLevel() == 4)
    {
        RouterRecord record = childNode->getData();
        cout << ", Leaf Data - IP: " << util.getOctet(record.getIpAdd(), 0) << "."
             << util.getOctet(record.getIpAdd(), 1) << "."
             << util.getOctet(record.getIpAdd(), 2) << "."
             << util.getOctet(record.getIpAdd(), 3)
             << "/" << record.getPrefix()
             << " Next Hop: " << record.getNextHop()
             << " Lifetime: " << record.getLifetime().count() << "s";
    }

    cout << endl;
}

void DataManager::printTreeCureentNode()
{
    std::cout << "Subtree from current node:" << std::endl;

    std::function<void(TreeNode<RouterRecord> *, int)> traverse =
        [&](TreeNode<RouterRecord> *node, int depth)
    {
        if (!node)
            return;

        for (int i = 0; i < depth; i++)
            std::cout << "  ";

        std::cout << "Level: " << node->getLevel() << ", Octet: " << node->getOctet();

        if (node->isLeaf() && node->getLevel() == 4)
        {
            std::cout << ", Data: " << endl
                      << "    ";
            cout << util.IPintToString(node->getData().getIpAdd());
            cout << "/" << node->getData().getPrefix() << " " << node->getData().getNextHop() << endl;
        }

        std::cout << std::endl;

        const auto &children = node->getChilds();
        for (const auto &child : children)
        {
            traverse(child.get(), depth + 1);
        }
    };

    traverse(tree.getCurent(), 0);
}

void DataManager::printCurrentNode()
{
    auto current = tree.getCurent();

    cout << "\nCurrent Node Details:" << endl;
    cout << "  Level: " << current->getLevel() << endl;
    cout << "  Octet: " << current->getOctet() << endl;

    if (current->isLeaf() && current->getLevel() == 4)
    {
        cout << util.IPintToString(current->getData().getIpAdd());
        cout << "/" << current->getData().getPrefix() << " " << current->getData().getNextHop() << endl;
    }

    int childCount = current->childCount();
    cout << "  Child Count: " << childCount << endl;

    if (childCount > 0)
    {
        cout << "  Children: ";
        const auto &children = current->getChilds();
        for (size_t i = 0; i < children.size(); i++)
        {
            cout << children[i]->getOctet();
            if (i < children.size() - 1)
            {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

void DataManager::moveUp()
{
    auto current = tree.getCurent();
    auto parent = current->getParent();

    if (parent)
    {
        if (current == tree.getRoot())
        {
            std::cout << "Already at the root node." << std::endl;
            return;
        }

        std::function<TreeNode<RouterRecord> *(TreeNode<RouterRecord> *, TreeNode<RouterRecord> *)> findParent =
            [&](TreeNode<RouterRecord> *node, TreeNode<RouterRecord> *targetParent) -> TreeNode<RouterRecord> *
        {
            if (!node)
                return nullptr;

            if (node == targetParent)
            {
                return node;
            }

            const auto &children = node->getChilds();
            for (const auto &child : children)
            {
                auto result = findParent(child.get(), targetParent);
                if (result)
                    return result;
            }

            return nullptr;
        };

        auto parentPtr = findParent(tree.getRoot(), parent);
        if (parentPtr)
        {
            tree.setCurent(parentPtr);
            std::cout << "Moved up to parent node at level " << parentPtr->getLevel() << std::endl;
        }
        else
        {
            std::cout << "Error: Parent node not found in tree" << std::endl;
        }
    }
    else
    {
        std::cout << "Already at the root node." << std::endl;
    }
}

int DataManager::childCount()
{
    return tree.getCurent()->childCount();
}

void DataManager::moveDown(size_t childIndex)
{
    auto current = tree.getCurent();
    const auto &children = current->getChilds();

    if (!children.empty() && childIndex < children.size())
    {
        tree.setCurent(children[childIndex].get());
        std::cout << "Moved down to child node at level " << children[childIndex]->getLevel() << std::endl;
    }
    else
    {
        std::cout << "No child node available at index " << childIndex << std::endl;
    }
}

void DataManager::printTree()
{
    std::cout << "Complete Tree Structure:" << std::endl;
    printTreeNode(tree.getRoot(), 0);
}

void DataManager::printTreeNode(TreeNode<RouterRecord> *node, int level)
{
    if (!node)
        return;

    std::string indent = "";
    for (int i = 0; i < level; i++)
    {
        indent += "    ";
    }

    std::cout << indent << "Level: " << node->getLevel() << ", Octet: " << node->getOctet();

    if (node->isLeaf() && node->getLevel() == 4)
    {
        std::cout << ", Data: " << "    ";
        cout << util.IPintToString(node->getData().getIpAdd());
        cout << "/" << node->getData().getPrefix() << " " << node->getData().getNextHop() << endl;
    }

    std::cout << std::endl;

    const auto &children = node->getChilds();
    for (const auto &child : children)
    {
        printTreeNode(child.get(), level + 1);
    }
}

myArray<RouterRecord> DataManager::getSequentialDataFromCurrentNode()
{
    return getSequentialDataFromNode(tree.getCurent());
}

myArray<RouterRecord> DataManager::getSequentialDataFromNode(TreeNode<RouterRecord> *node)
{
    myArray<RouterRecord> sequentialData;

    if (!node)
        return sequentialData;

    std::function<void(TreeNode<RouterRecord> *)> collectData =
        [&](TreeNode<RouterRecord> *currentNode)
    {
        if (!currentNode)
            return;

        if (currentNode->isLeaf() && currentNode->getLevel() == 4)
        {
            sequentialData.push_back(currentNode->getData());
        }

        const auto &children = currentNode->getChilds();
        for (const auto &child : children)
        {
            collectData(child.get());
        }
    };

    collectData(node);
    return sequentialData;
}

void DataManager::sortRecordsByPrefix()
{
    if (records.empty())
    {
        cout << "No records to sort." << endl;
        return;
    }

    myArray<RouterRecord> recordsCopy;
    for (const auto &record : records)
    {
        recordsCopy.push_back(record);
    }

    UniversalSorter<RouterRecord> sorter;
    auto prefixComparator = RouterRecordComparators::comparePrefix();

    cout << "Sorting " << recordsCopy.size() << " records by prefix..." << endl;

    auto sortTime = sorter.measureSortTime(recordsCopy, prefixComparator);

    cout << "Sorting completed in " << sortTime << " microseconds." << endl;

    if (recordsCopy.size() <= 20)
    {
        SortingResultsDisplay::displayPrefixSorted(recordsCopy);
    }
    else
    {
        cout << "Too many records to display all. Showing first 20:" << endl;
        myArray<RouterRecord> subset;
        for (int i = 0; i < 20; i++)
        {
            subset.push_back(recordsCopy[i]);
        }
        SortingResultsDisplay::displayPrefixSorted(subset);
        cout << "\n... and " << (recordsCopy.size() - 20) << " more records." << endl;
    }
}

void DataManager::sortRecordsByTime()
{
    if (records.empty())
    {
        cout << "No records to sort." << endl;
        return;
    }

    myArray<RouterRecord> recordsCopy;
    for (const auto &record : records)
    {
        recordsCopy.push_back(record);
    }

    UniversalSorter<RouterRecord> sorter;
    auto timeComparator = RouterRecordComparators::compareTime();

    cout << "Sorting " << recordsCopy.size() << " records by lifetime..." << endl;

    auto sortTime = sorter.measureSortTime(recordsCopy, timeComparator);

    cout << "Sorting completed in " << sortTime << " microseconds." << endl;

    if (recordsCopy.size() <= 20)
    {
        SortingResultsDisplay::displayTimeSorted(recordsCopy);
    }
    else
    {
        cout << "Too many records to display all. Showing first 20:" << endl;
        myArray<RouterRecord> subset;
        for (int i = 0; i < 20; i++)
        {
            subset.push_back(recordsCopy[i]);
        }
        SortingResultsDisplay::displayTimeSorted(subset);
        cout << "\n... and " << (recordsCopy.size() - 20) << " more records." << endl;
    }
}

void DataManager::sortCurrentNodeByPrefix()
{
    myArray<RouterRecord> nodeData = getSequentialDataFromCurrentNode();

    if (nodeData.empty())
    {
        cout << "No records found in current node subtree." << endl;
        return;
    }

    UniversalSorter<RouterRecord> sorter;
    auto prefixComparator = RouterRecordComparators::comparePrefix();

    cout << "Sorting " << nodeData.size() << " records from current node by prefix..." << endl;

    auto sortTime = sorter.measureSortTime(nodeData, prefixComparator);

    cout << "Sorting completed in " << sortTime << " microseconds." << endl;

    SortingResultsDisplay::displayPrefixSorted(nodeData);
}

void DataManager::sortCurrentNodeByTime()
{
    myArray<RouterRecord> nodeData = getSequentialDataFromCurrentNode();

    if (nodeData.empty())
    {
        cout << "No records found in current node subtree." << endl;
        return;
    }

    UniversalSorter<RouterRecord> sorter;
    auto timeComparator = RouterRecordComparators::compareTime();

    cout << "Sorting " << nodeData.size() << " records from current node by lifetime..." << endl;

    auto sortTime = sorter.measureSortTime(nodeData, timeComparator);

    cout << "Sorting completed in " << sortTime << " microseconds." << endl;

    SortingResultsDisplay::displayTimeSorted(nodeData);
}

void DataManager::saveSortedRecordsByPrefix(const string &filename)
{
    if (records.empty())
    {
        cout << "No records to sort and save." << endl;
        return;
    }

    myArray<RouterRecord> recordsCopy;
    for (const auto &record : records)
    {
        recordsCopy.push_back(record);
    }

    UniversalSorter<RouterRecord> sorter;
    auto prefixComparator = RouterRecordComparators::comparePrefix();

    cout << "Sorting " << recordsCopy.size() << " records by prefix..." << endl;
    auto sortTime = sorter.measureSortTime(recordsCopy, prefixComparator);
    cout << "Sorting completed in " << sortTime << " microseconds." << endl;

    string outputFilename = generateFileName(filename, "prefix");
    saveRecordsToFile(recordsCopy, outputFilename, "Prefix");

    cout << "Records saved to: " << outputFilename << endl;
}

void DataManager::saveSortedRecordsByTime(const string &filename)
{
    if (records.empty())
    {
        cout << "No records to sort and save." << endl;
        return;
    }

    myArray<RouterRecord> recordsCopy;
    for (const auto &record : records)
    {
        recordsCopy.push_back(record);
    }

    UniversalSorter<RouterRecord> sorter;
    auto timeComparator = RouterRecordComparators::compareTime();

    cout << "Sorting " << recordsCopy.size() << " records by lifetime..." << endl;
    auto sortTime = sorter.measureSortTime(recordsCopy, timeComparator);
    cout << "Sorting completed in " << sortTime << " microseconds." << endl;

    string outputFilename = generateFileName(filename, "time");
    saveRecordsToFile(recordsCopy, outputFilename, "Lifetime");

    cout << "Records saved to: " << outputFilename << endl;
}

void DataManager::saveSortedCurrentNodeByPrefix(const string &filename)
{
    myArray<RouterRecord> nodeData = getSequentialDataFromCurrentNode();

    if (nodeData.empty())
    {
        cout << "No records found in current node subtree." << endl;
        return;
    }

    UniversalSorter<RouterRecord> sorter;
    auto prefixComparator = RouterRecordComparators::comparePrefix();

    cout << "Sorting " << nodeData.size() << " records from current node by prefix..." << endl;
    auto sortTime = sorter.measureSortTime(nodeData, prefixComparator);
    cout << "Sorting completed in " << sortTime << " microseconds." << endl;

    string outputFilename = generateFileName(filename, "node_prefix");
    saveRecordsToFile(nodeData, outputFilename, "Node Prefix");

    cout << "Records saved to: " << outputFilename << endl;
}

void DataManager::saveSortedCurrentNodeByTime(const string &filename)
{
    myArray<RouterRecord> nodeData = getSequentialDataFromCurrentNode();

    if (nodeData.empty())
    {
        cout << "No records found in current node subtree." << endl;
        return;
    }

    UniversalSorter<RouterRecord> sorter;
    auto timeComparator = RouterRecordComparators::compareTime();

    cout << "Sorting " << nodeData.size() << " records from current node by lifetime..." << endl;
    auto sortTime = sorter.measureSortTime(nodeData, timeComparator);
    cout << "Sorting completed in " << sortTime << " microseconds." << endl;

    string outputFilename = generateFileName(filename, "node_time");
    saveRecordsToFile(nodeData, outputFilename, "Node Lifetime");

    cout << "Records saved to: " << outputFilename << endl;
}

void DataManager::saveRecordsToFile(const myArray<RouterRecord> &records, const string &filename, const string &sortType)
{
    ofstream outFile(filename);
    if (!outFile.is_open())
    {
        cout << "Error: Could not create output file: " << filename << endl;
        return;
    }

    auto now = chrono::system_clock::now();
    auto time_t = chrono::system_clock::to_time_t(now);

    outFile << "# Router Records - Sorted by " << sortType << endl;
    outFile << "# Generated: " << ctime(&time_t);
    outFile << "# Total records: " << records.size() << endl;
    outFile << "# Format: IP_ADDRESS/PREFIX,NEXT_HOP,LIFETIME_SECONDS,NETWORK_ADDRESS" << endl;
    outFile << "#" << endl;

    for (size_t i = 0; i < records.size(); i++)
    {
        const auto &record = records[i];

        uint32_t prefix = record.getPrefix();
        uint32_t mask = (prefix == 0) ? 0 : (0xFFFFFFFF << (32 - prefix));
        uint32_t network = record.getIpAdd() & mask;

        outFile << util.IPintToString(record.getIpAdd()) << "/" << record.getPrefix()
                << "," << util.IPintToString(record.getNextHop())
                << "," << record.getLifetime().count()
                << "," << util.IPintToString(network)
                << endl;
    }

    outFile.close();
    cout << "Successfully saved " << records.size() << " records." << endl;
}

string DataManager::generateFileName(const string &baseFilename, const string &sortType)
{
    auto now = chrono::system_clock::now();
    auto time_t = chrono::system_clock::to_time_t(now);
    auto tm = *localtime(&time_t);

    stringstream ss;
    ss << baseFilename << "_" << sortType << "_"
       << (tm.tm_year + 1900)
       << setfill('0') << setw(2) << (tm.tm_mon + 1)
       << setfill('0') << setw(2) << tm.tm_mday << "_"
       << setfill('0') << setw(2) << tm.tm_hour
       << setfill('0') << setw(2) << tm.tm_min
       << setfill('0') << setw(2) << tm.tm_sec
       << ".csv";

    return ss.str();
}