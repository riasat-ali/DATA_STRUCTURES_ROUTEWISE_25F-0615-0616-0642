#include <iostream>
#include <fstream>
#include <string>
#include "MODULE1.h"
#include "MODULE2.h"
#include "MODULE3.h"
#include "MODULE4.h"
#include "MODULE5.h"
#include "MODULE6.h"
#include "MODULE7.h"
#include "MODULE8.h"
#include "REPORTS.h"
#ifdef ROUTEWISE_SFML
#include "NETWORKVIEW.h"
#endif

struct App
{
    RecordManager records;
    DispatchManager dispatcher;
    HistoryManager history;
    ParcelIndex index;
    CityNetwork network;
};

bool inputEnded = false;
bool currentAdmin = true;
string currentUser = "guest";

string trim(string text)
{
    int start = 0;
    int end = (int)text.length();
    while (start < end && (text[start] == ' ' || text[start] == '\t' || text[start] == '\r'))
    {
        start++;
    }
    while (end > start && (text[end - 1] == ' ' || text[end - 1] == '\t' || text[end - 1] == '\r'))
    {
        end--;
    }
    return text.substr(start, end - start);
}

string readLine(string prompt)
{
    cout << prompt;
    string line;
    if (getline(cin, line).fail() == true)
    {
        inputEnded = true;
        return "";
    }
    return trim(line);
}

bool parseInteger(string text, int& value)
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

bool parseDecimal(string text, double& value)
{
    if (text == "" || text.length() > 12)
    {
        return false;
    }
    value = 0;
    double divider = 1;
    bool afterDot = false;
    int digits = 0;
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (text[i] == '.')
        {
            if (afterDot == true)
            {
                return false;
            }
            afterDot = true;
        }
        else if (text[i] >= '0' && text[i] <= '9')
        {
            digits++;
            if (afterDot == false)
            {
                value = value * 10 + (text[i] - '0');
            }
            else
            {
                divider = divider * 10;
                value = value + (text[i] - '0') / divider;
            }
        }
        else
        {
            return false;
        }
    }
    return digits > 0;
}

int readInt(string prompt)
{
    int value;
    if (parseInteger(readLine(prompt), value) == false)
    {
        return -1;
    }
    return value;
}

double readDecimal(string prompt)
{
    double value;
    if (parseDecimal(readLine(prompt), value) == false)
    {
        return -1;
    }
    return value;
}

string nextField(string& line)
{
    int position = (int)line.find('|');
    string field;
    if (position == (int)string::npos)
    {
        field = line;
        line = "";
    }
    else
    {
        field = line.substr(0, position);
        line = line.substr(position + 1);
    }
    return trim(field);
}

string dataPath(string name)
{
    string prefix = "";
    for (int level = 0; level < 4; level++)
    {
        string inDataFolder = prefix + "data/" + name;
        ifstream first(inDataFolder.c_str());
        if (first.is_open() == true)
        {
            return inDataFolder;
        }
        string inSameFolder = prefix + name;
        ifstream second(inSameFolder.c_str());
        if (second.is_open() == true)
        {
            return inSameFolder;
        }
        prefix = "../" + prefix;
    }
    return name;
}

bool locationsKnown(App& app, string source, string destination)
{
    if (app.network.getLocationCount() == 0)
    {
        return true;
    }
    return app.network.findLocation(source) != -1 && app.network.findLocation(destination) != -1;
}

void printLocations(App& app)
{
    int total = app.network.getLocationCount();
    if (total == 0)
    {
        cout << "The city network has no locations yet." << endl;
        return;
    }
    cout << "Available locations: ";
    for (int i = 0; i < total; i++)
    {
        cout << app.network.getName(i);
        if (i < total - 1)
        {
            cout << ", ";
        }
    }
    cout << endl;
}

bool loadCustomers(App& app, string path, int& added, int& skipped)
{
    added = 0;
    skipped = 0;
    ifstream file(path.c_str());
    if (file.is_open() == false)
    {
        return false;
    }
    string line;
    while (getline(file, line))
    {
        line = trim(line);
        if (line == "" || line[0] == '#')
        {
            continue;
        }
        string idText = nextField(line);
        string name = nextField(line);
        string phone = nextField(line);
        string address = trim(line);
        int id;
        if (parseInteger(idText, id) == false || address.find('|') != string::npos)
        {
            skipped++;
            continue;
        }
        if (app.records.registerCustomer(id, name, phone, address) == RESULT_OK)
        {
            added++;
        }
        else
        {
            skipped++;
        }
    }
    return true;
}

