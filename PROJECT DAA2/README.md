# Floyd-Warshall – All-Pairs Shortest Path

**Real-world context:** A ride-sharing app (like Ride or ZayRide Ethiopia) computing the shortest distance between any two cities for fare estimation and ETA prediction across Ethiopia's road network.

---

## Project Structure`

```
floyd-warshall/
├── generate_dataset.cpp      # Generates cities.csv with 50 Ethiopian cities & edges
├── floyd_warshall.cpp        # Floyd-Warshall algorithm + path reconstruction
├── cities.csv                # Graph dataset (50 Ethiopian cities, weighted edges)
└── output_results.txt        # Generated at runtime
```

---

## Algorithm

Floyd-Warshall computes shortest paths between **all pairs** of vertices using dynamic programming.

```
for k in 0..V:
  for i in 0..V:
    for j in 0..V:
      if dist[i][k] + dist[k][j] < dist[i][j]:
        dist[i][j] = dist[i][k] + dist[k][j]
```

| Property         | Value                |
| ---------------- | -------------------- |
| Time Complexity  | O(V³)               |
| Space Complexity | O(V²)               |
| Graph Type       | Weighted, Undirected |
| Cities (V)       | 50                   |

---

## How to Run

### Option A – Visual Studio

1. Open `floyd_warshall.vcxproj` in Visual Studio 2019/2022
2. Set build to **x64 | Debug**
3. Make sure `cities.csv` is in the same folder as the `.exe` (or the project directory)
4. Press **Ctrl+F5** to run

> To regenerate the dataset, open and run `generate_dataset.vcxproj` first.

### Option B – Command Line (g++)

```bash
# Step 1: Generate dataset (optional – cities.csv already included)
g++ generate_dataset.cpp -o generate_dataset
./generate_dataset

# Step 2: Run algorithm
g++ floyd_warshall.cpp -o floyd_warshall -std=c++17
./floyd_warshall
```

---

## Sample Output

```
==============================================
  Ride-Sharing All-Pairs Shortest Path
  Algorithm: Floyd-Warshall  |  Cities: 50
==============================================

Loaded 170 edges from cities.csv
Running Floyd-Warshall O(V^3) with V=50...
Completed in 0.389 ms

[Query] Addis Ababa --> Mekelle
  Shortest Distance : 780 km
  Estimated Fare    : ETB 11700  (@ ETB 15/km)
  Estimated ETA     : 9.8 hours  (@ 80 km/h avg)
  Route (4 stops): Addis Ababa -> Debre Birhan -> Dessie -> Woldia -> Mekelle
```

---

## Complexity Discussion

| Cities (V) | Operations (V³) | Feasibility        |
| ---------- | ---------------- | ------------------ |
| 50         | 125,000          | Instant (<1 ms)    |
| 500        | 125,000,000      | ~1 second          |
| 1,000      | 1,000,000,000    | ~10 seconds (slow) |
| 10,000     | 10¹²           | Impractical        |

For large-scale networks, better alternatives are:

- **Dijkstra per source** – O(V · E log V), good for sparse graphs
- **A\* with heuristics** – used in GPS navigation
- **Contraction Hierarchies** – used by Google Maps / HERE Maps

Floyd-Warshall is ideal when V ≤ 500 and the graph is dense.

---

## Real-World Connections

- GPS navigation (route planning)
- Network routing protocols (OSPF)
- Ride-sharing fare & ETA estimation
- Transportation logistics planning

---

## Dataset

`cities.csv` contains 50 Ethiopian cities with road distances (km).
Format: `from,to,distance_km`
Seed: `42` (reproducible with `generate_dataset.cpp`)
