#ifndef STACK_H
#define STACK_H

#include "LINKEDLIST.h"

template <typename T>
class Stack
{
private:
    LinkedList<T> list;

public:
    void push(T value)
    {
        list.pushFront(value);
    }

    bool pop(T& out)
    {
        return list.popFront(out);
    }

    bool peek(T& out)
    {
        return list.peekFront(out);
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