bool loadParcels(App& app, string path, int& added, int& skipped)
{
    added = 0;
    skipped = 0;
    ifstream file(path.c_str());
    if (file.is_open() == false)
    {
        return false;
    }
    string line;
    while (getline(file, line))
    {
        line = trim(line);
        if (line == "" || line[0] == '#')
        {
            continue;
        }
        string trackingText = nextField(line);
        string customerText = nextField(line);
        string source = nextField(line);
        string destination = nextField(line);
        string weightText = nextField(line);
        string priorityText = trim(line);
        int trackingId;
        int customerId;
        int priority;
        double weight;
        if (parseInteger(trackingText, trackingId) == false || parseInteger(customerText, customerId) == false
            || parseDecimal(weightText, weight) == false || parseInteger(priorityText, priority) == false)
        {
            skipped++;
            continue;
        }
        if (locationsKnown(app, source, destination) == false)
        {
            skipped++;
            continue;
        }
        if (app.records.registerParcel(trackingId, customerId, source, destination, weight, priority) == RESULT_OK)
        {
            app.index.add(app.records.findParcel(trackingId));
            added++;
        }
        else
        {
            skipped++;
        }
    }
    return true;
}

void loadStartupData(App& app)
{
    int added;
    int roads;
    int skipped;
    bool missing = false;
    if (app.network.loadFromFile(dataPath("network.txt"), added, roads, skipped) == true)
    {
        cout << "Network loaded: " << added << " locations, " << roads << " roads";
        cout << " (" << skipped << " skipped)" << endl;
    }
    else
    {
        cout << "network.txt not found. Starting with an empty network." << endl;
        missing = true;
    }
    if (loadCustomers(app, dataPath("customers.txt"), added, skipped) == true)
    {
        cout << "Customers loaded: " << added << " (" << skipped << " skipped)" << endl;
    }
    else
    {
        cout << "customers.txt not found. Starting with no customers." << endl;
        missing = true;
    }
    if (loadParcels(app, dataPath("parcels.txt"), added, skipped) == true)
    {
        cout << "Parcels loaded: " << added << " (" << skipped << " skipped)" << endl;
    }
    else
    {
        cout << "parcels.txt not found. Starting with no parcels." << endl;
        missing = true;
    }
    if (missing == true)
    {
        cout << "Hint: put network.txt, customers.txt and parcels.txt next to main.cpp (the project folder) or inside a data folder there." << endl;
    }
}

string findRole(string path, string username, string password)
{
    ifstream file(path.c_str());
    if (file.is_open() == false)
    {
        return "";
    }
    string line;
    while (getline(file, line))
    {
        line = trim(line);
        if (line == "" || line[0] == '#')
        {
            continue;
        }
        string fileUser = nextField(line);
        string filePassword = nextField(line);
        string role = trim(line);
        if (fileUser == username && filePassword == password)
        {
            if (role == "admin" || role == "dispatcher")
            {
                return role;
            }
        }
    }
    return "";
}

bool runLogin()
{
    string path = dataPath("users.txt");
    ifstream test(path.c_str());
    if (test.is_open() == false)
    {
        cout << "users.txt not found. Login is disabled and you are working as Admin." << endl;
        return true;
    }
    test.close();
    cout << endl << "LOGIN" << endl;
    for (int attempt = 1; attempt <= 3; attempt++)
    {
        string username = readLine("Username: ");
        string password = readLine("Password: ");
        if (inputEnded == true)
        {
            return false;
        }
        string role = findRole(path, username, password);
        if (role == "admin")
        {
            currentAdmin = true;
            currentUser = username;
            return true;
        }
        if (role == "dispatcher")
        {
            currentAdmin = false;
            currentUser = username;
            return true;
        }
        cout << "Wrong username or password (" << attempt << " of 3)." << endl;
    }
    cout << "Too many failed attempts." << endl;
    return false;
}

bool optionAllowed(int choice)
{
    if (currentAdmin == true)
    {
        return true;
    }
    if (choice == 1 || choice == 2 || choice == 11 || choice == 15 || choice == 16 || choice == 19)
    {
        return false;
    }
    return true;
}

