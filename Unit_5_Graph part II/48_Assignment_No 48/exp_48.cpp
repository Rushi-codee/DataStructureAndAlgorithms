#include <iostream>
#include <vector>
#include <climits>
using namespace std;

int minKey_rsp(vector<int>& key_rsp, vector<bool>& mstSet_rsp, int V_rsp) {
    int min_rsp = INT_MAX, min_index_rsp = -1;
    for (int v_rsp = 0; v_rsp < V_rsp; v_rsp++) {
        if (!mstSet_rsp[v_rsp] && key_rsp[v_rsp] < min_rsp) {
            min_rsp = key_rsp[v_rsp];
            min_index_rsp = v_rsp;
        }
    }
    return min_index_rsp;
}

void primMST_rsp(int V_rsp, vector<pair<int, int>> adj_rsp[]) {
    vector<int> parent_rsp(V_rsp, -1);
    vector<int> key_rsp(V_rsp, INT_MAX);
    vector<bool> mstSet_rsp(V_rsp, false);

    key_rsp[0] = 0; 

    for (int count_rsp = 0; count_rsp < V_rsp - 1; count_rsp++) {
        int u_rsp = minKey_rsp(key_rsp, mstSet_rsp, V_rsp);
        mstSet_rsp[u_rsp] = true;

        for (auto neighbor_rsp : adj_rsp[u_rsp]) {
            int v_rsp = neighbor_rsp.first;
            int weight_rsp = neighbor_rsp.second;
            if (!mstSet_rsp[v_rsp] && weight_rsp < key_rsp[v_rsp]) {
                parent_rsp[v_rsp] = u_rsp;
                key_rsp[v_rsp] = weight_rsp;
            }
        }
    }

    cout << "\nEdges in Minimum Spanning Tree:\n";
    for (int i_rsp = 1; i_rsp < V_rsp; i_rsp++) {
        cout << parent_rsp[i_rsp] << " - " << i_rsp << " : " << key_rsp[i_rsp] << endl;
    }
}

int main() {
    int V_rsp, E_rsp;
    cout << "Enter number of vertices: ";
    cin >> V_rsp;
    cout << "Enter number of edges: ";
    cin >> E_rsp;

    vector<pair<int, int>> adj_rsp[V_rsp];
    cout << "Enter edges in format: u v weight (0-based index)\n";
    for (int i_rsp = 0; i_rsp < E_rsp; i_rsp++) {
        int u_rsp, v_rsp, w_rsp;
        cin >> u_rsp >> v_rsp >> w_rsp;
        adj_rsp[u_rsp].push_back({v_rsp, w_rsp});
        adj_rsp[v_rsp].push_back({u_rsp, w_rsp}); 
    }

    primMST_rsp(V_rsp, adj_rsp);

    return 0;
}
