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
        adj_rsp[v_rsp].push_back(u_rsp); 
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
