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
