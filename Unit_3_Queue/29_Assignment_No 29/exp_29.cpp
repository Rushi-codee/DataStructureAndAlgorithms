#include <iostream>
using namespace std;

class MultipleQueue {
    int arr_rsp[20];
    int front1_rsp, rear1_rsp;
    int front2_rsp, rear2_rsp;
    int size_rsp;

public:
    MultipleQueue(int n_rsp) {
        size_rsp = n_rsp;
        front1_rsp = rear1_rsp = -1;
        front2_rsp = rear2_rsp = n_rsp;
    }

    void enqueue_rsp(int queueNumber_rsp, int value_rsp) {
        if (rear1_rsp + 1 == rear2_rsp) {
            cout << "Queue Overflow!\n";
            return;
        }

        if (queueNumber_rsp == 1) {
            if (front1_rsp == -1)
                front1_rsp = 0;
            arr_rsp[++rear1_rsp] = value_rsp;
        } else if (queueNumber_rsp == 2) {
            if (front2_rsp == size_rsp)
                front2_rsp = size_rsp - 1;
            arr_rsp[--rear2_rsp] = value_rsp;
        } else {
            cout << "Invalid queue number!\n";
            return;
        }

        cout << "Element " << value_rsp << " added to Queue " << queueNumber_rsp << ".\n";
    }

    void dequeue_rsp(int queueNumber_rsp) {
        if (queueNumber_rsp == 1) {
            if (front1_rsp == -1 || front1_rsp > rear1_rsp) {
                cout << "Queue 1 Underflow!\n";
                return;
            }
            cout << "Deleted element from Queue 1: " << arr_rsp[front1_rsp++] << endl;
            if (front1_rsp > rear1_rsp)
                front1_rsp = rear1_rsp = -1;
        } else if (queueNumber_rsp == 2) {
            if (front2_rsp == size_rsp || front2_rsp < rear2_rsp) {
                cout << "Queue 2 Underflow!\n";
                return;
            }
            cout << "Deleted element from Queue 2: " << arr_rsp[front2_rsp--] << endl;
            if (front2_rsp < rear2_rsp)
                front2_rsp = rear2_rsp = size_rsp;
        } else {
            cout << "Invalid queue number!\n";
        }
    }

    void display_rsp() {
        cout << "\nQueue 1 Elements: ";
        if (front1_rsp == -1)
            cout << "Empty";
        else
            for (int i_rsp = front1_rsp; i_rsp <= rear1_rsp; i_rsp++)
                cout << arr_rsp[i_rsp] << " ";

        cout << "\nQueue 2 Elements: ";
        if (front2_rsp == size_rsp)
            cout << "Empty";
        else
            for (int i_rsp = front2_rsp; i_rsp >= rear2_rsp; i_rsp--)
                cout << arr_rsp[i_rsp] << " ";
        cout << endl;
    }
};

int main() {
    int n_rsp, choice_rsp, value_rsp, queueNumber_rsp;
    cout << "Enter total size of array: ";
    cin >> n_rsp;

    MultipleQueue mq_rsp(n_rsp);

    do {
        cout << "\n--- Multiple Queue Menu ---\n";
        cout << "1. Add to Queue\n";
        cout << "2. Delete from Queue\n";
        cout << "3. Display Queues\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_rsp;

        switch (choice_rsp) {
        case 1:
            cout << "Enter Queue Number (1 or 2): ";
            cin >> queueNumber_rsp;
            cout << "Enter value: ";
            cin >> value_rsp;
            mq_rsp.enqueue_rsp(queueNumber_rsp, value_rsp);
            break;

        case 2:
            cout << "Enter Queue Number (1 or 2): ";
            cin >> queueNumber_rsp;
            mq_rsp.dequeue_rsp(queueNumber_rsp);
            break;

        case 3:
            mq_rsp.display_rsp();
            break;

        case 4:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice_rsp != 4);

    return 0;
}
