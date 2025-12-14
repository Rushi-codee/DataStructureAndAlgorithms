# Assignment 29: Implementation of Multiple Queues Using Array  

---

## Title  
Implementation of Two Queues Using a Single Array  

---

## Aim  
To design and implement a C++ program that demonstrates multiple queues (two queues) using a single array and perform the operations — Add, Delete, and Display.  

---

## Theory  
A **queue** is a linear data structure that follows the **FIFO (First In, First Out)** principle. In some applications, managing more than one queue within a single memory block can be efficient.  
This program implements **two queues within one array**, dividing the array logically between them.  

- **Queue 1** grows from the beginning of the array towards the right.  
- **Queue 2** grows from the end of the array towards the left.  

This technique optimizes memory utilization since both queues share the same array space dynamically.  
Operations performed are:  
- **Add (Enqueue):** Insert an element into the selected queue.  
- **Delete (Dequeue):** Remove an element from the selected queue.  
- **Display:** Show current contents of each queue.  

This implementation demonstrates efficient memory management and queue operation handling using arrays.  

---

## Algorithm  

1. Start the program.  
2. Define an array of size `n` and maintain four indices:  
   - `front1`, `rear1` for Queue 1  
   - `front2`, `rear2` for Queue 2  
3. For Queue 1:  
   - Enqueue when `rear1 < rear2 - 1`.  
   - Dequeue by incrementing `front1`.  
4. For Queue 2:  
   - Enqueue when `rear2 > rear1 + 1`.  
   - Dequeue by decrementing `rear2`.  
5. Display both queues separately.  
6. Repeat operations until the user chooses to exit.  

---

## Code  

```cpp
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

```

# Sample Output  

Enter total size of array: 4  

--- Multiple Queue Menu ---  
1. Add to Queue  
2. Delete from Queue  
3. Display Queues  
4. Exit  
Enter your choice: 1  
Enter Queue Number (1 or 2): 1  
Enter value: 20  
Element 20 added to Queue 1.  

--- Multiple Queue Menu ---  
1. Add to Queue  
2. Delete from Queue  
3. Display Queues  
4. Exit  
Enter your choice: 1  
Enter Queue Number (1 or 2): 1  
Enter value: 30  
Element 30 added to Queue 1.  

--- Multiple Queue Menu ---  
1. Add to Queue  
2. Delete from Queue  
3. Display Queues  
4. Exit  
Enter your choice: 1  
Enter Queue Number (1 or 2): 2  
Enter value: 50  
Element 50 added to Queue 2.  

--- Multiple Queue Menu ---  
1. Add to Queue  
2. Delete from Queue  
3. Display Queues  
4. Exit  
Enter your choice: 3  

Queue 1 Elements: 20 30  
Queue 2 Elements: 50  

--- Multiple Queue Menu ---  
1. Add to Queue  
2. Delete from Queue  
3. Display Queues  
4. Exit  
Enter your choice: 2  
Enter Queue Number (1 or 2): 2  
Deleted element from Queue 2: 50  

--- Multiple Queue Menu ---  
1. Add to Queue  
2. Delete from Queue  
3. Display Queues  
4. Exit  
Enter your choice: 2  
Enter Queue Number (1 or 2): 1  
Deleted element from Queue 1: 20  

--- Multiple Queue Menu ---  
1. Add to Queue  
2. Delete from Queue  
3. Display Queues  
4. Exit  
Enter your choice: 3  

Queue 1 Elements: 30  
Queue 2 Elements: Empty  

--- Multiple Queue Menu ---  
1. Add to Queue  
2. Delete from Queue  
3. Display Queues  
4. Exit  
Enter your choice: 4  
Exiting program...  


## Observation

The program successfully demonstrates multiple queue implementation using a single array.
It efficiently manages two queues by dividing the array logically, preventing memory waste.
All key operations such as insertion, deletion, and display for both queues work as expected.
The implementation ensures queue overflow and underflow conditions are properly handled.