#include <iostream>
using namespace std;

#define MAX 30 

class MultiStack {
private:
    int arr_rsp[MAX];
    int top_rsp[3];       
    int size_rsp;        
    int range_rsp;        

public:
    MultiStack() {
        size_rsp = MAX;
        range_rsp = size_rsp / 3; 
        top_rsp[0] = -1;
        top_rsp[1] = range_rsp - 1;
        top_rsp[2] = (2 * range_rsp) - 1;
    }

    bool isOverflow_rsp(int sn_rsp) {
        if (sn_rsp == 1 && top_rsp[0] == range_rsp - 1) return true;
        if (sn_rsp == 2 && top_rsp[1] == (2 * range_rsp) - 1) return true;
        if (sn_rsp == 3 && top_rsp[2] == size_rsp - 1) return true;
        return false;
    }

    bool isUnderflow_rsp(int sn_rsp) {
        if (sn_rsp == 1 && top_rsp[0] == -1) return true;
        if (sn_rsp == 2 && top_rsp[1] == range_rsp - 1) return true;
        if (sn_rsp == 3 && top_rsp[2] == (2 * range_rsp) - 1) return true;
        return false;
    }

    void push_rsp(int sn_rsp, int val_rsp) {
        if (isOverflow_rsp(sn_rsp)) {
            cout << "Stack " << sn_rsp << " Overflow!" << endl;
            return;
        }

        if (sn_rsp == 1)
            arr_rsp[++top_rsp[0]] = val_rsp;
        else if (sn_rsp == 2)
            arr_rsp[++top_rsp[1]] = val_rsp;
        else if (sn_rsp == 3)
            arr_rsp[++top_rsp[2]] = val_rsp;

        cout << "Pushed " << val_rsp << " into Stack " << sn_rsp << endl;
    }

    void pop_rsp(int sn_rsp) {
        if (isUnderflow_rsp(sn_rsp)) {
            cout << "Stack " << sn_rsp << " Underflow!" << endl;
            return;
        }

        int val_rsp;
        if (sn_rsp == 1)
            val_rsp = arr_rsp[top_rsp[0]--];
        else if (sn_rsp == 2)
            val_rsp = arr_rsp[top_rsp[1]--];
        else
            val_rsp = arr_rsp[top_rsp[2]--];

        cout << "Popped " << val_rsp << " from Stack " << sn_rsp << endl;
    }

    void display_rsp(int sn_rsp) {
        cout << "Stack " << sn_rsp << " elements: ";
        int start_rsp, end_rsp, t_rsp;

        if (sn_rsp == 1) {
            start_rsp = 0; end_rsp = range_rsp - 1; t_rsp = top_rsp[0];
        } else if (sn_rsp == 2) {
            start_rsp = range_rsp; end_rsp = (2 * range_rsp) - 1; t_rsp = top_rsp[1];
        } else {
            start_rsp = 2 * range_rsp; end_rsp = size_rsp - 1; t_rsp = top_rsp[2];
        }

        if (isUnderflow_rsp(sn_rsp)) {
            cout << "(empty)\n";
            return;
        }

        for (int i = t_rsp; i >= start_rsp; i--)
            cout << arr_rsp[i] << " ";
        cout << endl;
    }
};

int main() {
    MultiStack ms_rsp;
    int choice_rsp, sn_rsp, val_rsp;

    while (true) {
        cout << "\n=== Multiple Stack Menu ===\n";
        cout << "1. Push\n2. Pop\n3. Display\n4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_rsp;

        if (choice_rsp == 4) {
            cout << "Exiting program...\n";
            break;
        }

        cout << "Enter Stack Number (1-3): ";
        cin >> sn_rsp;

        switch (choice_rsp) {
        case 1:
            cout << "Enter value to push: ";
            cin >> val_rsp;
            ms_rsp.push_rsp(sn_rsp, val_rsp);
            break;
        case 2:
            ms_rsp.pop_rsp(sn_rsp);
            break;
        case 3:
            ms_rsp.display_rsp(sn_rsp);
            break;
        default:
            cout << "Invalid choice!" << endl;
        }
    }
    return 0;
}
