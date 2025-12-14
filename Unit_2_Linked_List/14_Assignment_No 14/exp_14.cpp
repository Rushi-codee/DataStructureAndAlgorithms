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