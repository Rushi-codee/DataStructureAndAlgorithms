# Assignment 45: Graph Traversal using Adjacency List

---

## Title  
Representation of a Graph using Adjacency List and Performing BFS & DFS Traversals

---

## Aim 
To accept a graph from the user, represent it using an adjacency list, and perform Breadth-First Search (BFS) and Depth-First Search (DFS) traversals.

---

## Theory  
A graph is a collection of vertices and edges connecting pairs of vertices. One of the efficient ways to represent a graph is by using an Adjacency List, where each vertex maintains a list of its directly connected vertices.

### Types of Graph Traversal:
- Breadth-First Search (BFS):  
  Traverses the graph level by level using a queue. It visits all vertices reachable from a starting vertex before moving to the next level.

- Depth-First Search (DFS):  
  Traverses the graph by going as deep as possible before backtracking, typically implemented using recursion or a stack.

These traversals are fundamental for analyzing graph structure, connectivity, shortest paths, and cycle detection.

---

## Algorithm  

1. Start the program.  
2. Input the number of vertices `n` and edges from the user.  
3. Create an adjacency list for each vertex to store its adjacent vertices.  
4. Input all edges (u, v) and update the adjacency list for both vertices (undirected graph).  
5. For BFS:  
   - Use a queue and a `visited` array.  
   - Enqueue the starting vertex, mark it visited, and explore all adjacent unvisited vertices.  
6. For DFS:  
   - Use recursion and a `visited` array.  
   - Visit a vertex, mark it visited, and recursively explore all adjacent unvisited vertices.  
7. Display the BFS and DFS traversal orders.  
8. Stop the program.

---

## Code  

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
    int n_rsp;
    vector<vector<int>> adj_rsp;

public:
    Graph(int vertices_rsp) {
        n_rsp = vertices_rsp;
        adj_rsp.resize(n_rsp);
    }

    void addEdge_rsp(int u_rsp, int v_rsp) {
        adj_rsp[u_rsp].push_back(v_rsp);
        adj_rsp[v_rsp].push_back(u_rsp); h
    }

    void BFS_rsp(int start_rsp) {
        vector<bool> visited_rsp(n_rsp, false);
        queue<int> q_rsp;

        visited_rsp[start_rsp] = true;
        q_rsp.push(start_rsp);

        cout << "\nBFS Traversal: ";
        while (!q_rsp.empty()) {
            int v_rsp = q_rsp.front();
            q_rsp.pop();
            cout << v_rsp << " ";

            for (int u_rsp : adj_rsp[v_rsp]) {
                if (!visited_rsp[u_rsp]) {
                    visited_rsp[u_rsp] = true;
                    q_rsp.push(u_rsp);
                }
            }
        }
        cout << endl;
    }

    void DFSUtil_rsp(int v_rsp, vector<bool>& visited_rsp) {
        visited_rsp[v_rsp] = true;
        cout << v_rsp << " ";
        for (int u_rsp : adj_rsp[v_rsp]) {
            if (!visited_rsp[u_rsp])
                DFSUtil_rsp(u_rsp, visited_rsp);
        }
    }

    void DFS_rsp(int start_rsp) {
        vector<bool> visited_rsp(n_rsp, false);
        cout << "\nDFS Traversal: ";
        DFSUtil_rsp(start_rsp, visited_rsp);
        cout << endl;
    }

    void display_rsp() {
        cout << "\nAdjacency List Representation:\n";
        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
            cout << i_rsp << " -> ";
            for (int v_rsp : adj_rsp[i_rsp])
                cout << v_rsp << " ";
            cout << endl;
        }
    }
};

int main() {
    int n_rsp, edges_rsp, u_rsp, v_rsp;
    cout << "Enter number of vertices: ";
    cin >> n_rsp;
    Graph g_rsp(n_rsp);

    cout << "Enter number of edges: ";
    cin >> edges_rsp;
    cout << "Enter edges (u v) format (0-based index):\n";
    for (int i_rsp = 0; i_rsp < edges_rsp; i_rsp++) {
        cin >> u_rsp >> v_rsp;
        g_rsp.addEdge_rsp(u_rsp, v_rsp);
    }

    g_rsp.display_rsp();

    int start_rsp;
    cout << "Enter starting vertex for BFS & DFS: ";
    cin >> start_rsp;

    g_rsp.BFS_rsp(start_rsp);
    g_rsp.DFS_rsp(start_rsp);

    return 0;
}
```
# Sample Output 

Enter number of vertices: 5  
Enter number of edges: 6  
Enter edges (u v) format (0-based index):  
0 1  
0 2  
1 3  
1 4  
2 4  
3 4  

Adjacency List Representation:  
0 -> 1 2  
1 -> 0 3 4  
2 -> 0 4  
3 -> 1 4  
4 -> 1 2 3  

Enter starting vertex for BFS & DFS: 0  

BFS Traversal: 0 1 2 3 4  
DFS Traversal: 0 1 3 4 2

# Observation

The program successfully accepts a user-defined graph, represents it using an adjacency list, and performs BFS and DFS traversals. The traversals correctly visit all reachable vertices from the given starting vertex in the expected order.