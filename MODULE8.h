#ifndef MODULE8_H
#define MODULE8_H

#include <iostream>
#include "LINKEDLIST.h"
#include "MODULE1.h"
#include "MODULE5.h"

struct MSTEdge
{
    int from;
    int to;
    int weight;
};

ResultCode computeMinimumNetwork(CityNetwork& network, LinkedList<MSTEdge>& edges, long long& totalCost, int& parts)
{
    edges.clear();
    totalCost = 0;
    parts = 0;
    int total = network.getLocationCount();
    if (total == 0)
    {
        return RESULT_INVALID;
    }

    const long long NONE = 4000000000000000000LL;
    long long* key = new long long[total];
    int* parent = new int[total];
    bool* inTree = new bool[total];
    for (int i = 0; i < total; i++)
    {
        key[i] = NONE;
        parent[i] = -1;
        inTree[i] = false;
    }

    for (int start = 0; start < total; start++)
    {
        if (inTree[start] == true)
        {
            continue;
        }
        parts++;
        key[start] = 0;
        while (true)
        {
            int current = -1;
            for (int i = 0; i < total; i++)
            {
                if (inTree[i] == false && key[i] != NONE)
                {
                    if (current == -1 || key[i] < key[current])
                    {
                        current = i;
                    }
                }
            }
            if (current == -1)
            {
                break;
            }
            inTree[current] = true;
            if (parent[current] != -1)
            {
                MSTEdge edge;
                edge.from = parent[current];
                edge.to = current;
                edge.weight = (int)key[current];
                edges.pushBack(edge);
                totalCost += key[current];
            }
            for (int next = 0; next < total; next++)
            {
                int weight = network.getWeight(current, next);
                if (weight > 0 && inTree[next] == false && weight < key[next])
                {
                    key[next] = weight;
                    parent[next] = current;
                }
            }
        }
    }

    delete[] key;
    delete[] parent;
    delete[] inTree;
    return RESULT_OK;
}

ResultCode buildMinimumNetwork(CityNetwork& network, long long& totalCost, int& parts)
{
    LinkedList<MSTEdge> edges;
    ResultCode result = computeMinimumNetwork(network, edges, totalCost, parts);
    if (result != RESULT_OK)
    {
        return result;
    }

    cout << "Minimum spanning tree (Prim's algorithm):" << endl;
    int chosen = 0;
    ListNode<MSTEdge>* current = edges.getHead();
    while (current != nullptr)
    {
        chosen++;
        cout << "  " << chosen << ". " << network.getName(current->data.from) << " - "
            << network.getName(current->data.to) << " (" << current->data.weight << " km)" << endl;
        current = current->next;
    }

    long long allRoads = 0;
    int total = network.getLocationCount();
    for (int i = 0; i < total; i++)
    {
        for (int j = i + 1; j < total; j++)
        {
            allRoads += network.getWeight(i, j);
        }
    }

    if (chosen == 0)
    {
        cout << "  No roads to select (nothing to connect)." << endl;
    }
    cout << "Roads selected: " << chosen << " of " << network.getRoadCount() << endl;
    cout << "Total network cost: " << totalCost << " km" << endl;
    cout << "Cost of all existing roads: " << allRoads << " km (saving " << allRoads - totalCost << " km)" << endl;
    if (parts > 1)
    {
        cout << "Warning: the network is not connected (" << parts
            << " separate parts), so this is a minimum spanning forest." << endl;
    }
    return RESULT_OK;
}

#endif