#  Assignment 3: Matrix Multiplication and Performance Analysis (Row-Major vs Column-Major Access)  

---

## Title  
Implement Matrix Multiplication and Analyse Its Performance Using Row-Major vs Column-Major Access Patterns in C++

---

## Aim  
Write a program to **perform matrix multiplication** and **compare performance** using row-major and column-major memory access patterns to understand the effect of memory layout on cache performance.  

---

## Theory  
Matrix multiplication is a core operation in linear algebra, where two matrices `A` (m × n) and `B` (n × p) are multiplied to produce a result matrix `C` (m × p). Each element `C[i][j]` is computed as the sum of products of corresponding elements from the i-th row of `A` and the j-th column of `B`.  

In C/C++, matrices are stored in **row-major order**, meaning consecutive elements of a row are stored next to each other in memory. Conversely, **column-major order** stores consecutive elements of a column together, which can affect performance in languages like Fortran or MATLAB.  

Accessing memory sequentially (row-wise in C++) improves **cache locality**, resulting in faster execution. Column-wise access in C++ may lead to more cache misses and slower performance.  

By measuring execution time of both row-major and column-major multiplication, we can analyze how **memory layout affects cache performance** and the efficiency of matrix computations in high-performance applications.  

Dynamic memory allocation using `malloc` and `free` allows creating matrices of arbitrary size, which is essential for performance testing with large matrices.  

---

## Algorithm  

1. Read dimensions of matrices `A` (m × n) and `B` (n × p).  
2. Dynamically allocate memory for matrices `A`, `B`, and `C` using `malloc`.  
3. Initialize matrices `A` and `B` with values (random or sequential).  
4. **Row-major multiplication:**  
   - Loop over `i` (rows of A), `j` (columns of B), and `k` (columns of A / rows of B).  
   - Compute `C[i][j] += A[i][k] * B[k][j]`.  
5. Measure execution time for row-major multiplication.  
6. **Column-major multiplication simulation:**  
   - Swap inner loops to access `B` column-wise.  
7. Measure execution time for column-major multiplication.  
8. Free dynamically allocated memory using `free`.  

---

## Code  

```cpp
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

```

## Sample Output

**Input :**
Enter dimensions of matrices (m n p): 100 100 100

**Output :**
Row-major multiplication time: 0.007 seconds
Column-major multiplication simulation time: 0.009 seconds

 **Observation :** Row-major multiplication is slightly faster than column-major simulation due to better cache locality in C++ memory layout.
