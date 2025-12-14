#include <iostream>
using namespace std;

class Node {
public:
    int coeff;
    int pow;
    Node* next;
    Node(int c, int p) {
        coeff = c;
        pow = p;
        next = nullptr;
    }
};

class Polynomial {
public:
    Node* head;
    Polynomial() {
        head = nullptr;
    }

    void create_rsp() {
        int n_rsp, c_rsp, p_rsp;
        cout << "Enter number of terms: ";
        cin >> n_rsp;
        for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
            cout << "Enter coefficient and power of term " << i_rsp + 1 << ": ";
            cin >> c_rsp >> p_rsp;
            insertTerm_rsp(c_rsp, p_rsp);
        }
    }

    void insertTerm_rsp(int c_rsp, int p_rsp) {
        Node* newNode_rsp = new Node(c_rsp, p_rsp);
        if (!head || head->pow < p_rsp) {
            newNode_rsp->next = head;
            head = newNode_rsp;
            return;
        }
        Node* temp_rsp = head;
        while (temp_rsp->next && temp_rsp->next->pow > p_rsp)
            temp_rsp = temp_rsp->next;

        if (temp_rsp->pow == p_rsp)
            temp_rsp->coeff += c_rsp;
        else {
            newNode_rsp->next = temp_rsp->next;
            temp_rsp->next = newNode_rsp;
        }
    }

    void display_rsp() {
        Node* temp_rsp = head;
        while (temp_rsp) {
            cout << temp_rsp->coeff << "x^" << temp_rsp->pow;
            if (temp_rsp->next)
                cout << " + ";
            temp_rsp = temp_rsp->next;
        }
        cout << endl;
    }

    Polynomial add_rsp(Polynomial P2_rsp) {
        Polynomial result_rsp;
        Node* p1_rsp = head;
        Node* p2_rsp = P2_rsp.head;

        while (p1_rsp && p2_rsp) {
            if (p1_rsp->pow == p2_rsp->pow) {
                result_rsp.insertTerm_rsp(p1_rsp->coeff + p2_rsp->coeff, p1_rsp->pow);
                p1_rsp = p1_rsp->next;
                p2_rsp = p2_rsp->next;
            } else if (p1_rsp->pow > p2_rsp->pow) {
                result_rsp.insertTerm_rsp(p1_rsp->coeff, p1_rsp->pow);
                p1_rsp = p1_rsp->next;
            } else {
                result_rsp.insertTerm_rsp(p2_rsp->coeff, p2_rsp->pow);
                p2_rsp = p2_rsp->next;
            }
        }

        while (p1_rsp) {
            result_rsp.insertTerm_rsp(p1_rsp->coeff, p1_rsp->pow);
            p1_rsp = p1_rsp->next;
        }

        while (p2_rsp) {
            result_rsp.insertTerm_rsp(p2_rsp->coeff, p2_rsp->pow);
            p2_rsp = p2_rsp->next;
        }

        return result_rsp;
    }
};

int main() {
    Polynomial P1_rsp, P2_rsp, sum_rsp;

    cout << "Enter first polynomial:" << endl;
    P1_rsp.create_rsp();

    cout << "Enter second polynomial:" << endl;
    P2_rsp.create_rsp();

    cout << "\nFirst Polynomial: ";
    P1_rsp.display_rsp();

    cout << "Second Polynomial: ";
    P2_rsp.display_rsp();

    sum_rsp = P1_rsp.add_rsp(P2_rsp);

    cout << "\nSum of Polynomials: ";
    sum_rsp.display_rsp();

    return 0;
}
