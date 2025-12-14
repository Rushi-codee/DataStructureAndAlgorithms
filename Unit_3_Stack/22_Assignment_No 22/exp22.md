# Assignment 22: Infix to Postfix Conversion using Stack  

---

## Title  
Conversion of Infix Expression to Postfix Expression using Stack  

---

## Aim  
To write a C++ program that converts a given infix expression (like `a-b*c-d/e+f`) into postfix form using a stack implemented with a linked list, while displaying each step of the conversion process to show how operators and operands are handled.

---

## Theory  
Infix expressions are written in the normal human-readable form where operators are placed between operands (e.g., `A + B`).  
However, computers prefer **postfix notation** (Reverse Polish Notation) since it removes the need for parentheses and follows a clear evaluation order using a **stack-based approach**.  

To convert infix to postfix, a **stack** is used to temporarily store operators and parentheses. Operands are sent directly to the output. When an operator is encountered, operators already in the stack are popped to the output according to their **precedence** and **associativity rules**.  
For example:
- Multiplication (`*`) and Division (`/`) have higher precedence than Addition (`+`) and Subtraction (`-`).
- Operators of equal precedence are evaluated **left to right** (except `^`, which is **right associative**).  

The algorithm ensures that after scanning the expression from left to right:
1. **Operands** are directly added to the postfix expression.
2. **Operators** are pushed or popped based on precedence.
3. **Parentheses** control grouping — `'('` is pushed and popped when `')'` appears.
4. Finally, any remaining operators in the stack are appended to the postfix output.

The use of a **linked list–based stack** ensures dynamic memory allocation and efficient push/pop operations in O(1) time, without size limitations.  
By printing stack contents and postfix expression after every token, we get a step-by-step visualization of the conversion, which helps understand the inner working of expression parsing.

---

## Algorithm  
1. Start and read the infix expression.  
2. Initialize an empty stack for operators and an empty string for postfix.  
3. Scan the infix expression from left to right.  
   - If the scanned character is an operand → append it to postfix.  
   - If it is `'('` → push it to stack.  
   - If it is `')'` → pop and append until `'('` is encountered.  
   - If it is an operator →  
     - Pop operators from stack with higher or equal precedence, then push the new operator.  
4. After scanning all characters, pop all remaining operators and append them to postfix.  
5. Display the final postfix expression.  
6. Stop.

---

## Code  

```cpp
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
```

## Sample Output 

Example Infix Expression: 
`a - b * c - d / e + f`

| Token | Action         | Stack (top → ...) | Postfix |
|------------|-------------------|------------------------|-------------|
| a | Append operand | (empty) | a |
| - | Push operator | - | a |
| b | Append operand | - | ab |
| * | Push operator | * - | ab |
| c | Append operand | * - | abc |
| - | Pop → append | - | abc* |
| - | Pop → append | (empty) | abc*- |
| - | Push operator | - | abc*- |
| d | Append operand | - | abc*-d |
| / | Push operator | / - | abc*-d |
| e | Append operand | / - | abc*-de |
| + | Pop → append | - | abc*-de/ |
| + | Pop → append | (empty) | abc*-de/- |
| + | Push operator | + | abc*-de/- |
| f | Append operand | + | abc*-de/-f |
| END | Pop → append | (empty) | abc*-de/-f+ |

Final Postfix Expression: 
`abc*-de/-f+`

Enter another infix expression (or press Enter to skip):

---
Observation

The program successfully converts infix expressions into postfix notation using a stack implemented via a linked list. It accurately follows operator precedence, associativity, and parenthesis rules. The detailed stepwise display of tokens, stack content, and postfix output after every operation clearly illustrates the conversion process, helping in understanding the working of expression evaluation using stacks.
