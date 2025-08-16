# 🧭 Binary Lifting and Path Queries in Trees  

Binary Lifting is a **powerful technique** used in tree algorithms for answering ancestor-related queries efficiently. It preprocesses the tree in **O(N log N)** and answers queries in **O(log N)**.  

This repository contains an implementation of **Binary Lifting** in C++ along with its applications like **LCA, k-th ancestor, and path queries (sum, xor, min, max)**.  

---

## ⚡ Features Implemented
### ✅ Preprocessing
- Depth array, parent array, and edge weights.  
- Binary lifting table `up[j][v]` (2^j-th ancestor).  
- Additional tables for **path queries**:  
  - `sumW[j][v]` → sum of edge weights in jump.  
  - `xorW[j][v]` → xor of edge weights in jump.  
  - `minW[j][v]` → minimum edge weight in jump.  
  - `maxW[j][v]` → maximum edge weight in jump.  

### ✅ Core Algorithms
1. **k-th Ancestor of a Node**  
   Find the k-th ancestor of any node in O(log N).  

2. **Lowest Common Ancestor (LCA)**  
   - Naive version.  
   - Optimized version using binary lifting.  

3. **Distance Between Two Nodes**  
   Using depth and LCA.  

4. **Path Queries**  
   - Distance between two nodes.  
   - XOR of edge weights on path.  
   - Sum of edge weights on path.  
   - Min/Max edge weight on path.  

---

## 📘 Example Tree Used
```
        0
       / \
      1   2
     / \ / \
    3  4 5  6

Edge Weights:
0-1: 4, 0-2: 5, 1-3: 3, 1-4: 6, 2-5: 7, 2-6: 2
```

Example query:  
```cpp
cout << XorBetween2Nodes(1, 2) << endl; 
// XOR of path 1 → 0 → 2
```

---

## ⚙️ Complexity
- **Preprocessing**: O(N log N)  
- **Query**: O(log N)  

---

## 🚀 Applications of Binary Lifting
- **Finding k-th ancestor of a node**  
- **Lowest Common Ancestor (LCA)**  
- **Distance between two nodes**  

### Path Queries
1. Distance between two nodes.  
2. XOR of edge weights between two nodes.  
3. Sum of edge weights between two nodes.  
4. Minimum/Maximum edge weight between two nodes.  

---

## 📂 File Structure
```
├── main.cpp     # Contains full implementation
├── input.txt    # Sample input
├── output.txt   # Sample output
└── README.md    # Documentation
```

---

## 🏃 How to Run
```bash
g++ main.cpp -o main
./main
```

With input redirection (sample provided in `input.txt`):
```bash
./main < input.txt > output.txt
```

---

## 🌟 Future Extensions
- Dynamic path queries using **Heavy-Light Decomposition (HLD)**.  
- Support for **node values** (instead of edge weights).  
- Euler Tour + RMQ for **O(1) LCA queries**.  
