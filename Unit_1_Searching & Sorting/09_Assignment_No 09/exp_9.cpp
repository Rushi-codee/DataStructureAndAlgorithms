#include <iostream>
using namespace std;

int main() {
    int n_rsp;
    cout << "Enter number of students: ";
    cin >> n_rsp;

    int marks_rsp[n_rsp];
    cout << "Enter marks of " << n_rsp << " students:\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cin >> marks_rsp[i_rsp];
    }

    cout << "\nMarks before sorting:\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << marks_rsp[i_rsp] << " ";
    }
    cout << "\n";

    for (int pass_rsp = 0; pass_rsp < n_rsp - 1; pass_rsp++) {
        for (int j_rsp = 0; j_rsp < n_rsp - pass_rsp - 1; j_rsp++) {
            if (marks_rsp[j_rsp] < marks_rsp[j_rsp + 1]) {
                swap(marks_rsp[j_rsp], marks_rsp[j_rsp + 1]);
            }
        }

        cout << "After Pass " << pass_rsp + 1 << ": ";
        for (int k_rsp = 0; k_rsp < n_rsp; k_rsp++) {
            cout << marks_rsp[k_rsp] << " ";
        }
        cout << "\n";
    }

    cout << "\nFinal Roll Number Assignment:\n";
    cout << "Roll No\tMarks\n";
    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        cout << i_rsp + 1 << "\t" << marks_rsp[i_rsp] << "\n";
    }

    return 0;
}
