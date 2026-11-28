[github_readme.md](https://github.com/user-attachments/files/35556002/github_readme.md)

<div align="center">

<!-- Animated Wave Header -->
<img src="https://capsule-render.vercel.app/api?type=waving&color=0:090d16,35:1e3a8a,70:0284c7,100:06b6d4&height=240&section=header&text=🚚%20RouteWise&fontSize=72&fontColor=ffffff&animation=twinkling&fontAlignY=36&desc=Smart%20Delivery%2C%20Priority%20Dispatch%20%26%20Route%20Optimization%20Engine&descAlignY=62&descSize=20" width="100%" />

<!-- Animated Typing SVG Tagline -->
<a href="https://git.io/typing-svg">
  <img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=20&duration=3000&pause=1000&color=38BDF8&center=true&vCenter=true&multiline=true&repeat=true&width=820&height=70&lines=Zero+STL+Containers.+100%25+Raw+C%2B%2B+Pointers+%26+Custom+ADTs.;Dijkstra+Routing+%7C+Prim's+MST+%7C+AVL+Trees+%7C+SFML+3.0+Visualizer!" alt="Typing SVG" />
</a>

<br/>

<!-- Tech & Course Badges -->
<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17%2F20-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" />
  <img src="https://img.shields.io/badge/SFML-3.0_Graphics-8CC445?style=for-the-badge&logo=sfml&logoColor=white" />
  <img src="https://img.shields.io/badge/STL_Usage-0%25_Banned-EF4444?style=for-the-badge&logo=probot&logoColor=white" />
  <img src="https://img.shields.io/badge/Course-CL2001_Data_Structures-1E3A8A?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Campus-FAST--NUCES_CFD-0284C7?style=for-the-badge" />
</p>

<!-- Quick Jump Navigation Bar -->
<p align="center">
  <a href="#-the-story--problem">🎯 The Mission</a> •
  <a href="#-visual-system-architecture">🗺️ Architecture</a> •
  <a href="#-under-the-hood-custom-data-structures">⚙️ Data Structures</a> •
  <a href="#-live-visual-walkthrough">📸 Screenshots</a> •
  <a href="#-speed--complexity-benchmarks">⚡ Benchmarks</a> •
  <a href="#-quick-start-guide">🚀 Run Locally</a> •
  <a href="#-the-squad">👨‍💻 The Squad</a>
</p>

</div>

---

## 🎯 The Story & Problem

Imagine running a city-wide courier network where **100+ parcels** are flying in every hour—some are routine textbooks, while others are **critical hospital supplies** needed *yesterday*. 

If your system relies on clunky linear searches or manual lists:
* ❌ **Customer support freezes** trying to find one tracking ID.
* ❌ **Urgent hospital parcels get stuck** behind normal deliveries.
* ❌ **One accidental click** marks a parcel *Delivered* with no `Ctrl+Z` to save you.
* ❌ **Drivers burn extra fuel** taking unoptimized roads across the city.

### 💡 Enter **RouteWise**!
Built from the ground up in **C++** at **FAST-NUCES (Chiniot-Faisalabad Campus)**, **RouteWise** turns chaotic courier operations into a **high-speed, algorithm-driven logistics command center**—complete with a live **SFML 3.0 interactive city map**!

> **🔥 Hardcore Engineering Rule:** Zero `std::vector`, zero `std::map`, zero `std::queue`, zero `std::priority_queue`. Every single Linked List, Stack, Queue, Max-Heap, Linear-Probing Hash Table, BST, AVL Tree, and Weighted Graph was **hand-crafted from scratch** using raw pointers and deterministic destructors.

---

## 🗺️ Visual System Architecture

Here is how data flows through **RouteWise**—from the moment a parcel enters the warehouse to the second it lights up on the SFML city map:

```mermaid
flowchart LR
    subgraph IN["📥 1. INGESTION & STORAGE"]
        direction TB
        F1[("📄 customers.txt\nparcels.txt\nnetwork.txt")] --> M1["🏢 MODULE 1\nRegistry Engine"]
        M1 --> HT["⚡ Linear-Probe Hash Table\nO(1) Tracking Lookup"]
        M1 --> LL1["🔗 Singly Linked List\nDynamic Customer Store"]
    end

    subgraph PROC["⚙️ 2. SMART DISPATCH & INDEXING"]
        direction TB
        M2["🚦 MODULE 2\nDispatch Router"]
        M2 -->|Urgent P1-P5| HP["🔥 Binary Max-Heap\nPriority + FIFO Tie-Break"]
        M2 -->|Standard| QU["🚶 Custom FIFO Queue\nArrival Order"]
        M4["🌲 MODULE 4\nTree Benchmark"] --> AVL["⚖️ Self-Balancing AVL\nvs. Unbalanced BST"]
        M3["⏪ MODULE 3\nAudit & Rollback"] --> STK["🥞 LIFO Undo Stack\nInstant Ctrl+Z"]
    end

    subgraph GRAPH["🌐 3. CITY GRAPH & VISUALIZER"]
        direction TB
        M5["🗺️ MODULE 5\nWeighted City Graph\n(Adj. List + Matrix)"]
        M5 --> M6["🔍 MODULE 6\nBFS & DFS Reachability"]
        M5 --> M7["🧭 MODULE 7\nDijkstra Shortest Path"]
        M5 --> M8["🌲 MODULE 8\nPrim's Minimum Spanning Tree"]
        M7 & M8 --> SFML["🎮 SFML 3.0 GUI\n1000x700 Interactive Map"]
    end

    IN ==> PROC ==> GRAPH

    style IN fill:#0f172a,stroke:#38bdf8,stroke-width:2px,color:#f8fafc
    style PROC fill:#1e1b4b,stroke:#818cf8,stroke-width:2px,color:#f8fafc
    style GRAPH fill:#064e3b,stroke:#34d399,stroke-width:2px,color:#f8fafc
```

---

## ⚙️ Under the Hood: Custom Data Structures

Every module in RouteWise is powered by a custom-built data structure tailored to crush a specific bottleneck:

<table>
  <tr>
    <th width="22%">Data Structure</th>
    <th width="18%">Header File</th>
    <th width="30%">Superpower in RouteWise</th>
    <th width="30%">How We Built It</th>
  </tr>
  <tr>
    <td><b>⚡ Hash Table</b></td>
    <td><code>MODULE1.h</code></td>
    <td>Instant <b>O(1)</b> parcel lookup by Tracking ID</td>
    <td>Open addressing with linear probing + automatic prime rehashing at <code>load > 0.5</code></td>
  </tr>
  <tr>
    <td><b>🔥 Binary Max-Heap</b></td>
    <td><code>HEAP.h</code></td>
    <td>Dispatches <b>Urgent</b> parcels first with deterministic tie-breaking</td>
    <td>Dynamic array heap sorting by <code>Priority (5→1)</code> then <code>Arrival Sequence</code></td>
  </tr>
  <tr>
    <td><b>🚶 FIFO Queue</b></td>
    <td><code>QUEUE.h</code></td>
    <td>Fair First-Come-First-Served standard delivery queue & BFS</td>
    <td>Pointer-based front/rear queue built over custom templated Linked List</td>
  </tr>
  <tr>
    <td><b>🥞 LIFO Undo Stack</b></td>
    <td><code>STACK.h</code></td>
    <td><b>One-Key Undo</b> for accidental dispatch or delivery updates</td>
    <td>Pushes state snapshots (<code>PreviousStatus</code>, <code>NewStatus</code>) for instant rollback</td>
  </tr>
  <tr>
    <td><b>⚖️ BST & AVL Tree</b></td>
    <td><code>MODULE4.h</code></td>
    <td>Ordered parcel indexing + live height/rotation benchmarking</td>
    <td>Full <b>LL, RR, LR, RL</b> rotations keeping height locked at <code>O(log N)</code></td>
  </tr>
  <tr>
    <td><b>🌐 Weighted Graph</b></td>
    <td><code>MODULE5.h</code></td>
    <td>Models 8 city hubs & 14 weighted roads for routing & MST</td>
    <td>Dual representation: <b>Adjacency List</b> (fast traversal) + <b>Matrix</b> (O(1) edge lookup)</td>
  </tr>
</table>

---

## 🎮 Interactive Control Center (20-Feature Menu)

RouteWise ships with **Role-Based Access Control** (`admin` vs. `dispatcher` via `Users.txt`) and a 20-option command interface:

```text
╔══════════════════════════════════════════════════════════════════════════╗
║                     🚚 ROUTEWISE LOGISTICS COMMAND CENTER                ║
╠════════════════════════════════════╦═════════════════════════════════════╣
║  📦 PARCEL & CUSTOMER OPS          ║  🌐 CITY GRAPH & OPTIMIZATION       ║
║  [1] Register New Customer         ║  [11] Manage City Network (Add/Load)║
║  [2] Register New Parcel           ║  [12] BFS Reachability Traversal    ║
║  [3] O(1) Hash Tracking Lookup     ║  [13] DFS Deep Network Exploration  ║
║  [4] Queue Normal Delivery         ║  [14] Dijkstra Shortest Route       ║
║  [5] Schedule Urgent Delivery      ║  [15] Prim's Minimum Spanning Tree  ║
╠════════════════════════════════════╬═════════════════════════════════════╣
║  ⚡ DISPATCH & AUDIT CONTROL       ║  📊 ANALYTICS & SFML VISUALS        ║
║  [6] Process Next Priority Parcel  ║  [16] BST vs. AVL Live Benchmark    ║
║  [7] Mark Parcel as Delivered      ║  [17] Live System Telemetry         ║
║  [8] Undo Last Action (Stack)      ║  [19] Export Reports (.txt / .csv)  ║
║  [9] View Pending Heap & Queue     ║  [20] Launch SFML 3.0 City Map! 🎮  ║
╚════════════════════════════════════╩═════════════════════════════════════╝
```

---

## 📸 Live Visual Walkthrough

### 1️⃣ Interactive SFML 3.0 City Network Visualizer (`Option 20`)
Press **`[1]`** for Full Network, **`[2]`** to highlight the **Shortest Delivery Route**, or **`[3]`** to illuminate **Prim's Minimum Spanning Tree** in real time!

<div align="center">
  <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/NETWORK_TREE.png" alt="SFML City Network Map" width="85%" />
  <br/>
  <sub><i>Hardware-accelerated 1000×700 SFML 3.0 window rendering 8 city hubs and 14 weighted roads.</i></sub>
</div>

---

### 2️⃣ Core Operations Gallery

<table>
  <tr>
    <td align="center" width="50%">
      <b>📦 Parcel Registration (Option 2)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/Parcel_Registration.png" width="100%" />
      <sub>Validates source/destination hubs & inserts into Hash Table + BST + AVL.</sub>
    </td>
    <td align="center" width="50%">
      <b>⚡ O(1) Hash Tracking Lookup (Option 3)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/Tracking_Lookup.png" width="100%" />
      <sub>Resolves Tracking ID 1005 in 1 hash probe & 1 AVL step!</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <b>🔥 Priority Max-Heap vs. FIFO Queue (Option 9)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/Urgent_Delivery.png" width="100%" />
      <sub>Priority 5 urgent parcels automatically jump ahead while preserving FIFO tie-breaks.</sub>
    </td>
    <td align="center" width="50%">
      <b>🚚 Smart Priority Dispatching (Option 6)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/Dispatched_Orders.png" width="100%" />
      <sub>Extracts highest-urgency parcel from Heap before touching Normal Queue.</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <b>🧭 Dijkstra Shortest Route (Option 14)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/Route_Optimizaton.png" width="100%" />
      <sub>Finds optimal multi-hop route: <code>Warehouse → City Center → University → Airport (18 km)</code>.</sub>
    </td>
    <td align="center" width="50%">
      <b>🌲 Prim's Minimum Spanning Tree (Option 15)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/MST.png" width="100%" />
      <sub>Connects all 8 hubs in <b>34 km</b> instead of 95 km—saving <b>61 km (64.2%)</b>!</sub>
    </td>
  </tr>
  <tr>
    <td align="center" width="50%">
      <b>⚖️ BST vs. AVL Height Showdown (Option 16)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/BST%20VS%20AVL.png" width="100%" />
      <sub>Sorted IDs skew BST to height <b>10</b>, while AVL stays balanced at height <b>4</b>!</sub>
    </td>
    <td align="center" width="50%">
      <b>📊 Executive Analytics Report (Option 19)</b><br/>
      <img src="DATA_STRUCTURES_PROJECT/SCREENSHOT/REPORT.png" width="100%" />
      <sub>Generates complete weight, priority, and delivery metrics + CSV export.</sub>
    </td>
  </tr>
</table>

---

## ⚡ Speed & Complexity Benchmarks

### 🔬 Empirical Showdown: Unbalanced BST vs. Self-Balancing AVL (`N = 10` Sorted IDs)
```text
Standard BST (Worst-Case Skew) : ████████████████████ Height: 10 | Lookups: 10 steps (O(N))
Self-Balancing AVL Tree        : ████████             Height:  4 | Lookups:  4 steps (O(log N)) -> 60% Faster!
```

### 📐 Asymptotic Complexity Matrix
*(Where $N$ = Parcels, $V$ = City Hubs, $E$ = Connecting Roads)*

| Operation | Underlying Data Structure | Average | Worst Case | Space |
| :--- | :--- | :---: | :---: | :---: |
| **Tracking ID Lookup** | Linear-Probing Hash Table | $\mathcal{O}(1)$ | $\mathcal{O}(N)$ | $\mathcal{O}(N)$ |
| **Normal Dispatch** | Custom Linked FIFO Queue | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ | $\mathcal{O}(1)$ |
| **Urgent Dispatch** | Dynamic Binary Max-Heap | $\mathcal{O}(\log N)$ | $\mathcal{O}(\log N)$ | $\mathcal{O}(N)$ |
| **Undo Last Action** | Custom LIFO Stack | $\mathcal{O}(1)$ | $\mathcal{O}(\log N)$ | $\mathcal{O}(H)$ |
| **Ordered Search (AVL)** | Height-Balanced AVL Tree | $\mathcal{O}(\log N)$ | $\mathcal{O}(\log N)$ | $\mathcal{O}(N)$ |
| **Reachability Check** | Iterative BFS / DFS | $\mathcal{O}(V + E)$ | $\mathcal{O}(V + E)$ | $\mathcal{O}(V)$ |
| **Shortest Path** | Dijkstra's Algorithm | $\mathcal{O}(V^2 + E)$ | $\mathcal{O}(V^2 + E)$ | $\mathcal{O}(V)$ |
| **Minimum Backbone** | Prim's MST Algorithm | $\mathcal{O}(V^2)$ | $\mathcal{O}(V^2)$ | $\mathcal{O}(V)$ |

---

## 🚀 Quick Start Guide

### 1️⃣ Prerequisites
* **OS:** Windows 10 / 11 (x64)
* **Compiler:** MSVC (Visual Studio 2022+) with **C++17 / C++20**
* **Graphics:** **SFML 3.0** (`sfml-graphics-d-3.dll`, `sfml-window-d-3.dll`, `sfml-system-d-3.dll`)

### 2️⃣ Build & Run
```bash
# 1. Clone the repository
git clone https://github.com/your-username/RouteWise.git
cd RouteWise/DATA_STRUCTURES_PROJECT

# 2. Open DATA_STRUCTURES_PROJECT.slnx in Visual Studio
# 3. Select Configuration: Debug | x64
# 4. Press Ctrl + F5 to compile and launch!
```

> **🔑 Default Login Credentials (`Users.txt`):**
> * **Admin Role:** `admin` / `admin123` *(Full access to network editing, MST, reports & records)*
> * **Dispatcher Role:** `dispatcher` / `dispatch123` *(Parcel lookup, priority dispatch & routing)*

---

## 👨‍💻 The Squad

<div align="center">

**National University of Computer and Emerging Sciences (FAST-NUCES)**  
**Chiniot-Faisalabad Campus**  
*CL2001 — Data Structures Lab Semester Project*

| Developer | Roll Number | Key Engineering Modules |
| :--- | :---: | :--- |
| **Rana Riyasat Ali Khan** | `25F-0642` | System Architecture, Custom ADTs (`LinkedList`, `Stack`, `Queue`, `Heap`), Hash Table & Priority Dispatch (`M1–M3`) |
| **Muhammad Uzair** | `25F-0615` | Unbalanced BST & Self-Balancing AVL Tree Indexing, Height/Rotation Benchmarking & File I/O (`M4`) |
| **Muhammad Hasnain Fareed** | `25F-0616` | Dual City Graph, BFS/DFS, Dijkstra Shortest Path, Prim's MST, Reports & SFML 3.0 GUI (`M5–M8`) |

<br/>

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:06b6d4,50:1e3a8a,100:090d16&height=120&section=footer" width="100%" />

</div>