void printMenu()
{
    cout << endl;
    cout << "=========================================" << endl;
    cout << " ROUTEWISE DELIVERY SYSTEM" << endl;
    cout << "=========================================" << endl;
    if (currentAdmin == true)
    {
        cout << " User: " << currentUser << " (Admin)" << endl;
    }
    else
    {
        cout << " User: " << currentUser << " (Dispatcher)" << endl;
    }
    cout << "1. Register Customer" << endl;
    cout << "2. Register Parcel" << endl;
    cout << "3. Search Parcel" << endl;
    cout << "4. Add Normal Delivery Request" << endl;
    cout << "5. Add Urgent Delivery Request" << endl;
    cout << "6. Process Next Delivery" << endl;
    cout << "7. Mark Parcel as Delivered" << endl;
    cout << "8. Undo Last Operation" << endl;
    cout << "9. Display Pending Deliveries" << endl;
    cout << "10. Display Records (parcels, customers, history)" << endl;
    cout << "11. City Network (display, add location, add road, load)" << endl;
    cout << "12. BFS Network Traversal" << endl;
    cout << "13. DFS Network Traversal" << endl;
    cout << "14. Find Shortest Delivery Route" << endl;
    cout << "15. Generate Minimum Delivery Network" << endl;
    cout << "16. Compare BST and AVL Performance" << endl;
    cout << "17. Display System Statistics" << endl;
    cout << "18. Exit" << endl;
    cout << "--- Bonus ---" << endl;
    cout << "19. Reports and Export" << endl;
#ifdef ROUTEWISE_SFML
    cout << "20. Network Map (SFML window)" << endl;
#endif
}

void registerCustomerMenu(App& app)
{
    int id = readInt("Customer ID: ");
    string name = readLine("Name: ");
    string phone = readLine("Phone: ");
    string address = readLine("Address: ");
    if (inputEnded == true)
    {
        return;
    }
    ResultCode result = app.records.registerCustomer(id, name, phone, address);
    if (result == RESULT_OK)
    {
        cout << "Customer registered." << endl;
    }
    else if (result == RESULT_DUPLICATE)
    {
        cout << "A customer with this ID already exists." << endl;
    }
    else
    {
        cout << "Invalid data. The ID must be a positive number and no field can be empty." << endl;
    }
}

void registerParcelMenu(App& app)
{
    int trackingId = readInt("Tracking ID: ");
    int customerId = readInt("Customer ID: ");
    printLocations(app);
    string source = readLine("Source: ");
    string destination = readLine("Destination: ");
    double weight = readDecimal("Weight (kg): ");
    int priority = readInt("Priority (1 = lowest, 5 = highest): ");
    if (inputEnded == true)
    {
        return;
    }
    if (locationsKnown(app, source, destination) == false)
    {
        cout << "Source and destination must be locations of the city network." << endl;
        return;
    }
    ResultCode result = app.records.registerParcel(trackingId, customerId, source, destination, weight, priority);
    if (result == RESULT_OK)
    {
        app.index.add(app.records.findParcel(trackingId));
        cout << "Parcel registered. Status: Registered." << endl;
    }
    else if (result == RESULT_DUPLICATE)
    {
        cout << "A parcel with this tracking ID already exists." << endl;
    }
    else if (result == RESULT_NOT_FOUND)
    {
        cout << "No customer with this ID. Register the customer first." << endl;
    }
    else
    {
        cout << "Invalid data. Check: positive IDs, weight above 0, priority 1 to 5, source different from destination." << endl;
    }
}

void searchParcelMenu(App& app)
{
    int id = readInt("Tracking ID: ");
    if (inputEnded == true)
    {
        return;
    }
    Parcel* parcel = app.records.findParcel(id);
    if (parcel == nullptr)
    {
        cout << "No parcel with this tracking ID." << endl;
        return;
    }
    cout << "Found using the hash table:" << endl;
    printParcel(parcel);
    Customer* customer = app.records.findCustomer(parcel->customerId);
    if (customer != nullptr)
    {
        cout << "Customer    : " << customer->name << " (" << customer->phone << ")" << endl;
    }
    int steps;
    app.index.search(id, steps);
    cout << "The AVL tree finds it in " << steps << " step(s)." << endl;
}

