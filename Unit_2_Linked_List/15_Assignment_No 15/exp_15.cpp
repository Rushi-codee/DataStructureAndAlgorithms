#include <iostream>
using namespace std;

struct Node_rsp {
    int bit;
    Node_rsp* prev;
    Node_rsp* next;
};

class Binary_rsp {
    Node_rsp* head;
    Node_rsp* tail;

public:
    Binary_rsp() {
        head = tail = NULL;
    }

    void insertBit_rsp(int b) {
        Node_rsp* newNode = new Node_rsp();
        newNode->bit = b;
        newNode->prev = newNode->next = NULL;

        if (!head)
            head = tail = newNode;
        else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    void display_rsp() {
        Node_rsp* temp = head;
        while (temp) {
            cout << temp->bit;
            temp = temp->next;
        }
        cout << endl;
    }

    Binary_rsp onesComplement_rsp() {
        Binary_rsp comp;
        Node_rsp* temp = head;
        while (temp) {
            comp.insertBit_rsp(temp->bit == 0 ? 1 : 0);
            temp = temp->next;
        }
        return comp;
    }

    Binary_rsp twosComplement_rsp() {
        Binary_rsp ones = onesComplement_rsp();
        Binary_rsp result;
        Node_rsp* temp = ones.tail;
        int carry = 1;

        while (temp) {
            int sum = temp->bit + carry;
            result.insertFront_rsp(sum % 2);
            carry = sum / 2;
            temp = temp->prev;
        }
        if (carry)
            result.insertFront_rsp(1);

        return result;
    }

    void insertFront_rsp(int b) {
        Node_rsp* newNode = new Node_rsp();
        newNode->bit = b;
        newNode->prev = NULL;
        newNode->next = head;

        if (head)
            head->prev = newNode;
        else
            tail = newNode;

        head = newNode;
    }

    static Binary_rsp add_rsp(Binary_rsp A, Binary_rsp B) {
        Binary_rsp result;
        Node_rsp* p = A.tail;
        Node_rsp* q = B.tail;
        int carry = 0;

        while (p || q || carry) {
            int bitA = p ? p->bit : 0;
            int bitB = q ? q->bit : 0;
            int sum = bitA + bitB + carry;

            result.insertFront_rsp(sum % 2);
            carry = sum / 2;

            if (p) p = p->prev;
            if (q) q = q->prev;
        }
        return result;
    }
};

int main() {
    Binary_rsp bin1, bin2;

    int n1, n2, bit;
    cout << "Enter number of bits in first binary number: ";
    cin >> n1;
    cout << "Enter bits: ";
    for (int i = 0; i < n1; i++) {
        cin >> bit;
        bin1.insertBit_rsp(bit);
    }

    cout << "First Binary Number: ";
    bin1.display_rsp();

    Binary_rsp oneC = bin1.onesComplement_rsp();
    cout << "1's Complement: ";
    oneC.display_rsp();

    Binary_rsp twoC = bin1.twosComplement_rsp();
    cout << "2's Complement: ";
    twoC.display_rsp();

    cout << "\nEnter number of bits in second binary number: ";
    cin >> n2;
    cout << "Enter bits: ";
    for (int i = 0; i < n2; i++) {
        cin >> bit;
        bin2.insertBit_rsp(bit);
    }

    cout << "Second Binary Number: ";
    bin2.display_rsp();

    Binary_rsp sum = Binary_rsp::add_rsp(bin1, bin2);
    cout << "Addition Result: ";
    sum.display_rsp();

    return 0;
}