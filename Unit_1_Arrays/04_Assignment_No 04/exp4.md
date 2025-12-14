# Assignment 4: Sparse Matrix Storage and Operations  

---

## Title  
Develop a program to identify and efficiently store a sparse matrix using compact representation and perform basic operations like display and simple transpose in C++  

---

## Aim  
Write a program to **efficiently store a sparse matrix** using a compact representation and perform basic operations such as **display** and **simple transpose**.  

---

## Theory  
A **sparse matrix** is a matrix in which most of the elements are zero. Storing all elements of such a matrix wastes memory.  

**Compact representation** stores only non-zero elements along with their **row and column indices**, reducing memory usage significantly. Common methods include:  

1. **Triplet representation (row, column, value)** – stores each non-zero element as a tuple.  
2. **Row-wise representation** – stores elements row by row, only storing non-zero values and their column indices.  

Operations on sparse matrices can be performed efficiently using these representations. For example:  
- **Display:** Print all elements in proper positions.  
- **Simple transpose:** Swap row and column indices in the triplet representation to get the transposed matrix.  

Using this approach saves memory and reduces computation for large matrices with very few non-zero elements.  

---

## Algorithm  

1. Read the dimensions of the matrix `m × n`.  
2. Read elements of the matrix and **identify non-zero elements**.  
3. Store non-zero elements in a **triplet array**: `(row, column, value)`.  
4. To **display** the matrix:  
   - Iterate over all positions and print zero if no triplet matches the position, otherwise print the stored value.  
5. To **transpose** the sparse matrix:  
   - Swap row and column indices for each triplet element.  
   - Optionally sort triplets by row and then column for display.  
6. Display the transposed matrix using the same method as step 4.  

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

    
    vector<Element> transpose_rsp;
    for (auto &e_rsp : sparse_rsp) {
        transpose_rsp.push_back({e_rsp.col, e_rsp.row, e_rsp.value});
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

    return 0;
}
```

## Sample Output

**Input:**

Enter number of rows and columns: 3 3

Enter elements of the matrix:

| 0 | 1 | 3 |
|---|---|---|
| 4 | 0 | 0 |
| 9 | 7 | 5 |


*Output:*

**Original Matrix:**

| 0 | 1 | 3 |
|---|---|---|
| 4 | 0 | 0 |
| 9 | 7 | 5 |

**Transposed Matrix:**

| 0 | 4 | 9 |
|---|---|---|
| 1 | 0 | 7 |
| 3 | 0 | 5 |


**Observation :** Non-zero elements are stored efficiently, and transpose swaps row and column indices without reconstructing the entire matrix.
