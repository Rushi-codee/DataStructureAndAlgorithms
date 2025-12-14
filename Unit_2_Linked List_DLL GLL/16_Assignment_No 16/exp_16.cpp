#include <iostream>
#include <string>
using namespace std;

class Node_rsp {
public:
    int flag;               
    string data_rsp;
    Node_rsp* down;
    Node_rsp* next;

    Node_rsp() {
        flag = 0;
        data_rsp = "";
        down = nullptr;
        next = nullptr;
    }
};

class GLL_rsp {
public:
    Node_rsp* head;

    GLL_rsp() {
        head = nullptr;
    }

    Node_rsp* createSet_rsp() {
        Node_rsp* start = nullptr;
        Node_rsp* curr = nullptr;
        string choice;

        cout << "Enter elements (type 'end' to finish this level):\n";

        while (true) {
            cout << "Enter 'a' for atom, 's' for sublist, or 'end' to stop: ";
            cin >> choice;

            if (choice == "end")
                break;

            Node_rsp* newNode = new Node_rsp();

            if (choice == "a") {
                cout << "Enter atom value: ";
                cin >> newNode->data_rsp;
                newNode->flag = 0;
            } else if (choice == "s") {
                cout << "Creating sublist:\n";
                newNode->flag = 1;
                newNode->down = createSet_rsp();
            } else {
                cout << "Invalid choice! Try again.\n";
                delete newNode;
                continue;
            }

            if (start == nullptr) {
                start = newNode;
                curr = newNode;
            } else {
                curr->next = newNode;
                curr = newNode;
            }
        }
        return start;
    }

    void displaySet_rsp(Node_rsp* node) {
        cout << "{ ";
        while (node != nullptr) {
            if (node->flag == 0) {
                cout << node->data_rsp;
            } else {
                displaySet_rsp(node->down);
            }
            if (node->next != nullptr)
                cout << ", ";
            node = node->next;
        }
        cout << " }";
    }
};

int main() {
    GLL_rsp gll_rsp;
    cout << "Create the Generalized Linked List Representation of Set:\n";
    gll_rsp.head = gll_rsp.createSet_rsp();

    cout << "\nSet Representation:\n";
    gll_rsp.displaySet_rsp(gll_rsp.head);
    cout << endl;

    return 0;
}