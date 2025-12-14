# Assignment 50: Dijkstra’s Algorithm Using Adjacency List

---

## Title  
Implementation of Dijkstra’s Algorithm to Find Shortest Distance Between Two Nodes Using Adjacency List

---

## Aim  
To design and implement a C++ program that finds the shortest distance between two nodes of a user-defined graph using Dijkstra’s algorithm with an adjacency list representation.

---

## Theory  
Dijkstra’s algorithm is used to find the shortest path from a source vertex to all other vertices in a weighted graph with non-negative edge weights. The graph is represented using an adjacency list to efficiently store edges. The algorithm maintains a set of vertices whose shortest distance from the source is already known and iteratively updates the shortest distances of adjacent vertices. It uses a priority queue or simple array to select the next vertex with the minimum distance.

Steps of Dijkstra’s Algorithm:  
1. Initialize distances of all vertices as infinity except the source vertex (distance = 0).  
2. Mark all vertices as unvisited.  
3. Select the unvisited vertex with the smallest distance.  
4. Update the distances of its adjacent vertices.  
5. Repeat steps 3-4 until all vertices are visited or the destination is reached.

---

## Algorithm  
1. Input the number of vertices and edges.  
2. Construct the adjacency list for the graph.  
3. Input the source and destination vertices.  
4. Initialize a distance array with infinity and set distance of source to 0.  
5. Initialize a visited array to keep track of visited vertices.  
6. Repeat for all vertices:  
   a. Select the unvisited vertex with minimum distance.  
   b. Mark it as visited.  
   c. Update the distances of all adjacent vertices if a shorter path is found.  
7. Print the shortest distance from source to destination.

---

## Code
```cpp
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

class Graph {
    int V_rsp;
    vector<pair<int, int>>* adj_rsp;

public:
    Graph(int vertices_rsp) {
        V_rsp = vertices_rsp;
        adj_rsp = new vector<pair<int,int>>[V_rsp];
    }

    void addEdge_rsp(int u_rsp, int v_rsp, int w_rsp) {
        adj_rsp[u_rsp].push_back({v_rsp, w_rsp});
        adj_rsp[v_rsp].push_back({u_rsp, w_rsp}); 
    }

    int minDistance_rsp(vector<int>& dist_rsp, vector<bool>& visited_rsp) {
        int min_dist_rsp = INT_MAX, min_index_rsp = -1;
        for (int v_rsp = 0; v_rsp < V_rsp; v_rsp++) {
            if (!visited_rsp[v_rsp] && dist_rsp[v_rsp] <= min_dist_rsp) {
                min_dist_rsp = dist_rsp[v_rsp];
                min_index_rsp = v_rsp;
            }
        }
        return min_index_rsp;
    }

    void dijkstra_rsp(int src_rsp, int dest_rsp) {
        vector<int> dist_rsp(V_rsp, INT_MAX);
        vector<bool> visited_rsp(V_rsp, false);
        dist_rsp[src_rsp] = 0;

        for (int count_rsp = 0; count_rsp < V_rsp - 1; count_rsp++) {
            int u_rsp = minDistance_rsp(dist_rsp, visited_rsp);
            visited_rsp[u_rsp] = true;

            for (auto neighbor_rsp : adj_rsp[u_rsp]) {
                int v_rsp = neighbor_rsp.first;
                int weight_rsp = neighbor_rsp.second;
                if (!visited_rsp[v_rsp] && dist_rsp[u_rsp] != INT_MAX &&
                    dist_rsp[u_rsp] + weight_rsp < dist_rsp[v_rsp]) {
                    dist_rsp[v_rsp] = dist_rsp[u_rsp] + weight_rsp;
                }
            }
        }

        cout << "\nShortest distance from " << src_rsp << " to " << dest_rsp << " is: " << dist_rsp[dest_rsp] << endl;
    }
};

int main() {
    int V_rsp, E_rsp;
    cout << "Enter number of vertices: ";
    cin >> V_rsp;
    cout << "Enter number of edges: ";
    cin >> E_rsp;

    Graph g_rsp(V_rsp);

    cout << "Enter edges (u v weight) with 0-based index:\n";
    for (int i = 0; i < E_rsp; i++) {
        int u_rsp, v_rsp, w_rsp;
        cin >> u_rsp >> v_rsp >> w_rsp;
        g_rsp.addEdge_rsp(u_rsp, v_rsp, w_rsp);
    }

    int src_rsp, dest_rsp;
    cout << "Enter source vertex: ";
    cin >> src_rsp;
    cout << "Enter destination vertex: ";
    cin >> dest_rsp;

    g_rsp.dijkstra_rsp(src_rsp, dest_rsp);
    return 0;
}

```
## Sample Output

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
Enter source vertex: 0  
Enter destination vertex: 4  

Shortest distance from 0 to 4 is: 7



# Observation

The program successfully calculates the shortest distance between any two user-defined nodes in a graph using Dijkstra’s algorithm and an adjacency list representation.