void addRequestMenu(App& app, bool urgent)
{
    int id = readInt("Tracking ID: ");
    if (inputEnded == true)
    {
        return;
    }
    Parcel* parcel = app.records.findParcel(id);
    ResultCode result;
    if (urgent == true)
    {
        result = app.dispatcher.addUrgentRequest(parcel);
    }
    else
    {
        result = app.dispatcher.addNormalRequest(parcel);
    }
    if (result == RESULT_NOT_FOUND)
    {
        cout << "No parcel with this tracking ID." << endl;
    }
    else if (result == RESULT_DUPLICATE)
    {
        cout << "This parcel already has a delivery request or was already processed." << endl;
    }
    else if (urgent == true)
    {
        cout << "Urgent request added (priority " << parcel->priority << "). Urgent pending: "
            << app.dispatcher.getUrgentCount() << endl;
    }
    else
    {
        cout << "Normal request added. Normal pending: " << app.dispatcher.getNormalCount() << endl;
    }
}

void processNextMenu(App& app)
{
    Parcel* parcel = nullptr;
    if (app.history.processNext(app.dispatcher, parcel) == false)
    {
        cout << "No pending deliveries." << endl;
        return;
    }
    if (parcel->urgent == true)
    {
        cout << "Dispatched (urgent): ";
    }
    else
    {
        cout << "Dispatched (normal): ";
    }
    printParcelLine(parcel);
}

void markDeliveredMenu(App& app)
{
    int id = readInt("Tracking ID: ");
    if (inputEnded == true)
    {
        return;
    }
    Parcel* parcel = app.records.findParcel(id);
    ResultCode result = app.history.markDelivered(parcel);
    if (result == RESULT_NOT_FOUND)
    {
        cout << "No parcel with this tracking ID." << endl;
    }
    else if (result == RESULT_INVALID)
    {
        cout << "Only a dispatched parcel can be delivered. Current status: " << statusToText(parcel->status) << endl;
    }
    else
    {
        cout << "Parcel " << id << " marked as delivered." << endl;
    }
}

void undoMenu(App& app)
{
    UndoRecord record;
    if (app.history.undoLast(app.dispatcher, record) == false)
    {
        cout << "Nothing to undo." << endl;
        return;
    }
    cout << "Undone: parcel " << record.parcel->trackingId << " is " << statusToText(record.previousStatus) << " again." << endl;
}

void recordsMenu(App& app)
{
    cout << "1. Parcel records (sorted by tracking ID)" << endl;
    cout << "2. Customer records" << endl;
    cout << "3. Delivery history" << endl;
    int choice = readInt("Choice: ");
    if (choice == 1)
    {
        if (app.index.size() == 0)
        {
            cout << "No parcels registered." << endl;
        }
        else
        {
            app.index.displaySorted();
        }
    }
    else if (choice == 2)
    {
        app.records.displayCustomers();
    }
    else if (choice == 3)
    {
        app.history.displayHistory();
    }
    else if (inputEnded == false)
    {
        cout << "Invalid choice." << endl;
    }
}

void networkMenu(App& app)
{
    while (inputEnded == false)
    {
        cout << endl;
        cout << "CITY NETWORK" << endl;
        cout << "1. Display network" << endl;
        cout << "2. Add location" << endl;
        cout << "3. Add road" << endl;
        cout << "4. Load network from file" << endl;
        cout << "0. Back" << endl;
        int choice = readInt("Choice: ");
        if (inputEnded == true || choice == 0)
        {
            return;
        }
        if (choice == 1)
        {
            app.network.displayNetwork();
        }
        else if (choice == 2)
        {
            string name = readLine("Location name: ");
            ResultCode result = app.network.addLocation(name);
            if (result == RESULT_OK)
            {
                cout << "Location added." << endl;
            }
            else if (result == RESULT_DUPLICATE)
            {
                cout << "This location already exists." << endl;
            }
            else if (inputEnded == false)
            {
                cout << "The name cannot be empty." << endl;
            }
        }
        else if (choice == 3)
        {
            printLocations(app);
            string from = readLine("First location: ");
            string to = readLine("Second location: ");
            int distance = readInt("Distance (km): ");
            if (inputEnded == true)
            {
                return;
            }
            ResultCode result = app.network.addRoad(from, to, distance);
            if (result == RESULT_OK)
            {
                cout << "Road added." << endl;
            }
            else if (result == RESULT_NOT_FOUND)
            {
                cout << "One of the locations was not found." << endl;
            }
            else if (result == RESULT_DUPLICATE)
            {
                cout << "A road between these locations already exists." << endl;
            }
            else
            {
                cout << "Invalid road. The distance must be a positive whole number and the locations must be different." << endl;
            }
        }
        else if (choice == 4)
        {
            string path = readLine("File name (press Enter for the default network file): ");
            if (path == "")
            {
                path = dataPath("network.txt");
            }
            int locations;
            int roads;
            int skipped;
            if (app.network.loadFromFile(path, locations, roads, skipped) == false)
            {
                cout << "Could not open " << path << "." << endl;
            }
            else
            {
                cout << "Loaded " << locations << " locations and " << roads << " roads (" << skipped << " skipped)." << endl;
            }
        }
        else
        {
            cout << "Invalid choice." << endl;
        }
    }
}

