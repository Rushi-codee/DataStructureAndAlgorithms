# Assignment 28: Passenger Queue Management System  

---

## Title  
Implementation of Passenger Queue Management using Linked List  

---

## Aim  
To write a C++ program that maintains a queue of passengers waiting to see a ticket agent. The system should allow insertion of new passengers at the rear, viewing and removing passengers from the front, and display the total number of passengers remaining in the queue before program termination.  

---

## Theory  
A **Queue** is a linear data structure that follows the **First-In-First-Out (FIFO)** principle — the element inserted first is the one removed first.  
Queues are widely used in real-world scenarios like ticket counters, call centers, and task scheduling systems.  

Using a **linked list** for queue implementation provides dynamic memory management, allowing the queue to grow and shrink as needed without a fixed size limitation.  
Each node (passenger) contains data fields (like name and age) and a pointer to the next node.  

### Key Operations:  
1. **Enqueue (Insert):** Adds a new passenger at the rear of the queue.  
2. **Dequeue (Remove):** Removes the passenger at the front of the queue.  
3. **Front (Peek):** Displays the passenger currently at the front.  
4. **Display Count:** Shows how many passengers are waiting before exiting the system.  

This program models a real-world passenger queue scenario efficiently using linked lists and basic queue operations.

---

## Algorithm  

1. Start the program.  
2. Define a `Passenger` structure with name, age, and a pointer to the next passenger.  
3. Create a `PassengerQueue` class containing `front` and `rear` pointers.  
4. Implement functions:  
   - `enqueue(name, age)` → Insert a new passenger at the rear.  
   - `dequeue()` → Remove and display the passenger at the front.  
   - `displayFront()` → Show details of the passenger at the front.  
   - `displayCount()` → Count and show remaining passengers.  
5. In the `main()` function, display a menu for user interaction.  
6. Perform queue operations based on the user’s choice.  
7. On exit, display the number of passengers left in the queue.  
8. Stop the program.  

---

## Code  

```cpp
#include <iostream>
#include <string>
using namespace std;

struct Passenger_rsp {
    string name_rsp;
    int age_rsp;
    Passenger_rsp* next_rsp;
};

class PassengerQueue_rsp {
private:
    Passenger_rsp* front_rsp;
    Passenger_rsp* rear_rsp;
    int count_rsp;

public:
    PassengerQueue_rsp() {
        front_rsp = rear_rsp = nullptr;
        count_rsp = 0;
    }

    void enqueue_rsp(string name_rsp, int age_rsp) {
        Passenger_rsp* newPassenger_rsp = new Passenger_rsp{name_rsp, age_rsp, nullptr};
        if (rear_rsp == nullptr) {
            front_rsp = rear_rsp = newPassenger_rsp;
        } else {
            rear_rsp->next_rsp = newPassenger_rsp;
            rear_rsp = newPassenger_rsp;
        }
        count_rsp++;
        cout << "Passenger " << name_rsp << " added to the queue.\n";
    }

    void dequeue_rsp() {
        if (front_rsp == nullptr) {
            cout << "No passengers to serve.\n";
            return;
        }
        Passenger_rsp* temp_rsp = front_rsp;
        cout << "Serving Passenger:\n";
        cout << "Name: " << temp_rsp->name_rsp << "\nAge: " << temp_rsp->age_rsp << endl;
        front_rsp = front_rsp->next_rsp;
        if (front_rsp == nullptr) rear_rsp = nullptr;
        delete temp_rsp;
        count_rsp--;
    }

    void displayFront_rsp() {
        if (front_rsp == nullptr) {
            cout << "No passengers waiting.\n";
            return;
        }
        cout << "Next Passenger:\n";
        cout << "Name: " << front_rsp->name_rsp << "\nAge: " << front_rsp->age_rsp << endl;
    }

    void displayCount_rsp() {
        cout << "Number of passengers left in queue: " << count_rsp << endl;
    }
};

int main() {
    PassengerQueue_rsp queue_rsp;
    int choice_rsp;
    string name_rsp;
    int age_rsp;

    do {
        cout << "\n--- Ticket Counter Menu ---\n";
        cout << "1. Add Passenger\n";
        cout << "2. Serve Passenger\n";
        cout << "3. Show Next Passenger\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_rsp;
        cin.ignore();

        switch (choice_rsp) {
        case 1:
            cout << "Enter passenger name: ";
            getline(cin, name_rsp);
            cout << "Enter age: ";
            cin >> age_rsp;
            queue_rsp.enqueue_rsp(name_rsp, age_rsp);
            break;

        case 2:
            queue_rsp.dequeue_rsp();
            break;

        case 3:
            queue_rsp.displayFront_rsp();
            break;

        case 4:
            cout << "\nExiting system...\n";
            queue_rsp.displayCount_rsp();
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while (choice_rsp != 4);

    return 0;
}
```
# Sample Output  

--- Ticket Counter Menu ---  
1. Add Passenger  
2. Serve Passenger  
3. Show Next Passenger  
4. Exit  
Enter your choice: 1  
Enter passenger name: ABC  
Enter age: 48  
Passenger ABC added to the queue.  

--- Ticket Counter Menu ---  
1. Add Passenger  
2. Serve Passenger  
3. Show Next Passenger  
4. Exit  
Enter your choice: 1  
Enter passenger name: PQR  
Enter age: 32  
Passenger PQR added to the queue.  

--- Ticket Counter Menu ---  
1. Add Passenger  
2. Serve Passenger  
3. Show Next Passenger  
4. Exit  
Enter your choice: 1  
Enter passenger name: XYZ  
Enter age: 66  
Passenger XYZ added to the queue.  

--- Ticket Counter Menu ---  
1. Add Passenger  
2. Serve Passenger  
3. Show Next Passenger  
4. Exit  
Enter your choice: 3  
Next Passenger:  
Name: ABC  
Age: 48  

--- Ticket Counter Menu ---  
1. Add Passenger  
2. Serve Passenger  
3. Show Next Passenger  
4. Exit  
Enter your choice: 2  
Serving Passenger:  
Name: ABC  
Age: 48  

--- Ticket Counter Menu ---  
1. Add Passenger  
2. Serve Passenger  
3. Show Next Passenger  
4. Exit  
Enter your choice: 3  
Next Passenger:  
Name: PQR  
Age: 32  

--- Ticket Counter Menu ---  
1. Add Passenger  
2. Serve Passenger  
3. Show Next Passenger  
4. Exit  
Enter your choice: 4  

Exiting system...  
Number of passengers left in queue: 2  

## Observation

The program successfully simulates a real-world passenger queue system using a linked list. Each passenger is dynamically added to the rear and served from the front, maintaining the FIFO order. The implementation efficiently handles insertion, deletion, and display operations while accurately tracking the total number of passengers remaining in the queue before termination.