#include <bits/stdc++.h>
using namespace std;

class Contact {
public:
    string name, phone, address;

    Contact() {}
    Contact(string n, string p, string a) {
        name = n;
        phone = p;
        address = a;
    }
};

class AVLNode {
public:
    Contact data;
    AVLNode *left;
    AVLNode *right;
    int height;

    AVLNode(Contact c) {
        data = c;
        left = right = nullptr;
        height = 1;
    }
};

class AVLTree {
private:
    AVLNode* root;

    int getHeight(AVLNode* node) {
        return node ? node->height : 0;
    }

    int getBalance(AVLNode* node) {
        return node ? getHeight(node->left) - getHeight(node->right) : 0;
    }

    void updateHeight(AVLNode* node) {
        if (node)
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));
    }

    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;
        x->right = y;
        y->left = T2;
        updateHeight(y);
        updateHeight(x);
        return x;
    }

    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;
        y->left = x;
        x->right = T2;
        updateHeight(x);
        updateHeight(y);
        return y;
    }

    AVLNode* rebalance(AVLNode* node) {
        updateHeight(node);
        int balance = getBalance(node);

        if (balance > 1) {
            if (getBalance(node->left) < 0)
                node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        if (balance < -1) {
            if (getBalance(node->right) > 0)
                node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        return node;
    }

    int compareNames(string a, string b) {
        return (a == b) ? 0 : (a < b ? -1 : 1);
    }

    AVLNode* insertNode(AVLNode* node, Contact c) {
        if (!node) return new AVLNode(c);

        int cmp = compareNames(c.name, node->data.name);

        if (cmp < 0)
            node->left = insertNode(node->left, c);
        else if (cmp > 0)
            node->right = insertNode(node->right, c);
        else {
            node->data = c; // update
            return node;
        }

        return rebalance(node);
    }

    AVLNode* minValueNode(AVLNode* node) {
        AVLNode* current = node;
        while (current->left)
            current = current->left;
        return current;
    }

    AVLNode* deleteNode(AVLNode* node, string name) {
        if (!node) return node;

        int cmp = compareNames(name, node->data.name);

        if (cmp < 0)
            node->left = deleteNode(node->left, name);
        else if (cmp > 0)
            node->right = deleteNode(node->right, name);
        else {
            if (!node->left || !node->right) {
                AVLNode* temp = node->left ? node->left : node->right;
                if (!temp) {
                    temp = node;
                    node = nullptr;
                } else {
                    *node = *temp;
                }
                delete temp;
            } else {
                AVLNode* temp = minValueNode(node->right);
                node->data = temp->data;
                node->right = deleteNode(node->right, temp->data.name);
            }
        }

        if (!node) return node;
        return rebalance(node);
    }

    AVLNode* searchNode(AVLNode* node, string name) {
        if (!node) return nullptr;
        int cmp = compareNames(name, node->data.name);
        if (cmp == 0) return node;
        if (cmp < 0) return searchNode(node->left, name);
        return searchNode(node->right, name);
    }

    void inorderTraversal(AVLNode* node) {
        if (!node) return;
        inorderTraversal(node->left);
        cout << "Name   : " << node->data.name << "\n";
        cout << "Phone  : " << node->data.phone << "\n";
        cout << "Address: " << node->data.address << "\n";
        cout << "----------------------------------\n";
        inorderTraversal(node->right);
    }

    void freeTree(AVLNode* node) {
        if (!node) return;
        freeTree(node->left);
        freeTree(node->right);
        delete node;
    }

    // == Extra Functions Start ==

    // Phone number search (recursive)
    AVLNode* searchNodeByPhone(AVLNode* node, string phone) {
        if (!node) return nullptr;
        if (node->data.phone == phone) return node;
        AVLNode* leftRes = searchNodeByPhone(node->left, phone);
        if (leftRes) return leftRes;
        return searchNodeByPhone(node->right, phone);
    }

    // Helper to save contacts in-order to file
    void saveHelper(AVLNode* node, ofstream& out) {
        if (!node) return;
        saveHelper(node->left, out);
        out << node->data.name << "," << node->data.phone << "," << node->data.address << "\n";
        saveHelper(node->right, out);
    }

    // Delete all nodes (before loading from file)
    void clearTree(AVLNode*& node) {
        if (!node) return;
        clearTree(node->left);
        clearTree(node->right);
        delete node;
        node = nullptr;
    }

    // == Extra Functions End ==

public:
    AVLTree() {
        root = nullptr;
    }

    ~AVLTree() {
        freeTree(root);
    }

    void insertContact(Contact c) {
        root = insertNode(root, c);
    }

    void deleteContact(string name) {
        root = deleteNode(root, name);
    }

    void searchContact(string name) {
        AVLNode* res = searchNode(root, name);
        if (res) {
            cout << "\nContact found:\n";
            cout << "Name   : " << res->data.name << "\n";
            cout << "Phone  : " << res->data.phone << "\n";
            cout << "Address: " << res->data.address << "\n";
        } else {
            cout << "\nContact not found.\n";
        }
    }

    void displayContacts() {
        if (!root)
            cout << "\nDirectory is empty.\n";
        else {
            cout << "\n--- Phone Directory (A → Z) ---\n";
            inorderTraversal(root);
        }
    }

    // === Feature 1: Search by Phone Number ===
    void searchContactByPhone(string phone) {
        AVLNode* res = searchNodeByPhone(root, phone);
        if (res) {
            cout << "\nContact found:\n";
            cout << "Name   : " << res->data.name << "\n";
            cout << "Phone  : " << res->data.phone << "\n";
            cout << "Address: " << res->data.address << "\n";
        } else {
            cout << "\nContact not found by phone number.\n";
        }
    }

    // === Feature 2: Save contacts to file ===
    void saveToFile(const string& filename) {
        ofstream out(filename);
        if (!out) {
            cout << "Error opening file for writing.\n";
            return;
        }
        saveHelper(root, out);
        out.close();
        cout << "Contacts saved to file.\n";
    }

    // === Feature 3: Load contacts from file ===
    void loadFromFile(const string& filename) {
        ifstream in(filename);
        if (!in) {
            cout << "Error opening file for reading.\n";
            return;
        }
        // Clear existing tree
        clearTree(root);
        string line, n, p, a;
        while (getline(in, line)) {
            stringstream ss(line);
            getline(ss, n, ',');
            getline(ss, p, ',');
            getline(ss, a, ',');
            insertContact(Contact(n, p, a));
        }
        in.close();
        cout << "Contacts loaded from file.\n";
    }
};

// ---------------- Main Function ----------------
int main() {
    AVLTree directory;
    int choice;
    string name, phone, address;

    while (true) {
        cout << "\n==== PHONE DIRECTORY (AVL TREE) ====\n";
        cout << "1. Add / Update Contact\n";
        cout << "2. Delete Contact\n";
        cout << "3. Search Contact\n";
        cout << "4. Display All Contacts\n";
        cout << "5. Exit\n";
        cout << "6. Search by Phone Number\n";
        cout << "7. Save contacts to file\n";
        cout << "8. Load contacts from file\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Try again.\n";
            continue;
        }
        cin.ignore();

        if (choice == 1) {
            cout << "Enter name: ";
            getline(cin, name);
            cout << "Enter phone: ";
            getline(cin, phone);
            cout << "Enter address: ";
            getline(cin, address);
            directory.insertContact(Contact(name, phone, address));
            cout << "Contact saved successfully!\n";
        }
        else if (choice == 2) {
            cout << "Enter name to delete: ";
            getline(cin, name);
            directory.deleteContact(name);
            cout << "If contact existed, it was deleted.\n";
        }
        else if (choice == 3) {
            cout << "Enter name to search: ";
            getline(cin, name);
            directory.searchContact(name);
        }
        else if (choice == 4) {
            directory.displayContacts();
        }
        else if (choice == 5) {
            cout << "Exiting Phone Directory...\n";
            break;
        }
        else if (choice == 6) {
            cout << "Enter phone to search: ";
            getline(cin, phone);
            directory.searchContactByPhone(phone);
        }
        else if (choice == 7) {
            directory.saveToFile("contacts.csv");
        }
        else if (choice == 8) {
            directory.loadFromFile("contacts.csv");
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }
    }

    return 0;
}