#ifndef MODULE6_H
#define MODULE6_H

#include <iostream>
#include "QUEUE.h"
#include "STACK.h"
#include "MODULE1.h"
#include "MODULE5.h"

void bfsFrom(CityNetwork& network, int start, bool* visited, bool show)
{
    Queue<int> queue;
    visited[start] = true;
    queue.enqueue(start);
    bool first = true;
    int current;
    while (queue.dequeue(current))
    {
        if (show == true)
        {
            if (first == false)
            {
                cout << " -> ";
            }
            cout << network.getName(current);
            first = false;
        }
        ListNode<Edge>* road = network.getEdges(current)->getHead();
        while (road != nullptr)
        {
            if (visited[road->data.to] == false)
            {
                visited[road->data.to] = true;
                queue.enqueue(road->data.to);
            }
            road = road->next;
        }
    }
    if (show == true)
    {
        cout << endl;
    }
}

void dfsFrom(CityNetwork& network, int start, bool* visited, bool show)
{
    Stack<int> stack;
    stack.push(start);
    bool first = true;
    int current;
    while (stack.pop(current))
    {
        if (visited[current] == true)
        {
            continue;
        }
        visited[current] = true;
        if (show == true)
        {
            if (first == false)
            {
                cout << " -> ";
            }
            cout << network.getName(current);
            first = false;
        }
        Stack<int> reversed;
        ListNode<Edge>* road = network.getEdges(current)->getHead();
        while (road != nullptr)
        {
            if (visited[road->data.to] == false)
            {
                reversed.push(road->data.to);
            }
            road = road->next;
        }
        int neighbour;
        while (reversed.pop(neighbour))
        {
            stack.push(neighbour);
        }
    }
    if (show == true)
    {
        cout << endl;
    }
}

ResultCode runTraversal(CityNetwork& network, string startName, string destinationName, bool useBfs, bool& reachable)
{
    reachable = false;
    int total = network.getLocationCount();
    if (total == 0)
    {
        return RESULT_INVALID;
    }
    int start = network.findLocation(startName);
    if (start == -1)
    {
        return RESULT_NOT_FOUND;
    }
    int destination = -1;
    if (destinationName != "")
    {
        destination = network.findLocation(destinationName);
        if (destination == -1)
        {
            return RESULT_NOT_FOUND;
        }
    }

    bool* visited = new bool[total];
    for (int i = 0; i < total; i++)
    {
        visited[i] = false;
    }

    if (useBfs == true)
    {
        cout << "BFS traversal from " << network.getName(start) << ":" << endl;
        bfsFrom(network, start, visited, true);
    }
    else
    {
        cout << "DFS traversal from " << network.getName(start) << ":" << endl;
        dfsFrom(network, start, visited, true);
    }

    int visitedCount = 0;
    for (int i = 0; i < total; i++)
    {
        if (visited[i] == true)
        {
            visitedCount++;
        }
    }
    cout << "Locations visited: " << visitedCount << " of " << total << endl;
    if (visitedCount < total)
    {
        cout << "Not reachable from " << network.getName(start) << ": ";
        bool firstName = true;
        for (int i = 0; i < total; i++)
        {
            if (visited[i] == false)
            {
                if (firstName == false)
                {
                    cout << ", ";
                }
                cout << network.getName(i);
                firstName = false;
            }
        }
        cout << endl;
    }

    if (destination != -1)
    {
        reachable = visited[destination];
        if (reachable == true)
        {
            cout << network.getName(destination) << " is reachable from " << network.getName(start) << "." << endl;
        }
        else
        {
            cout << network.getName(destination) << " is NOT reachable from " << network.getName(start) << "." << endl;
        }
    }

    delete[] visited;
    return RESULT_OK;
}

ResultCode runBFS(CityNetwork& network, string startName, string destinationName, bool& reachable)
{
    return runTraversal(network, startName, destinationName, true, reachable);
}

ResultCode runDFS(CityNetwork& network, string startName, string destinationName, bool& reachable)
{
    return runTraversal(network, startName, destinationName, false, reachable);
}

ResultCode checkReachable(CityNetwork& network, string fromName, string toName, bool& reachable)
{
    reachable = false;
    int total = network.getLocationCount();
    int from = network.findLocation(fromName);
    int to = network.findLocation(toName);
    if (from == -1 || to == -1)
    {
        return RESULT_NOT_FOUND;
    }
    bool* visited = new bool[total];
    for (int i = 0; i < total; i++)
    {
        visited[i] = false;
    }
    bfsFrom(network, from, visited, false);
    reachable = visited[to];
    delete[] visited;
    return RESULT_OK;
}

#endif