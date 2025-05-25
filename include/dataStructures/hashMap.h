#pragma once

#include "./myArray.h"

#include <utility>
#include <functional>
#include <stdexcept>

using namespace std;

template <typename Key, typename Value>
class hashMap
{
private:
    struct Pair
    {
        Key key;
        Value value;
        bool occupied;

        Pair() : occupied(false) {}
        Pair(const Key &k, const Value &v) : key(k), value(v), occupied(true) {}
    };

    myArray<Pair> items;
    size_t itemCount;
    float loadFactor = 0.9;

    size_t hash(const Key &key) const
    {
        return std::hash<Key>{}(key) % items.size();
    }

    void rehash()
    {
        myArray<Pair> oldItems = items;
        size_t oldItemSize = oldItems.size();
        auto newItems = myArray<Pair>(oldItemSize * 2);
        items = newItems;
        itemCount = 0;

        for (size_t i = 0; i < oldItems.size(); i++)
        {
            if (oldItems[i].occupied)
            {
                add(oldItems[i].key, oldItems[i].value);
            }
        }
    }

public:
    hashMap(size_t initialCapacity = 16)
        : items(initialCapacity), itemCount(0) {}

    hashMap(const hashMap &other)
        : items(other.items), itemCount(other.itemCount) {}

    ~hashMap()
    {
        clear();
    }

    hashMap &assign(const hashMap &other)
    {
        if (this != &other)
        {
            items = other.items;
            itemCount = other.itemCount;
        }
        return *this;
    }

    void add(const Key &key, const Value &value)
    {
        if ((float)itemCount / items.size() >= loadFactor)
        {
            rehash();
        }

        size_t index = hash(key);
        size_t originalIndex = index;

        do
        {
            if (!items[index].occupied)
            {
                items[index] = Pair(key, value);
                itemCount++;
                return;
            }
            else if (items[index].key == key)
            {
                items[index].value = value;
                return;
            }

            index = (index + 1) % items.size();
        } while (index != originalIndex);
    }

    bool contains(const Key &key) const
    {
        size_t index = hash(key);
        size_t originalIndex = index;

        do
        {
            if (!items[index].occupied)
            {
                return false;
            }
            else if (items[index].key == key)
            {
                return true;
            }

            index = (index + 1) % items.size();
        } while (index != originalIndex);

        return false;
    }

    Value &get(const Key &key)
    {
        size_t index = hash(key);
        size_t originalIndex = index;

        do
        {
            if (items[index].occupied && items[index].key == key)
            {
                return items[index].value;
            }

            index = (index + 1) % items.size();
        } while (index != originalIndex);

        throw out_of_range("Key not found");
    }

    const Value &get(const Key &key) const
    {
        size_t index = hash(key);
        size_t originalIndex = index;

        do
        {
            if (items[index].occupied && items[index].key == key)
            {
                return items[index].value;
            }

            index = (index + 1) % items.size();
        } while (index != originalIndex);

        throw out_of_range("Key not found");
    }

    bool remove(const Key &key)
    {
        size_t index = hash(key);
        size_t originalIndex = index;

        do
        {
            if (!items[index].occupied)
            {
                return false;
            }
            else if (items[index].key == key)
            {
                items[index].occupied = false;
                itemCount--;
                return true;
            }

            index = (index + 1) % items.size();
        } while (index != originalIndex);

        return false;
    }

    size_t size() const
    {
        return itemCount;
    }

    bool equals(const hashMap<Key, Value> &other) const
    {
        if (this == &other)
        {
            return true;
        }

        if (this->size() != other.size())
        {
            return false;
        }

        for (size_t i = 0; i < items.size(); i++)
        {
            if (items[i].occupied)
            {
                if (!other.contains(items[i].key) || other.get(items[i].key) != items[i].value)
                {
                    return false;
                }
            }
        }
        return true;
    }

    bool empty() const
    {
        return itemCount == 0;
    }

    void clear()
    {
        for (size_t i = 0; i < items.size(); i++)
        {
            items[i].occupied = false;
        }
        itemCount = 0;
    }

    class Iterator
    {
    private:
        myArray<Pair> *itemsPtr;
        size_t currentIndex;
        size_t endIndex;

        void findNextOccupied()
        {
            while (currentIndex < endIndex && !(*itemsPtr)[currentIndex].occupied)
            {
                currentIndex++;
            }
        }

    public:
        Iterator(myArray<Pair> *items, size_t index, size_t end)
            : itemsPtr(items), currentIndex(index), endIndex(end)
        {
            findNextOccupied();
        }

        pair<const Key &, Value &> operator*()
        {
            return {(*itemsPtr)[currentIndex].key, (*itemsPtr)[currentIndex].value};
        }

        Iterator &operator++()
        {
            currentIndex++;
            findNextOccupied();
            return *this;
        }

        Iterator operator++(int)
        {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }

        bool operator==(const Iterator &other) const
        {
            return itemsPtr == other.itemsPtr && currentIndex == other.currentIndex;
        }

        bool operator!=(const Iterator &other) const
        {
            return !(*this == other);
        }
    };

    Iterator begin()
    {
        return Iterator(&items, 0, items.size());
    }

    Iterator end()
    {
        return Iterator(&items, items.size(), items.size());
    }
};