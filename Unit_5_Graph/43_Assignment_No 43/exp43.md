# Assignment 43: Kruskal's Algorithm using Adjacency List

---

## Title  
Implementation of Kruskal’s Algorithm to find Minimum Spanning Tree (MST) using Adjacency List

---

## Aim  
To accept a graph from the user, represent it using an adjacency list, and implement Kruskal’s algorithm to find the Minimum Spanning Tree (MST).

---

## Theory  
A Minimum Spanning Tree (MST) of a connected, weighted, undirected graph is a subset of edges that:  

1. Connects all vertices without forming any cycle.  
2. Has the minimum possible total edge weight.  

Kruskal’s Algorithm works by:  

- Sorting all edges in increasing order of weight.  
- Picking the smallest edge and adding it to MST if it does not form a cycle.  
- Using Disjoint Set (Union-Find) to detect cycles efficiently.  
- Repeating until all vertices are connected.  

Using an adjacency list reduces memory usage for sparse graphs. Applications include network design, clustering, and optimization problems.

---

## Algorithm  

1. Start the program.  
2. Input number of vertices `n` and number of edges from the user.  
3. Create an adjacency list and store all edges with weights in a vector.  
4. Sort all edges in ascending order of weight.  
5. Initialize `parent` and `rank` arrays for union-find operations.  
6. For each edge in sorted order, check if including the edge forms a cycle using union-find:  
   - If no cycle, include the edge in MST and perform union of the two vertices.  
   - If cycle, skip the edge.  
7. Repeat until `n-1` edges are included in MST.  
8. Print MST edges and their weights along with total MST weight.  
9. Stop the program.

---

## Code  

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u_rsp, v_rsp, w_rsp;
};

class Graph {
    int n_rsp;
    vector<Edge> edges_rsp;

public:
    Graph(int vertices_rsp) {
        n_rsp = vertices_rsp;
    }

    void addEdge_rsp(int u_rsp, int v_rsp, int w_rsp) {
        Edge e_rsp = {u_rsp, v_rsp, w_rsp};
        edges_rsp.push_back(e_rsp);
    }

    int find_rsp(int parent_rsp[], int i_rsp) {
        if (parent_rsp[i_rsp] != i_rsp)
            parent_rsp[i_rsp] = find_rsp(parent_rsp, parent_rsp[i_rsp]);
        return parent_rsp[i_rsp];
    }

    void union_rsp(int parent_rsp[], int rank_rsp[], int x_rsp, int y_rsp) {
        int xroot_rsp = find_rsp(parent_rsp, x_rsp);
        int yroot_rsp = find_rsp(parent_rsp, y_rsp);

        if (rank_rsp[xroot_rsp] < rank_rsp[yroot_rsp])
            parent_rsp[xroot_rsp] = yroot_rsp;
        else if (rank_rsp[xroot_rsp] > rank_rsp[yroot_rsp])
            parent_rsp[yroot_rsp] = xroot_rsp;
        else {
            parent_rsp[yroot_rsp] = xroot_rsp;
            rank_rsp[xroot_rsp]++;
        }
    }

    void kruskalMST_rsp() {
        sort(edges_rsp.begin(), edges_rsp.end(), [](Edge a_rsp, Edge b_rsp) {
            return a_rsp.w_rsp < b_rsp.w_rsp;
        });

        int* parent_rsp = new int[n_rsp];
        int* rank_rsp = new int[n_rsp];
        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
            parent_rsp[i_rsp] = i_rsp;
            rank_rsp[i_rsp] = 0;
        }

        vector<Edge> mst_rsp;
        int e_rsp = 0, i_rsp = 0;

        while (e_rsp < n_rsp - 1 && i_rsp < edges_rsp.size()) {
            Edge next_edge_rsp = edges_rsp[i_rsp++];
            int x_rsp = find_rsp(parent_rsp, next_edge_rsp.u_rsp);
            int y_rsp = find_rsp(parent_rsp, next_edge_rsp.v_rsp);

            if (x_rsp != y_rsp) {
                mst_rsp.push_back(next_edge_rsp);
                union_rsp(parent_rsp, rank_rsp, x_rsp, y_rsp);
                e_rsp++;
            }
        }

        cout << "\nEdges in Minimum Spanning Tree:\n";
        int totalWeight_rsp = 0;
        for (auto edge_rsp : mst_rsp) {
            cout << edge_rsp.u_rsp << " - " << edge_rsp.v_rsp << "  Weight: " << edge_rsp.w_rsp << endl;
            totalWeight_rsp += edge_rsp.w_rsp;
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

    g_rsp.kruskalMST_rsp();
    return 0;
}
```
# Sample Output 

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

The program successfully accepts a user-defined weighted undirected graph, represents it using an adjacency list, and implements Kruskal’s algorithm to find the Minimum Spanning Tree (MST). The MST edges and total weight are correctly computed.