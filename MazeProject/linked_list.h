#ifndef LINKED_LIST_H
#define LINKED_LIST_H

template<typename T>
class LinkedList
{
public:
    struct Node
    {
        T value;
        Node* next;
        Node(const T& v) : value(v), next(nullptr) {}
    };

    LinkedList() : head(nullptr), tail(nullptr), _size(0) {}
    ~LinkedList() { clear(); }

    void push_front(const T& v)
    {
        Node* n = new Node(v);
        n->next = head;
        head = n;
        if (!tail) tail = n;
        ++_size;
    }

    void push_back(const T& v)
    {
        Node* n = new Node(v);
        if (tail) tail->next = n; else head = n;
        tail = n;
        ++_size;
    }

    bool empty() const { return head == nullptr; }

    T pop_front()
    {
        if (!head) throw "pop from empty list";
        Node* n = head;
        T v = n->value;
        head = head->next;
        if (!head) tail = nullptr;
        delete n;
        --_size;
        return v;
    }

    T pop_at(int idx)
    {
        if (idx < 0 || idx >= _size) throw "index out of range";
        if (idx == 0) return pop_front();
        Node* prev = head;
        for (int i = 0; i < idx - 1; ++i) prev = prev->next;
        Node* cur = prev->next;
        prev->next = cur->next;
        if (cur == tail) tail = prev;
        T v = cur->value;
        delete cur;
        --_size;
        return v;
    }

    void erase_at(int idx)
    {
        if (idx < 0 || idx >= _size) return;
        if (idx == 0) 
        { 
            Node* n = head; 
            head = head->next; 
            delete n; 
            if (!head)
            {
                tail = nullptr; --_size; return;
            }
        }
        Node* prev = head;
        for (int i = 0; i < idx - 1; ++i) prev = prev->next;
        Node* cur = prev->next;
        prev->next = cur->next;
        if (cur == tail) tail = prev;
        delete cur;
        --_size;
    }

    void clear()
    {
        while (head)
        {
            Node* n = head;
            head = head->next;
            delete n;
        }
        head = tail = nullptr;
        _size = 0;
    }

    T& front()
    {
        if (!head) throw "front from empty list";
        return head->value;
    }

    const T& front() const
    {
        if (!head) throw "front from empty list";
        return head->value;
    }

    int size() const { return _size; }

    struct Iterator
    {
        Node* node;
        Iterator(Node* n) : node(n) {}
        bool operator!=(const Iterator& other) const { return node != other.node; }
        const T& operator*() const { return node->value; }
        Iterator& operator++() { node = node->next; return *this; }
    };

    Iterator begin() const { return Iterator(head); }
    Iterator end() const { return Iterator(nullptr); }

private:
    Node* head;
    Node* tail;
    int _size;
};

#endif
