#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int roll_no;
    int total_marks;
};

void bubbleSort_rsp(Student arr_rsp[], int n_rsp, int &swapCount_rsp) {
    swapCount_rsp = 0;
    for (int i_rsp = 0; i_rsp < n_rsp - 1; i_rsp++) {
        for (int j_rsp = 0; j_rsp < n_rsp - i_rsp - 1; j_rsp++) {
            if (arr_rsp[j_rsp].roll_no > arr_rsp[j_rsp + 1].roll_no) {
                swap(arr_rsp[j_rsp], arr_rsp[j_rsp + 1]);
                swapCount_rsp++;
            }
        }
    }
}


int partition_rsp(Student arr_rsp[], int low_rsp, int high_rsp, int &swapCount_rsp) {
    int pivot_rsp = arr_rsp[high_rsp].roll_no;
    int i_rsp = low_rsp - 1;
    for (int j_rsp = low_rsp; j_rsp < high_rsp; j_rsp++) {
        if (arr_rsp[j_rsp].roll_no < pivot_rsp) {
            i_rsp++;
            swap(arr_rsp[i_rsp], arr_rsp[j_rsp]);
            swapCount_rsp++;
        }
    }
    swap(arr_rsp[i_rsp + 1], arr_rsp[high_rsp]);
    swapCount_rsp++;
    return i_rsp + 1;
}


void quickSort_rsp(Student arr_rsp[], int low_rsp, int high_rsp, int &swapCount_rsp) {
    if (low_rsp < high_rsp) {
        int pi_rsp = partition_rsp(arr_rsp, low_rsp, high_rsp, swapCount_rsp);
        quickSort_rsp(arr_rsp, low_rsp, pi_rsp - 1, swapCount_rsp);
        quickSort_rsp(arr_rsp, pi_rsp + 1, high_rsp, swapCount_rsp);
    }
}


void display_rsp(Student arr_rsp[], int n_rsp) {
    cout << "Roll No\tName\tTotal Marks\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << arr_rsp[i_rsp].roll_no << "\t"
             << arr_rsp[i_rsp].name << "\t"
             << arr_rsp[i_rsp].total_marks << "\n";
    }
}

int main() {
    int n_rsp;
    cout << "Enter number of students: ";
    cin >> n_rsp;
    cin.ignore();

    Student students_rsp[n_rsp], temp_rsp[n_rsp];
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << "\nEnter details of student " << i_rsp + 1 << ":\n";
        cout << "Name: ";
        getline(cin, students_rsp[i_rsp].name);
        cout << "Roll No: ";
        cin >> students_rsp[i_rsp].roll_no;
        cout << "Total Marks: ";
        cin >> students_rsp[i_rsp].total_marks;
        cin.ignore();
        temp_rsp[i_rsp] = students_rsp[i_rsp]; 
    }

    int bubbleSwaps_rsp = 0;
    bubbleSort_rsp(students_rsp, n_rsp, bubbleSwaps_rsp);
    cout << "\nAfter Bubble Sort (by Roll No):\n";
    display_rsp(students_rsp, n_rsp);
    cout << "Number of swaps in Bubble Sort: " << bubbleSwaps_rsp << "\n";

    int quickSwaps_rsp = 0;
    quickSort_rsp(temp_rsp, 0, n_rsp - 1, quickSwaps_rsp);
    cout << "\nAfter Quick Sort (by Roll No):\n";
    display_rsp(temp_rsp, n_rsp);
    cout << "Number of swaps in Quick Sort: " << quickSwaps_rsp << "\n";

    return 0;
}
