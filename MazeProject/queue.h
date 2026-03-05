#ifndef QUEUE_H
#define QUEUE_H

#include "linked_list.h"

template<typename T>
class Queue
{
public:
    Queue() {}
    void push(const T& v) { list.push_back(v); }
    T pop() { return list.pop_front(); }
    bool empty() const { return list.empty(); }
    int size() const { return list.size(); }
private:
    LinkedList<T> list;
};

#endif