void traversalMenu(App& app, bool useBfs)
{
    printLocations(app);
    string start = readLine("Start location: ");
    string destination = readLine("Destination to check (press Enter to skip): ");
    if (inputEnded == true)
    {
        return;
    }
    bool reachable;
    ResultCode result = runTraversal(app.network, start, destination, useBfs, reachable);
    if (result == RESULT_INVALID)
    {
        cout << "The city network is empty." << endl;
    }
    else if (result == RESULT_NOT_FOUND)
    {
        cout << "Location not found. Check the spelling." << endl;
    }
}

void shortestRouteMenu(App& app)
{
    printLocations(app);
    string source = readLine("Source: ");
    string destination = readLine("Destination: ");
    if (inputEnded == true)
    {
        return;
    }
    bool routeExists;
    long long distance;
    ResultCode result = shortestRoute(app.network, source, destination, routeExists, distance);
    if (result == RESULT_INVALID)
    {
        cout << "The city network is empty." << endl;
    }
    else if (result == RESULT_NOT_FOUND)
    {
        cout << "Location not found. Check the spelling." << endl;
    }
}

void minimumNetworkMenu(App& app)
{
    long long cost;
    int parts;
    if (buildMinimumNetwork(app.network, cost, parts) == RESULT_INVALID)
    {
        cout << "The city network is empty." << endl;
    }
}

void compareMenu(App& app)
{
    app.index.compare();
    int total = app.index.size();
    if (total == 0 || total > 31)
    {
        return;
    }
    string answer = readLine("Show the tree structures? (y/n): ");
    if (answer == "y" || answer == "Y")
    {
        app.index.displayBSTStructure();
        cout << endl;
        app.index.displayAVLStructure();
    }
}

void statisticsMenu(App& app)
{
    cout << "SYSTEM STATISTICS" << endl;
    cout << "Customers registered     : " << app.records.getCustomerCount() << endl;
    cout << "Parcels registered       : " << app.records.getParcelCount() << endl;
    cout << "Pending urgent deliveries: " << app.dispatcher.getUrgentCount() << endl;
    cout << "Pending normal deliveries: " << app.dispatcher.getNormalCount() << endl;
    cout << "Delivery history entries : " << app.history.getHistoryCount() << endl;
    cout << "Operations that can be undone: " << app.history.getUndoCount() << endl;
    cout << "Network locations        : " << app.network.getLocationCount() << endl;
    cout << "Network roads            : " << app.network.getRoadCount() << endl;
    cout << "BST height / AVL height  : " << app.index.getBSTHeight() << " / " << app.index.getAVLHeight() << endl;
}

