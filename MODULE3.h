#ifndef MODULE3_H
#define MODULE3_H

#include <iostream>
#include "LINKEDLIST.h"
#include "STACK.h"
#include "MODELS.h"
#include "MODULE1.h"
#include "MODULE2.h"

struct HistoryRecord
{
    int trackingId;
    ParcelStatus status;
};

struct UndoRecord
{
    Parcel* parcel;
    ParcelStatus previousStatus;
    ParcelStatus newStatus;
};

class HistoryManager
{
private:
    LinkedList<HistoryRecord> history;
    Stack<UndoRecord> undoStack;

    void addRecord(Parcel* parcel, ParcelStatus status)
    {
        HistoryRecord record;
        record.trackingId = parcel->trackingId;
        record.status = status;
        history.pushBack(record);
    }

    void saveUndo(Parcel* parcel, ParcelStatus previousStatus, ParcelStatus newStatus)
    {
        UndoRecord record;
        record.parcel = parcel;
        record.previousStatus = previousStatus;
        record.newStatus = newStatus;
        undoStack.push(record);
    }

public:
    bool processNext(DispatchManager& dispatcher, Parcel*& out)
    {
        if (dispatcher.processNext(out) == false)
        {
            return false;
        }
        saveUndo(out, STATUS_PENDING, STATUS_DISPATCHED);
        addRecord(out, STATUS_DISPATCHED);
        return true;
    }

    ResultCode markDelivered(Parcel* parcel)
    {
        if (parcel == nullptr)
        {
            return RESULT_NOT_FOUND;
        }
        if (parcel->status != STATUS_DISPATCHED)
        {
            return RESULT_INVALID;
        }
        parcel->status = STATUS_DELIVERED;
        saveUndo(parcel, STATUS_DISPATCHED, STATUS_DELIVERED);
        addRecord(parcel, STATUS_DELIVERED);
        return RESULT_OK;
    }

    bool undoLast(DispatchManager& dispatcher, UndoRecord& out)
    {
        UndoRecord record;
        if (undoStack.pop(record) == false)
        {
            return false;
        }
        if (record.newStatus == STATUS_DISPATCHED)
        {
            if (dispatcher.restore(record.parcel) == false)
            {
                undoStack.push(record);
                return false;
            }
        }
        else
        {
            record.parcel->status = record.previousStatus;
        }
        history.removeAt(history.size() - 1);
        out = record;
        return true;
    }

    void displayHistory()
    {
        if (history.isEmpty())
        {
            cout << "No delivery history." << endl;
            return;
        }
        int step = 1;
        ListNode<HistoryRecord>* current = history.getHead();
        while (current != nullptr)
        {
            cout << step << ". Tracking ID " << current->data.trackingId
                << " -> " << statusToText(current->data.status) << endl;
            step++;
            current = current->next;
        }
    }

    ListNode<HistoryRecord>* getHistoryHead()
    {
        return history.getHead();
    }

    int getHistoryCount()
    {
        return history.size();
    }

    int getUndoCount()
    {
        return undoStack.size();
    }
};

#endif
