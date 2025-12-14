# Assignment 46: Kruskal's Algorithm

---

## Title  
Implementation of Kruskal’s Algorithm to Find the Minimum Spanning Tree (MST) of a User-Defined Graph using Adjacency Matrix

---

## Aim  
To implement Kruskal’s algorithm to determine the minimum spanning tree (MST) of a graph entered by the user, and to represent the graph using an adjacency matrix.

---

## Theory 
A Minimum Spanning Tree (MST) of a connected, undirected graph is a subset of edges that connects all vertices with the minimum possible total edge weight and without forming cycles.  
Kruskal’s Algorithm is a greedy approach to find MST:  
1. Sort all edges in ascending order of their weights.  
2. Pick the smallest edge.  
3. Check if adding this edge forms a cycle using Union-Find (Disjoint Set).  
4. If no cycle is formed, include it in the MST.  
5. Repeat until the MST includes `(V-1)` edges (where `V` is the number of vertices).  

Adjacency Matrix representation stores graph edges in a 2D array, where element `[i][j]` is the weight of the edge between vertex `i` and vertex `j` (0 if no edge exists).  

This method is efficient for dense graphs and gives a clear view of edge weights for all vertex pairs.

---

## Algorithm  

1. Start the program.  
2. Input the number of vertices `V` from the user.  
3. Input the adjacency matrix representing the graph.  
4. Create a list of all edges with their weights from the adjacency matrix.  
5. Sort the edges in ascending order of weights.  
6. Initialize parent array for Union-Find to detect cycles.  
7. Iterate through the sorted edges:  
   - If the edge does not form a cycle, include it in the MST.  
   - Union the sets of the connected vertices.  
8. Repeat until `(V-1)` edges are included in the MST.  
9. Print the edges included in the MST and the total minimum cost.  
10. Stop the program.

---

## Code

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int src, dest, weight;
};

int find_rsp(vector<int>& parent_rsp, int i_rsp) {
    if (parent_rsp[i_rsp] == -1)
        return i_rsp;
    return parent_rsp[i_rsp] = find_rsp(parent_rsp, parent_rsp[i_rsp]);
}


void union_rsp(vector<int>& parent_rsp, int x_rsp, int y_rsp) {
    int xset_rsp = find_rsp(parent_rsp, x_rsp);
    int yset_rsp = find_rsp(parent_rsp, y_rsp);
    if (xset_rsp != yset_rsp)
        parent_rsp[xset_rsp] = yset_rsp;
}

int main() {
    int V_rsp;
    cout << "Enter number of vertices: ";
    cin >> V_rsp;

    int adj_rsp[V_rsp][V_rsp];
    cout << "Enter adjacency matrix (0 if no edge):\n";
    for (int i_rsp = 0; i_rsp < V_rsp; i_rsp++) {
        for (int j_rsp = 0; j_rsp < V_rsp; j_rsp++) {
            cin >> adj_rsp[i_rsp][j_rsp];
        }
    }

    vector<Edge> edges_rsp;
    for (int i_rsp = 0; i_rsp < V_rsp; i_rsp++) {
        for (int j_rsp = i_rsp + 1; j_rsp < V_rsp; j_rsp++) {
            if (adj_rsp[i_rsp][j_rsp] != 0) {
                edges_rsp.push_back({i_rsp, j_rsp, adj_rsp[i_rsp][j_rsp]});
            }
        }
    }

  
    sort(edges_rsp.begin(), edges_rsp.end(), [](Edge a, Edge b) {
        return a.weight < b.weight;
    });

    vector<int> parent_rsp(V_rsp, -1);
    vector<Edge> mst_rsp;
    int mst_cost_rsp = 0;

    for (auto edge_rsp : edges_rsp) {
        int x_rsp = find_rsp(parent_rsp, edge_rsp.src);
        int y_rsp = find_rsp(parent_rsp, edge_rsp.dest);

        if (x_rsp != y_rsp) {
            mst_rsp.push_back(edge_rsp);
            mst_cost_rsp += edge_rsp.weight;
            union_rsp(parent_rsp, x_rsp, y_rsp);
        }
    }

    cout << "\nEdges in Minimum Spanning Tree:\n";
    for (auto edge_rsp : mst_rsp) {
        cout << edge_rsp.src << " - " << edge_rsp.dest 
             << " : " << edge_rsp.weight << endl;
    }
    cout << "Total minimum cost: " << mst_cost_rsp << endl;

    return 0;
}
```
# Sample Output 

Enter number of vertices: 4  
Enter adjacency matrix (0 if no edge):  
0 10 6 0  
10 0 5 15  
6 5 0 4  
0 15 4 0  

Edges in Minimum Spanning Tree:  
2 - 3 : 4  
1 - 2 : 5  
0 - 2 : 6  

Total minimum cost: 15


# Observation

The program successfully implements Kruskal’s algorithm and outputs the minimum spanning tree along with its total cost. The adjacency matrix allows for flexible user-defined graphs, and the Union-Find structure prevents cycles efficiently.