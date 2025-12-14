#include <iostream>
#include <vector>
using namespace std;

struct Element {
    int row;
    int col;
    int value;
};

int main() {
    int m_rsp, n_rsp;
    cout << "Enter number of rows and columns: ";
    cin >> m_rsp >> n_rsp;

    vector<Element> sparse_rsp;

    cout << "Enter elements of the matrix:\n";
    for (int i_rsp = 0; i_rsp < m_rsp; i_rsp++) {
        for (int j_rsp = 0; j_rsp < n_rsp; j_rsp++) {
            int val_rsp;
            cin >> val_rsp;
            if (val_rsp != 0) {
                sparse_rsp.push_back({i_rsp, j_rsp, val_rsp});
            }
        }
    }

    
    int num_rsp = sparse_rsp.size();
    vector<Element> transpose_rsp(num_rsp);

   
    vector<int> count_rsp(n_rsp, 0);
    for (auto &e_rsp : sparse_rsp) {
        count_rsp[e_rsp.col]++;
    }

   
    vector<int> index_rsp(n_rsp, 0);
    index_rsp[0] = 0;
    for (int i_rsp = 1; i_rsp < n_rsp; i_rsp++) {
        index_rsp[i_rsp] = index_rsp[i_rsp - 1] + count_rsp[i_rsp - 1];
    }

 
    for (auto &e_rsp : sparse_rsp) {
        int pos_rsp = index_rsp[e_rsp.col];
        transpose_rsp[pos_rsp] = {e_rsp.col, e_rsp.row, e_rsp.value};
        index_rsp[e_rsp.col]++;
    }


    cout << "\nOriginal Matrix:\n";
    for (int i_rsp = 0; i_rsp < m_rsp; i_rsp++) {
        for (int j_rsp = 0; j_rsp < n_rsp; j_rsp++) {
            bool found_rsp = false;
            for (auto &e_rsp : sparse_rsp) {
                if (e_rsp.row == i_rsp && e_rsp.col == j_rsp) {
                    cout << e_rsp.value << "\t";
                    found_rsp = true;
                    break;
                }
            }
            if (!found_rsp) cout << "0\t";
        }
        cout << endl;
    }


    cout << "\nTransposed Matrix:\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {  
        for (int j_rsp = 0; j_rsp < m_rsp; j_rsp++) {
            bool found_rsp = false;
            for (auto &e_rsp : transpose_rsp) {
                if (e_rsp.row == i_rsp && e_rsp.col == j_rsp) {
                    cout << e_rsp.value << "\t";
                    found_rsp = true; 
                    break;
                }
            }
            if (!found_rsp) cout << "0\t";
        }
        cout << endl;
    }

    cout << "\nFast Transposed Matrix (Triplet Format):\n";
    cout << "Row\tCol\tValue\n";
    for (auto &e_rsp : transpose_rsp) {
        cout << e_rsp.row << "\t" << e_rsp.col << "\t" << e_rsp.value << endl;
    }

    return 0;
}
