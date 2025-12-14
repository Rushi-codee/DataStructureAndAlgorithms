#include <iostream>
using namespace std;

struct Employee {
    float height;
    float weight;
    float average;
};


void selectionSort_rsp(Employee arr_rsp[], int n_rsp) {
    for (int i_rsp = 0; i_rsp < n_rsp - 1; i_rsp++) {
        int minIdx_rsp = i_rsp;
        for (int j_rsp = i_rsp + 1; j_rsp < n_rsp; j_rsp++) {
            if (arr_rsp[j_rsp].average < arr_rsp[minIdx_rsp].average) {
                minIdx_rsp = j_rsp;
            }
        }
        swap(arr_rsp[i_rsp], arr_rsp[minIdx_rsp]);
    }
}


void merge_rsp(Employee arr_rsp[], int l_rsp, int m_rsp, int r_rsp) {
    int n1_rsp = m_rsp - l_rsp + 1;
    int n2_rsp = r_rsp - m_rsp;
    Employee L_rsp[n1_rsp], R_rsp[n2_rsp];

    for (int i_rsp = 0; i_rsp < n1_rsp; i_rsp++) L_rsp[i_rsp] = arr_rsp[l_rsp + i_rsp];
    for (int j_rsp = 0; j_rsp < n2_rsp; j_rsp++) R_rsp[j_rsp] = arr_rsp[m_rsp + 1 + j_rsp];

    int i_rsp = 0, j_rsp = 0, k_rsp = l_rsp;
    while (i_rsp < n1_rsp && j_rsp < n2_rsp) {
        if (L_rsp[i_rsp].average <= R_rsp[j_rsp].average) {
            arr_rsp[k_rsp++] = L_rsp[i_rsp++];
        } else {
            arr_rsp[k_rsp++] = R_rsp[j_rsp++];
        }
    }
    while (i_rsp < n1_rsp) arr_rsp[k_rsp++] = L_rsp[i_rsp++];
    while (j_rsp < n2_rsp) arr_rsp[k_rsp++] = R_rsp[j_rsp++];
}


void mergeSort_rsp(Employee arr_rsp[], int l_rsp, int r_rsp) {
    if (l_rsp < r_rsp) {
        int m_rsp = (l_rsp + r_rsp) / 2;
        mergeSort_rsp(arr_rsp, l_rsp, m_rsp);
        mergeSort_rsp(arr_rsp, m_rsp + 1, r_rsp);
        merge_rsp(arr_rsp, l_rsp, m_rsp, r_rsp);
    }
}

int main() {
    int n_rsp;
    cout << "Enter number of employees: ";
    cin >> n_rsp;

    Employee emp_rsp[n_rsp];
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << "Enter height and weight of employee " << i_rsp + 1 << ": ";
        cin >> emp_rsp[i_rsp].height >> emp_rsp[i_rsp].weight;
        emp_rsp[i_rsp].average = (emp_rsp[i_rsp].height + emp_rsp[i_rsp].weight) / 2.0f;
    }


    Employee empSel_rsp[n_rsp], empMer_rsp[n_rsp];
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        empSel_rsp[i_rsp] = emp_rsp[i_rsp];
        empMer_rsp[i_rsp] = emp_rsp[i_rsp];
    }

    selectionSort_rsp(empSel_rsp, n_rsp);
    cout << "\nEmployees sorted by Selection Sort (Average):\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << empSel_rsp[i_rsp].height << " " << empSel_rsp[i_rsp].weight
             << " Avg=" << empSel_rsp[i_rsp].average << "\n";
    }

    mergeSort_rsp(empMer_rsp, 0, n_rsp - 1);
    cout << "\nEmployees sorted by Merge Sort (Average):\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << empMer_rsp[i_rsp].height << " " << empMer_rsp[i_rsp].weight
             << " Avg=" << empMer_rsp[i_rsp].average << "\n";
    }

    return 0;
}
