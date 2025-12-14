#include <iostream>
#include <queue>
using namespace std;

class Graph{
    int n_rsp;
    int** adjMatrix_rsp;

public:
    Graph(int vertices_rsp) {
        n_rsp = vertices_rsp;
        adjMatrix_rsp = new int*[n_rsp];
        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
            adjMatrix_rsp[i_rsp] = new int[n_rsp];
            for (int j_rsp = 0; j_rsp < n_rsp; j_rsp++)
                adjMatrix_rsp[i_rsp][j_rsp] = 0;
        }
    }

    void addEdge_rsp(int u_rsp, int v_rsp) {
        adjMatrix_rsp[u_rsp][v_rsp] = 1;
        adjMatrix_rsp[v_rsp][u_rsp] = 1; 
    }

    void displayMatrix_rsp() {
        cout << "\nAdjacency Matrix:\n";
        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
            for (int j_rsp = 0; j_rsp < n_rsp; j_rsp++)
                cout << adjMatrix_rsp[i_rsp][j_rsp] << " ";
            cout << endl;
        }
    }

    void BFS_rsp(int start_rsp) {
        bool* visited_rsp = new bool[n_rsp]{false};
        queue<int> q_rsp;
        visited_rsp[start_rsp] = true;
        q_rsp.push(start_rsp);

        cout << "\nBFS Traversal: ";
        while (!q_rsp.empty()) {
            int v_rsp = q_rsp.front();
            cout << v_rsp << " ";
            q_rsp.pop();

            for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
                if (adjMatrix_rsp[v_rsp][i_rsp] && !visited_rsp[i_rsp]) {
                    q_rsp.push(i_rsp);
                    visited_rsp[i_rsp] = true;
                }
            }
        }
        cout << endl;
    }

    void DFSUtil_rsp(int v_rsp, bool visited_rsp[]) {
        visited_rsp[v_rsp] = true;
        cout << v_rsp << " ";
        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++)
            if (adjMatrix_rsp[v_rsp][i_rsp] && !visited_rsp[i_rsp])
                DFSUtil_rsp(i_rsp, visited_rsp);
    }

    void DFS_rsp(int start_rsp) {
        bool* visited_rsp = new bool[n_rsp]{false};
        cout << "\nDFS Traversal: ";
        DFSUtil_rsp(start_rsp, visited_rsp);
        cout << endl;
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

    g_rsp.displayMatrix_rsp();

    int start_rsp;
    cout << "Enter starting vertex for BFS & DFS: ";
    cin >> start_rsp;

    g_rsp.BFS_rsp(start_rsp);
    g_rsp.DFS_rsp(start_rsp);

    return 0;
}
