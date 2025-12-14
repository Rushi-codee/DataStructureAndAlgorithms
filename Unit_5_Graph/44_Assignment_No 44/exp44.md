# Assignment 44: Dijkstra's Algorithm using Adjacency List

---

## Title  
Implementation of Dijkstra’s Algorithm to find Shortest Distance between Two Nodes using Adjacency List

---

## Aim  
To accept a graph from the user, represent it using an adjacency list, and implement Dijkstra’s algorithm to find the shortest distance between two nodes.

---

## Theory  
Dijkstra’s Algorithm is a greedy algorithm used to find the shortest path from a single source vertex to all other vertices in a weighted graph with non-negative edge weights.  

- It maintains a set of vertices whose minimum distance from the source is known.  
- It repeatedly selects the vertex with the smallest tentative distance and updates the distances of its adjacent vertices.  
- The process continues until all vertices have been processed.  

**Adjacency List Representation** is memory-efficient for sparse graphs, where each vertex stores a list of its adjacent vertices and corresponding weights.

**Applications:**  
- GPS navigation systems  
- Network routing  
- Shortest path in maps and graphs  

---

## Algorithm  

1. Start the program.  
2. Input the number of vertices `n` and number of edges from the user.  
3. Create an adjacency list where each node stores its connected vertices and edge weights.  
4. Input the source and destination vertices.  
5. Initialize a `distance` array with infinity for all vertices except the source vertex (set to 0).  
6. Use a priority queue to repeatedly extract the vertex with the smallest distance.  
7. For each adjacent vertex, if the new distance through the current vertex is smaller than the known distance, update it.  
8. Continue until all vertices are processed or destination is reached.  
9. Display the shortest distance from source to destination.  
10. Stop the program.

---

## Code  

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

class Graph {
    int n_rsp;
    vector<pair<int, int>>* adj_rsp; 

public:
    Graph(int vertices_rsp) {
        n_rsp = vertices_rsp;
        adj_rsp = new vector<pair<int, int>>[n_rsp];
    }

    void addEdge_rsp(int u_rsp, int v_rsp, int w_rsp) {
        adj_rsp[u_rsp].push_back(make_pair(v_rsp, w_rsp));
        adj_rsp[v_rsp].push_back(make_pair(u_rsp, w_rsp)); 
    }

    void dijkstra_rsp(int src_rsp, int dest_rsp) {
        vector<int> dist_rsp(n_rsp, INT_MAX);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq_rsp;

        dist_rsp[src_rsp] = 0;
        pq_rsp.push({0, src_rsp});

        while (!pq_rsp.empty()) {
            int u_rsp = pq_rsp.top().second;
            int d_rsp = pq_rsp.top().first;
            pq_rsp.pop();

            if (d_rsp > dist_rsp[u_rsp])
                continue;

            for (auto edge_rsp : adj_rsp[u_rsp]) {
                int v_rsp = edge_rsp.first;
                int weight_rsp = edge_rsp.second;

                if (dist_rsp[v_rsp] > dist_rsp[u_rsp] + weight_rsp) {
                    dist_rsp[v_rsp] = dist_rsp[u_rsp] + weight_rsp;
                    pq_rsp.push({dist_rsp[v_rsp], v_rsp});
                }
            }
        }

        cout << "\nShortest distance from " << src_rsp << " to " << dest_rsp << " is: " << dist_rsp[dest_rsp] << endl;
    }
};

int main() {
    int n_rsp, edges_rsp, u_rsp, v_rsp, w_rsp, src_rsp, dest_rsp;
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

    cout << "Enter source vertex: ";
    cin >> src_rsp;
    cout << "Enter destination vertex: ";
    cin >> dest_rsp;

    g_rsp.dijkstra_rsp(src_rsp, dest_rsp);
    return 0;
}


```
# Sample Output 

Enter number of vertices: 5  
Enter number of edges: 7  
Enter edges (u v weight) with 0-based index:  
0 1 2  
0 2 4  
1 2 1  
1 3 7  
2 4 3  
3 4 2  
1 4 5  

Enter source vertex: 0  
Enter destination vertex: 3  

Shortest distance from 0 to 3 is: 8



# Observation

The program successfully accepts a user-defined weighted undirected graph, represents it using an adjacency list, and implements Dijkstra’s algorithm to find the shortest distance between two vertices. The algorithm correctly computes the minimal distance based on edge weights.