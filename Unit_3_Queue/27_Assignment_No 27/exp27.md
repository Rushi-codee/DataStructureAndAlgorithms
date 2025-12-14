# Assignment 27: Pizza Parlour Order Management using Circular Queue  

---

## Title  
Implementation of a Pizza Parlour Order Management System using Circular Queue in C++

---

## Aim  
To develop a C++ program that simulates a **pizza parlour order management system** using a **circular queue**, ensuring that customer orders are accepted, stored, and served on a **First-Come, First-Served (FCFS)** basis.

---

## Theory  
A **Circular Queue** is a linear data structure that follows the **FIFO (First In, First Out)** principle but treats the array as circular instead of linear. This means that when the rear of the queue reaches the end of the array, it wraps around to the beginning, efficiently utilizing available space.  

In this program, the **pizza parlour** accepts a maximum of `n` orders. Each order represents a customer request, and once placed, it cannot be canceled. The **circular queue** ensures that the oldest order is served first while managing new incoming orders dynamically.  

Key points of a Circular Queue:  
- The **front** pointer indicates the order to be served next.  
- The **rear** pointer indicates where the next order will be placed.  
- The queue is **full** when the next position of the rear becomes equal to the front.  
- The queue is **empty** when both front and rear are set to `-1`.  

This system efficiently handles the real-world order scheduling of a pizza parlour, minimizing wastage of array space and providing a logical service flow that reflects actual customer management.

---

## Algorithm  

1. Start the program.  
2. Initialize `front = -1`, `rear = -1`, and define an array to store orders.  
3. Create functions to perform the following operations:  
   - **placeOrder()** → Add a new order to the queue (enqueue operation).  
   - **serveOrder()** → Serve the next order in line (dequeue operation).  
   - **displayOrders()** → Display all current orders in the queue.  
4. Check conditions:  
   - Queue is **Full** → if `(rear + 1) % size == front`.  
   - Queue is **Empty** → if `front == -1`.  
5. If not full, insert the new order at `(rear + 1) % size`.  
6. If not empty, remove an order from the front and move `front = (front + 1) % size`.  
7. Repeat menu operations until the user exits.  
8. Stop the program.

---

## Code  

```cpp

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

```

# Sample Output  

Enter maximum number of orders: 5  

1. Place Order  
2. Serve Order  
3. Show Orders  
4. Exit  
Enter choice: 1  
Enter order: pizza  
Order placed: pizza  

1. Place Order  
2. Serve Order  
3. Show Orders  
4. Exit  
Enter choice: 1  
Enter order: burger  
Order placed: burger  

1. Place Order  
2. Serve Order  
3. Show Orders  
4. Exit  
Enter choice: 1  
Enter order: cold coffe  
Order placed: cold coffe  

1. Place Order  
2. Serve Order  
3. Show Orders  
4. Exit  
Enter choice: 3  
Pending orders:  
pizza  
burger  
cold coffe  

1. Place Order  
2. Serve Order  
3. Show Orders  
4. Exit  
Enter choice: 2  
Serving order: pizza  

1. Place Order  
2. Serve Order  
3. Show Orders  
4. Exit  
Enter choice: 3  
Pending orders:  
burger  
cold coffe  

1. Place Order  
2. Serve Order  
3. Show Orders  
4. Exit  
Enter choice: 4  

## Observation

The program successfully simulates a pizza parlour order system using a circular queue. Orders are placed and served on a First-Come, First-Served (FCFS) basis, ensuring fair service. The circular queue efficiently utilizes available space by wrapping around the array ends. The operations — placing, serving, and displaying orders — execute correctly, demonstrating the effective use of modular programming and circular queue logic for real-world queue management.
