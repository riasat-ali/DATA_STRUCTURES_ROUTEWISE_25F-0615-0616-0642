<div align="center">

<img src="banner.svg" alt="RouteWise - Smart Delivery and Route Optimization System" width="100%">

<br>

![C++](https://img.shields.io/badge/C%2B%2B-11-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Data Structures](https://img.shields.io/badge/Data%20Structures-from%20scratch-8b5cf6?style=for-the-badge)
![STL containers](https://img.shields.io/badge/STL%20containers-0-22c55e?style=for-the-badge)
![Memory](https://img.shields.io/badge/ASan%20%2B%20UBSan-clean-f97316?style=for-the-badge)
![SFML](https://img.shields.io/badge/SFML-2.6%20%7C%203.x%20(optional)-4ade80?style=for-the-badge)
![FAST-NUCES](https://img.shields.io/badge/FAST--NUCES-CL2001-0ea5e9?style=for-the-badge)

**A console delivery system where every data structure is built by hand and every one of them has a real job to do.**

</div>

<img src="divider.svg" width="100%" alt="">

## ✨ What is RouteWise?

RouteWise runs the day of a courier company: customers and parcels are registered, urgent parcels jump the queue, every status change can be undone, parcels are searchable in a split second, and the city road network is used to find the **shortest delivery route** and the **cheapest road network that connects every location**.

It is the semester project of **CL2001 - Data Structures Lab**. The point is not isolated demos: linked lists, stacks, queues, a heap, a hash table, a BST, an AVL tree and a graph are all **implemented from scratch and wired into one application**. No `vector`, `map`, `queue` or any other STL container is used.

<div align="center">
<img src="network.svg" alt="Animated sample network: Dijkstra route and Prim minimum spanning tree" width="720">
<br>
<sub>The sample network from <code>data/network.txt</code>, alternating between the shortest route (Dijkstra) and the minimum spanning tree (Prim).</sub>
</div>

<img src="divider.svg" width="100%" alt="">

## 🧩 Features

| # | Module | What it does | Built with |
|:-:|---|---|---|
| 1 | 📦 **Customer and parcel management** | Register customers and parcels, instant lookup by tracking ID | Linked list, **hash table** (linear probing, rehashing) |
| 2 | 🚚 **Request and dispatch** | Normal requests in arrival order, urgent ones by priority (ties by arrival) | **Queue**, binary **heap** |
| 3 | ⏪ **History and undo** | Log of every dispatch and delivery, undo of the last status change | Linked list, **stack** |
| 4 | 🌳 **Parcel search trees** | Ordered parcel index, BST vs AVL height comparison | **BST**, **AVL tree** (4 rotation cases) |
| 5 | 🗺️ **City network** | Locations and weighted two-way roads, list and matrix views | **Graph** (adjacency list and matrix) |
| 6 | 🔎 **Network exploration** | Traversal order and reachability check | **BFS** (queue), **DFS** (stack) |
| 7 | 🧭 **Best delivery route** | Shortest route and total distance | **Dijkstra** |
| 8 | 🏗️ **Network planning** | Cheapest set of roads that connects every location | **Prim** (minimum spanning tree) |

**🎁 Bonus features**

- 📊 Delivery statistics and reports (on screen or saved to a file)
- 📁 Export of completed deliveries to CSV (opens in Excel)
- 🔐 Administrator and dispatcher login roles
- 🖼️ Visual display of the road network (SFML window, optional)

## 👥 Team

<table align="center">
<tr>
<td align="center" width="33%">
<h3>Rana Riasat Ali Khan</h3>
<code>25F-0642</code><br><br>
<b>Modules 3, 4 and 8</b><br>
History and undo<br>BST and AVL trees<br>Minimum spanning tree
</td>
<td align="center" width="33%">
<h3>Mohammad Uzair Younas</h3>
<code>25F-0615</code><br><br>
<b>Modules 1, 2 and main</b><br>
Records and hash table<br>Dispatch queue and heap<br>Menu, login, integration
</td>
<td align="center" width="33%">
<h3>Mohammad Hasnain Fareed</h3>
<code>25F-0616</code><br><br>
<b>Modules 5, 6 and 7</b><br>
City network graph<br>BFS and DFS<br>Dijkstra shortest route
</td>
</tr>
</table>

<p align="center"><sub>FAST-NUCES, Chiniot-Faisalabad Campus · CL2001 Data Structures Lab · Fall 2026</sub></p>

<img src="divider.svg" width="100%" alt="">

## 🚀 Quick start

```bash
g++ -std=c++11 main.cpp -o routewise
./routewise
```

Then log in as `admin` / `admin123`. The sample data loads automatically.

<details>
<summary><b>🪟 Visual Studio</b></summary>

1. Create a C++ Console App project and add `main.cpp`, the `include` folder and the `data` folder (or copy them into the project folder).
2. Build and run. The program looks for the data files in `data/`, next to `main.cpp`, or up to three folders above the program.

</details>

<details>
<summary><b>🖼️ Optional network map (SFML 2.6 or 3.x)</b></summary>

- Define `ROUTEWISE_SFML` (g++: `-DROUTEWISE_SFML`; Visual Studio: Preprocessor Definitions).
- Link `sfml-graphics`, `sfml-window`, `sfml-system` and keep the SFML DLLs next to the executable. SFML 3 needs C++17.
- g++ example: `g++ -std=c++17 -DROUTEWISE_SFML main.cpp -o routewise -lsfml-graphics -lsfml-window -lsfml-system`
- Without the definition the program builds without SFML and menu option 20 is not shown.
- In the window: `1` network, `2` shortest route, `3` minimum spanning tree, `Esc` closes.

</details>

<details>
<summary><b>🔐 Login accounts</b> (<code>data/users.txt</code>)</summary>

| User | Password | Role |
|---|---|---|
| `admin` | `admin123` | Admin: every menu option |
| `dispatcher` | `dispatch123` | Dispatcher: daily operations. Options 1, 2, 11, 15, 16 and 19 are refused |

If `users.txt` is missing, login is disabled and the program runs as Admin.

</details>

<details>
<summary><b>📄 Data files</b></summary>

Fields are separated by `|`, lines starting with `#` are comments, invalid lines are skipped and counted.

- `network.txt`: `L|location` and `R|location1|location2|km`
- `customers.txt`: `customerId|name|phone|address`
- `parcels.txt`: `trackingId|customerId|source|destination|weightKg|priority(1-5)`
- `users.txt`: `username|password|admin or dispatcher`

The program is not hard-coded to the sample data: everything can also be entered through the menu (option 11 adds locations and roads, or loads another network file).

</details>

## 🎛️ Menu

```
 1. Register Customer               10. Display Records (parcels, customers, history)
 2. Register Parcel                 11. City Network (display, add location, add road, load)
 3. Search Parcel                   12. BFS Network Traversal
 4. Add Normal Delivery Request     13. DFS Network Traversal
 5. Add Urgent Delivery Request     14. Find Shortest Delivery Route
 6. Process Next Delivery           15. Generate Minimum Delivery Network
 7. Mark Parcel as Delivered        16. Compare BST and AVL Performance
 8. Undo Last Operation             17. Display System Statistics
 9. Display Pending Deliveries      18. Exit
                                    19. Reports and Export            (bonus)
                                    20. Network Map, SFML window      (bonus, optional)
```

## 🔄 How it works

**The life of a parcel.** Undo walks the same road backwards.

```mermaid
stateDiagram-v2
    [*] --> Registered: register parcel
    Registered --> Pending: normal or urgent request
    Pending --> Dispatched: process next
    Dispatched --> Delivered: mark delivered
    Delivered --> Dispatched: undo
    Dispatched --> Pending: undo (back in its exact place)
```

**Who gets dispatched next.**

```mermaid
flowchart TD
    A[Process next delivery] --> B{Urgent heap empty?}
    B -- no --> C[Take the highest priority, ties go to the earlier arrival]
    B -- yes --> D{Normal queue empty?}
    D -- no --> E[Take the first parcel in line]
    D -- yes --> F[No pending deliveries]
    C --> G[Status becomes Dispatched, undo record pushed on the stack]
    E --> G
```

**How the modules fit together.**

```mermaid
flowchart LR
    M["main.cpp<br/>menu and login"] --> R["Module 1<br/>hash table and records"]
    M --> D["Module 2<br/>queue and heap"]
    M --> H["Module 3<br/>list and undo stack"]
    M --> T["Module 4<br/>BST and AVL"]
    M --> N["Module 5<br/>graph"]
    N --> B["Module 6<br/>BFS and DFS"]
    N --> S["Module 7<br/>Dijkstra"]
    N --> P["Module 8<br/>Prim MST"]
    D --> H
```

<img src="divider.svg" width="100%" alt="">

## 🎬 Demo walk-through (sample data)

<details open>
<summary><b>The required demonstration scenario, step by step</b></summary>

1. **Hash lookup:** option 3, tracking ID `1005`: found with customer details, and the AVL tree finds it in a few steps.
2. **Normal and urgent dispatch:** option 4 for `1005` and `1001`, option 5 for `1002` (priority 5), `1003` (priority 5) and `1009` (priority 4). Option 9 lists the urgent parcels as 1002, 1003, 1009 (priority first, ties by arrival) and the normal parcels as 1005, 1001. Option 6 four times dispatches 1002, 1003, 1009, 1005: urgent first, normal only when no urgent parcel is left.
3. **Undo:** option 7 for `1002`, then option 8: parcel 1002 is back to *Dispatched*. Another undo puts the last dispatched parcel back in its exact place in the heap or queue.
4. **BST vs AVL:** option 16. Registration order gives height 4 for both trees; the same 10 parcels inserted in ascending ID order give **BST height 10 and AVL height 4** (6 rotations).
5. **BFS and DFS from Warehouse:**
   - BFS: Warehouse → City Center → Industrial Area → Railway Station → University → Hospital → Residential Area → Airport
   - DFS: Warehouse → City Center → University → Airport → Hospital → Residential Area → Railway Station → Industrial Area
6. **Shortest path:** option 14, Warehouse to Airport: `Warehouse -> City Center -> University -> Airport`, **18 km**.
7. **Minimum spanning tree:** option 15: 7 of 14 roads, **34 km** (all roads together: 95 km, saving 61 km).

</details>

## 📸 Screenshots

| Parcel registration | Priority dispatching |
|:-:|:-:|
| ![Parcel registration](docs/screenshots/01_parcel_registration.png) | ![Priority dispatching](docs/screenshots/02_priority_dispatch.png) |

| Tracking lookup | Route optimization |
|:-:|:-:|
| ![Tracking lookup](docs/screenshots/03_tracking_lookup.png) | ![Route optimization](docs/screenshots/04_route_optimization.png) |

| BST vs AVL | Minimum spanning tree |
|:-:|:-:|
| ![BST vs AVL](docs/screenshots/05_bst_avl_compare.png) | ![Minimum spanning tree](docs/screenshots/06_minimum_spanning_tree.png) |

| Network map (SFML) | Delivery report |
|:-:|:-:|
| ![Network map](docs/screenshots/07_network_map.png) | ![Delivery report](docs/screenshots/08_report.png) |

## 🧱 Project structure

```
RouteWise/
├── main.cpp                 menu, login, input handling (the only file that is compiled)
├── include/
│   ├── LinkedList.h  Stack.h  Queue.h  Heap.h     custom templates
│   ├── Models.h                                    Customer, Parcel, ParcelStatus
│   ├── Module1.h ... Module8.h                     one header per module
│   ├── Reports.h                                   bonus: statistics and CSV export
│   └── NetworkView.h                               bonus: SFML network map
├── data/                    sample dataset and login accounts
├── docs/                    UML diagrams, screenshots, animated README assets
└── README.md
```

Template classes (`LinkedList`, `Stack`, `Queue`, `Heap`) live completely inside their header. Only `main.cpp` is compiled, so there is nothing else to link.

<img src="divider.svg" width="100%" alt="">

## ⏱️ Time complexity

n = number of records, V = locations, E = roads, k = elements in the structure.

<details>
<summary><b>Show the full table</b></summary>

| Operation | Time |
|---|---|
| Linked list push front/back, pop front | O(1) |
| Linked list remove at index | O(n) |
| Stack push / pop / peek | O(1) |
| Queue enqueue / dequeue | O(1) |
| Heap insert / extract top | O(log k) |
| Hash table insert / find (linear probing, load factor ≤ 0.5) | O(1) average, O(n) worst case |
| Hash table rehash | O(n), rare |
| Customer lookup (linked list) | O(n) |
| Add normal request / add urgent request | O(1) / O(log k) |
| Process next delivery | O(1) queue, O(log k) heap |
| Undo | O(1) pop plus restore: O(1) queue, O(log k) heap |
| BST insert / search | O(log n) average, O(n) worst case |
| AVL insert / search | O(log n) always |
| Tree traversal | O(n) |
| Add road / add location | O(1) amortized |
| Find location by name | O(V) |
| BFS / DFS (adjacency list) | O(V + E) |
| Dijkstra (minimum found by scanning) | O(V² + E) |
| Prim (adjacency matrix) | O(V²) |

Memory: adjacency list O(V + E), adjacency matrix O(V²).

</details>

## 🛠️ Implementation notes

<details>
<summary><b>Design decisions and quality checks</b></summary>

- **Ownership is explicit:** the hash table owns all `Parcel` records, `RecordManager` owns all customers, every other structure (queue, heap, history, trees) only keeps `Parcel*` pointers. All memory is freed when the program ends.
- **Nothing crashes on bad input:** every operation validates and reports a result (`OK`, `DUPLICATE`, `NOT_FOUND`, `INVALID`): empty structures, duplicate IDs, unknown locations, non-positive weights, disconnected networks, wrong menu input.
- **Undo** covers the status-changing operations *Process Next* and *Mark Delivered*. A request that was added to the queue or heap cannot be undone, because removing an element from the middle of a heap or queue is not an operation of those structures.
- **Dijkstra and Prim** use simple minimum scans instead of a heap-based priority queue because the networks are small and the code is easier to explain.
- **Verification:** the shortest-path and spanning-tree code was checked against independent implementations (Floyd-Warshall and Kruskal) on random networks, and the whole program was run with AddressSanitizer and UBSan without errors.

</details>

<img src="divider.svg" width="100%" alt="">

<div align="center">

**RouteWise** · built with ☕ and a lot of pointers by Rana Riasat Ali Khan, Mohammad Uzair Younas and Mohammad Hasnain Fareed

<sub>FAST-NUCES Chiniot-Faisalabad Campus · CL2001 Data Structures Lab · Fall 2026</sub>

</div>
