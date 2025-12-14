# 📘 Assignment 39: Product Inventory Management Using BST  

---

## Title  
Program to Implement a Product Inventory Management System for a Shop Using a Search Tree (BST)  

---

## Aim  
To design and implement a C++ program that manages a product inventory using a Binary Search Tree (BST) organized by product name, allowing insertion, display of all items, and listing of expired products.  

---

## Theory  

A Binary Search Tree (BST) is a hierarchical data structure that allows efficient storage, search, and traversal. By organizing products by name, BST ensures that inorder traversal outputs products in alphabetical order, while preorder traversal can be used for operations like listing expired items.  

Each product node contains:  
- Unique Product Code  
- Product Name  
- Price  
- Quantity in Stock  
- Date Received  
- Expiration Date  

BST insertion is based on product name. Inorder traversal displays all items sorted alphabetically. Preorder traversal lists products with expiration dates earlier than the current date to identify expired products.  

---

## Algorithm  

1. Start the program.  
2. Define a `ProductNode` class with product details and left/right pointers.  
3. Define a `BST` class with functions:  
   - `insertProduct` — insert a product node in BST based on product name.  
   - `inorderDisplay` — display all products sorted by name.  
   - `preorderExpired` — display expired products in preorder traversal.  
4. Input product details from the user.  
5. Insert products into the BST.  
6. Display all products using **inorder traversal**.  
7. List expired products using **preorder traversal**.  
8. Stop the program.  

---

## Code  

```cpp
#include <iostream>
#include <string>
using namespace std;

class ProductNode {
public:
    int code_rsp;
    string name_rsp;
    double price_rsp;
    int quantity_rsp;
    string dateReceived_rsp;
    string expiryDate_rsp;
    ProductNode* left_rsp;
    ProductNode* right_rsp;

    ProductNode(int c_rsp, string n_rsp, double p_rsp, int q_rsp, string dR_rsp, string eD_rsp) {
        code_rsp = c_rsp;
        name_rsp = n_rsp;
        price_rsp = p_rsp;
        quantity_rsp = q_rsp;
        dateReceived_rsp = dR_rsp;
        expiryDate_rsp = eD_rsp;
        left_rsp = right_rsp = NULL;
    }
};

class BST {
public:
    ProductNode* root_rsp;

    BST() {
        root_rsp = NULL;
    }

    ProductNode* insertProduct_rsp(ProductNode* root_rsp, ProductNode* newNode_rsp) {
        if (root_rsp == NULL)
            return newNode_rsp;

        if (newNode_rsp->name_rsp < root_rsp->name_rsp)
            root_rsp->left_rsp = insertProduct_rsp(root_rsp->left_rsp, newNode_rsp);
        else
            root_rsp->right_rsp = insertProduct_rsp(root_rsp->right_rsp, newNode_rsp);

        return root_rsp;
    }

    void inorderDisplay_rsp(ProductNode* root_rsp) {
        if (root_rsp == NULL)
            return;
        inorderDisplay_rsp(root_rsp->left_rsp);
        cout << "Code: " << root_rsp->code_rsp
             << " | Name: " << root_rsp->name_rsp
             << " | Price: " << root_rsp->price_rsp
             << " | Qty: " << root_rsp->quantity_rsp
             << " | Received: " << root_rsp->dateReceived_rsp
             << " | Expiry: " << root_rsp->expiryDate_rsp << endl;
        inorderDisplay_rsp(root_rsp->right_rsp);
    }

    void preorderExpired_rsp(ProductNode* root_rsp, string currentDate_rsp) {
        if (root_rsp == NULL)
            return;

        if (root_rsp->expiryDate_rsp < currentDate_rsp)
            cout << "Expired -> Code: " << root_rsp->code_rsp
                 << " | Name: " << root_rsp->name_rsp
                 << " | Expiry: " << root_rsp->expiryDate_rsp << endl;

        preorderExpired_rsp(root_rsp->left_rsp, currentDate_rsp);
        preorderExpired_rsp(root_rsp->right_rsp, currentDate_rsp);
    }
};

int main() {
    BST tree_rsp;
    int n_rsp;
    cout << "Enter number of products: ";
    cin >> n_rsp;
    cin.ignore();

    for (int i_rsp = 0; i_rsp < n_rsp; i_rsp++) {
        int code_rsp, quantity_rsp;
        string name_rsp, dateReceived_rsp, expiryDate_rsp;
        double price_rsp;

        cout << "\nEnter Product Code: ";
        cin >> code_rsp;
        cin.ignore();
        cout << "Enter Product Name: ";
        getline(cin, name_rsp);
        cout << "Enter Price: ";
        cin >> price_rsp;
        cout << "Enter Quantity: ";
        cin >> quantity_rsp;
        cin.ignore();
        cout << "Enter Date Received (YYYY-MM-DD): ";
        getline(cin, dateReceived_rsp);
        cout << "Enter Expiry Date (YYYY-MM-DD): ";
        getline(cin, expiryDate_rsp);

        ProductNode* newNode_rsp = new ProductNode(code_rsp, name_rsp, price_rsp, quantity_rsp, dateReceived_rsp, expiryDate_rsp);
        tree_rsp.root_rsp = tree_rsp.insertProduct_rsp(tree_rsp.root_rsp, newNode_rsp);
    }

    cout << "\n--- Inventory (Sorted by Product Name) ---\n";
    tree_rsp.inorderDisplay_rsp(tree_rsp.root_rsp);

    string currentDate_rsp;
    cout << "\nEnter current date (YYYY-MM-DD) to check expired products: ";
    getline(cin, currentDate_rsp);

    cout << "\n--- Expired Products (Preorder) ---\n";
    tree_rsp.preorderExpired_rsp(tree_rsp.root_rsp, currentDate_rsp);

    return 0;
}

```
# Sample Output  

Enter number of products: 3  

Enter Product Code: 101  
Enter Product Name: Milk  
Enter Price: 50  
Enter Quantity: 10  
Enter Date Received (YYYY-MM-DD): 2025-11-01  
Enter Expiry Date (YYYY-MM-DD): 2025-11-05  

Enter Product Code: 102  
Enter Product Name: Bread  
Enter Price: 30  
Enter Quantity: 20  
Enter Date Received (YYYY-MM-DD): 2025-11-01  
Enter Expiry Date (YYYY-MM-DD): 2025-11-03  

Enter Product Code: 103  
Enter Product Name: Butter  
Enter Price: 70  
Enter Quantity: 5  
Enter Date Received (YYYY-MM-DD): 2025-11-01  
Enter Expiry Date (YYYY-MM-DD): 2025-11-10  

--- Inventory (Sorted by Product Name) ---  
Code: 102 | Name: Bread | Price: 30 | Qty: 20 | Received: 2025-11-01 | Expiry: 2025-11-03  
Code: 103 | Name: Butter | Price: 70 | Qty: 5 | Received: 2025-11-01 | Expiry: 2025-11-10  
Code: 101 | Name: Milk | Price: 50 | Qty: 10 | Received: 2025-11-01 | Expiry: 2025-11-05  

Enter current date (YYYY-MM-DD) to check expired products: 2025-11-06  

--- Expired Products (Preorder) ---  
Expired -> Code: 101 | Name: Milk | Expiry: 2025-11-05  
Expired -> Code: 102 | Name: Bread | Expiry: 2025-11-03

## Observation

The BST organizes products alphabetically by name, allowing inorder traversal to display the inventory sorted. Expired products are efficiently identified using preorder traversal, comparing each product’s expiry date with the current date. The program dynamically handles multiple product entries, showing inventory management and expiry tracking in a structured, efficient manner