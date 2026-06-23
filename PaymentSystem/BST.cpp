// ============================================================
// BST.cpp
// Binary Search Tree (BST) implementation for Customer storage
//
// DSA Concept: Binary Search Tree
// - Customers are stored sorted by Customer ID
// - Supports Insert, Search, Delete, and Inorder Traversal
//
// Time Complexities:
//   Insert:    O(h) where h = height of tree
//   Search:    O(h)
//   Delete:    O(h)
//   Inorder:   O(n) where n = number of nodes
//   Best case h = O(log n), Worst case h = O(n)
// ============================================================

#pragma once

#include "Customer.cpp"  // Include Customer class definition
#include <vector>

// ============================================================
// BSTNode Structure
// Each node holds a Customer object and pointers to children
// ============================================================
struct BSTNode {
    Customer data;      // Customer stored in this node
    BSTNode* left;      // Pointer to left child (smaller IDs)
    BSTNode* right;     // Pointer to right child (larger IDs)

    // Constructor: Create a node with given customer data
    BSTNode(Customer c) {
        data = c;
        left = nullptr;
        right = nullptr;
    }
};

// ============================================================
// BST Class
// Manages customers using a Binary Search Tree
// Sorted by Customer ID for efficient searching
// ============================================================
class BST {
private:
    BSTNode* root;  // Pointer to the root node of the tree

    // --------------------------------------------------------
    // Private Helper: Insert a customer into the subtree
    // Recursively finds the correct position based on ID
    //
    // Algorithm:
    //   1. If current node is NULL, create new node here
    //   2. If new ID < current ID, go left
    //   3. If new ID > current ID, go right
    //   4. If equal, customer already exists (skip)
    // --------------------------------------------------------
    BSTNode* insertHelper(BSTNode* node, Customer customer) {
        // Base case: empty spot found, insert here
        if (node == nullptr) {
            return new BSTNode(customer);
        }

        // Recursive cases: navigate left or right
        if (customer.customerID < node->data.customerID) {
            node->left = insertHelper(node->left, customer);
        }
        else if (customer.customerID > node->data.customerID) {
            node->right = insertHelper(node->right, customer);
        }
        // If equal, duplicate - do nothing

        return node;
    }

    // --------------------------------------------------------
    // Private Helper: Search for a customer by ID
    // Returns pointer to the node if found, nullptr otherwise
    // Time Complexity: O(h)
    // --------------------------------------------------------
    BSTNode* searchHelper(BSTNode* node, int id) {
        if (node == nullptr || node->data.customerID == id) {
            return node;
        }

        if (id < node->data.customerID) {
            return searchHelper(node->left, id);
        }
        else {
            return searchHelper(node->right, id);
        }
    }

    // --------------------------------------------------------
    // Private Helper: Find the minimum value node in a subtree
    // Used during deletion to find inorder successor
    // The minimum value is always at the leftmost node
    // --------------------------------------------------------
    BSTNode* findMin(BSTNode* node) {
        BSTNode* current = node;
        while (current != nullptr && current->left != nullptr) {
            current = current->left;
        }
        return current;
    }

    // --------------------------------------------------------
    // Private Helper: Delete a node with given ID
    //
    // Three cases for BST deletion:
    //   Case 1: Leaf node (no children) -> Simply remove
    //   Case 2: One child -> Replace with child
    //   Case 3: Two children -> Replace with inorder successor
    //
    // Time Complexity: O(h)
    // --------------------------------------------------------
    BSTNode* deleteHelper(BSTNode* node, int id) {
        if (node == nullptr) return nullptr;

        // Navigate to the node to delete
        if (id < node->data.customerID) {
            node->left = deleteHelper(node->left, id);
        }
        else if (id > node->data.customerID) {
            node->right = deleteHelper(node->right, id);
        }
        else {
            // Found the node to delete!

            // Case 1 & 2: Node has 0 or 1 child
            if (node->left == nullptr) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }

            // Case 3: Node has 2 children
            // Find inorder successor (smallest in right subtree)
            BSTNode* successor = findMin(node->right);
            node->data = successor->data;
            node->right = deleteHelper(node->right, successor->data.customerID);
        }

        return node;
    }

    // --------------------------------------------------------
    // Private Helper: Inorder Traversal (Left -> Root -> Right)
    // Visits nodes in ascending order of Customer ID
    // Time Complexity: O(n)
    // --------------------------------------------------------
    void inorderHelper(BSTNode* node) {
        if (node == nullptr) return;

        inorderHelper(node->left);      // Visit left subtree
        node->data.display();           // Visit current node
        inorderHelper(node->right);     // Visit right subtree
    }

    // --------------------------------------------------------
    // Private Helper: Collect all customers into a vector
    // Uses inorder traversal to get sorted order
    // --------------------------------------------------------
    void collectHelper(BSTNode* node, vector<Customer>& customers) {
        if (node == nullptr) return;

        collectHelper(node->left, customers);
        customers.push_back(node->data);
        collectHelper(node->right, customers);
    }

    // --------------------------------------------------------
    // Private Helper: Count total nodes in the tree
    // --------------------------------------------------------
    int countHelper(BSTNode* node) {
        if (node == nullptr) return 0;
        return 1 + countHelper(node->left) + countHelper(node->right);
    }

    // --------------------------------------------------------
    // Private Helper: Find maximum customer ID in the tree
    // The max ID is always at the rightmost node
    // --------------------------------------------------------
    int findMaxIDHelper(BSTNode* node) {
        if (node == nullptr) return 0;
        if (node->right == nullptr) return node->data.customerID;
        return findMaxIDHelper(node->right);
    }

public:
    // Constructor: Initialize empty BST
    BST() {
        root = nullptr;
    }

    // Insert a new customer into the BST
    void insert(Customer customer) {
        root = insertHelper(root, customer);
    }

    // Search for a customer by ID
    // Returns pointer to Customer if found, nullptr otherwise
    Customer* search(int id) {
        BSTNode* result = searchHelper(root, id);
        if (result != nullptr) {
            return &(result->data);
        }
        return nullptr;
    }

    // Delete a customer by ID
    void deleteCustomer(int id) {
        if (search(id) == nullptr) {
            cout << "  [!] Customer with ID " << id << " not found!" << endl;
            return;
        }
        root = deleteHelper(root, id);
        cout << "  [+] Customer " << id << " deleted successfully." << endl;
    }

    // Display all customers in sorted order (Inorder Traversal)
    void displayInorder() {
        if (root == nullptr) {
            cout << "  [!] No customers in the system." << endl;
            return;
        }

        cout << "  +--------+----------------------+--------------+----------------+" << endl;
        cout << "  |   ID   | Name                 | Phone        | Balance        |" << endl;
        cout << "  +--------+----------------------+--------------+----------------+" << endl;
        inorderHelper(root);
        cout << "  +--------+----------------------+--------------+----------------+" << endl;
    }

    // Get all customers as a vector (for file saving)
    vector<Customer> getAllCustomers() {
        vector<Customer> customers;
        collectHelper(root, customers);
        return customers;
    }

    // Get total number of customers
    int getCount() {
        return countHelper(root);
    }

    // Get the maximum customer ID (for auto-increment)
    int getMaxID() {
        return findMaxIDHelper(root);
    }

    // Check if the BST is empty
    bool isEmpty() {
        return root == nullptr;
    }
};
