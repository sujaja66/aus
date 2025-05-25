#pragma once
#include <iostream>
#include <stdexcept>
#include <utility>

template <typename Value>
class myArray
{
private:
    Value *data;
    size_t capacity;
    size_t size_;

    void reallocate(size_t newCapacity)
    {
        if (newCapacity == 0)
        {
            newCapacity = capacity * 2;
        }
        Value *newData = new Value[newCapacity];

        for (size_t i = 0; i < size_; i++)
        {
            newData[i] = std::move(data[i]);
        }

        delete[] data;

        data = newData;
        capacity = newCapacity;
    }

public:
    myArray() : data(nullptr), capacity(0), size_(0)
    {
        reallocate(2);
    }

    explicit myArray(size_t initialSize) : data(nullptr), capacity(0), size_(0)
    {
        reallocate(initialSize);
        size_ = initialSize;

        for (size_t i = 0; i < size_; i++)
        {
            data[i] = Value();
        }
    }

    myArray(size_t initialSize, const Value &value) : data(nullptr), capacity(0), size_(0)
    {
        reallocate(initialSize);
        size_ = initialSize;

        for (size_t i = 0; i < size_; i++)
        {
            data[i] = value;
        }
    }

    myArray(const myArray<Value> &other) : data(nullptr), capacity(0), size_(0)
    {
        reallocate(other.size_);
        size_ = other.size_;

        for (size_t i = 0; i < size_; i++)
        {
            data[i] = other.data[i];
        }
    }

    myArray(myArray<Value> &&other) noexcept : data(other.data), capacity(other.capacity), size_(other.size_)
    {
        other.data = nullptr;
        other.capacity = 0;
        other.size_ = 0;
    }

    ~myArray()
    {
        delete[] data;
    }

    myArray<Value> &operator=(const myArray<Value> &other)
    {
        if (this != &other)
        {
            reallocate(other.size_);
            size_ = other.size_;

            for (size_t i = 0; i < size_; i++)
            {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    myArray<Value> &operator=(myArray<Value> &&other) noexcept
    {
        if (this != &other)
        {
            delete[] data;

            data = other.data;
            capacity = other.capacity;
            size_ = other.size_;

            other.data = nullptr;
            other.capacity = 0;
            other.size_ = 0;
        }
        return *this;
    }

    Value &operator[](size_t index)
    {
        return data[index];
    }

    const Value &operator[](size_t index) const
    {
        return data[index];
    }

    Value &at(size_t index)
    {
        if (index >= size_)
        {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    const Value &at(size_t index) const
    {
        if (index >= size_)
        {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    Value &front()
    {
        if (size_ == 0)
            throw std::out_of_range("Array is empty");
        return data[0];
    }

    const Value &front() const
    {
        if (size_ == 0)
            throw std::out_of_range("Array is empty");
        return data[0];
    }

    Value &back()
    {
        if (size_ == 0)
            throw std::out_of_range("Array is empty");
        return data[size_ - 1];
    }

    const Value &back() const
    {
        if (size_ == 0)
            throw std::out_of_range("Array is empty");
        return data[size_ - 1];
    }

    Value *data_ptr()
    {
        return data;
    }

    const Value *data_ptr() const
    {
        return data;
    }

    bool empty() const
    {
        return size_ == 0;
    }

    size_t size() const
    {
        return size_;
    }

    size_t max_size() const
    {
        return static_cast<size_t>(-1) / sizeof(Value);
    }

    void reserve(size_t newCapacity)
    {
        if (newCapacity > capacity)
        {
            reallocate(newCapacity);
        }
    }

    size_t get_capacity() const
    {
        return capacity;
    }

    void shrink_to_fit()
    {
        if (size_ < capacity)
        {
            reallocate(size_);
        }
    }

    void clear()
    {
        size_ = 0;
    }

    void push_back(const Value &value)
    {
        while (size_ >= capacity)
        {
            reallocate(capacity * 2);
        }
        data[size_] = value;
        size_++;
    }

    void push_back(Value &&value)
    {
        while (size_ >= capacity)
        {
            reallocate(capacity * 2);
        }
        data[size_] = std::move(value);
        size_++;
    }

    void pop_back()
    {
        if (size_ > 0)
        {
            size_--;
        }
    }

    void resize(size_t newSize)
    {
        if (newSize > capacity)
        {
            reallocate(newSize);
        }

        if (newSize > size_)
        {
            for (size_t i = size_; i < newSize; i++)
            {
                data[i] = Value();
            }
        }

        size_ = newSize;
    }

    void resize(size_t newSize, const Value &value)
    {
        if (newSize > capacity)
        {
            reallocate(newSize);
        }

        if (newSize > size_)
        {
            for (size_t i = size_; i < newSize; i++)
            {
                data[i] = value;
            }
        }

        size_ = newSize;
    }

    void remove(const Value &value)
    {
        for (size_t i = 0; i < size_; i++)
        {
            if (data[i] == value)
            {
                for (size_t j = i; j < size_ - 1; j++)
                {
                    data[j] = std::move(data[j + 1]);
                }
                size_--;
                break;
            }
        }
    }

    bool contains(const Value &value) const
    {
        for (size_t i = 0; i < size_; i++)
        {
            if (data[i] == value)
            {
                return true;
            }
        }
        return false;
    }

    void remove_at(const size_t index)
    {
        if (index >= size_)
        {
            throw std::out_of_range("Index out of range");
        }

        for (size_t i = index; i < size_ - 1; i++)
        {
            data[i] = std::move(data[i + 1]);
        }
        size_--;
    }

    class Iterator
    {
    private:
        Value *ptr;

    public:
        Iterator(Value *p) : ptr(p) {}

        Value &operator*()
        {
            return *ptr;
        }

        const Value &operator*() const
        {
            return *ptr;
        }

        Value *operator->()
        {
            return ptr;
        }

        const Value *operator->() const
        {
            return ptr;
        }

        Iterator &operator++()
        {
            ptr++;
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
            return ptr == other.ptr;
        }

        bool operator!=(const Iterator &other) const
        {
            return ptr != other.ptr;
        }
    };

    class ConstIterator
    {
    private:
        const Value *ptr;

    public:
        ConstIterator(const Value *p) : ptr(p) {}

        const Value &operator*() const
        {
            return *ptr;
        }

        const Value *operator->() const
        {
            return ptr;
        }

        ConstIterator &operator++()
        {
            ptr++;
            return *this;
        }

        ConstIterator operator++(int)
        {
            ConstIterator temp = *this;
            ++(*this);
            return temp;
        }

        bool operator==(const ConstIterator &other) const
        {
            return ptr == other.ptr;
        }

        bool operator!=(const ConstIterator &other) const
        {
            return ptr != other.ptr;
        }
    };

    Iterator begin()
    {
        return Iterator(data);
    }

    Iterator end()
    {
        return Iterator(data + size_);
    }

    ConstIterator begin() const
    {
        return ConstIterator(data);
    }

    ConstIterator end() const
    {
        return ConstIterator(data + size_);
    }

};