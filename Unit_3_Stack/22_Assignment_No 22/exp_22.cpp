#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    char data;
    Node* next;
    Node(char d) { data = d; next = nullptr; }
};


class Stack {
private:
    Node* top_rsp;
public:
    Stack() { top_rsp = nullptr; }

    bool isEmpty_rsp() { return top_rsp == nullptr; }

    void push_rsp(char ch_rsp) {
        Node* newNode_rsp = new Node(ch_rsp);
        newNode_rsp->next = top_rsp;
        top_rsp = newNode_rsp;
    }

    char pop_rsp() {
        if (isEmpty_rsp()) return '\0';
        Node* temp_rsp = top_rsp;
        char val_rsp = temp_rsp->data;
        top_rsp = top_rsp->next;
        delete temp_rsp;
        return val_rsp;
    }

    char peek_rsp() {
        if (isEmpty_rsp()) return '\0';
        return top_rsp->data;
    }

    string stackContent_rsp() {
        string s_rsp = "";
        Node* temp_rsp = top_rsp;
        while (temp_rsp) {
            s_rsp.push_back(temp_rsp->data);
            if (temp_rsp->next) s_rsp.push_back(' ');
            temp_rsp = temp_rsp->next;
        }
        return s_rsp.empty() ? "(empty)" : s_rsp;
    }
};

int precedence_rsp(char op_rsp) {
    if (op_rsp == '^') return 3;
    if (op_rsp == '*' || op_rsp == '/') return 2;
    if (op_rsp == '+' || op_rsp == '-') return 1;
    return 0;
}

bool isOperator_rsp(char ch_rsp) {
    return ch_rsp == '+' || ch_rsp == '-' || ch_rsp == '*' || ch_rsp == '/' || ch_rsp == '^';
}

string infixToPostfixWithSteps_rsp(const string& infix_rsp) {
    Stack st_rsp;
    string postfix_rsp = "";

    cout << "Token\tAction\t\tStack (top->...)\tPostfix\n";
    cout << "-------------------------------------------------------------\n";

    for (size_t i_rsp = 0; i_rsp < infix_rsp.length(); ++i_rsp) {
        char token_rsp = infix_rsp[i_rsp];
        if (token_rsp == ' ' || token_rsp == '\t') continue;

        if (isalnum(token_rsp)) {
            postfix_rsp.push_back(token_rsp);
            cout << token_rsp << "\tAppend operand\t" << st_rsp.stackContent_rsp() << "\t\t" << postfix_rsp << "\n";
        }
        else if (token_rsp == '(') {
            st_rsp.push_rsp(token_rsp);
            cout << token_rsp << "\tPush '('\t\t" << st_rsp.stackContent_rsp() << "\t\t" << postfix_rsp << "\n";
        }
        else if (token_rsp == ')') {
            while (!st_rsp.isEmpty_rsp() && st_rsp.peek_rsp() != '(') {
                postfix_rsp.push_back(st_rsp.pop_rsp());
                cout << token_rsp << "\tPop -> append\t" << st_rsp.stackContent_rsp() << "\t\t" << postfix_rsp << "\n";
            }
            if (!st_rsp.isEmpty_rsp()) st_rsp.pop_rsp();
            cout << token_rsp << "\tPop '('\t\t" << st_rsp.stackContent_rsp() << "\t\t" << postfix_rsp << "\n";
        }
        else if (isOperator_rsp(token_rsp)) {
            while (!st_rsp.isEmpty_rsp() && precedence_rsp(st_rsp.peek_rsp()) >= precedence_rsp(token_rsp)) {
                postfix_rsp.push_back(st_rsp.pop_rsp());
                cout << token_rsp << "\tPop -> append\t" << st_rsp.stackContent_rsp() << "\t\t" << postfix_rsp << "\n";
            }
            st_rsp.push_rsp(token_rsp);
            cout << token_rsp << "\tPush operator\t" << st_rsp.stackContent_rsp() << "\t\t" << postfix_rsp << "\n";
        }
    }

    while (!st_rsp.isEmpty_rsp()) {
        postfix_rsp.push_back(st_rsp.pop_rsp());
        cout << "END\tPop -> append\t" << st_rsp.stackContent_rsp() << "\t\t" << postfix_rsp << "\n";
    }

    return postfix_rsp;
}

int main() {
    string example_rsp = "a-b*c-d/e+f";
    cout << "Converting example infix: " << example_rsp << "\n\n";
    string postfix_example_rsp = infixToPostfixWithSteps_rsp(example_rsp);
    cout << "\nFinal Postfix: " << postfix_example_rsp << "\n\n";

    string input_rsp;
    cout << "Enter another infix expression (or press Enter to skip): ";
    getline(cin, input_rsp); // consume newline
    getline(cin, input_rsp);
    if (!input_rsp.empty()) {
        cout << "\nConverting: " << input_rsp << "\n\n";
        string result_rsp = infixToPostfixWithSteps_rsp(input_rsp);
        cout << "\nFinal Postfix: " << result_rsp << "\n";
    }
    return 0;
}
