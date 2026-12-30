#ifndef MAXHEAP_H
#define MAXHEAP_H
#include "song.h"
#include <vector>
#include <algorithm>

using namespace std;

class MaxHeap {
    vector<Song> heap;

    bool higher(const Song &a, const Song &b) const {
        return a.rating == b.rating
                   ? a.popularity > b.popularity
                   : a.rating > b.rating;
    }

public:
    void insert(const Song &s) {
        heap.push_back(s);

        int i = (int)heap.size() - 1;

        while (i > 0) {
            int p = (i - 1) / 2;

            if (higher(heap[p], heap[i]))
                break;

            swap(heap[p], heap[i]);
            i = p;
        }
    }

    bool removeMax(Song &result) {
        if (heap.empty())
            return false;

        result = heap[0];
        heap[0] = heap.back();
        heap.pop_back();

        int i = 0;

        while (true) {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int best = i;

            if (l < (int)heap.size() && higher(heap[l], heap[best]))
                best = l;

            if (r < (int)heap.size() && higher(heap[r], heap[best]))
                best = r;

            if (best == i)
                break;

            swap(heap[i], heap[best]);
            i = best;
        }

        return true;
    }
};

#endif