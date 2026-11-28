#ifndef HEAP_H
#define HEAP_H

template <typename T>
struct HeapItem
{
    T data;
    int priority;
    int order;
};

template <typename T>
class Heap
{
private:
    HeapItem<T>* items;
    int count;
    int capacity;

    bool isBetter(int a, int b)
    {
        if (items[a].priority != items[b].priority)
        {
            return items[a].priority > items[b].priority;
        }
        return items[a].order < items[b].order;
    }

    void swapItems(int a, int b)
    {
        HeapItem<T> temp = items[a];
        items[a] = items[b];
        items[b] = temp;
    }

    void grow()
    {
        int newCapacity = capacity * 2;
        HeapItem<T>* bigger = new HeapItem<T>[newCapacity];
        for (int i = 0; i < count; i++)
        {
            bigger[i] = items[i];
        }
        delete[] items;
        items = bigger;
        capacity = newCapacity;
    }

    void moveUp(int index)
    {
        while (index > 0)
        {
            int parent = (index - 1) / 2;
            if (isBetter(index, parent))
            {
                swapItems(index, parent);
                index = parent;
            }
            else
            {
                break;
            }
        }
    }

    void moveDown(int index)
    {
        while (true)
        {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int best = index;
            if (left < count && isBetter(left, best))
            {
                best = left;
            }
            if (right < count && isBetter(right, best))
            {
                best = right;
            }
            if (best == index)
            {
                break;
            }
            swapItems(index, best);
            index = best;
        }
    }

public:
    Heap()
    {
        capacity = 10;
        count = 0;
        items = new HeapItem<T>[capacity];
    }

    ~Heap()
    {
        delete[] items;
    }

    void insert(T data, int priority, int order)
    {
        if (count == capacity)
        {
            grow();
        }
        items[count].data = data;
        items[count].priority = priority;
        items[count].order = order;
        moveUp(count);
        count++;
    }

    bool extractTop(T& out)
    {
        if (count == 0)
        {
            return false;
        }
        out = items[0].data;
        count--;
        items[0] = items[count];
        moveDown(0);
        return true;
    }

    bool peekTop(T& out)
    {
        if (count == 0)
        {
            return false;
        }
        out = items[0].data;
        return true;
    }

    bool isEmpty()
    {
        return count == 0;
    }

    int size()
    {
        return count;
    }

    void clear()
    {
        count = 0;
    }
};

#endif