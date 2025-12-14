#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u_rsp, v_rsp, w_rsp;
};

class Graph {
    int n_rsp;
    vector<Edge> edges_rsp;

public:
    Graph(int vertices_rsp) {
        n_rsp = vertices_rsp;
    }

    void addEdge_rsp(int u_rsp, int v_rsp, int w_rsp) {
        Edge e_rsp = {u_rsp, v_rsp, w_rsp};
        edges_rsp.push_back(e_rsp);
    }

    int find_rsp(int parent_rsp[], int i_rsp) {
        if (parent_rsp[i_rsp] != i_rsp)
            parent_rsp[i_rsp] = find_rsp(parent_rsp, parent_rsp[i_rsp]);
        return parent_rsp[i_rsp];
    }

    void union_rsp(int parent_rsp[], int rank_rsp[], int x_rsp, int y_rsp) {
        int xroot_rsp = find_rsp(parent_rsp, x_rsp);
        int yroot_rsp = find_rsp(parent_rsp, y_rsp);

        if (rank_rsp[xroot_rsp] < rank_rsp[yroot_rsp])
            parent_rsp[xroot_rsp] = yroot_rsp;
        else if (rank_rsp[xroot_rsp] > rank_rsp[yroot_rsp])
            parent_rsp[yroot_rsp] = xroot_rsp;
        else {
            parent_rsp[yroot_rsp] = xroot_rsp;
            rank_rsp[xroot_rsp]++;
        }
    }

    void kruskalMST_rsp() {
        sort(edges_rsp.begin(), edges_rsp.end(), [](Edge a_rsp, Edge b_rsp) {
            return a_rsp.w_rsp < b_rsp.w_rsp;
        });

        int* parent_rsp = new int[n_rsp];
        int* rank_rsp = new int[n_rsp];
        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
            parent_rsp[i_rsp] = i_rsp;
            rank_rsp[i_rsp] = 0;
        }

        vector<Edge> mst_rsp;
        int e_rsp = 0, i_rsp = 0;

        while (e_rsp < n_rsp - 1 && i_rsp < edges_rsp.size()) {
            Edge next_edge_rsp = edges_rsp[i_rsp++];
            int x_rsp = find_rsp(parent_rsp, next_edge_rsp.u_rsp);
            int y_rsp = find_rsp(parent_rsp, next_edge_rsp.v_rsp);

            if (x_rsp != y_rsp) {
                mst_rsp.push_back(next_edge_rsp);
                union_rsp(parent_rsp, rank_rsp, x_rsp, y_rsp);
                e_rsp++;
            }
        }

        cout << "\nEdges in Minimum Spanning Tree:\n";
        int totalWeight_rsp = 0;
        for (auto edge_rsp : mst_rsp) {
            cout << edge_rsp.u_rsp << " - " << edge_rsp.v_rsp << "  Weight: " << edge_rsp.w_rsp << endl;
            totalWeight_rsp += edge_rsp.w_rsp;
        }
        cout << "Total weight of MST: " << totalWeight_rsp << endl;
    }
};

int main() {
    int n_rsp, edges_rsp, u_rsp, v_rsp, w_rsp;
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

    g_rsp.kruskalMST_rsp();
    return 0;
}
