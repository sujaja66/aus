#include "../include/DataManager.h"
#include "../include/utils/Utility.h"
#include "../include/utils/Filter.h"
#include "../include/RouterRecord.h"
#include "../include/dataStructures/TreeNode.h"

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


void DataManager::searchByIPTree(int ip, int prefix)
{
    myArray<int> octets;
    for (size_t i = 0; i < 4; i++)
    {
        octets.push_back(util.getOctet(ip, i));
    }

    myArray<std::shared_ptr<TreeNode<RouterRecord>>> oldMatch;
    oldMatch.push_back(tree.getRoot());
    myArray<std::shared_ptr<TreeNode<RouterRecord>>> newMatch;

    int prefix_ = (prefix > 8) ? 8 : prefix;

    for (int i = 0; i < 4; i++)
    {
        for (auto node : oldMatch)
        {
            for (auto child : node->getChilds())
            {
                if (util.compareOctets(child->getOctet(), octets[i], prefix_))
                {
                    newMatch.push_back(child);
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
        cout << "No matching records found." << endl;
        return;
    }

    cout << "Found " << newMatch.size() << " matching record(s):" << endl;
    for (auto node : newMatch)
    {
        RouterRecord record = node->getData();
        cout << util.IPintToString(record.getIpAdd());
        cout << "/" << record.getPrefix() << " " << record.getNextHop() << endl;
    }
}

void DataManager::searchByPrefixTree(int prefix)
{
    std::cout << "Searching for records with prefix: " << prefix << std::endl;

    myArray<RouterRecord> results = searchByPrefix(tree.getRoot(), prefix);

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

myArray<RouterRecord> DataManager::searchByPrefix(std::shared_ptr<TreeNode<RouterRecord>> node, int prefix)
{
    myArray<RouterRecord> results;

    // Check if node is null
    if (!node)
    {
        return results;
    }

    // Check if it's a leaf node at level 4
    if (node->isLeaf() && node->getLevel() == 4)
    {
        // If the prefix matches, add the record to results
        if (node->getData().getPrefix() == prefix)
        {
            results.push_back(node->getData());
        }
        return results;
    }

    // If not a leaf, recursively search all children
    for (auto &child : node->getChilds())
    {
        // Get results from this child
        myArray<RouterRecord> childResults = searchByPrefix(child, prefix);

        // Add child results to our results
        for (size_t i = 0; i < childResults.size(); i++)
        {
            results.push_back(childResults[i]);
        }
    }

    return results;
}

void DataManager::searchByNextHopTree(int nextHop)
{
    bool found = false;

    // Need to traverse the entire tree to find nodes with matching next hop
    std::function<void(std::shared_ptr<TreeNode<RouterRecord>>)> traverseTree =
        [&](std::shared_ptr<TreeNode<RouterRecord>> node)
    {
        if (!node)
            return;

        // Check if this is a leaf node with data
        if (node->isLeaf() && node->getLevel() == 4)
        {
            if (node->getData().getNextHop() == nextHop)
            {
                if (!found)
                {
                    cout << "Records with specified next hop found in tree:" << endl;
                    found = true;
                }
                cout << util.IPintToString(node->getData().getIpAdd());
                cout << "/" << node->getData().getPrefix() << " " << node->getData().getNextHop() << endl;
            }
        }

        // Recursively check all children
        for (auto &child : node->getChilds())
        {
            traverseTree(child);
        }
    };

    traverseTree(tree.getRoot());

    if (!found)
    {
        cout << "No records with the specified next hop found in tree." << endl;
    }
}

void DataManager::searchByLifetimeTree(hours maxH, minutes maxM, seconds maxS, hours minH, minutes minM, seconds minS)
{
    bool found = false;

    // Convert min and max times to seconds for easier comparison
    int64_t minTotalSeconds =
        std::chrono::duration_cast<std::chrono::seconds>(minH).count() +
        std::chrono::duration_cast<std::chrono::seconds>(minM).count() +
        minS.count();

    int64_t maxTotalSeconds =
        std::chrono::duration_cast<std::chrono::seconds>(maxH).count() +
        std::chrono::duration_cast<std::chrono::seconds>(maxM).count() +
        maxS.count();

    // Traverse the entire tree to find nodes with matching lifetime
    std::function<void(std::shared_ptr<TreeNode<RouterRecord>>)> traverseTree =
        [&](std::shared_ptr<TreeNode<RouterRecord>> node)
    {
        if (!node)
            return;

        // Check if this is a leaf node with data
        if (node->isLeaf() && node->getLevel() == 4)
        {
            // Get total seconds from the record's lifetime components
            int64_t recordTotalSeconds =
                std::chrono::duration_cast<std::chrono::seconds>(node->getData().getHours()).count() +
                std::chrono::duration_cast<std::chrono::seconds>(node->getData().getMinutes()).count() +
                node->getData().getLifetime().count();

            // Check if the record's lifetime is within the specified range
            if (recordTotalSeconds >= minTotalSeconds && recordTotalSeconds <= maxTotalSeconds)
            {
                if (!found)
                {
                    cout << "Records with lifetime in specified range found in tree:" << endl;
                    found = true;
                }
                cout << util.IPintToString(node->getData().getIpAdd());
                cout << "/" << node->getData().getPrefix() << " " << node->getData().getNextHop() << endl;
            }
        }

        // Recursively check all children
        for (auto &child : node->getChilds())
        {
            traverseTree(child);
        }
    };

    traverseTree(tree.getRoot());

    if (!found)
    {
        cout << "No records with lifetime in the specified range found in tree." << endl;
    }
}

// ============================
// Search Methods - Array Based
// ============================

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

    // Calculate total seconds for min and max time
    auto maxTotalSeconds = std::chrono::duration_cast<seconds>(maxH + maxM + maxS).count();
    auto minTotalSeconds = std::chrono::duration_cast<seconds>(minH + minM + minS).count();

    for (auto &record : records)
    {
        // Get the lifetime in seconds for comparison
        auto recordLifetime = record.getLifetime().count();

        // Check if the record's lifetime falls within the specified range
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

// ============================
// New Filter Methods - From Current Node
// ============================

void DataManager::filterByIPFromNode(int ip, int prefix)
{
    cout << "Filtering by IP from current node:" << endl;

    myArray<int> octets;
    for (size_t i = 0; i < 4; i++)
    {
        octets.push_back(util.getOctet(ip, i));
    }

    myArray<std::shared_ptr<TreeNode<RouterRecord>>> oldMatch;
    oldMatch.push_back(tree.getCurent()); // Start from current node instead of root
    myArray<std::shared_ptr<TreeNode<RouterRecord>>> newMatch;

    // Calculate the starting level based on current node
    int startLevel = tree.getCurent()->getLevel();
    int prefix_ = prefix - startLevel * 8;
    if (prefix_ < 0)
        prefix_ = 0;
    if (prefix_ > 8)
        prefix_ = 8;

    for (int i = startLevel; i < 4; i++)
    {
        for (auto node : oldMatch)
        {
            for (auto child : node->getChilds())
            {
                if (util.compareOctets(child->getOctet(), octets[i], prefix_))
                {
                    newMatch.push_back(child);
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
        cout << "No matching records found from current node." << endl;
        return;
    }

    cout << "Found " << newMatch.size() << " matching record(s) from current node:" << endl;
    for (auto node : newMatch)
    {
        RouterRecord record = node->getData();
        cout << util.IPintToString(record.getIpAdd());
        cout << "/" << record.getPrefix() << " " << record.getNextHop() << endl;
    }
}

void DataManager::filterByPrefixFromNode(int prefix)
{
    std::cout << "Filtering by prefix " << prefix << " from current node:" << std::endl;

    myArray<RouterRecord> results = searchByPrefix(tree.getCurent(), prefix);

    if (results.empty())
    {
        std::cout << "No records found with prefix " << prefix << " from current node." << std::endl;
    }
    else
    {
        std::cout << "Found " << results.size() << " records with prefix " << prefix << " from current node:" << std::endl;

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

void DataManager::filterByNextHopFromNode(int nextHop)
{
    bool found = false;

    std::cout << "Filtering by next hop " << nextHop << " from current node:" << std::endl;

    // Need to traverse the tree from current node to find nodes with matching next hop
    std::function<void(std::shared_ptr<TreeNode<RouterRecord>>)> traverseTree =
        [&](std::shared_ptr<TreeNode<RouterRecord>> node)
    {
        if (!node)
            return;

        // Check if this is a leaf node with data
        if (node->isLeaf() && node->getLevel() == 4)
        {
            if (node->getData().getNextHop() == nextHop)
            {
                if (!found)
                {
                    cout << "Records with specified next hop found from current node:" << endl;
                    found = true;
                }
                cout << util.IPintToString(node->getData().getIpAdd());
                cout << "/" << node->getData().getPrefix() << " " << node->getData().getNextHop() << endl;
            }
        }

        // Recursively check all children
        for (auto &child : node->getChilds())
        {
            traverseTree(child);
        }
    };

    traverseTree(tree.getCurent()); // Start from current node instead of root

    if (!found)
    {
        cout << "No records with the specified next hop found from current node." << endl;
    }
}

void DataManager::filterByLifetimeFromNode(hours maxH, minutes maxM, seconds maxS, hours minH, minutes minM, seconds minS)
{
    bool found = false;

    std::cout << "Filtering by lifetime from current node:" << std::endl;

    // Convert min and max times to seconds for easier comparison
    int64_t minTotalSeconds =
        std::chrono::duration_cast<std::chrono::seconds>(minH).count() +
        std::chrono::duration_cast<std::chrono::seconds>(minM).count() +
        minS.count();

    int64_t maxTotalSeconds =
        std::chrono::duration_cast<std::chrono::seconds>(maxH).count() +
        std::chrono::duration_cast<std::chrono::seconds>(maxM).count() +
        maxS.count();

    // Traverse the tree from current node to find nodes with matching lifetime
    std::function<void(std::shared_ptr<TreeNode<RouterRecord>>)> traverseTree =
        [&](std::shared_ptr<TreeNode<RouterRecord>> node)
    {
        if (!node)
            return;

        // Check if this is a leaf node with data
        if (node->isLeaf() && node->getLevel() == 4)
        {
            // Get total seconds from the record's lifetime components
            int64_t recordTotalSeconds =
                std::chrono::duration_cast<std::chrono::seconds>(node->getData().getHours()).count() +
                std::chrono::duration_cast<std::chrono::seconds>(node->getData().getMinutes()).count() +
                node->getData().getLifetime().count();

            // Check if the record's lifetime is within the specified range
            if (recordTotalSeconds >= minTotalSeconds && recordTotalSeconds <= maxTotalSeconds)
            {
                if (!found)
                {
                    cout << "Records with lifetime in specified range found from current node:" << endl;
                    found = true;
                }
                cout << util.IPintToString(node->getData().getIpAdd());
                cout << "/" << node->getData().getPrefix() << " " << node->getData().getNextHop() << endl;
            }
        }

        // Recursively check all children
        for (auto &child : node->getChilds())
        {
            traverseTree(child);
        }
    };

    traverseTree(tree.getCurent()); // Start from current node instead of root

    if (!found)
    {
        cout << "No records with lifetime in the specified range found from current node." << endl;
    }
}

// ============================
// Tree Navigation and Display Methods
// ============================

void DataManager::printTreePreOrder()
{
    std::cout << "Pre-order traversal of the tree:" << std::endl;

    std::function<void(std::shared_ptr<TreeNode<RouterRecord>>, int)> traverse =
        [&](std::shared_ptr<TreeNode<RouterRecord>> node, int depth)
    {
        if (!node)
            return;

        // Print the current node with indentation based on depth
        for (int i = 0; i < depth; i++)
            std::cout << "  ";

        std::cout << "Level: " << node->getLevel() << ", Octet: " << node->getOctet();

        if (node->isLeaf() && node->getLevel() == 4)
        {
            std::cout << ", Data: " << endl << "    ";
            cout << util.IPintToString(node->getData().getIpAdd());
            cout << "/" << node->getData().getPrefix() << " " << node->getData().getNextHop() << endl;
        }

        std::cout << std::endl;

        // Recursively process all children
        for (auto &child : node->getChilds())
        {
            traverse(child, depth + 1);
        }
    };

    traverse(tree.getRoot(), 0);
}

void DataManager::printChildInfo(int childIndex)
{
    // Get the current node and its children
    auto current = tree.getCurent();
    auto children = current->getChilds();

    if (childIndex < 0 || childIndex >= children.size())
    {
        cout << "Invalid child index" << endl;
        return;
    }

    auto childNode = children[childIndex];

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

    std::function<void(std::shared_ptr<TreeNode<RouterRecord>>, int)> traverse =
        [&](std::shared_ptr<TreeNode<RouterRecord>> node, int depth)
    {
        if (!node)
            return;

        // Print the current node with indentation based on depth
        for (int i = 0; i < depth; i++)
            std::cout << "  ";

        std::cout << "Level: " << node->getLevel() << ", Octet: " << node->getOctet();

        if (node->isLeaf() && node->getLevel() == 4)
        {
            std::cout << ", Data: " << endl << "    ";
            cout << util.IPintToString(node->getData().getIpAdd());
            cout << "/" << node->getData().getPrefix() << " " << node->getData().getNextHop() << endl;
        }

        std::cout << std::endl;

        // Recursively process all children
        for (auto &child : node->getChilds())
        {
            traverse(child, depth + 1);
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

    // If it's a leaf node at level 4, print its data
    if (current->isLeaf() && current->getLevel() == 4)
    {
        cout << util.IPintToString(current->getData().getIpAdd());
        cout << "/" << current->getData().getPrefix() << " " << current->getData().getNextHop() << endl;
    }

    // Print information about children
    int childCount = current->childCount();
    cout << "  Child Count: " << childCount << endl;

    if (childCount > 0)
    {
        cout << "  Children: ";
        auto children = current->getChilds();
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
        // Find the shared_ptr for the parent node
        if (current == tree.getRoot())
        {
            std::cout << "Already at the root node." << std::endl;
            return;
        }

        // Find the parent node in the tree
        std::function<std::shared_ptr<TreeNode<RouterRecord>>(std::shared_ptr<TreeNode<RouterRecord>>, TreeNode<RouterRecord> *)> findParent =
            [&](std::shared_ptr<TreeNode<RouterRecord>> node, TreeNode<RouterRecord> *targetParent) -> std::shared_ptr<TreeNode<RouterRecord>>
        {
            if (!node)
                return nullptr;

            if (node.get() == targetParent)
            {
                return node;
            }

            for (auto &child : node->getChilds())
            {
                auto result = findParent(child, targetParent);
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
    auto children = current->getChilds();

    if (!children.empty() && childIndex < children.size())
    {
        tree.setCurent(children[childIndex]);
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

void DataManager::printTreeNode(std::shared_ptr<TreeNode<RouterRecord>> node, int level)
{
    if (!node)
        return;

    // Create indentation based on level
    std::string indent = "";
    for (int i = 0; i < level; i++)
    {
        indent += "    ";
    }

    // Print node information with appropriate indentation
    std::cout << indent << "Level: " << node->getLevel() << ", Octet: " << node->getOctet();

    // If this is a leaf node at level 4, also print its data
    if (node->isLeaf() && node->getLevel() == 4)
    {
        std::cout << ", Data: " << "    ";
        cout << util.IPintToString(node->getData().getIpAdd());
        cout << "/" << node->getData().getPrefix() << " " << node->getData().getNextHop() << endl;
    }

    std::cout << std::endl;

    // Recursively print all children
    for (auto &child : node->getChilds())
    {
        printTreeNode(child, level + 1);
    }
}