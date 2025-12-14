# Assignment 41: Graph Representation and Traversals

---

## Title  
Representation of a Graph using Adjacency Matrix and Performing BFS & DFS Traversals

---

## Aim  
To accept a graph from the user, represent it using an adjacency matrix, and perform Breadth-First Search (BFS) and Depth-First Search (DFS) traversals.

---

## Theory  
A graph is a collection of vertices (nodes) and edges connecting pairs of vertices. Graphs can be represented in several ways, and one of the most common is the adjacency matrix.  

- **Adjacency Matrix:** A 2D array where `matrix[i][j] = 1` indicates an edge between vertex `i` and `j`, and `0` indicates no edge.  
- **Breadth-First Search (BFS):** Traverses the graph level by level using a queue. It visits all vertices reachable from a starting vertex before moving to the next level.  
- **Depth-First Search (DFS):** Traverses the graph by exploring as far as possible along each branch before backtracking. Typically implemented using recursion or a stack.  

This helps in understanding graph traversal techniques and their applications in pathfinding, network analysis, and other algorithms.

---

## Algorithm  

1. Start the program.  
2. Input the number of vertices `n` and number of edges from the user.  
3. Initialize an `n x n` adjacency matrix with all values as 0.  
4. Input each edge (u, v) and update the adjacency matrix to 1 for both [u][v] and [v][u] (for undirected graph).  
5. Display the adjacency matrix.  
6. For BFS traversal: initialize a queue and a `visited` array, enqueue the starting vertex, mark it visited, and repeatedly dequeue a vertex, process it, and enqueue all its unvisited adjacent vertices until the queue is empty.  
7. For DFS traversal: initialize a `visited` array, call a recursive DFS function starting from the chosen vertex, mark it visited, process it, and recursively visit all unvisited adjacent vertices.  
8. Display the BFS and DFS traversal sequences.  
9. Stop the program.


---

## Code  

```cpp
#include <iostream>
#include <queue>
using namespace std;

class Graph{
    int n_rsp;
    int** adjMatrix_rsp;

public:
    Graph(int vertices_rsp) {
        n_rsp = vertices_rsp;
        adjMatrix_rsp = new int*[n_rsp];
        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
            adjMatrix_rsp[i_rsp] = new int[n_rsp];
            for (int j_rsp = 0; j_rsp < n_rsp; j_rsp++)
                adjMatrix_rsp[i_rsp][j_rsp] = 0;
        }
    }

    void addEdge_rsp(int u_rsp, int v_rsp) {
        adjMatrix_rsp[u_rsp][v_rsp] = 1;
        adjMatrix_rsp[v_rsp][u_rsp] = 1; 
    }

    void displayMatrix_rsp() {
        cout << "\nAdjacency Matrix:\n";
        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
            for (int j_rsp = 0; j_rsp < n_rsp; j_rsp++)
                cout << adjMatrix_rsp[i_rsp][j_rsp] << " ";
            cout << endl;
        }
    }

    void BFS_rsp(int start_rsp) {
        bool* visited_rsp = new bool[n_rsp]{false};
        queue<int> q_rsp;
        visited_rsp[start_rsp] = true;
        q_rsp.push(start_rsp);

        cout << "\nBFS Traversal: ";
        while (!q_rsp.empty()) {
            int v_rsp = q_rsp.front();
            cout << v_rsp << " ";
            q_rsp.pop();

            for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
                if (adjMatrix_rsp[v_rsp][i_rsp] && !visited_rsp[i_rsp]) {
                    q_rsp.push(i_rsp);
                    visited_rsp[i_rsp] = true;
                }
            }
        }
        cout << endl;
    }

    void DFSUtil_rsp(int v_rsp, bool visited_rsp[]) {
        visited_rsp[v_rsp] = true;
        cout << v_rsp << " ";
        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++)
            if (adjMatrix_rsp[v_rsp][i_rsp] && !visited_rsp[i_rsp])
                DFSUtil_rsp(i_rsp, visited_rsp);
    }

    void DFS_rsp(int start_rsp) {
        bool* visited_rsp = new bool[n_rsp]{false};
        cout << "\nDFS Traversal: ";
        DFSUtil_rsp(start_rsp, visited_rsp);
        cout << endl;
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

    g_rsp.displayMatrix_rsp();

    int start_rsp;
    cout << "Enter starting vertex for BFS & DFS: ";
    cin >> start_rsp;

    g_rsp.BFS_rsp(start_rsp);
    g_rsp.DFS_rsp(start_rsp);

    return 0;
}

```
## Sample Output  

Enter number of vertices: 4  
Enter number of edges: 4  
Enter edges (u v) format (0-based index):  
0 1  
0 2  
1 2  
2 3  

Adjacency Matrix:  
0 1 1 0  
1 0 1 0  
1 1 0 1  
0 0 1 0  

Enter starting vertex for BFS & DFS: 0  

BFS Traversal: 0 1 2 3  
DFS Traversal: 0 1 2 3

## Observation

The program successfully accepts a user-defined graph, represents it as an adjacency matrix, and performs BFS and DFS traversals. The traversals correctly visit all reachable vertices from the starting vertex.