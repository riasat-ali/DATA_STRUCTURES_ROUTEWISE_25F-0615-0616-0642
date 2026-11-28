[github_readme (4).md](https://github.com/user-attachments/files/35556903/github_readme.4.md)
<div align="center">

<!-- 🔥 HERO NEON WAVE BANNER -->
<img src="https://capsule-render.vercel.app/api?type=waving&color=0:050811,25:0f172a,55:1d4ed8,80:0284c7,100:06b6d4&height=230&section=header&text=ROUTEWISE&fontSize=76&fontColor=ffffff&fontAlignY=38&desc=Zero-STL%20Smart%20Delivery%2C%20Priority%20Dispatch%20%26%20Route%20Optimization%20Engine&descAlignY=62&descSize=17" width="100%" alt="RouteWise Header Banner" />

<!-- ⌨️ DYNAMIC TYPING SVG SUBTITLE -->
<a href="https://git.io/typing-svg">
  <img src="https://readme-typing-svg.herokuapp.com?font=Fira+Code&weight=700&size=18&duration=2800&pause=900&color=38BDF8&center=true&vCenter=true&width=860&lines=0%25+STL+Containers+%7C+100%25+Hand-Crafted+Raw+C%2B%2B+Pointers+%26+Templates;Dijkstra+Routing+%7C+Prim's+MST+%7C+AVL+Trees+%7C+SFML+3.0+Live+Map" alt="Typing SVG" />
</a>

<br/>

<!-- 🏅 HIGH-IMPACT TECH & UNIVERSITY BADGES -->
<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-ISO_17%2F20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" />
  <img src="https://img.shields.io/badge/SFML-3.0_Engine-8CC445?style=for-the-badge&logo=sfml&logoColor=white" />
  <img src="https://img.shields.io/badge/STL_Containers-ZERO_(0%25)-DC2626?style=for-the-badge&logo=probot&logoColor=white" />
  <img src="https://img.shields.io/badge/Memory_Leaks-0_Bytes_(RAII)-10B981?style=for-the-badge&logo=checkmarx&logoColor=white" />
  <img src="https://img.shields.io/badge/FAST--NUCES-Chiniot--Faisalabad-1E3A8A?style=for-the-badge&logo=academia&logoColor=white" />
</p>

<!-- ⚡ QUICK TELEPORT BAR -->
<p align="center">
  <a href="#-why-routewise-exists">🔥 The Hook</a> •
  <a href="#-three-tier-system-architecture">🗺️ Architecture</a> •
  <a href="#-parcel-lifecycle--rollback-state-machine">🔄 Lifecycle</a> •
  <a href="#-custom-data-structures-arsenal">⚙️ Custom ADTs</a> •
  <a href="#-live-visual-showcase">📸 Visual Showcase</a> •
  <a href="#-speed--benchmark-arena">⚡ Benchmarks</a> •
  <a href="#-launch-in-60-seconds">🚀 Quick Start</a> •
  <a href="#-the-engineering-squad">👨‍💻 Squad</a>
</p>

<img src="https://user-images.githubusercontent.com/73097560/115834477-dbab4500-a447-11eb-908a-139a6edaec5c.gif" width="100%">

</div>

## 🔥 Why RouteWise Exists

Picture a bustling metropolitan courier hub processing **hundreds of parcels every hour**—from everyday e-commerce packages to **life-critical hospital deliveries** that cannot afford a single minute of delay.

In legacy systems built on unindexed lists and manual dispatching:
<table>
  <tr>
    <td width="50%" valign="top">
      <h3>❌ Without RouteWise (Chaos)</h3>
      <ul>
        <li>🐌 <b>Sluggish $\mathcal{O}(N)$ Lookups:</b> Customer support stalls scanning records linearly.</li>
        <li>🚨 <b>Priority Gridlock:</b> Urgent medical parcels wait behind routine shipments.</li>
        <li>💥 <b>No Undo Safety Net:</b> One wrong status update corrupts delivery logs permanently.</li>
        <li>⛽ <b>Wasted Fuel & Mileage:</b> Drivers take unoptimized routes across disconnected roads.</li>
      </ul>
    </td>
    <td width="50%" valign="top">
      <h3>✅ With RouteWise (Precision)</h3>
      <ul>
        <li>⚡ <b>Instant $\mathcal{O}(1)$ Tracking:</b> Open-addressed Hash Table resolves IDs in 1 probe.</li>
        <li>🔥 <b>Smart Heap Preemption:</b> Max-Heap rockets Priority-5 parcels straight to dispatch.</li>
        <li>⏪ <b>Instant <code>Ctrl+Z</code> Rollback:</b> LIFO Undo Stack reverses mistakes in $\mathcal{O}(1)$ time.</li>
        <li>🧭 <b>Graph Intelligence + SFML GUI:</b> Dijkstra & Prim's MST rendered live on a 2D map!</li>
      </ul>
    </td>
  </tr>
</table>

> **💎 The Zero-STL Flex:** Built for **CL2001 — Data Structures Lab** at **FAST-NUCES (Chiniot-Faisalabad Campus)**, RouteWise bans `std::vector`, `std::map`, `std::stack`, `std::queue`, and `std::priority_queue`. Every single pointer, node, rotation, heapify, hash probe, and graph edge is **engineered 100% from scratch in C++**.

<img src="https://user-images.githubusercontent.com/73097560/115834477-dbab4500-a447-11eb-908a-139a6edaec5c.gif" width="100%">

## 🗺️ Three-Tier System Architecture

```mermaid
flowchart TB
    subgraph TIER1["🔐 TIER 1: PRESENTATION, AUTH & INTEGRATION LAYER (main.cpp)"]
        direction LR
        AUTH["🛡️ Role-Based Login\n(Users.txt: Admin / Dispatcher / Guest)"]
        CLI["⌨️ 20-Option Interactive Command Center\n+ Flat-File Persistence (.txt / .csv)"]
        AUTH <--> CLI
    end

    subgraph TIER2["⚙️ TIER 2: EIGHT ZERO-STL LOGISTICS & GRAPH MODULES"]
        direction LR
        M12["🏢 M1 & M2 (Uzair)\nHash Table + Customer List\nMax-Heap + FIFO Queue"]
        M348["🌲 M3, M4 & M8 (Rana Riasat)\nHistory List + Undo Stack\nBST vs. AVL + Prim's MST"]
        M567["🌐 M5, M6 & M7 (Hasnain)\nDual City Graph (List & Matrix)\nIterative BFS/DFS + Dijkstra"]
    end

    subgraph TIER3["🧱 TIER 3: CUSTOM FOUNDATION ADTs & SFML 3.0 VISUALIZER"]
        direction LR
        ADTS["⚡ LINKEDLIST.h • STACK.h • QUEUE.h • HEAP.h • MODELS.h\n(Raw Pointers, Dynamic Arrays & Deterministic RAII Destructors)"]
        GUI["🎮 SFML 3.0 City Map (1000×700)\nFull Network | Dijkstra Path | Prim's MST"]
    end

    TIER1 ==> TIER2 ==> TIER3

    style TIER1 fill:#0f172a,stroke:#38bdf8,stroke-width:2px,color:#f8fafc
    style TIER2 fill:#1e1b4b,stroke:#818cf8,stroke-width:2px,color:#f8fafc
    style TIER3 fill:#064e3b,stroke:#34d399,stroke-width:2px,color:#f8fafc
```

---

## 🔄 Parcel Lifecycle & Rollback State Machine

Every parcel moves through a deterministic state machine backed by real-time stack snapshots—allowing instant rollback at any stage:

```mermaid
stateDiagram-v2
    direction LR
    [*] --> Registered : 📦 Option 2 (Hash + BST + AVL Insert)
    Registered --> Pending : 🚦 Option 4 (Normal Queue) or Option 5 (Urgent Max-Heap)
    Pending --> Dispatched : 🚚 Option 6 (Extract Max-Heap / Dequeue FIFO)
    Dispatched --> Delivered : ✅ Option 7 (Log to History Linked List)
    Dispatched --> Pending : ⏪ Option 8 (LIFO Undo Stack Rollback!)
    Delivered --> Dispatched : ⏪ Option 8 (LIFO Undo Stack Rollback!)
    Delivered --> [*] : 📊 Option 19 (Export to CSV / TXT Report)
```

---

## ⚙️ Custom Data Structures Arsenal

<table>
  <thead>
    <tr>
      <th width="20%">Structure</th>
      <th width="16%">Source File</th>
      <th width="32%">Mission-Critical Role</th>
      <th width="32%">Engineering Highlights</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td><b>⚡ Hash Table</b></td>
      <td><code>MODULE1.h</code></td>
      <td>Instant $\mathcal{O}(1)$ parcel lookup via <code>TrackingID</code></td>
      <td>Open addressing with linear probing, prime capacity (<code>11</code>), and auto-rehashing at <code>load > 0.50</code></td>
    </tr>
    <tr>
      <td><b>🔥 Binary Max-Heap</b></td>
      <td><code>HEAP.h / MODULE2.h</code></td>
      <td>Priority scheduling for urgent shipments (<code>P5 → P1</code>)</td>
      <td>Dynamic resizing array heap with secondary arrival-order tie-breaking (<code>order_a &lt; order_b</code>)</td>
    </tr>
    <tr>
      <td><b>🚶 FIFO Queue</b></td>
      <td><code>QUEUE.h / MODULE6.h</code></td>
      <td>Standard delivery queue & level-order BFS exploration</td>
      <td>$\mathcal{O}(1)$ head/tail pointer operations built atop templated <code>LinkedList&lt;T&gt;</code></td>
    </tr>
    <tr>
      <td><b>🥞 LIFO Stack</b></td>
      <td><code>STACK.h / MODULE3.h</code></td>
      <td><code>Ctrl+Z</code> Undo engine, iterative DFS & route backtracking</td>
      <td>Stores <code>UndoRecord</code> state deltas to revert dispatches back into Heap/Queue</td>
    </tr>
    <tr>
      <td><b>⚖️ BST & AVL Tree</b></td>
      <td><code>MODULE4.h</code></td>
      <td>Sorted parcel indexing & live height/rotation benchmarking</td>
      <td>Full <b>LL, RR, LR, RL</b> rotations + sideways ASCII tree topology renderer</td>
    </tr>
    <tr>
      <td><b>🌐 Weighted Graph</b></td>
      <td><code>MODULE5.h–8.h</code></td>
      <td>Models 8 city hubs & 14 weighted roads for routing & MST</td>
      <td>Hybrid <b>Adjacency List</b> (BFS/DFS/Dijkstra) + <b>Adjacency Matrix</b> (Prim's MST & SFML)</td>
    </tr>
  </tbody>
</table>

<details>
<summary><b>🖥️ Click to Expand: 20-Command Interactive Console Control Center</b></summary>
<br/>

```text
╔══════════════════════════════════════════════════════════════════════════════╗
║                       🚚 ROUTEWISE LOGISTICS COMMAND CENTER                  ║
║                     Role-Based Access: Admin & Dispatcher                    ║
╠══════════════════════════════════════╦═══════════════════════════════════════╣
║  📦 CUSTOMER & PARCEL REGISTRY       ║  🌐 CITY GRAPH & ROUTE OPTIMIZATION   ║
║  [1]  Register Customer (M1)         ║  [11] City Network (Load/Add - M5)    ║
║  [2]  Register Parcel (M1)           ║  [12] BFS Reachability Traversal (M6) ║
║  [3]  O(1) Hash Tracking Lookup      ║  [13] DFS Deep Exploration (M6)       ║
║  [4]  Add Normal Delivery (M2)       ║  [14] Dijkstra Shortest Route (M7)    ║
║  [5]  Add Urgent Delivery (M2)       ║  [15] Prim's Minimum Spanning Tree(M8)║
╠══════════════════════════════════════╬═══════════════════════════════════════╣
║  ⚡ DISPATCH & UNDO OPERATIONS       ║  📊 DIAGNOSTICS & SFML 3.0 VISUALS    ║
║  [6]  Process Next Priority Parcel   ║  [16] BST vs. AVL Benchmark (M4)      ║
║  [7]  Mark Parcel as Delivered (M3)  ║  [17] Live System Telemetry           ║
║  [8]  Undo Last Action (Stack - M3)  ║  [18] Safe Shutdown & Memory Cleanup  ║
║  [9]  Display Pending Heap & Queue   ║  [19] Export Reports (.txt / .csv)    ║
║  [10] View Parcels, Customers & Logs ║  [20] Launch SFML 3.0 City Map! 🎮    ║
╚══════════════════════════════════════╩═══════════════════════════════════════╝
```
</details>

<img src="https://user-images.githubusercontent.com/73097560/115834477-dbab4500-a447-11eb-908a-139a6edaec5c.gif" width="100%">

## 📸 Live Visual Showcase

### 🎮 Highlight: Interactive SFML 3.0 City Network Visualizer (`Option 20`)
Launch a dedicated `1000×700` hardware-accelerated window and toggle live graph overlays using hotkeys:
* **`[1]` Full City Network:** Displays all 8 urban hubs and 14 weighted roads.
* **`[2]` Shortest Delivery Route:** Illuminates the optimal Dijkstra path in **Amber Gold**.
* **`[3]` Minimum Spanning Tree:** Highlights Prim's 34 km minimum-cost backbone in **Emerald Green**.

<div align="center">
  <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/NETWORK_TREE.png" alt="SFML 3.0 Interactive City Network Map" width="88%" />
  <br/>
  <sub><i>Real-time SFML 3.0 rendering of Warehouse, City Center, University, Hospital, Airport, Railway Station, Industrial & Residential Areas.</i></sub>
</div>

<br/>

### 🖥️ Console Execution & Algorithmic Output Gallery

<table>
  <tr>
    <td align="center" width="50%">
      <b>📦 Parcel Registration (Option 2 — M1)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/Parcel_Registration.png" width="100%" />
      <sub>Validates hubs & inserts simultaneously into Hash Table, BST & AVL.</sub>
    </td>
    <td align="center" width="50%">
      <b>⚡ O(1) Hash Tracking Lookup (Option 3 — M1/M4)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/Tracking_Lookup.png" width="100%" />
      <sub>Locates Tracking ID <code>1005</code> in 1 hash probe & 1 AVL step.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <b>🔥 Max-Heap vs. FIFO Queue (Option 9 — M2)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/Urgent_Delivery.png" width="100%" />
      <sub>Urgent P5 parcels preempt normal deliveries with arrival tie-breaking.</sub>
    </td>
    <td align="center" width="50%">
      <b>🚚 Priority Dispatch Execution (Option 6 — M2/M3)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/Dispatched_Orders.png" width="100%" />
      <sub>Extracts highest-priority shipment & pushes rollback delta to Undo Stack.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <b>🧭 Dijkstra Shortest Path (Option 14 — M7)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/Route_Optimizaton.png" width="100%" />
      <sub>Optimal route: <code>Warehouse → City Center → University → Airport (18 km)</code>.</sub>
    </td>
    <td align="center" width="50%">
      <b>🌲 Prim's Minimum Spanning Tree (Option 15 — M8)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/MST.png" width="100%" />
      <sub>Connects all 8 hubs in <b>34 km</b> vs. 95 km—saving <b>61 km (64.2%)</b>!</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <b>⚖️ BST vs. AVL Height Benchmark (Option 16 — M4)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/BST%20VS%20AVL.png" width="100%" />
      <sub>Sorted IDs skew BST to height <b>10</b>, while AVL stays balanced at height <b>4</b>!</sub>
    </td>
    <td align="center" width="50%">
      <b>📊 Executive Analytics Report (Option 19)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/REPORT.png" width="100%" />
      <sub>Real-time delivery telemetry, weight analytics & CSV export.</sub>
    </td>
  </tr>
</table>

<img src="https://user-images.githubusercontent.com/73097560/115834477-dbab4500-a447-11eb-908a-139a6edaec5c.gif" width="100%">

## ⚡ Speed & Benchmark Arena

### 📊 Visual Impact: Why Self-Balancing AVL & Prim's MST Matter
```text
🌲 TREE HEIGHT (N = 10 Sorted Parcels)
Unbalanced BST (Worst-Case Skew) : ████████████████████  Height: 10 | Lookups: 10 steps
Self-Balancing AVL (6 Rotations) : ████████              Height:  4 | Lookups:  4 steps  ⚡ 60% FASTER

🛣️ CITY NETWORK INFRASTRUCTURE COST (8 Hubs, 14 Roads)
All Existing City Roads          : ████████████████████  95 km (100.0%)
Prim's Minimum Spanning Tree     : ███████               34 km ( 35.8%)  💰 61 KM (64.2%) SAVED!
```

### 📐 Asymptotic Complexity Matrix
*(Where $N$ = Parcels, $V$ = City Locations, $E$ = Connecting Roads)*

| Module | Operation | Underlying Data Structure | Average | Worst Case | Space |
| :---: | :--- | :--- | :---: | :---: | :---: |
| **M1** | **Tracking ID Lookup** | Linear-Probing Hash Table | $\mathcal{O}(1)$ | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ |
| **M2** | **Normal Dispatch** | Custom Linked FIFO Queue | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ |
| **M2** | **Urgent Dispatch** | Dynamic Binary Max-Heap | $\mathcal{O}(\log N)$ | $\mathcal{O}(\log N)$ | $\mathcal{O}(N)$ |
| **M3** | **Undo Last Action** | Custom LIFO Undo Stack | $\mathcal{O}(1)$ | $\mathcal{O}(\log N)$ | $\mathcal{O}(H)$ |
| **M4** | **Ordered Search (BST)** | Unbalanced Binary Search Tree | $\mathcal{O}(\log N)$ | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ |
| **M4** | **Ordered Search (AVL)** | Height-Balanced AVL Tree | $\mathcal{O}(\log N)$ | $\mathcal{O}(\log N)$ | $\mathcal{O}(N)$ |
| **M6** | **Network Reachability** | Iterative BFS / DFS | $\mathcal{O}(V + E)$ | $\mathcal{O}(V + E)$ | $\mathcal{O}(V)$ |
| **M7** | **Shortest Delivery Route** | Dijkstra's Algorithm | $\mathcal{O}(V^2 + E)$ | $\mathcal{O}(V^2 + E)$ | $\mathcal{O}(V)$ |
| **M8** | **Minimum Network Plan** | Prim's MST Algorithm | $\mathcal{O}(V^2)$ | $\mathcal{O}(V^2)$ | $\mathcal{O}(V)$ |

<img src="https://user-images.githubusercontent.com/73097560/115834477-dbab4500-a447-11eb-908a-139a6edaec5c.gif" width="100%">

## 🚀 Launch in 60 Seconds

### 1️⃣ Prerequisites
* **Platform:** Windows 10 / 11 (`x64`)
* **Compiler:** Visual Studio 2022+ (`ISO C++17 / C++20`)
* **Graphics:** **SFML 3.0** (`sfml-graphics-d-3.dll`, `sfml-window-d-3.dll`, `sfml-system-d-3.dll` included in `x64/Debug`)

### 2️⃣ Clone & Run
```bash
# 1. Clone the repository
git clone https://github.com/your-username/RouteWise.git
cd RouteWise/DATA_STRUCTURES_PROJECT

# 2. Open DATA_STRUCTURES_PROJECT.slnx in Visual Studio
# 3. Set Solution Configuration to: Debug | x64
# 4. Press Ctrl + F5 to build and launch RouteWise!
```

> **🔑 Built-In Role Credentials (`Users.txt`):**
> * 🛡️ **Admin:** `admin` / `admin123` *(Full access to customer/parcel registry, network topology, MST & exports)*
> * 🚚 **Dispatcher:** `dispatcher` / `dispatch123` *(Fast tracking lookup, priority dispatch, undo & shortest-path routing)*

---

## 👨‍💻 The Engineering Squad

<div align="center">

### 🏛️ National University of Computer and Emerging Sciences (FAST-NUCES)
**Chiniot-Faisalabad Campus**  
*CL2001 — Data Structures Lab Semester Project*

<table>
  <tr>
    <td align="center" width="33%">
      <h3>🧑‍💻 Rana Riasat Ali Khan</h3>
      <code>Roll No: 25F-0642</code><br/><br/>
      <sub><b>Modules 3, 4 & 8</b><br/>Delivery History & LIFO Undo Stack (<code>M3</code>), BST vs. Self-Balancing AVL Tree Indexing & Benchmarks (<code>M4</code>), Prim's Minimum Spanning Tree (<code>M8</code>)</sub>
    </td>
    <td align="center" width="33%">
      <h3>🧑‍💻 Muhammad Uzair</h3>
      <code>Roll No: 25F-0615</code><br/><br/>
      <sub><b>Modules 1, 2 & Main Integration</b><br/>Customer List & Linear-Probe Hash Table (<code>M1</code>), Priority Max-Heap & FIFO Queue Dispatch (<code>M2</code>), Core CLI & System Integration (<code>main.cpp</code>)</sub>
    </td>
    <td align="center" width="33%">
      <h3>🧑‍💻 Muhammad Hasnain Fareed</h3>
      <code>Roll No: 25F-0616</code><br/><br/>
      <sub><b>Modules 5, 6 & 7</b><br/>Weighted City Graph — Adj. List & Matrix (<code>M5</code>), Iterative BFS & DFS Reachability Traversals (<code>M6</code>), Dijkstra's Shortest Path Routing (<code>M7</code>)</sub>
    </td>
  </tr>
</table>

<br/>

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:06b6d4,50:1d4ed8,100:050811&height=130&section=footer" width="100%" alt="RouteWise Footer Banner" />

</div>
