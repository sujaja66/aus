#pragma once
#include <iostream>
#include <stdexcept>

template <typename T>
class myArray
{
public:
    // Add these typedefs to be STL-compatible
    using value_type = T;
    using reference = T &;
    using const_reference = const T &;
    using size_type = size_t;
    using difference_type = std::ptrdiff_t;

private:
    T *data;
    size_t capacity;
    size_t size_;

    void reallocate(size_t newCapacity)
    {
        T *newData = new T[newCapacity];

        for (size_t i = 0; i < size_; i++)
        {
            newData[i] = data[i];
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
            data[i] = T();
        }
    }

    myArray(size_t initialSize, const T &value) : data(nullptr), capacity(0), size_(0)
    {
        reallocate(initialSize);
        size_ = initialSize;

        for (size_t i = 0; i < size_; i++)
        {
            data[i] = value;
        }
    }

    myArray(const myArray<T> &other) : data(nullptr), capacity(0), size_(0)
    {
        reallocate(other.size_);
        size_ = other.size_;

        for (size_t i = 0; i < size_; i++)
        {
            data[i] = other.data[i];
        }
    }

    ~myArray()
    {
        delete[] data;
    }

    myArray<T> &operator=(const myArray<T> &other)
    {
        if (this != &other)
        {
            delete[] data;
            data = nullptr;

            reallocate(other.size_);
            size_ = other.size_;

            for (size_t i = 0; i < size_; i++)
            {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    T &operator[](size_t index)
    {
        return data[index];
    }

    const T &operator[](size_t index) const
    {
        return data[index];
    }

    T &at(size_t index)
    {
        if (index >= size_)
        {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    const T &at(size_t index) const
    {
        if (index >= size_)
        {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    T &front()
    {
        if (size_ == 0)
            throw std::out_of_range("Array is empty");
        return data[0];
    }

    const T &front() const
    {
        if (size_ == 0)
            throw std::out_of_range("Array is empty");
        return data[0];
    }

    T &back()
    {
        if (size_ == 0)
            throw std::out_of_range("Array is empty");
        return data[size_ - 1];
    }

    const T &back() const
    {
        if (size_ == 0)
            throw std::out_of_range("Array is empty");
        return data[size_ - 1];
    }

    T *data_ptr()
    {
        return data;
    }

    const T *data_ptr() const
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
        return static_cast<size_t>(-1) / sizeof(T);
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

    void push_back(const T &value)
    {
        if (size_ >= capacity)
        {
            reallocate(capacity * 2);
        }
        data[size_] = value;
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
                data[i] = T();
            }
        }

        size_ = newSize;
    }

    void resize(size_t newSize, const T &value)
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

    void remove(const T &value)
    {
        for (size_t i = 0; i < size_; i++)
        {
            if (data[i] == value)
            {
                for (size_t j = i; j < size_ - 1; j++)
                {
                    data[j] = data[j - 1];
                }
                size_--;
                break;
            }
        }

    }

    class Iterator
    {
    public:
        // Iterator traits for STL compatibility
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T *;
        using reference = T &;

    private:
        T *ptr;

    public:
        Iterator(T *p) : ptr(p) {}

        T &operator*()
        {
            return *ptr;
        }

        const T &operator*() const
        {
            return *ptr;
        }

        T *operator->()
        {
            return ptr;
        }

        const T *operator->() const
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

    // Add iterator compatibility methods
    Iterator begin()
    {
        return Iterator(data);
    }

    Iterator end()
    {
        return Iterator(data + size_);
    }

    // Add const_iterator support if needed
    class const_iterator
    {
        // Similar to Iterator but with const access
    };
};