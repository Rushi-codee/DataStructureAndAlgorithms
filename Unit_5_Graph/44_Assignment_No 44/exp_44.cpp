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
