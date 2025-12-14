# Assignment 14: Implementation of Set Operations Using Linked Lists  

---

## Title  
**Implementation of Set Operations Using Linked Lists to Analyze Student Sports Preferences**  

---

## Aim  
To design and implement a C++ program that represents two sets of students — those who like Cricket and those who like Football — using linked lists, and perform operations such as intersection, symmetric difference, and complement to analyze student interests.

---

## Theory  

A set is a well-defined collection of distinct elements that supports mathematical operations such as union, intersection, and difference. In this program, we represent sets using linked lists to efficiently store and manipulate student roll numbers without needing a fixed array size.  

Linked lists provide a dynamic structure where each node stores a roll number and a pointer to the next node, allowing flexible insertion, traversal, and comparison of elements. This dynamic behavior makes linked lists suitable for implementing set operations when the number of students is not known in advance.  

In this experiment,  
- Set A represents students who like *Cricket*, and  
- Set B represents students who like *Football*.  

The program performs the following operations:  
- **Intersection (A ∩ B):** Finds students who like both Cricket and Football.  
- **Symmetric Difference (A Δ B):** Finds students who like either Cricket or Football, but not both.  
- **Complement:** Calculates the number of students who like neither Cricket nor Football, using the total class strength.  

This implementation effectively demonstrates how **linked lists** can be used to simulate mathematical sets and perform real-world data analysis through dynamic memory allocation and logical operations.  

---

## Algorithm  

1. **Start**  
2. Define a `Node_rsp` structure with roll number and pointer to the next node.  
3. Create two linked lists:  
   - Set A → Students who like Cricket  
   - Set B → Students who like Football  
4. Input total number of students in the class.  
5. Input roll numbers for both sets.  
6. Perform the following operations:  
   - **Intersection:** Compare each node in A with nodes in B to find common roll numbers.  
   - **Symmetric Difference:** Add elements that are present in only one of the two sets.  
   - **Complement:** Subtract the count of students in A ∪ B from total students.  
7. Display the resulting sets and counts.  
8. **Stop**  

---

## Code  

```cpp
#include <iostream>
using namespace std;

struct Node_rsp {
    int roll;
    Node_rsp* next;
};

class Set_rsp {
    Node_rsp* head;

public:
    Set_rsp() { head = NULL; }

    void insert_rsp(int r) {
        Node_rsp* newNode = new Node_rsp();
        newNode->roll = r;
        newNode->next = NULL;

        if (!head)
            head = newNode;
        else {
            Node_rsp* temp = head;
            while (temp->next)
                temp = temp->next;
            temp->next = newNode;
        }
    }

    bool search_rsp(int r) {
        Node_rsp* temp = head;
        while (temp) {
            if (temp->roll == r)
                return true;
            temp = temp->next;
        }
        return false;
    }

    void display_rsp() {
        Node_rsp* temp = head;
        if (!temp) {
            cout << "{ }" << endl;
            return;
        }
        cout << "{ ";
        while (temp) {
            cout << temp->roll;
            if (temp->next)
                cout << ", ";
            temp = temp->next;
        }
        cout << " }" << endl;
    }
    Set_rsp intersection_rsp(Set_rsp B) {
        Set_rsp result;
        Node_rsp* temp = head;
        while (temp) {
            if (B.search_rsp(temp->roll))
                result.insert_rsp(temp->roll);
            temp = temp->next;
        }
        return result;
    }

    Set_rsp symmetricDiff_rsp(Set_rsp B) {
        Set_rsp result;
        Node_rsp* temp = head;


        while (temp) {
            if (!B.search_rsp(temp->roll))
                result.insert_rsp(temp->roll);
            temp = temp->next;
        }

        temp = B.head;
        while (temp) {
            if (!this->search_rsp(temp->roll))
                result.insert_rsp(temp->roll);
            temp = temp->next;
        }
        return result;
    }

    int count_rsp() {
        int count = 0;
        Node_rsp* temp = head;
        while (temp) {
            count++;
            temp = temp->next;
        }
        return count;
    }
};

int main() {
    Set_rsp cricket_rsp, football_rsp;

    int total;
    cout << "Enter total number of students in class: ";
    cin >> total;

    int n1, n2, roll;
    cout << "Enter number of students who like Cricket: ";
    cin >> n1;
    cout << "Enter roll numbers of students who like Cricket: ";
    for (int i = 0; i < n1; i++) {
        cin >> roll;
        cricket_rsp.insert_rsp(roll);
    }

    cout << "Enter number of students who like Football: ";
    cin >> n2;
    cout << "Enter roll numbers of students who like Football: ";
    for (int i = 0; i < n2; i++) {
        cin >> roll;
        football_rsp.insert_rsp(roll);
    }

    cout << "\nStudents who like Cricket: ";
    cricket_rsp.display_rsp();

    cout << "Students who like Football: ";
    football_rsp.display_rsp();

    Set_rsp both_rsp = cricket_rsp.intersection_rsp(football_rsp);
    cout << "\nStudents who like both Cricket and Football: ";
    both_rsp.display_rsp();

    Set_rsp either_rsp = cricket_rsp.symmetricDiff_rsp(football_rsp);
    cout << "Students who like either Cricket or Football (but not both): ";
    either_rsp.display_rsp();

    int neither = total - (cricket_rsp.symmetricDiff_rsp(football_rsp).count_rsp() + both_rsp.count_rsp());
    cout << "Number of students who like neither Cricket nor Football: " << neither << endl;

    return 0;
}

```
## sample output

Enter total number of students in class: 10  
Enter number of students who like Cricket: 6  
Enter roll numbers of students who like Cricket: 1 3 5 7 4 2  
Enter number of students who like Football: 4  
Enter roll numbers of students who like Football: 2 6 8 9  

### Students who like Cricket:
{ 1, 3, 5, 7, 4, 2 }

### Students who like Football:
{ 2, 6, 8, 9 }


### Students who like both Cricket and Football:
{ 2 }

### Students who like either Cricket or Football (but not both):
{ 1, 3, 5, 7, 4, 6, 8, 9 }

### Number of students who like neither Cricket nor Football:
1

## Observation  

The program successfully demonstrates the implementation of set operations using linked lists.
Each student’s roll number is represented dynamically as a node, enabling efficient storage and comparison.
The operations — intersection, symmetric difference, and complement — were performed accurately using logical traversal and search techniques.The results correctly identify students who like both, either, or neither of the two sports.
This practical approach reinforces how linked lists can model mathematical concepts for real-world data handling and analysis.