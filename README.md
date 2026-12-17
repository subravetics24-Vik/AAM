# Centroid Decomposition – Tree Distance Optimization

## 📌 Overview

This project implements **Centroid Decomposition** on a tree to efficiently select a maximum number of nodes such that the distance between any two selected nodes is at least `d`.

The algorithm uses centroid decomposition to answer distance queries and perform updates efficiently.

## 🎯 Objective

Given:
- A tree containing `n` nodes.
- An integer `d`, representing the minimum allowed distance between selected nodes.
- `n-1` edges connecting the nodes.

The objective is to select nodes such that the distance between every pair of selected nodes is at least `d`.

The program processes nodes in decreasing order of their depth and selects a node only if its distance from all previously selected nodes is at least `d`.

## ⚙️ Algorithm Used

**Centroid Decomposition**

Centroid Decomposition is a technique used to divide a tree into smaller subtrees by repeatedly finding and removing a centroid.

A centroid is a node whose removal divides the tree into components, each containing at most half of the original tree's nodes.

### Main Operations

1. **Build Centroid Decomposition**
   - Find the centroid of the current tree component.
   - Calculate distances from the centroid to all nodes in that component.
   - Store centroid-distance information in the `paths` vector.
   - Mark the centroid as blocked.
   - Recursively process the remaining components.

2. **Query Operation**
   - For a given node `u`, calculate its minimum distance to any previously selected node.
   - Use the stored centroid-distance information to calculate the minimum distance efficiently.

3. **Update Operation**
   - When a node is selected, update the minimum distance information for all its associated centroids.

4. **Greedy Selection**
   - Calculate the depth of every node.
   - Sort nodes in decreasing order of depth.
   - Select a node if its minimum distance from previously selected nodes is at least `d`.

## 🧠 Important Data Structures

| Variable | Purpose |
|---|---|
| `adj` | Stores the adjacency list of the tree. |
| `paths` | Stores centroid and distance pairs for every node. |
| `sub` | Stores subtree sizes. |
| `par` | Stores temporary parent information during centroid finding. |
| `best` | Stores the minimum distance from each centroid to a selected node. |
| `blocked` | Marks centroids that have already been removed. |
| `depth` | Stores the depth of each node in the original tree. |
| `ans` | Stores the selected nodes. |

## 💻 Implementation

The program is implemented in C++ using:
- STL vectors
- Stacks
- Pairs and tuples
- Sorting
- Centroid Decomposition
- Greedy Algorithm

## ▶️ Input Format

```text
n d
a1 b1
a2 b2
...
a(n-1) b(n-1)
```

Where:
- `n` = Number of nodes.
- `d` = Minimum required distance.
- Each subsequent line represents an edge between two nodes.

## 📥 Sample Input

```text
5 2
1 2
1 3
2 4
2 5
```

## 📤 Sample Output

```text
3
3 4 5
```

## 🔍 Explanation

The tree contains five nodes.

The minimum allowed distance is `d = 2`.

The algorithm processes nodes in decreasing order of depth.

- Node `3` is selected.
- Node `4` is selected because its distance from node `3` is 3.
- Node `5` is selected because its distance from both previously selected nodes is at least 2.
- The remaining nodes are not selected because they do not satisfy the distance condition.

Therefore, the selected nodes are `3, 4, 5`.

## ⏱️ Time Complexity

| Operation | Complexity |
|---|---|
| Building Centroid Decomposition | O(n log n) |
| Query Operation | O(log n) |
| Update Operation | O(log n) |
| Sorting Nodes | O(n log n) |
| Processing All Nodes | O(n log n) |

**Overall Time Complexity:** O(n log n)

**Space Complexity:** O(n log n)

## 🚀 How to Run

1. Save the source code in a file named `main.cpp`.
2. Open a terminal in the project directory.
3. Compile the program:

```bash
g++ -std=c++17 main.cpp -o main
```

4. Execute the program:

```bash
./main
```

For Windows:

```bash
main.exe
```

5. Enter the number of nodes, minimum distance, and tree edges.

## 📚 Concepts Learned

- Tree Data Structures
- Graph Traversal
- Depth-First Search (DFS)
- Subtree Size Calculation
- Centroid Decomposition
- Greedy Algorithms
- Distance Queries
- STL in C++

## 🏁 Conclusion

This project demonstrates the application of Centroid Decomposition combined with a Greedy Algorithm to efficiently select nodes in a tree while maintaining a minimum distance constraint.

It reduces the cost of repeated distance calculations by storing centroid-distance information and supporting efficient query and update operations.