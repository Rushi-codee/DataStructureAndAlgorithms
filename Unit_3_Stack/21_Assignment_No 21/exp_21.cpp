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
