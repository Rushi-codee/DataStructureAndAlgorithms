# Assignment 25: Evaluation of Postfix Expression using Stack  

---

## Title  
Implementation of Postfix Expression Evaluation using Stack in C++  

---

## Aim  
To write a C++ program that evaluates a postfix (Reverse Polish Notation) expression consisting of single-digit operands and binary operators (`+`, `-`, `*`, `/`) using the stack data structure.  

---

## Theory  
A postfix expression, also known as Reverse Polish Notation (RPN), is a mathematical notation in which operators follow their operands. Unlike infix expressions, postfix expressions do not require parentheses to define operator precedence, as the order of evaluation is inherently determined by the position of operators.  

For example:  
- Infix: `2 + 3 * 4`  
- Postfix: `2 3 4 * +`  

### Working of Postfix Evaluation:
The **stack** plays a key role in evaluating postfix expressions because it helps store operands temporarily and ensures correct operator precedence.

1. **Traverse** the postfix expression from left to right.  
2. **If an operand** is encountered → push it onto the stack.  
3. **If an operator** is encountered → pop the top two operands from the stack, perform the corresponding operation, and push the result back.  
4. Continue until the expression ends.  
5. The final value left on the stack is the **result** of the expression.  

### Example:  
Expression: `5 3 1 * + 9 -`  
Step-by-step:  
- Push 5  
- Push 3  
- Push 1 → operator `*` → 3 * 1 = 3 → push 3  
- Operator `+` → 5 + 3 = 8 → push 8  
- Push 9 → operator `-` → 8 - 9 = -1 → final result = -1  

### Applications:
- Used in **compiler design** for expression evaluation.  
- Helpful in **expression parsing** in calculators.  
- Eliminates need for parentheses in complex arithmetic.  

---

## Algorithm  

1. Start the program.  
2. Initialize an empty stack.  
3. Traverse the postfix expression from left to right.  
4. For each character:  
   - If it is an operand (digit), push it onto the stack.  
   - If it is an operator:  
     - Pop the top two operands from the stack.  
     - Apply the operator.  
     - Push the result back onto the stack.  
5. After traversal, the stack will contain a single element — the result.  
6. Display the final result.  
7. Stop the program.  

---

## Code  

```cpp
#include <iostream>
#include <stack>
#include <string>
#include <cctype>  
using namespace std;

int evaluatePostfix_rsp(const string& expr_rsp) {
    stack<int> stk_rsp;

    for (char ch_rsp : expr_rsp) {
        if (isdigit(ch_rsp)) {
            stk_rsp.push(ch_rsp - '0');
        } 
        else {
            int val2_rsp = stk_rsp.top(); stk_rsp.pop();
            int val1_rsp = stk_rsp.top(); stk_rsp.pop();

            switch (ch_rsp) {
                case '+': stk_rsp.push(val1_rsp + val2_rsp); break;
                case '-': stk_rsp.push(val1_rsp - val2_rsp); break;
                case '*': stk_rsp.push(val1_rsp * val2_rsp); break;
                case '/': 
                    if (val2_rsp == 0) {
                        cout << "Error: Division by zero!" << endl;
                        return 0;
                    }
                    stk_rsp.push(val1_rsp / val2_rsp); 
                    break;
                default: 
                    cout << "Invalid character in expression!" << endl;
                    return 0;
            }
        }
    }

    return stk_rsp.top();
}

int main() {
    string expr_rsp;
    cout << "Enter a postfix expression: ";
    cin >> expr_rsp;

    int result_rsp = evaluatePostfix_rsp(expr_rsp);
    cout << "Result: " << result_rsp << endl;

    return 0;
}
```
---
## Sample Output 

Enter a postfix expression: 53+82-*

Result: 48

---
## Observation

The program efficiently evaluates postfix expressions using a stack-based approach. Each operand is pushed and used only when an operator is encountered, ensuring correct precedence without parentheses. This demonstrates how stacks simplify expression evaluation in compiler design and arithmetic computation.