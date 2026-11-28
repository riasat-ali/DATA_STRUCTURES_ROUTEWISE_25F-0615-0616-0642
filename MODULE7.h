#ifndef MODULE7_H
#define MODULE7_H

#include <iostream>
#include "LINKEDLIST.h"
#include "STACK.h"
#include "MODULE1.h"
#include "MODULE5.h"

const long long NO_DISTANCE = 4000000000000000000LL;

ResultCode findShortestPath(CityNetwork& network, string sourceName, string destinationName, LinkedList<int>& path, bool& routeExists, long long& totalDistance)
{
    path.clear();
    routeExists = false;
    totalDistance = 0;
    int total = network.getLocationCount();
    if (total == 0)
    {
        return RESULT_INVALID;
    }
    int source = network.findLocation(sourceName);
    int destination = network.findLocation(destinationName);
    if (source == -1 || destination == -1)
    {
        return RESULT_NOT_FOUND;
    }

    long long* distance = new long long[total];
    int* previous = new int[total];
    bool* done = new bool[total];
    for (int i = 0; i < total; i++)
    {
        distance[i] = NO_DISTANCE;
        previous[i] = -1;
        done[i] = false;
    }
    distance[source] = 0;

    for (int round = 0; round < total; round++)
    {
        int current = -1;
        for (int i = 0; i < total; i++)
        {
            if (done[i] == false && distance[i] != NO_DISTANCE)
            {
                if (current == -1 || distance[i] < distance[current])
                {
                    current = i;
                }
            }
        }
        if (current == -1)
        {
            break;
        }
        done[current] = true;
        if (current == destination)
        {
            break;
        }
        ListNode<Edge>* road = network.getEdges(current)->getHead();
        while (road != nullptr)
        {
            int next = road->data.to;
            long long newDistance = distance[current] + road->data.weight;
            if (done[next] == false && newDistance < distance[next])
            {
                distance[next] = newDistance;
                previous[next] = current;
            }
            road = road->next;
        }
    }

    if (distance[destination] != NO_DISTANCE)
    {
        routeExists = true;
        totalDistance = distance[destination];
        Stack<int> reversed;
        int step = destination;
        while (step != -1)
        {
            reversed.push(step);
            step = previous[step];
        }
        int location;
        while (reversed.pop(location))
        {
            path.pushBack(location);
        }
    }

    delete[] distance;
    delete[] previous;
    delete[] done;
    return RESULT_OK;
}

ResultCode shortestRoute(CityNetwork& network, string sourceName, string destinationName, bool& routeExists, long long& totalDistance)
{
    LinkedList<int> path;
    ResultCode result = findShortestPath(network, sourceName, destinationName, path, routeExists, totalDistance);
    if (result != RESULT_OK)
    {
        return result;
    }

    cout << "Source: " << network.getName(network.findLocation(sourceName)) << endl;
    cout << "Destination: " << network.getName(network.findLocation(destinationName)) << endl;
    if (routeExists == false)
    {
        cout << "No route exists between these locations." << endl;
        return RESULT_OK;
    }
    cout << "Recommended Route:" << endl;
    ListNode<int>* current = path.getHead();
    while (current != nullptr)
    {
        cout << network.getName(current->data);
        if (current->next != nullptr)
        {
            cout << " -> ";
        }
        current = current->next;
    }
    cout << endl;
    cout << "Total Distance: " << totalDistance << " km" << endl;
    return RESULT_OK;
}

#endif