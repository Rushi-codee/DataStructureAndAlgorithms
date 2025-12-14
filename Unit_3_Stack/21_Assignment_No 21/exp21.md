# Assignment 21: Stock Price Tracker using Stack (Linked List Implementation)

---

## Title  
Implementation of Stack using Linked List to Build a Stock Price Tracker  

---

## Aim  
To write a C++ program that implements a **stack using a linked list** to record and manage daily stock prices entered by the user.  
The system should support operations such as adding, removing, viewing the latest stock price, and checking whether the stack is empty.

---

## Theory  

A **stack** is a linear data structure that follows the **Last In, First Out (LIFO)** principle, where the element added last is the first to be removed.  
Stacks are widely used in real-world applications such as undo-redo operations, expression evaluation, and backtracking problems.  

In this assignment, the stack is implemented using a **linked list**, which provides dynamic memory allocation and eliminates the size limitation of arrays.  
Each node in the linked list contains:
- **Data field:** to store the stock price.
- **Pointer field:** to store the address of the next node (representing the next stock entry).

This program demonstrates how a **stack can simulate a stock price tracker**, where each stock price entered by the user is pushed onto the stack.  
Users can:
- **Add new stock prices (record)** using the push operation.  
- **Remove the latest stock price (remove)** using the pop operation.  
- **View the most recent stock price (latest)** without removing it.  
- **Check if the tracker is empty (isEmpty)** to validate data presence.  

By using a linked list, the program provides efficient insertion and deletion at the top of the stack with **O(1)** time complexity.  
It also ensures memory is used only when needed, which is ideal for managing continuously changing datasets like stock prices.

---

## Algorithm  

1. Start the program.  
2. Define a `Node_rsp` structure containing `price_rsp` and a pointer `next_rsp`.  
3. Define a `StockStack_rsp` class with a `top_rsp` pointer and implement the following functions:  
   - `record_rsp(price_rsp)` → Push a new stock price onto the stack.  
   - `remove_rsp()` → Pop and remove the top stock price.  
   - `latest_rsp()` → Display the top element without removing it.  
   - `isEmpty_rsp()` → Check whether the stack is empty.  
   - `display_rsp()` → Display all stored stock prices.  
4. Create a menu-driven interface to allow users to choose operations.  
5. Continue performing operations until the user exits.  
6. Stop the program.  

---

## Code  

```cpp
#include <iostream>
using namespace std;

class Node {
public:
    int price_rsp;
    Node* next_rsp;
    Node(int price_rsp) {
        this->price_rsp = price_rsp;
        this->next_rsp = nullptr;
    }
};

class StockStack {
private:
    Node* top_rsp;

public:
    StockStack() { top_rsp = nullptr; }

    bool isEmpty_rsp() {
        return top_rsp == nullptr;
    }

    void record_rsp(int price_rsp) {
        Node* newNode_rsp = new Node(price_rsp);
        newNode_rsp->next_rsp = top_rsp;
        top_rsp = newNode_rsp;
        cout << "Price " << price_rsp << " recorded successfully.\n";
    }

    void remove_rsp() {
        if (isEmpty_rsp()) {
            cout << "No prices to remove.\n";
            return;
        }
        cout << "Removed latest price: " << top_rsp->price_rsp << endl;
        Node* temp_rsp = top_rsp;
        top_rsp = top_rsp->next_rsp;
        delete temp_rsp;
    }

    void latest_rsp() {
        if (isEmpty_rsp()) {
            cout << "No prices recorded yet.\n";
            return;
        }
        cout << "Latest recorded price: " << top_rsp->price_rsp << endl;
    }

    void display_rsp() {
        if (isEmpty_rsp()) {
            cout << "No stock prices recorded.\n";
            return;
        }
        cout << "Stock Prices (Latest to Oldest): ";
        Node* temp_rsp = top_rsp;
        while (temp_rsp) {
            cout << temp_rsp->price_rsp << " ";
            temp_rsp = temp_rsp->next_rsp;
        }
        cout << endl;
    }
};

int main() {
    StockStack stock_rsp;
    int choice_rsp, price_rsp;

    while (true) {
        cout << "\n=== Stock Price Tracker ===\n";
        cout << "1. Record New Price\n";
        cout << "2. Remove Latest Price\n";
        cout << "3. View Latest Price\n";
        cout << "4. Display All Prices\n";
        cout << "5. Check if Empty\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice_rsp;

        switch (choice_rsp) {
        case 1:
            cout << "Enter stock price: ";
            cin >> price_rsp;
            stock_rsp.record_rsp(price_rsp);
            break;
        case 2:
            stock_rsp.remove_rsp();
            break;
        case 3:
            stock_rsp.latest_rsp();
            break;
        case 4:
            stock_rsp.display_rsp();
            break;
        case 5:
            if (stock_rsp.isEmpty_rsp())
                cout << "No prices recorded yet.\n";
            else
                cout << "Stack contains recorded prices.\n";
            break;
        case 6:
            cout << "Exiting... Thank you!\n";
            return 0;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    }
}


```
## Sample Output 

 === Stock Price Tracker ===
1. Record New Price  
2. Remove Latest Price  
3. View Latest Price  
4. Display All Prices  
5. Check if Empty  
6. Exit  

Enter your choice: 1  
Enter stock price: 10  
Price 10 recorded successfully.

Enter your choice: 1  
Enter stock price: 20  
Price 20 recorded successfully.

Enter your choice: 1  
Enter stock price: 30  
Price 30 recorded successfully.

Enter your choice: 1  
Enter stock price: 40  
Price 40 recorded successfully.

Enter your choice: 4  
Stock Prices (Latest to Oldest): 40 30 20 10  

Enter your choice: 3  
Latest recorded price: 40  

Enter your choice: 5  
Stack contains recorded prices.

Enter your choice: 2  
Removed latest price: 40  

Enter your choice: 4  
Stock Prices (Latest to Oldest): 30 20 10  

Enter your choice: 6  
Exiting... Thank you!

## Observation

The program successfully demonstrates stack implementation using a linked list for tracking stock prices dynamically.
Each stock price is stored as a node, and operations such as record, remove, latest, and display function as expected.
The stack follows the LIFO principle, where the latest recorded price is always accessed first.
This implementation provides a real-world analogy for maintaining stock price history, allowing efficient insertion and removal using dynamic memory management in C++.