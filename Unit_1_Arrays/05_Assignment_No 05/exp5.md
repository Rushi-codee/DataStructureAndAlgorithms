# Assignment 5: Fast Transpose of Sparse Matrix  

---

## Title  
**Develop a program to compute the fast transpose of a sparse matrix using its compact (triplet) representation efficiently in C++**  

---

## Aim  
Write a program to **efficiently compute the transpose** of a sparse matrix using its **compact triplet representation**, minimizing time complexity compared to simple transpose.  

---

## Theory  
A **sparse matrix** is a matrix where most elements are zero. Storing all elements wastes memory. The **triplet representation** stores only non-zero elements as `(row, column, value)`.  

A **simple transpose** swaps row and column indices for each element, but may require searching or sorting to display the transposed matrix.  

A **fast transpose algorithm** improves efficiency by:  
1. Counting the number of non-zero elements in each column of the original matrix.  
2. Using these counts to calculate the starting position of each row in the transposed matrix.  
3. Placing elements directly into the transposed array without searching.  

This reduces the complexity from **O(n * t)** (simple method) to **O(t + n)**, where `t` is the number of non-zero elements and `n` is the number of columns.  

---

## Algorithm  

1. Read the dimensions `m × n` and number of non-zero elements `t`.  
2. Store the non-zero elements in a **triplet array**: `(row, col, value)`.  
3. Initialize `row_terms` array of size `n` to count the number of non-zero elements in each column.  
4. Compute `starting_pos` array to determine starting index in transposed array for each row.  
5. Iterate through the original triplets and place each element in the transposed array at the correct position using `starting_pos`.  
6. Display the **transposed matrix** in triplet format or reconstruct full matrix for printing.  

---

## Code  

```cpp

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

```
## Sample Output

**Input:**

Enter number of rows and columns: 3 3  
Enter elements of the matrix: 1 2 3 4 5 6 7 8 9

---

**Original Matrix:**

| 1 | 2 | 3 |
|---|---|---|
| 4 | 5 | 6 |
| 7 | 8 | 9 |

**Transposed Matrix:**

| 1 | 4 | 7 |
|---|---|---|
| 2 | 5 | 8 |
| 3 | 6 | 9 |

---

**Fast Transposed Matrix (Triplet Format):**

| Row | Col | Value |
|-----|-----|-------|
| 0   | 0   | 1     |
| 0   | 1   | 4     |
| 0   | 2   | 7     |
| 1   | 0   | 2     |
| 1   | 1   | 5     |
| 1   | 2   | 8     |
| 2   | 0   | 3     |
| 2   | 1   | 6     |
| 2   | 2   | 9     |

---

**Observation:**  

The fast transpose algorithm efficiently rearranges the triplet representation of the sparse matrix by swapping row and column indices without reconstructing the entire matrix. This reduces computation time for large sparse matrices while preserving the correct transposed order.

