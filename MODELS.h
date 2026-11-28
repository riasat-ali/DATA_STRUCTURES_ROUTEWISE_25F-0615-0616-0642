#ifndef MODELS_H
#define MODELS_H

#include <string>
using namespace std;

enum ParcelStatus
{
    STATUS_REGISTERED,
    STATUS_PENDING,
    STATUS_DISPATCHED,
    STATUS_DELIVERED
};

struct Customer
{
    int customerId;
    string name;
    string phone;
    string address;
};

struct Parcel
{
    int trackingId;
    int customerId;
    string source;
    string destination;
    double weight;
    int priority;
    ParcelStatus status;
    bool urgent;
    int requestOrder;
};

string statusToText(ParcelStatus status)
{
    if (status == STATUS_REGISTERED)
    {
        return "Registered";
    }
    if (status == STATUS_PENDING)
    {
        return "Pending";
    }
    if (status == STATUS_DISPATCHED)
    {
        return "Dispatched";
    }
    return "Delivered";
}

#endif