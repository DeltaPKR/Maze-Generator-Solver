#ifndef STACK_H
#define STACK_H

#include "linked_list.h"

template<typename T>
class Stack
{
public:
    Stack() {}
    void push(const T& v) { list.push_front(v); }
    T pop() { return list.pop_front(); }
    bool empty() const { return list.empty(); }
    int size() const { return list.size(); }
    T& top() { return list.front(); }
    const T& top() const { return list.front(); }
private:
    LinkedList<T> list;
};

#endif
