#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main() {
    int m_rsp, n_rsp, p_rsp;
    cout << "Enter dimensions of matrices (m n p): ";
    cin >> m_rsp >> n_rsp >> p_rsp;

    int** A_rsp = (int**)malloc(m_rsp * sizeof(int*));
    int** B_rsp = (int**)malloc(n_rsp * sizeof(int*));
    int** C_rsp = (int**)malloc(m_rsp * sizeof(int*));

    for (int i_rsp = 0; i_rsp < m_rsp; i_rsp++) C_rsp[i_rsp] = (int*)malloc(p_rsp * sizeof(int));
    for (int i_rsp = 0; i_rsp < m_rsp; i_rsp++) A_rsp[i_rsp] = (int*)malloc(n_rsp * sizeof(int));
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) B_rsp[i_rsp] = (int*)malloc(p_rsp * sizeof(int));

    
    srand(time(0));
    for (int i_rsp = 0; i_rsp < m_rsp; i_rsp++)
        for (int j_rsp = 0; j_rsp < n_rsp; j_rsp++)
            A_rsp[i_rsp][j_rsp] = rand() % 10;

    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++)
        for (int j_rsp = 0; j_rsp < p_rsp; j_rsp++)
            B_rsp[i_rsp][j_rsp] = rand() % 10;

    
    for (int i_rsp = 0; i_rsp < m_rsp; i_rsp++)
        for (int j_rsp = 0; j_rsp < p_rsp; j_rsp++)
            C_rsp[i_rsp][j_rsp] = 0;

    clock_t start_rsp = clock();
    for (int i_rsp = 0; i_rsp < m_rsp; i_rsp++)
        for (int j_rsp = 0; j_rsp < p_rsp; j_rsp++)
            for (int k_rsp = 0; k_rsp < n_rsp; k_rsp++)
                C_rsp[i_rsp][j_rsp] += A_rsp[i_rsp][k_rsp] * B_rsp[k_rsp][j_rsp];
    clock_t end_rsp = clock();
    double row_major_time_rsp = double(end_rsp - start_rsp) / CLOCKS_PER_SEC;
    cout << "\nRow-major multiplication time: " << row_major_time_rsp << " seconds\n";

    
    for (int i_rsp = 0; i_rsp < m_rsp; i_rsp++)
        for (int j_rsp = 0; j_rsp < p_rsp; j_rsp++)
            C_rsp[i_rsp][j_rsp] = 0;

    start_rsp = clock();
    for (int i_rsp = 0; i_rsp < m_rsp; i_rsp++)
        for (int k_rsp = 0; k_rsp < n_rsp; k_rsp++)
            for (int j_rsp = 0; j_rsp < p_rsp; j_rsp++)
                C_rsp[i_rsp][j_rsp] += A_rsp[i_rsp][k_rsp] * B_rsp[k_rsp][j_rsp];
    end_rsp = clock();
    double col_major_time_rsp = double(end_rsp - start_rsp) / CLOCKS_PER_SEC;
    cout << "Column-major multiplication simulation time: " << col_major_time_rsp << " seconds\n";

    for (int i_rsp = 0; i_rsp < m_rsp; i_rsp++) free(A_rsp[i_rsp]);
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) free(B_rsp[i_rsp]);
    for (int i_rsp = 0; i_rsp < m_rsp; i_rsp++) free(C_rsp[i_rsp]);
    free(A_rsp); free(B_rsp); free(C_rsp);

    return 0;
}
