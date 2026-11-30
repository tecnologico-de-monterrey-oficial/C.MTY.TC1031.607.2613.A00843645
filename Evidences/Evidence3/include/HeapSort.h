//Daniela Chavez Ibarra
// A00843645

#ifndef HEAPSORT_H
#define HEAPSORT_H

using namespace std;
#include <vector>
#include <cstddef>
#include "Heap.h"

template <typename T, typename Compare>
void heapSort(vector<T>& items, Compare comp, size_t& totalComparisons, size_t& heapHeight) {
    Heap<T, Compare> heap(comp);
    heap.resetComparisons();

    for (size_t i = 0; i < items.size(); ++i) {
        heap.push(items[i]);
    }

    heapHeight = heap.height();

    for (size_t i = 0; i < items.size(); ++i) {
        items[i] = heap.top();
        heap.pop();
    }

    totalComparisons = heap.getComparisons();
}

#endif // HEAPSORT_H