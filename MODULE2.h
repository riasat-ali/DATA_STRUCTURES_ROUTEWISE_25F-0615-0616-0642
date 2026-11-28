#ifndef MODULE2_H
#define MODULE2_H

#include <iostream>
#include "LINKEDLIST.h"
#include "QUEUE.h"
#include "HEAP.h"
#include "MODELS.h"
#include "MODULE1.h"

class DispatchManager
{
private:
    Queue<Parcel*> normalQueue;
    Heap<Parcel*> urgentHeap;
    int nextOrder;

    void printLine(Parcel* parcel)
    {
        cout << "#" << parcel->requestOrder << " | Tracking ID: " << parcel->trackingId << " | Priority: " << parcel->priority << " | " << parcel->source << " -> " << parcel->destination << endl;
    }

public:
    DispatchManager()
    {
        nextOrder = 1;
    }

    ResultCode addNormalRequest(Parcel* parcel)
    {
        if (parcel == nullptr)
        {
            return RESULT_NOT_FOUND;
        }
        if (parcel->status != STATUS_REGISTERED)
        {
            return RESULT_DUPLICATE;
        }
        parcel->urgent = false;
        parcel->requestOrder = nextOrder;
        nextOrder++;
        parcel->status = STATUS_PENDING;
        normalQueue.enqueue(parcel);
        return RESULT_OK;
    }

    ResultCode addUrgentRequest(Parcel* parcel)
    {
        if (parcel == nullptr)
        {
            return RESULT_NOT_FOUND;
        }
        if (parcel->status != STATUS_REGISTERED)
        {
            return RESULT_DUPLICATE;
        }
        parcel->urgent = true;
        parcel->requestOrder = nextOrder;
        nextOrder++;
        parcel->status = STATUS_PENDING;
        urgentHeap.insert(parcel, parcel->priority, parcel->requestOrder);
        return RESULT_OK;
    }

    bool processNext(Parcel*& out)
    {
        if (urgentHeap.isEmpty() == false)
        {
            urgentHeap.extractTop(out);
        }
        else if (normalQueue.isEmpty() == false)
        {
            normalQueue.dequeue(out);
        }
        else
        {
            return false;
        }
        out->status = STATUS_DISPATCHED;
        return true;
    }

    bool restore(Parcel* parcel)
    {
        if (parcel == nullptr || parcel->status != STATUS_DISPATCHED)
        {
            return false;
        }
        parcel->status = STATUS_PENDING;
        if (parcel->urgent == true)
        {
            urgentHeap.insert(parcel, parcel->priority, parcel->requestOrder);
        }
        else
        {
            normalQueue.enqueueFront(parcel);
        }
        return true;
    }

    void displayPending()
    {
        if (urgentHeap.isEmpty() && normalQueue.isEmpty())
        {
            cout << "No pending deliveries." << endl;
            return;
        }

        cout << "Urgent deliveries (highest priority first):" << endl;
        if (urgentHeap.isEmpty())
        {
            cout << "  none" << endl;
        }
        LinkedList<Parcel*> temp;
        Parcel* parcel;
        while (urgentHeap.extractTop(parcel))
        {
            temp.pushBack(parcel);
            cout << "  ";
            printLine(parcel);
        }
        ListNode<Parcel*>* node = temp.getHead();
        while (node != nullptr)
        {
            urgentHeap.insert(node->data, node->data->priority, node->data->requestOrder);
            node = node->next;
        }

        cout << "Normal deliveries (arrival order):" << endl;
        if (normalQueue.isEmpty())
        {
            cout << "  none" << endl;
        }
        ListNode<Parcel*>* current = normalQueue.getHead();
        while (current != nullptr)
        {
            cout << "  ";
            printLine(current->data);
            current = current->next;
        }
    }

    int getUrgentCount()
    {
        return urgentHeap.size();
    }

    int getNormalCount()
    {
        return normalQueue.size();
    }

    int getPendingCount()
    {
        return urgentHeap.size() + normalQueue.size();
    }
};

#endif