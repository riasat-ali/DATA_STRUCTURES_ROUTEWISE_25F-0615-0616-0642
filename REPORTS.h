#ifndef REPORTS_H
#define REPORTS_H

#include <iostream>
#include <iomanip>
#include "MODELS.h"
#include "MODULE1.h"
#include "MODULE2.h"
#include "MODULE3.h"
#include "MODULE5.h"

int countByStatus(RecordManager& records, ParcelStatus status)
{
    int count = 0;
    for (int i = 0; i < records.getParcelSlotCount(); i++)
    {
        Parcel* parcel = records.getParcelSlot(i);
        if (parcel != nullptr && parcel->status == status)
        {
            count++;
        }
    }
    return count;
}

int countByPriority(RecordManager& records, int priority)
{
    int count = 0;
    for (int i = 0; i < records.getParcelSlotCount(); i++)
    {
        Parcel* parcel = records.getParcelSlot(i);
        if (parcel != nullptr && parcel->priority == priority)
        {
            count++;
        }
    }
    return count;
}

int countRequested(RecordManager& records, bool urgent)
{
    int count = 0;
    for (int i = 0; i < records.getParcelSlotCount(); i++)
    {
        Parcel* parcel = records.getParcelSlot(i);
        if (parcel != nullptr && parcel->status != STATUS_REGISTERED && parcel->urgent == urgent)
        {
            count++;
        }
    }
    return count;
}

double totalWeight(RecordManager& records, bool onlyDelivered)
{
    double sum = 0;
    for (int i = 0; i < records.getParcelSlotCount(); i++)
    {
        Parcel* parcel = records.getParcelSlot(i);
        if (parcel != nullptr)
        {
            if (onlyDelivered == false || parcel->status == STATUS_DELIVERED)
            {
                sum = sum + parcel->weight;
            }
        }
    }
    return sum;
}

int countCompleted(HistoryManager& history)
{
    int count = 0;
    ListNode<HistoryRecord>* current = history.getHistoryHead();
    while (current != nullptr)
    {
        if (current->data.status == STATUS_DELIVERED)
        {
            count++;
        }
        current = current->next;
    }
    return count;
}

void writeReport(RecordManager& records, DispatchManager& dispatcher, HistoryManager& history, CityNetwork& network, ostream& out)
{
    int parcels = records.getParcelCount();
    int delivered = countByStatus(records, STATUS_DELIVERED);

    streamsize oldPrecision = out.precision(1);
    out.setf(ios::fixed);

    out << "=========================================" << endl;
    out << " ROUTEWISE DELIVERY REPORT" << endl;
    out << "=========================================" << endl;
    out << "Customers registered : " << records.getCustomerCount() << endl;
    out << "Parcels registered   : " << parcels << endl;
    out << endl;

    out << "Parcels by status" << endl;
    out << "  Registered (no request yet): " << countByStatus(records, STATUS_REGISTERED) << endl;
    out << "  Pending                    : " << countByStatus(records, STATUS_PENDING) << endl;
    out << "  Dispatched                 : " << countByStatus(records, STATUS_DISPATCHED) << endl;
    out << "  Delivered                  : " << delivered << endl;
    if (parcels > 0)
    {
        out << "  Delivery rate              : " << (delivered * 100.0 / parcels) << "%" << endl;
    }
    out << endl;

    out << "Delivery requests" << endl;
    out << "  Urgent : " << countRequested(records, true) << endl;
    out << "  Normal : " << countRequested(records, false) << endl;
    out << "  Waiting now (urgent / normal): " << dispatcher.getUrgentCount() << " / " << dispatcher.getNormalCount() << endl;
    out << endl;

    out << "Parcels by priority" << endl;
    for (int priority = 5; priority >= 1; priority--)
    {
        out << "  Priority " << priority << " : " << countByPriority(records, priority) << endl;
    }
    out << endl;

    out << "Weight" << endl;
    out << "  Total weight     : " << totalWeight(records, false) << " kg" << endl;
    out << "  Delivered weight : " << totalWeight(records, true) << " kg" << endl;
    if (parcels > 0)
    {
        out << "  Average parcel   : " << (totalWeight(records, false) / parcels) << " kg" << endl;
    }
    out << endl;

    out << "Operations" << endl;
    out << "  History entries      : " << history.getHistoryCount() << endl;
    out << "  Completed deliveries : " << countCompleted(history) << endl;
    out << "  Can be undone        : " << history.getUndoCount() << endl;
    out << endl;

    out << "City network" << endl;
    out << "  Locations : " << network.getLocationCount() << endl;
    out << "  Roads     : " << network.getRoadCount() << endl;

    out.precision(oldPrecision);
    out.unsetf(ios::fixed);
}

string csvField(string text)
{
    string result = "\"";
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (text[i] == '"')
        {
            result = result + "\"\"";
        }
        else
        {
            result = result + text[i];
        }
    }
    return result + "\"";
}

int writeCompletedDeliveries(RecordManager& records, HistoryManager& history, ostream& out)
{
    out << "Delivery No,Tracking ID,Customer ID,Customer Name,Phone,Source,Destination,Weight (kg),Priority,Type" << endl;
    int number = 0;
    ListNode<HistoryRecord>* current = history.getHistoryHead();
    while (current != nullptr)
    {
        if (current->data.status == STATUS_DELIVERED)
        {
            Parcel* parcel = records.findParcel(current->data.trackingId);
            if (parcel != nullptr)
            {
                Customer* customer = records.findCustomer(parcel->customerId);
                string name = "";
                string phone = "";
                if (customer != nullptr)
                {
                    name = customer->name;
                    phone = customer->phone;
                }
                string type = "Normal";
                if (parcel->urgent == true)
                {
                    type = "Urgent";
                }
                number++;
                out << number << "," << parcel->trackingId << "," << parcel->customerId << ","
                    << csvField(name) << "," << csvField(phone) << "," << csvField(parcel->source) << ","
                    << csvField(parcel->destination) << "," << parcel->weight << "," << parcel->priority << ","
                    << type << endl;
            }
        }
        current = current->next;
    }
    return number;
}

#endif
