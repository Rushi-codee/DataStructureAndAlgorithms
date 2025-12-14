#include <iostream>
using namespace std;

void swap_rsp(int &a_rsp, int &b_rsp) {
    int temp_rsp = a_rsp;
    a_rsp = b_rsp;
    b_rsp = temp_rsp;
}


int partition_rsp(int arr_rsp[], int low_rsp, int high_rsp) {
    int pivot_rsp = arr_rsp[high_rsp];
    int i_rsp = low_rsp - 1;
    for (int j_rsp = low_rsp; j_rsp < high_rsp; j_rsp++) {
        if (arr_rsp[j_rsp] < pivot_rsp) {
            i_rsp++;
            swap_rsp(arr_rsp[i_rsp], arr_rsp[j_rsp]);
        }
    }
    swap_rsp(arr_rsp[i_rsp + 1], arr_rsp[high_rsp]);
    return i_rsp + 1;
}


void quickSort_rsp(int arr_rsp[], int low_rsp, int high_rsp) {
    if (low_rsp < high_rsp) {
        int pi_rsp = partition_rsp(arr_rsp, low_rsp, high_rsp);
        quickSort_rsp(arr_rsp, low_rsp, pi_rsp - 1);
        quickSort_rsp(arr_rsp, pi_rsp + 1, high_rsp);
    }
}


pair<int,int> findMinMax_rsp(int arr_rsp[], int low_rsp, int high_rsp) {
    if (low_rsp == high_rsp)
        return {arr_rsp[low_rsp], arr_rsp[low_rsp]};
    if (high_rsp == low_rsp + 1) {
        if (arr_rsp[low_rsp] < arr_rsp[high_rsp])
            return {arr_rsp[low_rsp], arr_rsp[high_rsp]};
        else
            return {arr_rsp[high_rsp], arr_rsp[low_rsp]};
    }
    int mid_rsp = (low_rsp + high_rsp) / 2;
    pair<int,int> left_rsp = findMinMax_rsp(arr_rsp, low_rsp, mid_rsp);
    pair<int,int> right_rsp = findMinMax_rsp(arr_rsp, mid_rsp + 1, high_rsp);
    int minimum_rsp = (left_rsp.first < right_rsp.first) ? left_rsp.first : right_rsp.first;
    int maximum_rsp = (left_rsp.second > right_rsp.second) ? left_rsp.second : right_rsp.second;
    return {minimum_rsp, maximum_rsp};
}


void printArray_rsp(int arr_rsp[], int n_rsp) {
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++)
        cout << arr_rsp[i_rsp] << " ";
    cout << endl;
}

int main() {
    int n_rsp;
    cout << "Enter number of students: ";
    cin >> n_rsp;

    int marks_rsp[n_rsp];
    cout << "Enter marks of " << n_rsp << " students:\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++)
        cin >> marks_rsp[i_rsp];

    cout << "\nMarks before sorting:\n";
    printArray_rsp(marks_rsp, n_rsp);

    quickSort_rsp(marks_rsp, 0, n_rsp - 1);

    cout << "\nMarks after Quick Sort (ascending order):\n";
    printArray_rsp(marks_rsp, n_rsp);

    pair<int,int> minmax_rsp = findMinMax_rsp(marks_rsp, 0, n_rsp - 1);
    cout << "\nMinimum marks: " << minmax_rsp.first << endl;
    cout << "Maximum marks: " << minmax_rsp.second << endl;

    return 0;
}
