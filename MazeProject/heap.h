#ifndef HEAP_H
#define HEAP_H

#include <vector>
#include <utility>

template<typename T>
class BinaryHeap
{
public:
    BinaryHeap() {}

    void push(const T& v)
    {
        data.push_back(v);
        sift_up((int)data.size() - 1);
    }

    T top() const { return data.front(); }

    void pop()
    {
        if (data.empty()) return;
        data[0] = data.back();
        data.pop_back();
        if (!data.empty()) sift_down(0);
    }

    bool empty() const { return data.empty(); }

    int size() const { return (int)data.size(); }

private:
    std::vector<T> data;

    void sift_up(int i)
    {
        while (i > 0)
        {
            int p = (i - 1) / 2;
            if (!(data[i] < data[p])) break;
            std::swap(data[i], data[p]);
            i = p;
        }
    }
    void sift_down(int i)
    {
        int n = (int)data.size();
        while (true)
        {
            int l = 2 * i + 1;
            int r = 2 * i + 2;
            int smallest = i;
            if (l < n && data[l] < data[smallest]) smallest = l;
            if (r < n && data[r] < data[smallest]) smallest = r;
            if (smallest == i) break;
            std::swap(data[i], data[smallest]);
            i = smallest;
        }
    }
};

#endif
