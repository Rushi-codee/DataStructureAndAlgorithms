#include <iostream>
using namespace std;

class Node_rsp {
public:
    int data_rsp;
    Node_rsp* next_rsp;
    Node_rsp(int data_rsp) {
        this->data_rsp = data_rsp;
        next_rsp = nullptr;
    }
};

class LinkedList_rsp {
public:
    Node_rsp* head_rsp;
    LinkedList_rsp() { head_rsp = nullptr; }

    void insert_rsp(int data_rsp) {
        Node_rsp* newNode_rsp = new Node_rsp(data_rsp);
        if (!head_rsp) {
            head_rsp = newNode_rsp;
            return;
        }
        Node_rsp* temp_rsp = head_rsp;
        while (temp_rsp->next_rsp)
            temp_rsp = temp_rsp->next_rsp;
        temp_rsp->next_rsp = newNode_rsp;
    }

  
    void display_rsp(Node_rsp* node_rsp) {
        while (node_rsp) {
            cout << node_rsp->data_rsp << " ";
            node_rsp = node_rsp->next_rsp;
        }
        cout << endl;
    }

  
    void frontBackSplit_rsp(Node_rsp* source_rsp, Node_rsp** front_rsp, Node_rsp** back_rsp) {
        if (source_rsp == nullptr || source_rsp->next_rsp == nullptr) {
            *front_rsp = source_rsp;
            *back_rsp = nullptr;
            return;
        }

        Node_rsp* slow_rsp = source_rsp;
        Node_rsp* fast_rsp = source_rsp->next_rsp;

        while (fast_rsp != nullptr) {
            fast_rsp = fast_rsp->next_rsp;
            if (fast_rsp != nullptr) {
                slow_rsp = slow_rsp->next_rsp;
                fast_rsp = fast_rsp->next_rsp;
            }
        }

        *front_rsp = source_rsp;
        *back_rsp = slow_rsp->next_rsp;
        slow_rsp->next_rsp = nullptr;
    }
};

int main() {
    LinkedList_rsp list_rsp;
    int n_rsp, val_rsp;

    cout << "Enter number of elements: ";
    cin >> n_rsp;

    cout << "Enter elements: ";
    for (int i = 0; i < n_rsp; i++) {
        cin >> val_rsp;
        list_rsp.insert_rsp(val_rsp);
    }

    Node_rsp* front_rsp = nullptr;
    Node_rsp* back_rsp = nullptr;

    list_rsp.frontBackSplit_rsp(list_rsp.head_rsp, &front_rsp, &back_rsp);

    cout << "\nFront List: ";
    list_rsp.display_rsp(front_rsp);

    cout << "Back List: ";
    list_rsp.display_rsp(back_rsp);

    return 0;
}
