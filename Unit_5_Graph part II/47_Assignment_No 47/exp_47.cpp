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