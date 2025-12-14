#include <iostream>
#include <cstdlib> 
using namespace std;

int main() {
    int** magic_square_rsp = nullptr;
    int n_rsp, num_rsp;
    int row_rsp, col_rsp, next_row_rsp, next_col_rsp;

    cout << "Enter the value of n : ";
    cin >> n_rsp;

    if (n_rsp <= 0 || n_rsp % 2 == 0) {
        cout << "Error: n must be positive odd number." << endl;
        return -1;
    }

   
    magic_square_rsp = (int**)malloc(n_rsp * sizeof(int*));
    if (magic_square_rsp == nullptr) {
        cout << "Memory allocation failed." << endl;
        return -1;
    }

    for (int i = 0; i < n_rsp; i++) {
        magic_square_rsp[i] = (int*)malloc(n_rsp * sizeof(int));
        if (magic_square_rsp[i] == nullptr) {
            cout << "Memory allocation failed." << endl;
            return -1;
        }
    }


    for (int i = 0; i < n_rsp; i++)
        for (int j = 0; j < n_rsp; j++)
            magic_square_rsp[i][j] = 0;


    row_rsp = 0;
    col_rsp = n_rsp / 2;

   
    for (num_rsp = 1; num_rsp <= n_rsp * n_rsp; num_rsp++) {
        magic_square_rsp[row_rsp][col_rsp] = num_rsp;

        next_row_rsp = row_rsp - 1;
        next_col_rsp = col_rsp + 1;

  
        if (next_row_rsp < 0) next_row_rsp = n_rsp - 1;
        if (next_col_rsp == n_rsp) next_col_rsp = 0;

        if (magic_square_rsp[next_row_rsp][next_col_rsp] != 0) {
            next_row_rsp = (row_rsp + 1) % n_rsp;
            next_col_rsp = col_rsp;
        }

        row_rsp = next_row_rsp;
        col_rsp = next_col_rsp;
    }


    cout << "\nMagic Square:\n";
    for (int i = 0; i < n_rsp; i++) {
        for (int j = 0; j < n_rsp; j++)
            cout << magic_square_rsp[i][j] << "\t";
        cout << endl;
    }

    cout << "Magic Sum: " << n_rsp * (n_rsp * n_rsp + 1) / 2 << endl;

    for (int i = 0; i < n_rsp; i++)
        free(magic_square_rsp[i]);
    free(magic_square_rsp);

    return 0;
}