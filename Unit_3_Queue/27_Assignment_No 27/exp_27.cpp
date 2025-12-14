#include <iostream>
using namespace std;

class PizzaQueue {
    string* orders_rsp;
    int front_rsp, rear_rsp, size_rsp, capacity_rsp;

public:
    PizzaQueue(int maxOrders_rsp) {
        capacity_rsp = maxOrders_rsp;
        orders_rsp = new string[capacity_rsp];
        front_rsp = rear_rsp = -1;
        size_rsp = 0;
    }

    bool isFull_rsp() {
        return size_rsp == capacity_rsp;
    }

    bool isEmpty_rsp() {
        return size_rsp == 0;
    }

    void placeOrder_rsp(string order_rsp) {
        if (isFull_rsp()) {
            cout << "Order limit reached.\n";
            return;
        }
        if (isEmpty_rsp()) {
            front_rsp = rear_rsp = 0;
        } else {
            rear_rsp = (rear_rsp + 1) % capacity_rsp;
        }
        orders_rsp[rear_rsp] = order_rsp;
        size_rsp++;
        cout << "Order placed: " << order_rsp << "\n";
    }

    void serveOrder_rsp() {
        if (isEmpty_rsp()) {
            cout << "No orders to serve.\n";
            return;
        }
        cout << "Serving order: " << orders_rsp[front_rsp] << "\n";
        front_rsp = (front_rsp + 1) % capacity_rsp;
        size_rsp--;
        if (size_rsp == 0) front_rsp = rear_rsp = -1;
    }

    void showOrders_rsp() {
        if (isEmpty_rsp()) {
            cout << "No pending orders.\n";
            return;
        }
        cout << "Pending orders:\n";
        int i_rsp = front_rsp;
        for (int count_rsp = 0; count_rsp < size_rsp; count_rsp++) {
            cout << orders_rsp[i_rsp] << "\n";
            i_rsp = (i_rsp + 1) % capacity_rsp;
        }
    }

    ~PizzaQueue() {
        delete[] orders_rsp;
    }
};

int main() {
    int maxOrders_rsp;
    cout << "Enter maximum number of orders: ";
    cin >> maxOrders_rsp;
    cin.ignore();

    PizzaQueue pq(maxOrders_rsp);
    int choice_rsp;
    string order_rsp;

    do {
        cout << "\n1. Place Order\n2. Serve Order\n3. Show Orders\n4. Exit\nEnter choice: ";
        cin >> choice_rsp;
        cin.ignore();

        if (choice_rsp == 1) {
            cout << "Enter order: ";
            getline(cin, order_rsp);
            pq.placeOrder_rsp(order_rsp);
        } else if (choice_rsp == 2) {
            pq.serveOrder_rsp();
        } else if (choice_rsp == 3) {
            pq.showOrders_rsp();
        } else if (choice_rsp != 4) {
            cout << "Invalid choice.\n";
        }
    } while (choice_rsp != 4);

    return 0;
}
