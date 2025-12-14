# Assignment 24: Check for Balanced Parentheses using Stack  

---

## Title  
Implementation of Balanced Parentheses Checker using Stack in C++  

---

## Aim  
To design and implement a C++ program that verifies whether a given string containing different types of parentheses — `'(' , ')' , '{' , '}' , '[' , ']'` — is **balanced** using the stack data structure.  

---

## Theory  
In programming and mathematics, **balanced parentheses** are essential for ensuring that expressions are well-formed and syntactically correct. For example, in arithmetic expressions and programming languages, every opening bracket must have a matching closing bracket in the correct order.  

A **stack** is the most suitable data structure for this task because it follows the **Last In, First Out (LIFO)** principle, meaning the last opened bracket should be the first one to close.  

### Working Principle:
1. **Opening Brackets:**  
   When the program encounters `(`, `{`, or `[`, it pushes them onto the stack.  
2. **Closing Brackets:**  
   When `)`, `}`, or `]` is encountered, the program checks the top of the stack:  
   - If the stack is empty, it means there’s no corresponding opening bracket → *Unbalanced*.  
   - If the top of the stack has a matching opening bracket, it is popped off.  
   - If it doesn’t match, the expression is *Unbalanced*.  
3. **End of String:**  
   If the stack is empty after processing all characters, the parentheses are *Balanced*; otherwise, some brackets remain unmatched.  

### Applications:
- **Compilers and Interpreters:** To verify syntactically valid expressions.  
- **Mathematical Expression Evaluation:** Ensuring correct nesting of operations.  
- **XML/HTML Validation:** Matching opening and closing tags.  
- **Algorithm Design:** For expression parsing and code validation tools.

This implementation helps students understand how stacks can be applied in real-world scenarios that require tracking paired symbols or nested structures.

---

## Algorithm  
1. Start the program.  
2. Initialize an empty stack.  
3. Read the input string.  
4. Traverse the string character by character.  
   - If an opening bracket (`(`, `{`, `[`), push it onto the stack.  
   - If a closing bracket (`)`, `}`, `]`):  
     - If the stack is empty → Unbalanced.  
     - Otherwise, check the top element of the stack for a matching pair.  
     - If matched → Pop the element; else → Unbalanced.  
5. After traversal, if the stack is empty → Balanced; otherwise → Unbalanced.  
6. Display the result.  
7. Stop the program.  

---

## Code  

```cpp
#include <iostream>
#include <stack>
#include <string>
using namespace std;

bool isMatchingPair_rsp(char open_rsp, char close_rsp) {
    return (open_rsp == '(' && close_rsp == ')') ||
           (open_rsp == '{' && close_rsp == '}') ||
           (open_rsp == '[' && close_rsp == ']');
}

bool isBalanced_rsp(const string& expr_rsp) {
    stack<char> stk_rsp;
    for (char ch_rsp : expr_rsp) {
        if (ch_rsp == '(' || ch_rsp == '{' || ch_rsp == '[') {
            stk_rsp.push(ch_rsp);
        } 
        else if (ch_rsp == ')' || ch_rsp == '}' || ch_rsp == ']') {
            if (stk_rsp.empty() || !isMatchingPair_rsp(stk_rsp.top(), ch_rsp))
                return false;
            stk_rsp.pop();
        }
    }
    return stk_rsp.empty();
}

int main() {
    string expr_rsp;
    cout << "Enter a string containing parentheses: ";
    cin >> expr_rsp;

    if (isBalanced_rsp(expr_rsp))
        cout << "The parentheses are balanced." << endl;
    else
        cout << "The parentheses are NOT balanced." << endl;

    return 0;
}

```
## Sample Output 

Enter a string containing parentheses: `{[()]}`  
The parentheses are balanced.

---

Enter a string containing parentheses: `{([)]}`  
The parentheses are NOT balanced.

## Observation

The program efficiently determines whether parentheses in a string are balanced by utilizing a stack for temporary storage of unmatched opening brackets. This ensures that each opening bracket has a valid closing counterpart and maintains the correct nesting order. The stack-based approach demonstrates the real-world use of data structures in parsing and syntax validation processes.