#ifndef MODULE5_H
#define MODULE5_H

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include "LINKEDLIST.h"
#include "MODULE1.h"

struct Edge
{
    int to;
    int weight;
};

class CityNetwork
{
private:
    string* names;
    LinkedList<Edge>** adjacency;
    int** matrix;
    int count;
    int capacity;
    int roadCount;

    string lowerCase(string text)
    {
        for (int i = 0; i < (int)text.length(); i++)
        {
            if (text[i] >= 'A' && text[i] <= 'Z')
            {
                text[i] = text[i] + 32;
            }
        }
        return text;
    }

    void grow()
    {
        int newCapacity = 8;
        if (capacity > 0)
        {
            newCapacity = capacity * 2;
        }
        string* newNames = new string[newCapacity];
        LinkedList<Edge>** newAdjacency = new LinkedList<Edge>*[newCapacity];
        int** newMatrix = new int* [newCapacity];
        for (int i = 0; i < newCapacity; i++)
        {
            newAdjacency[i] = nullptr;
            newMatrix[i] = new int[newCapacity];
            for (int j = 0; j < newCapacity; j++)
            {
                newMatrix[i][j] = 0;
            }
        }
        for (int i = 0; i < count; i++)
        {
            newNames[i] = names[i];
            newAdjacency[i] = adjacency[i];
            for (int j = 0; j < count; j++)
            {
                newMatrix[i][j] = matrix[i][j];
            }
        }
        for (int i = 0; i < capacity; i++)
        {
            delete[] matrix[i];
        }
        delete[] matrix;
        delete[] adjacency;
        delete[] names;
        names = newNames;
        adjacency = newAdjacency;
        matrix = newMatrix;
        capacity = newCapacity;
    }

    bool parseNumber(string text, int& value)
    {
        if (text == "" || text.length() > 9)
        {
            return false;
        }
        value = 0;
        for (int i = 0; i < (int)text.length(); i++)
        {
            if (text[i] < '0' || text[i] > '9')
            {
                return false;
            }
            value = value * 10 + (text[i] - '0');
        }
        return true;
    }

public:
    CityNetwork()
    {
        names = nullptr;
        adjacency = nullptr;
        matrix = nullptr;
        count = 0;
        capacity = 0;
        roadCount = 0;
        grow();
    }

    ~CityNetwork()
    {
        for (int i = 0; i < count; i++)
        {
            delete adjacency[i];
        }
        for (int i = 0; i < capacity; i++)
        {
            delete[] matrix[i];
        }
        delete[] matrix;
        delete[] adjacency;
        delete[] names;
    }

    int findLocation(string name)
    {
        string wanted = lowerCase(name);
        for (int i = 0; i < count; i++)
        {
            if (lowerCase(names[i]) == wanted)
            {
                return i;
            }
        }
        return -1;
    }

    ResultCode addLocation(string name)
    {
        if (name == "")
        {
            return RESULT_INVALID;
        }
        if (findLocation(name) != -1)
        {
            return RESULT_DUPLICATE;
        }
        if (count == capacity)
        {
            grow();
        }
        names[count] = name;
        adjacency[count] = new LinkedList<Edge>;
        count++;
        return RESULT_OK;
    }

    ResultCode addRoad(string from, string to, int weight)
    {
        if (weight <= 0)
        {
            return RESULT_INVALID;
        }
        int a = findLocation(from);
        int b = findLocation(to);
        if (a == -1 || b == -1)
        {
            return RESULT_NOT_FOUND;
        }
        if (a == b)
        {
            return RESULT_INVALID;
        }
        if (matrix[a][b] != 0)
        {
            return RESULT_DUPLICATE;
        }
        Edge edge;
        edge.to = b;
        edge.weight = weight;
        adjacency[a]->pushBack(edge);
        edge.to = a;
        adjacency[b]->pushBack(edge);
        matrix[a][b] = weight;
        matrix[b][a] = weight;
        roadCount++;
        return RESULT_OK;
    }

    bool loadFromFile(string filename, int& locationsAdded, int& roadsAdded, int& skipped)
    {
        locationsAdded = 0;
        roadsAdded = 0;
        skipped = 0;
        ifstream file(filename.c_str());
        if (file.is_open() == false)
        {
            return false;
        }
        string line;
        while (getline(file, line))
        {
            if (line.length() > 0 && line[line.length() - 1] == '\r')
            {
                line = line.substr(0, line.length() - 1);
            }
            if (line == "" || line[0] == '#')
            {
                continue;
            }
            if (line.length() > 2 && line[0] == 'L' && line[1] == '|')
            {
                if (addLocation(line.substr(2)) == RESULT_OK)
                {
                    locationsAdded++;
                }
                else
                {
                    skipped++;
                }
            }
            else if (line.length() > 2 && line[0] == 'R' && line[1] == '|')
            {
                int firstBar = line.find('|', 2);
                int secondBar = -1;
                if (firstBar != (int)string::npos)
                {
                    secondBar = line.find('|', firstBar + 1);
                }
                int weight = 0;
                if (secondBar == -1 || secondBar == (int)string::npos
                    || parseNumber(line.substr(secondBar + 1), weight) == false)
                {
                    skipped++;
                    continue;
                }
                string from = line.substr(2, firstBar - 2);
                string to = line.substr(firstBar + 1, secondBar - firstBar - 1);
                if (addRoad(from, to, weight) == RESULT_OK)
                {
                    roadsAdded++;
                }
                else
                {
                    skipped++;
                }
            }
            else
            {
                skipped++;
            }
        }
        file.close();
        return true;
    }

    void displayNetwork()
    {
        if (count == 0)
        {
            cout << "Network is empty." << endl;
            return;
        }
        cout << "Locations: " << count << " | Roads: " << roadCount << endl;
        cout << endl << "Adjacency list:" << endl;
        for (int i = 0; i < count; i++)
        {
            cout << "  " << names[i] << " -> ";
            ListNode<Edge>* current = adjacency[i]->getHead();
            if (current == nullptr)
            {
                cout << "(no roads)";
            }
            while (current != nullptr)
            {
                cout << names[current->data.to] << " (" << current->data.weight << " km)";
                if (current->next != nullptr)
                {
                    cout << ", ";
                }
                current = current->next;
            }
            cout << endl;
        }

        cout << endl << "Adjacency matrix (- means no direct road):" << endl;
        for (int i = 0; i < count; i++)
        {
            cout << "  [" << i << "] " << names[i] << endl;
        }
        cout << "     ";
        for (int j = 0; j < count; j++)
        {
            cout << setw(4) << j;
        }
        cout << endl;
        for (int i = 0; i < count; i++)
        {
            cout << setw(4) << i << " ";
            for (int j = 0; j < count; j++)
            {
                if (matrix[i][j] == 0)
                {
                    cout << setw(4) << "-";
                }
                else
                {
                    cout << setw(4) << matrix[i][j];
                }
            }
            cout << endl;
        }
    }

    string getName(int index)
    {
        if (index < 0 || index >= count)
        {
            return "";
        }
        return names[index];
    }

    LinkedList<Edge>* getEdges(int index)
    {
        if (index < 0 || index >= count)
        {
            return nullptr;
        }
        return adjacency[index];
    }

    int getWeight(int a, int b)
    {
        if (a < 0 || b < 0 || a >= count || b >= count)
        {
            return 0;
        }
        return matrix[a][b];
    }

    int getLocationCount()
    {
        return count;
    }

    int getRoadCount()
    {
        return roadCount;
    }
};

#endif
