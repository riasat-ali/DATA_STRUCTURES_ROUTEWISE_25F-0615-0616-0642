#ifndef LINKEDLIST_H
#define LINKEDLIST_H

template <typename T>
struct ListNode
{
    T data;
    ListNode<T>* next;
};

template <typename T>
class LinkedList
{
private:
    ListNode<T>* head;
    ListNode<T>* tail;
    int count;

public:
    LinkedList()
    {
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    ~LinkedList()
    {
        clear();
    }

    void pushFront(T value)
    {
        ListNode<T>* node = new ListNode<T>;
        node->data = value;
        node->next = head;
        head = node;
        if (tail == nullptr)
        {
            tail = node;
        }
        count++;
    }

    void pushBack(T value)
    {
        ListNode<T>* node = new ListNode<T>;
        node->data = value;
        node->next = nullptr;
        if (tail == nullptr)
        {
            head = node;
        }
        else
        {
            tail->next = node;
        }
        tail = node;
        count++;
    }

    bool popFront(T& out)
    {
        if (head == nullptr)
        {
            return false;
        }
        ListNode<T>* node = head;
        out = node->data;
        head = head->next;
        if (head == nullptr)
        {
            tail = nullptr;
        }
        delete node;
        count--;
        return true;
    }

    bool peekFront(T& out)
    {
        if (head == nullptr)
        {
            return false;
        }
        out = head->data;
        return true;
    }

    bool removeAt(int index)
    {
        if (index < 0 || index >= count)
        {
            return false;
        }
        ListNode<T>* previous = nullptr;
        ListNode<T>* current = head;
        for (int i = 0; i < index; i++)
        {
            previous = current;
            current = current->next;
        }
        if (previous == nullptr)
        {
            head = current->next;
        }
        else
        {
            previous->next = current->next;
        }
        if (current == tail)
        {
            tail = previous;
        }
        delete current;
        count--;
        return true;
    }

    ListNode<T>* getHead()
    {
        return head;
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
        while (head != nullptr)
        {
            ListNode<T>* node = head;
            head = head->next;
            delete node;
        }
        tail = nullptr;
        count = 0;
    }
};

#endif
