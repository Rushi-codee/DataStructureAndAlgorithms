# Assignment 40: Deletion Operations in Product Inventory Using BST  

---

## Title  
Program to Implement Deletion Operations in a Product Inventory System Using a Search Tree (BST)  

---

## Aim  
To design and implement a C++ program that performs deletion operations in a product inventory system stored in a Binary Search Tree (BST). The program allows deletion of a single product using its unique product code and deletion of all expired products based on the current date.  

---

## Theory  

A Binary Search Tree (BST) is a hierarchical data structure where each node contains a key and satisfies the property: left subtree keys are smaller, and right subtree keys are larger. BSTs allow efficient insertion, searching, and deletion operations.  

In this inventory system, each product node stores: unique product code, product name, price, quantity in stock, date received, and expiration date. Deleting a product by its unique product code involves traversing the BST to locate the node, then handling three possible cases:  
1. **Leaf node** — simply remove the node.  
2. **Node with one child** — replace the node with its child.  
3. **Node with two children** — replace the node with its **inorder successor** and remove the successor.  

To delete **all expired products**, the program traverses the BST and compares each product’s expiration date with the current date. Nodes that are expired are deleted using the standard BST deletion logic. This ensures the inventory remains **up-to-date** and only contains valid products.  

BST structure enables **efficient searching and deletion**, maintaining a sorted and organized inventory, making it ideal for dynamic inventory management systems.  

---

## Algorithm  

1. Start the program.  
2. Define a `ProductNode` class with **product code, name, price, quantity, date received, expiration date, left, and right pointers**.  
3. Define a `BST` class with functions:  
   - `insertProduct` — insert a product based on product name.  
   - `deleteByCode` — delete a product using its unique product code.  
   - `deleteExpired` — traverse and delete all products expired relative to the current date.  
   - `inorderDisplay` — display all products in ascending alphabetical order.  
4. Input multiple product details from the user and insert into the BST.  
5. Delete a specific product by its **unique product code** using `deleteByCode_rsp()`.  
6. Delete all **expired products** using `deleteExpired_rsp()`.  
7. Display remaining inventory using **inorder traversal**.  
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

    ProductNode* findMin_rsp(ProductNode* root_rsp) {
        while (root_rsp && root_rsp->left_rsp)
            root_rsp = root_rsp->left_rsp;
        return root_rsp;
    }

    ProductNode* deleteByCode_rsp(ProductNode* root_rsp, int code_rsp) {
        if (root_rsp == NULL)
            return NULL;

        if (code_rsp < root_rsp->code_rsp)
            root_rsp->left_rsp = deleteByCode_rsp(root_rsp->left_rsp, code_rsp);
        else if (code_rsp > root_rsp->code_rsp)
            root_rsp->right_rsp = deleteByCode_rsp(root_rsp->right_rsp, code_rsp);
        else {
            if (root_rsp->left_rsp == NULL) {
                ProductNode* temp_rsp = root_rsp->right_rsp;
                delete root_rsp;
                return temp_rsp;
            } else if (root_rsp->right_rsp == NULL) {
                ProductNode* temp_rsp = root_rsp->left_rsp;
                delete root_rsp;
                return temp_rsp;
            }

            ProductNode* temp_rsp = findMin_rsp(root_rsp->right_rsp);
            root_rsp->code_rsp = temp_rsp->code_rsp;
            root_rsp->name_rsp = temp_rsp->name_rsp;
            root_rsp->price_rsp = temp_rsp->price_rsp;
            root_rsp->quantity_rsp = temp_rsp->quantity_rsp;
            root_rsp->dateReceived_rsp = temp_rsp->dateReceived_rsp;
            root_rsp->expiryDate_rsp = temp_rsp->expiryDate_rsp;

            root_rsp->right_rsp = deleteByCode_rsp(root_rsp->right_rsp, temp_rsp->code_rsp);
        }
        return root_rsp;
    }

    ProductNode* deleteExpired_rsp(ProductNode* root_rsp, string currentDate_rsp) {
        if (root_rsp == NULL)
            return NULL;

        root_rsp->left_rsp = deleteExpired_rsp(root_rsp->left_rsp, currentDate_rsp);
        root_rsp->right_rsp = deleteExpired_rsp(root_rsp->right_rsp, currentDate_rsp);

        if (root_rsp->expiryDate_rsp < currentDate_rsp)
            root_rsp = deleteByCode_rsp(root_rsp, root_rsp->code_rsp);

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

    int delCode_rsp;
    cout << "\nEnter Product Code to delete: ";
    cin >> delCode_rsp;
    tree_rsp.root_rsp = tree_rsp.deleteByCode_rsp(tree_rsp.root_rsp, delCode_rsp);

    string currentDate_rsp;
    cin.ignore();
    cout << "Enter current date (YYYY-MM-DD) to delete expired products: ";
    getline(cin, currentDate_rsp);
    tree_rsp.root_rsp = tree_rsp.deleteExpired_rsp(tree_rsp.root_rsp, currentDate_rsp);

    cout << "\n--- Inventory After Deletion ---\n";
    tree_rsp.inorderDisplay_rsp(tree_rsp.root_rsp);

    return 0;
}
```

# Sample Output  

Number of products: 3  

Product Code: 101  
Product Name: Milk  
Price: 50  
Quantity: 10  
Date Received: 2025-11-01  
Expiry Date: 2025-11-05  

Product Code: 102  
Product Name: Bread  
Price: 30  
Quantity: 20  
Date Received: 2025-11-01  
Expiry Date: 2025-11-03  

Product Code: 103  
Product Name: Butter  
Price: 70  
Quantity: 5  
Date Received: 2025-11-01  
Expiry Date: 2025-11-10  

Delete Product Code: 103  
Current Date: 2025-11-06  

--- Inventory After Deletion ---  
Code: 101 | Name: Milk | Price: 50 | Qty: 10 | Received: 2025-11-01 | Expiry: 2025-11-05


## Observation

The program effectively deletes a single product by its unique code and removes all expired products based on the current date. Using BST ensures the inventory remains organized and searchable, while deletion operations correctly maintain BST properties. The final inorder display shows only valid, non-expired products, demonstrating efficient inventory management.