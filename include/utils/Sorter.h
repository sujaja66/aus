#pragma once

#include "../dataStructures/myArray.h"
#include "../RouterRecord.h"
#include <functional>
#include <chrono>
#include <iomanip>

using namespace std;

template <typename T>
class UniversalSorter
{
private:
    template <typename Comparator>
    void merge(myArray<T> &arr, int left, int mid, int right, Comparator comp)
    {
        int n1 = mid - left + 1;
        int n2 = right - mid;

        myArray<T> leftArr(n1);
        myArray<T> rightArr(n2);

        for (int i = 0; i < n1; i++)
            leftArr[i] = arr[left + i];
        for (int j = 0; j < n2; j++)
            rightArr[j] = arr[mid + 1 + j];

        int i = 0, j = 0, k = left;

        while (i < n1 && j < n2)
        {
            if (comp(leftArr[i], rightArr[j]) <= 0)
            {
                arr[k] = leftArr[i];
                i++;
            }
            else
            {
                arr[k] = rightArr[j];
                j++;
            }
            k++;
        }

        while (i < n1)
        {
            arr[k] = leftArr[i];
            i++;
            k++;
        }

        while (j < n2)
        {
            arr[k] = rightArr[j];
            j++;
            k++;
        }
    }

    template <typename Comparator>
    void mergeSort(myArray<T> &arr, int left, int right, Comparator comp)
    {
        if (left < right)
        {
            int mid = left + (right - left) / 2;

            mergeSort(arr, left, mid, comp);
            mergeSort(arr, mid + 1, right, comp);

            merge(arr, left, mid, right, comp);
        }
    }

public:
    UniversalSorter() = default;
    ~UniversalSorter() = default;

    template <typename Comparator>
    void sort(myArray<T> &arr, Comparator comp)
    {
        if (arr.size() <= 1)
            return;

        mergeSort(arr, 0, arr.size() - 1, comp);
    }

    template <typename Comparator>
    long long measureSortTime(myArray<T> &arr, Comparator comp)
    {
        auto start = chrono::high_resolution_clock::now();
        sort(arr, comp);
        auto end = chrono::high_resolution_clock::now();
        return chrono::duration_cast<chrono::microseconds>(end - start).count();
    }
};



