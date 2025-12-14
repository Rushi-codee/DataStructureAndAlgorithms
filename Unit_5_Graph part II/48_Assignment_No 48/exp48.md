#  Assignment 48: Prim’s Algorithm using Adjacency List

---

## Title  
Implementation of Prim’s Algorithm to Find Minimum Spanning Tree (MST) of a User-Defined Graph using Adjacency List 


---

## Aim  
To implement Prim’s algorithm to find the minimum spanning tree (MST) of a graph entered by the user, using an adjacency list representation.

---

## Theory  
Prim’s Algorithm is a greedy algorithm used to find the minimum spanning tree (MST) of a connected, undirected, weighted graph.  

Steps of Prim’s Algorithm:  
1. Start with any vertex as part of the MST.  
2. Find the smallest weight edge that connects a vertex in the MST to a vertex outside the MST.  
3. Include that vertex and edge in the MST.  
4. Repeat step 2 until all vertices are included.  

Adjacency List Representation stores the graph as an array of lists. Each list contains nodes connected to a particular vertex along with the edge weight. This representation is memory-efficient, especially for sparse graphs, and allows easy traversal of neighbors.

---

## Algorithm  

1. Start the program.  
2. Input the number of vertices `V` from the user.  
3. Input the adjacency list with edge weights.  
4. Initialize a `key` array with `INF` and a `mstSet` array as false for all vertices.  
5. Set the key of the starting vertex to 0.  
6. Repeat `V` times:  
   - Pick the vertex `u` with minimum key value not yet included in MST.  
   - Include `u` in MST (`mstSet[u] = true`).  
   - Update the key values of all adjacent vertices of `u` if the edge weight is smaller than the current key value.  
7. Print the edges and weights included in the MST.  
8. Stop the program.

---

## Code

```cpp
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int minKey_rsp(vector<int>& key_rsp, vector<bool>& mstSet_rsp, int V_rsp) {
    int min_rsp = INT_MAX, min_index_rsp = -1;
    for (int v_rsp = 0; v_rsp < V_rsp; v_rsp++) {
        if (!mstSet_rsp[v_rsp] && key_rsp[v_rsp] < min_rsp) {
            min_rsp = key_rsp[v_rsp];
            min_index_rsp = v_rsp;
        }
    }
    return min_index_rsp;
}

void primMST_rsp(int V_rsp, vector<pair<int, int>> adj_rsp[]) {
    vector<int> parent_rsp(V_rsp, -1);
    vector<int> key_rsp(V_rsp, INT_MAX);
    vector<bool> mstSet_rsp(V_rsp, false);

    key_rsp[0] = 0; 

    for (int count_rsp = 0; count_rsp < V_rsp - 1; count_rsp++) {
        int u_rsp = minKey_rsp(key_rsp, mstSet_rsp, V_rsp);
        mstSet_rsp[u_rsp] = true;

        for (auto neighbor_rsp : adj_rsp[u_rsp]) {
            int v_rsp = neighbor_rsp.first;
            int weight_rsp = neighbor_rsp.second;
            if (!mstSet_rsp[v_rsp] && weight_rsp < key_rsp[v_rsp]) {
                parent_rsp[v_rsp] = u_rsp;
                key_rsp[v_rsp] = weight_rsp;
            }
        }
    }

    cout << "\nEdges in Minimum Spanning Tree:\n";
    for (int i_rsp = 1; i_rsp < V_rsp; i_rsp++) {
        cout << parent_rsp[i_rsp] << " - " << i_rsp << " : " << key_rsp[i_rsp] << endl;
    }
}

int main() {
    int V_rsp, E_rsp;
    cout << "Enter number of vertices: ";
    cin >> V_rsp;
    cout << "Enter number of edges: ";
    cin >> E_rsp;

    vector<pair<int, int>> adj_rsp[V_rsp];
    cout << "Enter edges in format: u v weight (0-based index)\n";
    for (int i_rsp = 0; i_rsp < E_rsp; i_rsp++) {
        int u_rsp, v_rsp, w_rsp;
        cin >> u_rsp >> v_rsp >> w_rsp;
        adj_rsp[u_rsp].push_back({v_rsp, w_rsp});
        adj_rsp[v_rsp].push_back({u_rsp, w_rsp}); 
    }

    primMST_rsp(V_rsp, adj_rsp);

    return 0;
}
```

# Sample Output 

Enter number of vertices: 5  
Enter number of edges: 7  
Enter edges in format: u v weight (0-based index)  
0 1 2  
0 3 6  
1 2 3  
1 3 8  
1 4 5  
2 4 7  
3 4 9  

Edges in Minimum Spanning Tree: 
0 - 1 : 2  
1 - 2 : 3  
0 - 3 : 6  
1 - 4 : 5

# Observation

The program successfully finds the minimum spanning tree of a user-defined graph using Prim’s algorithm. Using an adjacency list, it efficiently handles sparse graphs and outputs the MST edges along with their weights.