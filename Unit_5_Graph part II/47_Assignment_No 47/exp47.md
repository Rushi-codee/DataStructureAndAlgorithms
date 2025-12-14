# Assignment 47: Dijkstra’s Algorithm using Adjacency Matrix

---

## Title  
Implementation of Dijkstra’s Algorithm to Find Shortest Distance Between Two Nodes of a User-Defined Graph using Adjacency Matrix 


---

## Aim  
To implement Dijkstra’s algorithm to find the shortest distance between two nodes in a graph entered by the user, using an adjacency matrix representation.

---

## Theory  
Dijkstra’s Algorithm is a greedy algorithm used to find the shortest path from a source node to all other nodes in a weighted, connected graph with non-negative edge weights.  

**Key Steps:**  
1. Initialize distances from the source node to all other nodes as infinity (`INF`), except the source itself which is 0.  
2. Create a set of visited nodes to track nodes whose shortest distance is already found.  
3. Pick the unvisited node with the smallest distance, mark it as visited.  
4. Update the distances of its neighboring nodes if a shorter path is found through the current node.  
5. Repeat steps 3–4 until all nodes are visited or the destination node distance is finalized.  

**Adjacency Matrix** stores edge weights between nodes. Element `[i][j]` represents the weight from node `i` to node `j` (0 if no edge exists).

---

## Algorithm  

1. Start the program.  
2. Input the number of vertices `V` from the user.  
3. Input the adjacency matrix representing the graph.  
4. Input the source node and destination node.  
5. Initialize distance array (`dist`) with `INF`, except for the source node set to 0.  
6. Initialize a `visited` array to track visited nodes.  
7. Repeat until all nodes are visited:  
   - Select the unvisited node with the minimum distance.  
   - Mark it as visited.  
   - Update distances of neighboring unvisited nodes if a shorter path is found.  
8. Print the shortest distance from source to destination.  
9. Stop the program.

---

## Code

```cpp
#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int minDistance_rsp(vector<int>& dist_rsp, vector<bool>& visited_rsp, int V_rsp) {
    int min_rsp = INT_MAX, min_index_rsp = -1;
    for (int i_rsp = 0; i_rsp < V_rsp; i_rsp++) {
        if (!visited_rsp[i_rsp] && dist_rsp[i_rsp] <= min_rsp) {
            min_rsp = dist_rsp[i_rsp];
            min_index_rsp = i_rsp;
        }
    }
    return min_index_rsp;
}

void dijkstra_rsp(int V_rsp, int graph_rsp[][10], int src_rsp, int dest_rsp) {
    vector<int> dist_rsp(V_rsp, INT_MAX);
    vector<bool> visited_rsp(V_rsp, false);
    dist_rsp[src_rsp] = 0;

    for (int count_rsp = 0; count_rsp < V_rsp - 1; count_rsp++) {
        int u_rsp = minDistance_rsp(dist_rsp, visited_rsp, V_rsp);
        visited_rsp[u_rsp] = true;

        for (int v_rsp = 0; v_rsp < V_rsp; v_rsp++) {
            if (!visited_rsp[v_rsp] && graph_rsp[u_rsp][v_rsp] && dist_rsp[u_rsp] != INT_MAX &&
                dist_rsp[u_rsp] + graph_rsp[u_rsp][v_rsp] < dist_rsp[v_rsp]) {
                dist_rsp[v_rsp] = dist_rsp[u_rsp] + graph_rsp[u_rsp][v_rsp];
            }
        }
    }

    cout << "\nShortest distance from node " << src_rsp << " to node " << dest_rsp 
         << " is: " << dist_rsp[dest_rsp] << endl;
}

int main() {
    int V_rsp;
    cout << "Enter number of vertices: ";
    cin >> V_rsp;

    int graph_rsp[10][10];
    cout << "Enter adjacency matrix (0 if no edge):\n";
    for (int i_rsp = 0; i_rsp < V_rsp; i_rsp++) {
        for (int j_rsp = 0; j_rsp < V_rsp; j_rsp++) {
            cin >> graph_rsp[i_rsp][j_rsp];
        }
    }

    int src_rsp, dest_rsp;
    cout << "Enter source node: ";
    cin >> src_rsp;
    cout << "Enter destination node: ";
    cin >> dest_rsp;

    dijkstra_rsp(V_rsp, graph_rsp, src_rsp, dest_rsp);

    return 0;
}
```
# Sample Output 

Enter number of vertices: 5  
Enter adjacency matrix (0 if no edge):  
0 10 0 5 0  
0 0 1 2 0  
0 0 0 0 4  
0 3 9 0 2  
7 0 6 0 0  

Enter source node: 0  
Enter destination node: 4  

Shortest distance from node 0 to node 4 is: 7

## Observation

The program correctly calculates the shortest distance between two nodes using Dijkstra’s algorithm. Using the adjacency matrix, it efficiently tracks edge weights and updates distances, ensuring the minimum distance is found without cycles or negative weights.