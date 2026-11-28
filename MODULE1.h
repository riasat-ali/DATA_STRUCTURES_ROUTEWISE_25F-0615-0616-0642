#ifndef MODULE1_H
#define MODULE1_H

#include <iostream>
#include "LINKEDLIST.h"
#include "MODELS.h"

enum ResultCode
{
    RESULT_OK,
    RESULT_DUPLICATE,
    RESULT_NOT_FOUND,
    RESULT_INVALID
};

class ParcelHashTable
{
private:
    Parcel** slots;
    int capacity;
    int count;

    int hashFunction(int key, int size)
    {
        return key % size;
    }

    void placeParcel(Parcel** array, int size, Parcel* parcel)
    {
        int index = hashFunction(parcel->trackingId, size);
        while (array[index] != nullptr)
        {
            index = (index + 1) % size;
        }
        array[index] = parcel;
    }

    void rehash()
    {
        int newCapacity = capacity * 2 + 1;
        Parcel** bigger = new Parcel * [newCapacity];
        for (int i = 0; i < newCapacity; i++)
        {
            bigger[i] = nullptr;
        }
        for (int i = 0; i < capacity; i++)
        {
            if (slots[i] != nullptr)
            {
                placeParcel(bigger, newCapacity, slots[i]);
            }
        }
        delete[] slots;
        slots = bigger;
        capacity = newCapacity;
    }

public:
    ParcelHashTable()
    {
        capacity = 11;
        count = 0;
        slots = new Parcel * [capacity];
        for (int i = 0; i < capacity; i++)
        {
            slots[i] = nullptr;
        }
    }

    ~ParcelHashTable()
    {
        for (int i = 0; i < capacity; i++)
        {
            if (slots[i] != nullptr)
            {
                delete slots[i];
            }
        }
        delete[] slots;
    }

    bool insert(Parcel* parcel)
    {
        if (find(parcel->trackingId) != nullptr)
        {
            return false;
        }
        if ((count + 1) * 2 > capacity)
        {
            rehash();
        }
        placeParcel(slots, capacity, parcel);
        count++;
        return true;
    }

    Parcel* find(int key)
    {
        int index = hashFunction(key, capacity);
        int steps = 0;
        while (slots[index] != nullptr && steps < capacity)
        {
            if (slots[index]->trackingId == key)
            {
                return slots[index];
            }
            index = (index + 1) % capacity;
            steps++;
        }
        return nullptr;
    }

    Parcel* getSlot(int index)
    {
        if (index < 0 || index >= capacity)
        {
            return nullptr;
        }
        return slots[index];
    }

    int getCapacity()
    {
        return capacity;
    }

    int size()
    {
        return count;
    }
};

void printParcel(Parcel* parcel)
{
    cout << "Tracking ID : " << parcel->trackingId << endl;
    cout << "Customer ID : " << parcel->customerId << endl;
    cout << "Route       : " << parcel->source << " -> " << parcel->destination << endl;
    cout << "Weight      : " << parcel->weight << " kg" << endl;
    cout << "Priority    : " << parcel->priority << endl;
    cout << "Status      : " << statusToText(parcel->status) << endl;
}

class RecordManager
{
private:
    LinkedList<Customer*> customers;
    ParcelHashTable parcels;

public:
    ~RecordManager()
    {
        Customer* customer;
        while (customers.popFront(customer))
        {
            delete customer;
        }
    }

    Customer* findCustomer(int customerId)
    {
        ListNode<Customer*>* current = customers.getHead();
        while (current != nullptr)
        {
            if (current->data->customerId == customerId)
            {
                return current->data;
            }
            current = current->next;
        }
        return nullptr;
    }

    ResultCode registerCustomer(int customerId, string name, string phone, string address)
    {
        if (customerId <= 0 || name == "" || phone == "" || address == "")
        {
            return RESULT_INVALID;
        }
        if (findCustomer(customerId) != nullptr)
        {
            return RESULT_DUPLICATE;
        }
        Customer* customer = new Customer;
        customer->customerId = customerId;
        customer->name = name;
        customer->phone = phone;
        customer->address = address;
        customers.pushBack(customer);
        return RESULT_OK;
    }

    ResultCode registerParcel(int trackingId, int customerId, string source, string destination, double weight, int priority)
    {
        if (trackingId <= 0 || weight <= 0 || priority < 1 || priority > 5)
        {
            return RESULT_INVALID;
        }
        if (source == "" || destination == "" || source == destination)
        {
            return RESULT_INVALID;
        }
        if (findCustomer(customerId) == nullptr)
        {
            return RESULT_NOT_FOUND;
        }
        Parcel* parcel = new Parcel;
        parcel->trackingId = trackingId;
        parcel->customerId = customerId;
        parcel->source = source;
        parcel->destination = destination;
        parcel->weight = weight;
        parcel->priority = priority;
        parcel->status = STATUS_REGISTERED;
        parcel->urgent = false;
        parcel->requestOrder = 0;
        if (parcels.insert(parcel) == false)
        {
            delete parcel;
            return RESULT_DUPLICATE;
        }
        return RESULT_OK;
    }

    Parcel* findParcel(int trackingId)
    {
        return parcels.find(trackingId);
    }

    void displayCustomers()
    {
        if (customers.isEmpty())
        {
            cout << "No customers registered." << endl;
            return;
        }
        ListNode<Customer*>* current = customers.getHead();
        while (current != nullptr)
        {
            cout << current->data->customerId << " | " << current->data->name << " | "
                << current->data->phone << " | " << current->data->address << endl;
            current = current->next;
        }
    }

    void displayParcels()
    {
        if (parcels.size() == 0)
        {
            cout << "No parcels registered." << endl;
            return;
        }
        for (int i = 0; i < parcels.getCapacity(); i++)
        {
            Parcel* parcel = parcels.getSlot(i);
            if (parcel != nullptr)
            {
                printParcel(parcel);
                cout << "-----------------------" << endl;
            }
        }
    }

    Parcel* getParcelSlot(int index)
    {
        return parcels.getSlot(index);
    }

    int getParcelSlotCount()
    {
        return parcels.getCapacity();
    }


    int getCustomerCount()
    {
        return customers.size();
    }

    int getParcelCount()
    {
        return parcels.size();
    }
};

#endif
