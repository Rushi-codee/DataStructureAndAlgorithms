#include <iostream>
#include <vector>
#include <climits>
using namespace std;

class Graph{
    int n_rsp;
    vector<pair<int,int>>* adj_rsp;

public:
    Graph(int vertices_rsp) {
        n_rsp = vertices_rsp;
        adj_rsp = new vector<pair<int,int>>[n_rsp];
    }

    void addEdge_rsp(int u_rsp, int v_rsp, int w_rsp) {
        adj_rsp[u_rsp].push_back(make_pair(v_rsp, w_rsp));
        adj_rsp[v_rsp].push_back(make_pair(u_rsp, w_rsp)); 
    }

    int minKey_rsp(int key_rsp[], bool mstSet_rsp[]) {
        int min_rsp = INT_MAX, min_index_rsp;
        for (int v_rsp = 0; v_rsp < n_rsp; v_rsp++)
            if (!mstSet_rsp[v_rsp] && key_rsp[v_rsp] < min_rsp)
                min_rsp = key_rsp[v_rsp], min_index_rsp = v_rsp;
        return min_index_rsp;
    }

    void primMST_rsp() {
        int* parent_rsp = new int[n_rsp];
        int* key_rsp = new int[n_rsp];
        bool* mstSet_rsp = new bool[n_rsp];

        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
            key_rsp[i_rsp] = INT_MAX;
            mstSet_rsp[i_rsp] = false;
        }

        key_rsp[0] = 0;
        parent_rsp[0] = -1;

        for (int count_rsp = 0; count_rsp < n_rsp - 1; count_rsp++) {
            int u_rsp = minKey_rsp(key_rsp, mstSet_rsp);
            mstSet_rsp[u_rsp] = true;

            for (auto i_rsp : adj_rsp[u_rsp]) {
                int v_rsp = i_rsp.first;
                int w_rsp = i_rsp.second;
                if (!mstSet_rsp[v_rsp] && w_rsp < key_rsp[v_rsp]) {
                    parent_rsp[v_rsp] = u_rsp;
                    key_rsp[v_rsp] = w_rsp;
                }
            }
        }

        cout << "\nEdges in Minimum Spanning Tree:\n";
        int totalWeight_rsp = 0;
        for (int i_rsp = 1; i_rsp < n_rsp; i_rsp++) {
            cout << parent_rsp[i_rsp] << " - " << i_rsp << "  Weight: " << key_rsp[i_rsp] << endl;
            totalWeight_rsp += key_rsp[i_rsp];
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

    g_rsp.primMST_rsp();
    return 0;
}
