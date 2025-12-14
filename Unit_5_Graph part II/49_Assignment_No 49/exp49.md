#  Assignment 49: Kruskal’s Algorithm using Adjacency List

---

## Title  
Implementation of Kruskal’s Algorithm to Find Minimum Spanning Tree (MST) of a User-Defined Graph using Adjacency List 


---

## Aim  
To implement Kruskal’s algorithm to determine the minimum spanning tree (MST) of a graph entered by the user, using an adjacency list representation.

---

## Theory  
A Minimum Spanning Tree (MST) of a connected, undirected graph is a subset of edges that connects all vertices with the minimum possible total edge weight and without forming cycles.  
**Kruskal’s Algorithm is a greedy method to find MST:  

1. Sort all edges in ascending order of weights.  
2. Pick the smallest edge.  
3. If including the edge does not form a cycle (using Union-Find), add it to the MST.  
4. Repeat until `(V-1)` edges are included in the MST.  

Adjacency List Representation stores each vertex with a list of its connected vertices along with edge weights. It is memory-efficient for sparse graphs and allows easy traversal of neighbors.

---

## Algorithm  

1. Start the program.  
2. Input the number of vertices `V` and edges `E`.  
3. Input all edges (source, destination, weight) and store them in a list.  
4. Sort edges in ascending order of weight.  
5. Initialize parent array for Union-Find to detect cycles.  
6. Iterate through sorted edges:  
   - If edge does not form a cycle, include it in MST.  
   - Union the sets of the connected vertices.  
7. Repeat until `(V-1)` edges are included in MST.  
8. Print the MST edges and total cost.  
9. Stop the program.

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
    int V_rsp, E_rsp;
    cout << "Enter number of vertices: ";
    cin >> V_rsp;
    cout << "Enter number of edges: ";
    cin >> E_rsp;

    vector<Edge> edges_rsp(E_rsp);
    cout << "Enter edges in format: src dest weight (0-based index)\n";
    for (int i_rsp = 0; i_rsp < E_rsp; i_rsp++) {
        cin >> edges_rsp[i_rsp].src >> edges_rsp[i_rsp].dest >> edges_rsp[i_rsp].weight;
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
        if (mst_rsp.size() == V_rsp - 1)
            break;
    }

    cout << "\nEdges in Minimum Spanning Tree:\n";
    for (auto edge_rsp : mst_rsp) {
        cout << edge_rsp.src << " - " << edge_rsp.dest << " : " << edge_rsp.weight << endl;
    }
    cout << "Total minimum cost: " << mst_cost_rsp << endl;

    return 0;
}
```
# Sample Output

Enter number of vertices: 5  
Enter number of edges: 7  
Enter edges in format: src dest weight (0-based index)  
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
1 - 4 : 5  
0 - 3 : 6  
Total minimum cost: 16

## Observation

The program successfully computes the minimum spanning tree of a user-defined graph using Kruskal’s algorithm. The adjacency list representation allows easy input of edges, and the Union-Find structure efficiently prevents cycles.