#pragma once

#include "./table.h"
#include "./hashMap.h"

namespace ds::adt
{

    template <typename K, typename T>
    class HashMapAdapter : public Table<K, T>
    {
    private:
        hashMap<K, T> map_;

    public:
        HashMapAdapter(size_t initialCapacity = 16)
            : map_(initialCapacity) {}

        HashMapAdapter(const HashMapAdapter &other)
            : map_(other.map_) {}

        ADT &assign(const ADT &other) override
        {
            auto *otherTable = dynamic_cast<const HashMapAdapter *>(&other);
            if (otherTable != nullptr)
                map_ = otherTable->map_;
            return *this;
        }

        void insert(const K &key, T data) override
        {
            if (contains(key))
            {
                throw std::logic_error("Table already contains element associated with given key!");
            }
            map_.add(key, data);
        }

        bool tryFind(const K &key, T *&data) const override
        {
            if (!map_.contains(key))
            {
                return false;
            }
            data = const_cast<T *>(&const_cast<hashMap<K, T> &>(map_).get(key));
            return true;
        }

        T remove(const K &key) override
        {
            if (!map_.contains(key))
            {
                throw std::out_of_range("No such key!");
            }
            T result = map_.get(key);
            map_.remove(key);
            return result;
        }

        bool contains(const K &key) const
        {
            return map_.contains(key);
        }

        bool equals(const ADT &other) override
        {
            auto *otherTable = dynamic_cast<const HashMapAdapter *>(&other);
            return map_.equals(otherTable->map_);
        }

        size_t size() const override
        {
            return map_.size();
        }

        bool isEmpty() const override
        {
            return map_.empty();
        }

        void clear() override
        {
            map_.clear();
        }

        class HashMapIterator
        {
        private:
            typename hashMap<K, T>::Iterator mapIterator_;

        public:
            HashMapIterator(typename hashMap<K, T>::Iterator iter)
                : mapIterator_(iter) {}

            TableItem<K, T> operator*()
            {
                auto [key, value] = *mapIterator_;
                return {key, value};
            }

            HashMapIterator &operator++()
            {
                ++mapIterator_;
                return *this;
            }

            HashMapIterator operator++(int)
            {
                HashMapIterator tmp = *this;
                ++(*this);
                return tmp;
            }

            bool operator==(const HashMapIterator &other) const
            {
                return mapIterator_ == other.mapIterator_;
            }

            bool operator!=(const HashMapIterator &other) const
            {
                return !(*this == other);
            }
        };

        HashMapIterator begin()
        {
            return HashMapIterator(map_.begin());
        }

        HashMapIterator end()
        {
            return HashMapIterator(map_.end());
        }
    };

} // namespace ds::adt