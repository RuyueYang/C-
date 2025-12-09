# Graph Algorithm Visualization (C++)

A lightweight C++ project that implements classic graph algorithms  
and exports visualization-friendly JSON logs.  
Designed for learning, interviews, and demonstrating algorithm skills.

---

## ✨ Features

- Implemented Dijkstra, Prim, and Kruskal algorithms  
- Object-oriented design (`Graph`, `Algorithms`, `Visualizer`)  
- JSON output for visualization  
- Uses STL containers: `vector`, `priority_queue`, `unordered_map`  
- Optional DSU optimization for Kruskal  
- Fully self-contained — **no external libraries needed**

---

## 📂 Project Structure

.
├── main.cpp
├── README.md
└── (optional) /visualization

---

## 🧠 Algorithms Included

### **Dijkstra (Shortest Path)**  
- Uses a *min-heap* priority queue  
- Automatically logs visited nodes & distances  
- Handles large sparse graphs efficiently  

### **Prim (Minimum Spanning Tree)**  
- Classic greedy MST algorithm  
- Priority queue based  
- Good performance on dense/medium graphs  

### **Kruskal (Minimum Spanning Tree)**  
- Fully optimized DSU (Union-Find)  
- Path compression + union-by-rank  
- Near O(E log E) performance  

---

## 📤 JSON Output Example

```
json
{
  "visited": [
    {"node": 0, "dist": 0},
    {"node": 2, "dist": 2},
    {"node": 4, "dist": 5}
  ]
}
```

---

## 🛠 Compile & Run
g++ -std=c++17 main.cpp -o graph
./graph

---

## 🧪 Future Improvements

Add support for A* and Bellman-Ford
Build a web visualization dashboard
Add logging for Prim & Kruskal
Benchmark tool for comparing algorithms
Support directed graphs & negative weights


