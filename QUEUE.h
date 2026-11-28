#ifndef QUEUE_H
#define QUEUE_H

#include "LINKEDLIST.h"

template <typename T>
class Queue
{
private:
    LinkedList<T> list;

public:
    void enqueue(T value)
    {
        list.pushBack(value);
    }

    void enqueueFront(T value)
    {
        list.pushFront(value);
    }

    bool dequeue(T& out)
    {
        return list.popFront(out);
    }

    bool front(T& out)
    {
        return list.peekFront(out);
    }

    ListNode<T>* getHead()
    {
        return list.getHead();
    }

    bool isEmpty()
    {
        return list.isEmpty();
    }

    int size()
    {
        return list.size();
    }

    void clear()
    {
        list.clear();
    }
};

#endif
