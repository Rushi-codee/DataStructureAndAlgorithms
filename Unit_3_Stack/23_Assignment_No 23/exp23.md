# Assignment 23: Implementation of Multiple Stacks using Array  

---

## Title  
Implementation of Multiple Stacks (More Than Two) Using a Single Array in C++  

---

## Aim  
To write a C++ program to implement multiple stacks (more than two) using a single array and perform various stack operations such as **Push**, **Pop**, **Display**, and handle conditions like **Stack Overflow** and **Stack Underflow**.  

---

## Theory  
A **stack** is a linear data structure that follows the **Last In, First Out (LIFO)** principle.  
In many applications, it is sometimes necessary to maintain **multiple stacks** simultaneously within the same array to optimize memory usage instead of allocating separate arrays for each stack.

In a **Multiple Stack Implementation using an Array**,  
- The array is **divided logically** into equal or variable parts for each stack.  
- Each stack has its **own top pointer** indicating the index of the topmost element.  
- Operations like `push()` and `pop()` are performed based on the stack number selected by the user.

### Advantages:
- Efficient use of memory since all stacks share a common array space.  
- Easy to expand or reduce the number of stacks by adjusting index ranges.  

### Common Operations:
1. **Push:** Insert an element into a specific stack.  
2. **Pop:** Remove the topmost element from a specific stack.  
3. **Display:** Show the contents of a specific stack.  
4. **Overflow:** Occurs when trying to push an element into a full stack region.  
5. **Underflow:** Occurs when trying to pop from an empty stack.

This implementation provides a clear understanding of how multiple stack boundaries are managed within a single array using top pointers.

---

## Algorithm  
1. Start the program.  
2. Declare an array `arr[]` of fixed size and variables to store top pointers for each stack.  
3. Initialize each `top` with its respective starting position.  
4. Define functions:  
   - `push(stackNumber, value)` — Push element into selected stack if space available.  
   - `pop(stackNumber)` — Pop element from selected stack if not empty.  
   - `display(stackNumber)` — Show all elements of that stack.  
5. Check **Overflow** when the stack’s next index exceeds its partition limit.  
6. Check **Underflow** when trying to pop from an empty stack.  
7. Use a menu to perform operations on user-selected stack.  
8. Stop the program.  

---

## Code  

```cpp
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
```

## Sample Output 

=== Multiple Stack Menu ===
1. Push  
2. Pop  
3. Display  
4. Exit  

Enter your choice: 1  
Enter Stack Number (1–3): 1  
Enter value to push: 10  
Pushed 10 into Stack 1

Enter your choice: 1  
Enter Stack Number (1–3): 1  
Enter value to push: 20  
Pushed 20 into Stack 1

Enter your choice: 1  
Enter Stack Number (1–3): 2  
Enter value to push: 30  
Pushed 30 into Stack 2

Enter your choice: 1  
Enter Stack Number (1–3): 3  
Enter value to push: 40  
Pushed 40 into Stack 3

Enter your choice: 3  
Enter Stack Number (1–3): 1  
Stack 1 elements: 20 10  

Enter your choice: 3  
Enter Stack Number (1–3): 3  
Stack 3 elements: 40  

Enter your choice: 2  
Enter Stack Number (1–3): 1  
Popped 20 from Stack 1

Enter your choice: 4  
Exiting program...

## Observation

The program successfully implements multiple stacks (three in this case) using a single array. Each stack performs independent push, pop, and display operations without interfering with other stacks. Overflow and underflow conditions are properly handled. This demonstrates efficient memory sharing for multiple stack structures within one array.