void reportsMenu(App& app)
{
    cout << "1. Show delivery report" << endl;
    cout << "2. Save delivery report to a file" << endl;
    cout << "3. Export completed deliveries (CSV file)" << endl;
    int choice = readInt("Choice: ");
    if (choice == 1)
    {
        writeReport(app.records, app.dispatcher, app.history, app.network, cout);
    }
    else if (choice == 2)
    {
        string path = readLine("File name (press Enter for delivery_report.txt): ");
        if (path == "")
        {
            path = "delivery_report.txt";
        }
        ofstream file(path.c_str());
        if (file.is_open() == false)
        {
            cout << "Could not create " << path << "." << endl;
            return;
        }
        writeReport(app.records, app.dispatcher, app.history, app.network, file);
        file.close();
        cout << "Report saved to " << path << "." << endl;
    }
    else if (choice == 3)
    {
        if (countCompleted(app.history) == 0)
        {
            cout << "No completed deliveries yet. Mark a parcel as delivered first." << endl;
            return;
        }
        string path = readLine("File name (press Enter for completed_deliveries.csv): ");
        if (path == "")
        {
            path = "completed_deliveries.csv";
        }
        ofstream file(path.c_str());
        if (file.is_open() == false)
        {
            cout << "Could not create " << path << "." << endl;
            return;
        }
        int written = writeCompletedDeliveries(app.records, app.history, file);
        file.close();
        cout << written << " completed deliveries exported to " << path << "." << endl;
    }
    else if (inputEnded == false)
    {
        cout << "Invalid choice." << endl;
    }
}

#ifdef ROUTEWISE_SFML
void networkMapMenu(App& app)
{
    if (app.network.getLocationCount() == 0)
    {
        cout << "The city network is empty." << endl;
        return;
    }
    printLocations(app);
    string source = readLine("Route to highlight - source (press Enter to skip): ");
    string destination = "";
    if (source != "")
    {
        destination = readLine("Route to highlight - destination: ");
    }
    if (inputEnded == true)
    {
        return;
    }
    LinkedList<int> route;
    bool routeExists = false;
    long long routeDistance = 0;
    if (source != "")
    {
        ResultCode result = findShortestPath(app.network, source, destination, route, routeExists, routeDistance);
        if (result != RESULT_OK)
        {
            cout << "Location not found. The map will open without a route." << endl;
        }
        else if (routeExists == false)
        {
            cout << "No route exists between these locations. The map will open without a route." << endl;
        }
    }
    LinkedList<MSTEdge> tree;
    long long treeCost;
    int parts;
    computeMinimumNetwork(app.network, tree, treeCost, parts);
    cout << "Map window opened. Keys: 1 = network, 2 = shortest route, 3 = minimum spanning tree, Esc = close." << endl;
    showNetworkWindow(app.network, route, routeDistance, tree, treeCost);
}
#endif

int main()
{
    App app;
    loadStartupData(app);
    if (runLogin() == false)
    {
        return 0;
    }

    bool running = true;
    while (running == true && inputEnded == false)
    {
        printMenu();
        int choice = readInt("Enter your choice: ");
        if (inputEnded == true)
        {
            break;
        }
        cout << endl;
        if (optionAllowed(choice) == false)
        {
            cout << "Access denied. This option needs the Admin role." << endl;
            continue;
        }
        if (choice == 1)
        {
            registerCustomerMenu(app);
        }
        else if (choice == 2)
        {
            registerParcelMenu(app);
        }
        else if (choice == 3)
        {
            searchParcelMenu(app);
        }
        else if (choice == 4)
        {
            addRequestMenu(app, false);
        }
        else if (choice == 5)
        {
            addRequestMenu(app, true);
        }
        else if (choice == 6)
        {
            processNextMenu(app);
        }
        else if (choice == 7)
        {
            markDeliveredMenu(app);
        }
        else if (choice == 8)
        {
            undoMenu(app);
        }
        else if (choice == 9)
        {
            app.dispatcher.displayPending();
        }
        else if (choice == 10)
        {
            recordsMenu(app);
        }
        else if (choice == 11)
        {
            networkMenu(app);
        }
        else if (choice == 12)
        {
            traversalMenu(app, true);
        }
        else if (choice == 13)
        {
            traversalMenu(app, false);
        }
        else if (choice == 14)
        {
            shortestRouteMenu(app);
        }
        else if (choice == 15)
        {
            minimumNetworkMenu(app);
        }
        else if (choice == 16)
        {
            compareMenu(app);
        }
        else if (choice == 17)
        {
            statisticsMenu(app);
        }
        else if (choice == 18)
        {
            cout << "Goodbye." << endl;
            running = false;
        }
        else if (choice == 19)
        {
            reportsMenu(app);
        }
#ifdef ROUTEWISE_SFML
        else if (choice == 20)
        {
            networkMapMenu(app);
        }
#endif
        else
        {
            cout << "Invalid choice. Enter a number from the menu." << endl;
        }
    }
    return 0;
}