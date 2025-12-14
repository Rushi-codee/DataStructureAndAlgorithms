#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int src, dest, weight;
};


int find_rsp(vector<int>& parent_rsp, int i_rsp) {
    if (parent_rsp[i_rsp] == -1)
        return i_rsp;
    return parent_rsp[i_rsp] = find_rsp(parent_rsp, parent_rsp[i_rsp]);
}

void union_rsp(vector<int>& parent_rsp, int x_rsp, int y_rsp) {
    int xset_rsp = find_rsp(parent_rsp, x_rsp);
    int yset_rsp = find_rsp(parent_rsp, y_rsp);
    if (xset_rsp != yset_rsp)
        parent_rsp[xset_rsp] = yset_rsp;
}

int main() {
    int V_rsp, E_rsp;
    cout << "Enter number of vertices: ";
    cin >> V_rsp;
    cout << "Enter number of edges: ";
    cin >> E_rsp;

    vector<Edge> edges_rsp(E_rsp);
    cout << "Enter edges in format: src dest weight (0-based index)\n";
    for (int i_rsp = 0; i_rsp < E_rsp; i_rsp++) {
        cin >> edges_rsp[i_rsp].src >> edges_rsp[i_rsp].dest >> edges_rsp[i_rsp].weight;
    }

    sort(edges_rsp.begin(), edges_rsp.end(), [](Edge a, Edge b) {
        return a.weight < b.weight;
    });

    vector<int> parent_rsp(V_rsp, -1);
    vector<Edge> mst_rsp;
    int mst_cost_rsp = 0;

    for (auto edge_rsp : edges_rsp) {
        int x_rsp = find_rsp(parent_rsp, edge_rsp.src);
        int y_rsp = find_rsp(parent_rsp, edge_rsp.dest);

        if (x_rsp != y_rsp) {
            mst_rsp.push_back(edge_rsp);
            mst_cost_rsp += edge_rsp.weight;
            union_rsp(parent_rsp, x_rsp, y_rsp);
        }
        if (mst_rsp.size() == V_rsp - 1)
            break;
    }

    cout << "\nEdges in Minimum Spanning Tree:\n";
    for (auto edge_rsp : mst_rsp) {
        cout << edge_rsp.src << " - " << edge_rsp.dest << " : " << edge_rsp.weight << endl;
    }
    cout << "Total minimum cost: " << mst_cost_rsp << endl;

    return 0;
}
