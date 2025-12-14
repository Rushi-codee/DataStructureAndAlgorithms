# Assignment 42: Prim's Algorithm using Adjacency List

---

## Title  
Implementation of Prim’s Algorithm to find Minimum Spanning Tree (MST) using Adjacency List

---

## Aim  
To accept a graph from the user, represent it using an adjacency list, and implement Prim’s algorithm to find the Minimum Spanning Tree (MST).

---

## Theory  
A Minimum Spanning Tree (MST) of a connected, weighted, undirected graph is a subset of edges that:  

1. Connects all vertices without forming any cycle.  
2. Has the minimum possible total edge weight.  

**Prim’s Algorithm** builds the MST incrementally by:  

- Starting from any vertex, repeatedly adding the **minimum weight edge** that connects a visited vertex to an unvisited vertex.  
- Using an adjacency list representation reduces memory usage for sparse graphs.  
- A priority queue or linear search can be used to find the minimum weight edge in each step.  

Applications of MST include network design (like computer networks, road networks), clustering, and approximation algorithms.

---

## Algorithm  

1. Start the program.  
2. Input number of vertices `n` and number of edges from the user.  
3. Create an adjacency list for each vertex and store all edges with weights.  
4. Initialize arrays: `key` (to store minimum edge weight for each vertex), `parent` (to store MST structure), and `mstSet` (to mark vertices included in MST).  
5. Set the key of starting vertex to 0.  
6. Repeat for all vertices:  
   - Pick the vertex `u` with minimum key value that is not in MST.  
   - Include `u` in MST (`mstSet[u] = true`).  
   - For each adjacent vertex `v` of `u`, if `v` is not in MST and weight(u,v) < key[v], update key[v] and set parent[v] = u.  
7. After all vertices are included, print the MST edges and their weights.  
8. Stop the program.

---

## Code  

```cpp
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

class Graph{
    int n_rsp;
    vector<pair<int,int>>* adj_rsp;

public:
    Graph(int vertices_rsp) {
        n_rsp = vertices_rsp;
        adj_rsp = new vector<pair<int,int>>[n_rsp];
    }

    void addEdge_rsp(int u_rsp, int v_rsp, int w_rsp) {
        adj_rsp[u_rsp].push_back(make_pair(v_rsp, w_rsp));
        adj_rsp[v_rsp].push_back(make_pair(u_rsp, w_rsp)); 
    }

    int minKey_rsp(int key_rsp[], bool mstSet_rsp[]) {
        int min_rsp = INT_MAX, min_index_rsp;
        for (int v_rsp = 0; v_rsp < n_rsp; v_rsp++)
            if (!mstSet_rsp[v_rsp] && key_rsp[v_rsp] < min_rsp)
                min_rsp = key_rsp[v_rsp], min_index_rsp = v_rsp;
        return min_index_rsp;
    }

    void primMST_rsp() {
        int* parent_rsp = new int[n_rsp];
        int* key_rsp = new int[n_rsp];
        bool* mstSet_rsp = new bool[n_rsp];

        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
            key_rsp[i_rsp] = INT_MAX;
            mstSet_rsp[i_rsp] = false;
        }

        key_rsp[0] = 0;
        parent_rsp[0] = -1;

        for (int count_rsp = 0; count_rsp < n_rsp - 1; count_rsp++) {
            int u_rsp = minKey_rsp(key_rsp, mstSet_rsp);
            mstSet_rsp[u_rsp] = true;

            for (auto i_rsp : adj_rsp[u_rsp]) {
                int v_rsp = i_rsp.first;
                int w_rsp = i_rsp.second;
                if (!mstSet_rsp[v_rsp] && w_rsp < key_rsp[v_rsp]) {
                    parent_rsp[v_rsp] = u_rsp;
                    key_rsp[v_rsp] = w_rsp;
                }
            }
        }

        cout << "\nEdges in Minimum Spanning Tree:\n";
        int totalWeight_rsp = 0;
        for (int i_rsp = 1; i_rsp < n_rsp; i_rsp++) {
            cout << parent_rsp[i_rsp] << " - " << i_rsp << "  Weight: " << key_rsp[i_rsp] << endl;
            totalWeight_rsp += key_rsp[i_rsp];
        }
        cout << "Total weight of MST: " << totalWeight_rsp << endl;
    }
};

int main() {
    int n_rsp, edges_rsp, u_rsp, v_rsp, w_rsp;
    cout << "Enter number of vertices: ";
    cin >> n_rsp;
    Graph g_rsp(n_rsp);

    cout << "Enter number of edges: ";
    cin >> edges_rsp;
    cout << "Enter edges (u v weight) with 0-based index:\n";
    for (int i_rsp = 0; i_rsp < edges_rsp; i_rsp++) {
        cin >> u_rsp >> v_rsp >> w_rsp;
        g_rsp.addEdge_rsp(u_rsp, v_rsp, w_rsp);
    }

    g_rsp.primMST_rsp();
    return 0;
}
```
# Sample output

Enter number of vertices: 5  
Enter number of edges: 7  
Enter edges (u v weight) with 0-based index:  
0 1 2  
0 3 6  
1 2 3  
1 3 8  
1 4 5  
2 4 7  
3 4 9  

Edges in Minimum Spanning Tree: 
0 - 1  Weight: 2  
1 - 2  Weight: 3  
0 - 3  Weight: 6  
1 - 4  Weight: 5  

Total weight of MST: 16

## Observation

The program successfully accepts a user-defined weighted undirected graph, represents it using an adjacency list, and implements Prim’s algorithm to find the Minimum Spanning Tree (MST). The MST edges and their total weight are correctly computed.