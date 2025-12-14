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