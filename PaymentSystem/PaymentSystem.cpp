// ============================================================
// PaymentSystem.cpp
// Core system logic that ties all modules together
//
// This file contains the PaymentSystem class which:
//   - Manages all data structures (BST, Queue, Stack, Graph)
//   - Handles transaction processing and validation
//   - Implements Merge Sort and Searching algorithms
//   - Provides fraud detection and analytics
//   - Coordinates file I/O for persistence
//   - Provides Customer and Admin portals
// ============================================================

#pragma once

#include "BST.cpp"             // Binary Search Tree for customers
#include "PaymentQueue.cpp"    // Queue for pending payments
#include "RollbackStack.cpp"   // Stack for rollback
#include "FraudGraph.cpp"      // Graph for fraud detection
#include "FileManager.cpp"     // File I/O manager

#include <unordered_map>       // Hashing for O(1) transaction lookup
#include <vector>
#include <algorithm>           // For swap
#include <limits>              // For input clearing

class PaymentSystem {
private:
    // ---- Data Structures ----
    BST customerBST;                                    // BST for customer storage
    PaymentQueue paymentQueue;                          // Queue for pending payments
    RollbackStack rollbackStack;                        // Stack for rollback
    FraudGraph fraudGraph;                              // Graph for fraud detection
    FileManager fileManager;                            // File I/O

    // ---- Hashing: O(1) transaction lookup ----
    unordered_map<int, Transaction> transactionMap;

    // ---- All transactions stored in a vector ----
    vector<Transaction> allTransactions;

    // ---- Auto-increment counters ----
    int nextCustomerID;
    int nextTransactionID;

    // ---- Fraud alert counter ----
    int fraudAlertCount;

    // ---- Authentication State ----
    int loggedInCustomerID;
    bool isAdminLoggedIn;

    // ============================================================
    // MERGE SORT IMPLEMENTATION (Custom - not using STL sort)
    // ============================================================

    void mergeByAmount(vector<Transaction>& arr, int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;

        vector<Transaction> leftArr(n1);
        vector<Transaction> rightArr(n2);

        for (int i = 0; i < n1; i++) leftArr[i] = arr[left + i];
        for (int j = 0; j < n2; j++) rightArr[j] = arr[mid + 1 + j];

        int i = 0, j = 0, k = left;
        while (i < n1 && j < n2) {
            if (leftArr[i].amount <= rightArr[j].amount) {
                arr[k] = leftArr[i];
                i++;
            } else {
                arr[k] = rightArr[j];
                j++;
            }
            k++;
        }
        while (i < n1) { arr[k] = leftArr[i]; i++; k++; }
        while (j < n2) { arr[k] = rightArr[j]; j++; k++; }
    }

    void mergeSortByAmount(vector<Transaction>& arr, int left, int right) {
        if (left < right) {
            int mid = left + (right - left) / 2;
            mergeSortByAmount(arr, left, mid);
            mergeSortByAmount(arr, mid + 1, right);
            mergeByAmount(arr, left, mid, right);
        }
    }

    void mergeByID(vector<Transaction>& arr, int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;

        vector<Transaction> leftArr(n1);
        vector<Transaction> rightArr(n2);

        for (int i = 0; i < n1; i++) leftArr[i] = arr[left + i];
        for (int j = 0; j < n2; j++) rightArr[j] = arr[mid + 1 + j];

        int i = 0, j = 0, k = left;
        while (i < n1 && j < n2) {
            if (leftArr[i].transactionID <= rightArr[j].transactionID) {
                arr[k] = leftArr[i];
                i++;
            } else {
                arr[k] = rightArr[j];
                j++;
            }
            k++;
        }
        while (i < n1) { arr[k] = leftArr[i]; i++; k++; }
        while (j < n2) { arr[k] = rightArr[j]; j++; k++; }
    }

    void mergeSortByID(vector<Transaction>& arr, int left, int right) {
        if (left < right) {
            int mid = left + (right - left) / 2;
            mergeSortByID(arr, left, mid);
            mergeSortByID(arr, mid + 1, right);
            mergeByID(arr, left, mid, right);
        }
    }

public:
    PaymentSystem() {
        nextCustomerID = 1001;
        nextTransactionID = 5001;
        fraudAlertCount = 0;
        loggedInCustomerID = -1;
        isAdminLoggedIn = false;

        loadData();
    }

    // ============================================================
    // CUSTOMER PORTAL METHODS
    // ============================================================

    void registerCustomer() {
        cout << "\n  ======== CUSTOMER REGISTRATION ========" << endl;
        string name, phone, password;
        double balance;

        cout << "  Enter Full Name: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, name);

        cout << "  Enter Phone Number: ";
        getline(cin, phone);

        cout << "  Enter Password: ";
        getline(cin, password);

        cout << "  Enter Initial Deposit (Rs.): ";
        cin >> balance;

        if (balance < 0) {
            cout << "  [!] Balance cannot be negative!" << endl;
            return;
        }

        Customer newCustomer(nextCustomerID, name, phone, password, balance);
        customerBST.insert(newCustomer);

        cout << "\n  [+] Registration Successful!" << endl;
        cout << "  [+] Your Customer ID is: " << nextCustomerID << " (Please remember this to login)" << endl;

        nextCustomerID++;
        saveData();
    }

    bool customerLogin() {
        cout << "\n  ======== CUSTOMER LOGIN ========" << endl;
        int id;
        string password;

        cout << "  Enter Customer ID: ";
        cin >> id;
        cout << "  Enter Password: ";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(cin, password);

        Customer* found = customerBST.search(id);
        if (found != nullptr && found->password == password) {
            loggedInCustomerID = id;
            cout << "  [+] Login Successful! Welcome, " << found->name << "!" << endl;
            return true;
        } else {
            cout << "  [!] Invalid Customer ID or Password!" << endl;
            return false;
        }
    }

    void customerLogout() {
        loggedInCustomerID = -1;
        cout << "  [+] Logged out successfully." << endl;
    }

    void customerDashboard() {
        int choice;
        while (loggedInCustomerID != -1) {
            Customer* currentUser = customerBST.search(loggedInCustomerID);
            if(currentUser == nullptr) {
                cout << "  [!] Error finding user profile." << endl;
                break;
            }

            cout << "\n  =================================" << endl;
            cout << "  CUSTOMER DASHBOARD" << endl;
            cout << "  Logged In User: " << currentUser->name << " (ID: " << currentUser->customerID << ")" << endl;
            cout << "  =================================" << endl;
            cout << "  1. View Profile" << endl;
            cout << "  2. Check Balance" << endl;
            cout << "  3. Send Money" << endl;
            cout << "  4. View My Transactions" << endl;
            cout << "  5. Logout" << endl;
            cout << "  =================================" << endl;
            cout << "  Enter choice: ";
            cin >> choice;

            if (cin.fail()) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            switch (choice) {
                case 1:
                    cout << "\n  --- My Profile ---" << endl;
                    cout << "  +--------+----------------------+--------------+----------------+" << endl;
                    cout << "  |   ID   | Name                 | Phone        | Balance        |" << endl;
                    cout << "  +--------+----------------------+--------------+----------------+" << endl;
                    currentUser->display();
                    cout << "  +--------+----------------------+--------------+----------------+" << endl;
                    break;
                case 2:
                    cout << "\n  --- Current Balance ---" << endl;
                    cout << "  Available Balance: Rs. " << fixed << setprecision(2) << currentUser->balance << endl;
                    break;
                case 3:
                    sendMoney();
                    break;
                case 4:
                    viewMyTransactions();
                    break;
                case 5:
                    customerLogout();
                    break;
                default:
                    cout << "  [!] Invalid choice." << endl;
            }
        }
    }

    void sendMoney() {
        cout << "\n  --- Send Money ---" << endl;
        int receiverID;
        double amount;

        cout << "  Enter Receiver ID: ";
        cin >> receiverID;

        if (receiverID == loggedInCustomerID) {
            cout << "  [!] You cannot send money to yourself!" << endl;
            return;
        }

        Customer* receiver = customerBST.search(receiverID);
        if (receiver == nullptr) {
            cout << "  [!] Receiver not found!" << endl;
            return;
        }

        cout << "  Enter Amount (Rs.): ";
        cin >> amount;

        if (amount <= 0) {
            cout << "  [!] Amount must be greater than 0!" << endl;
            return;
        }

        Customer* sender = customerBST.search(loggedInCustomerID);
        if (sender->balance < amount) {
            cout << "  [!] INSUFFICIENT BALANCE!" << endl;
            cout << "  [!] Transaction Failed." << endl;
            return;
        }

        // Fraud Rule 1
        if (amount > 50000) {
            cout << "\n  !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
            cout << "  !!   HIGH VALUE TRANSACTION ALERT          !!" << endl;
            cout << "  !!   Amount: Rs." << fixed << setprecision(2) << amount << "                !!" << endl;
            cout << "  !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
            fraudAlertCount++;
        }

        Transaction newTxn(nextTransactionID, loggedInCustomerID, receiverID, amount);
        paymentQueue.enqueue(newTxn);
        transactionMap[nextTransactionID] = newTxn;
        allTransactions.push_back(newTxn);

        cout << "  [+] Transaction Initiated!" << endl;
        cout << "  [+] Transaction ID: " << nextTransactionID << endl;
        cout << "  [+] Status: Pending (Added to queue for processing)" << endl;

        nextTransactionID++;
        saveData();
    }

    void viewMyTransactions() {
        cout << "\n  --- My Transactions ---" << endl;
        bool found = false;
        cout << "  +--------+----------+----------+-------------+--------------+" << endl;
        cout << "  | TxnID  | Sender   | Receiver | Amount      | Status       |" << endl;
        cout << "  +--------+----------+----------+-------------+--------------+" << endl;

        for (int i = 0; i < (int)allTransactions.size(); i++) {
            if (allTransactions[i].senderID == loggedInCustomerID || allTransactions[i].receiverID == loggedInCustomerID) {
                allTransactions[i].display();
                found = true;
            }
        }
        cout << "  +--------+----------+----------+-------------+--------------+" << endl;
        if (!found) {
            cout << "  [!] No transactions found for your account." << endl;
        }
    }


    // ============================================================
    // ADMIN PORTAL METHODS
    // ============================================================

    bool adminLogin() {
        cout << "\n  ======== ADMIN LOGIN ========" << endl;
        string username, password;
        cout << "  Username: ";
        cin >> username;
        cout << "  Password: ";
        cin >> password;

        if (username == "admin" && password == "admin123") {
            isAdminLoggedIn = true;
            cout << "  [+] Admin Login Successful!" << endl;
            return true;
        } else {
            cout << "  [!] Invalid Admin Credentials!" << endl;
            return false;
        }
    }

    void adminLogout() {
        isAdminLoggedIn = false;
        cout << "  [+] Admin logged out." << endl;
    }

    void adminDashboard() {
        int choice;
        while (isAdminLoggedIn) {
            cout << "\n  =================================" << endl;
            cout << "  ADMIN DASHBOARD" << endl;
            cout << "  =================================" << endl;
            cout << "  1.  View Customers" << endl;
            cout << "  2.  Search Customer (BST)" << endl;
            cout << "  3.  Delete Customer" << endl;
            cout << "  4.  Process Payments (Queue)" << endl;
            cout << "  5.  View Transactions" << endl;
            cout << "  6.  Search Transaction" << endl;
            cout << "  7.  Sort Transactions (Merge Sort)" << endl;
            cout << "  8.  Rollback Transaction (Stack)" << endl;
            cout << "  9.  Transaction Network Analysis (BFS)" << endl;
            cout << "  10. Fraud Chain Investigation (DFS)" << endl;
            cout << "  11. Fraud Detection (Cycle Detection)" << endl;
            cout << "  12. Analytics Dashboard" << endl;
            cout << "  13. Save Data" << endl;
            cout << "  14. Logout" << endl;
            cout << "  =================================" << endl;
            cout << "  Enter choice: ";
            cin >> choice;

            if (cin.fail()) {
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            switch (choice) {
                case 1: viewCustomers(); break;
                case 2: searchCustomer(); break;
                case 3: deleteCustomer(); break;
                case 4: processPayments(); break;
                case 5: viewTransactions(); break;
                case 6: searchTransaction(); break;
                case 7: sortTransactions(); break;
                case 8: rollbackTransaction(); break;
                case 9: performBFS(); break;
                case 10: performDFS(); break;
                case 11: detectFraud(); break;
                case 12: analyticsDashboard(); break;
                case 13: saveData(); cout << "  [+] Data saved." << endl; break;
                case 14: adminLogout(); break;
                default: cout << "  [!] Invalid choice." << endl;
            }
        }
    }

    // ------------------------------------------------------------
    // Admin Operations
    // ------------------------------------------------------------

    void viewCustomers() {
        cout << "\n  ======== ALL CUSTOMERS (BST Inorder Traversal) ========" << endl;
        customerBST.displayInorder();
        cout << "  Total Customers: " << customerBST.getCount() << endl;
    }

    void searchCustomer() {
        cout << "\n  ======== SEARCH CUSTOMER ========" << endl;
        int id;
        cout << "  Enter Customer ID to search: ";
        cin >> id;

        Customer* found = customerBST.search(id);
        if (found != nullptr) {
            cout << "\n  [+] Customer Found!" << endl;
            cout << "  +--------+----------------------+--------------+----------------+" << endl;
            cout << "  |   ID   | Name                 | Phone        | Balance        |" << endl;
            cout << "  +--------+----------------------+--------------+----------------+" << endl;
            found->display();
            cout << "  +--------+----------------------+--------------+----------------+" << endl;
        } else {
            cout << "  [!] Customer with ID " << id << " not found!" << endl;
        }
    }

    void deleteCustomer() {
        cout << "\n  ======== DELETE CUSTOMER ========" << endl;
        int id;
        cout << "  Enter Customer ID to delete: ";
        cin >> id;

        Customer* found = customerBST.search(id);
        if (found == nullptr) {
            cout << "  [!] Customer with ID " << id << " not found!" << endl;
            return;
        }

        cout << "  Customer to delete: " << found->name << endl;
        cout << "  Are you sure? (y/n): ";
        char confirm;
        cin >> confirm;

        if (confirm == 'y' || confirm == 'Y') {
            customerBST.deleteCustomer(id);
            saveData();
        }
    }

    void processPayments() {
        cout << "\n  ======== PROCESS PAYMENTS (QUEUE FIFO) ========" << endl;

        if (paymentQueue.isEmpty()) {
            cout << "  [!] No pending payments to process!" << endl;
            return;
        }

        int processedCount = 0;
        int failedCount = 0;

        while (!paymentQueue.isEmpty()) {
            Transaction txn = paymentQueue.dequeue();
            cout << "\n  Processing Transaction " << txn.transactionID << "..." << endl;

            Customer* sender = customerBST.search(txn.senderID);
            Customer* receiver = customerBST.search(txn.receiverID);

            if (sender == nullptr || receiver == nullptr) {
                cout << "  [!] Sender or Receiver not found!" << endl;
                txn.status = "Failed";
                updateTransactionStatus(txn.transactionID, "Failed");
                failedCount++;
                continue;
            }

            if (sender->balance < txn.amount) {
                cout << "  [!] INSUFFICIENT BALANCE for TxnID " << txn.transactionID << "!" << endl;
                txn.status = "Failed";
                updateTransactionStatus(txn.transactionID, "Failed");
                failedCount++;
                continue;
            }

            sender->balance -= txn.amount;
            receiver->balance += txn.amount;

            txn.status = "Success";
            updateTransactionStatus(txn.transactionID, "Success");

            rollbackStack.push(txn);
            fraudGraph.addEdge(txn.senderID, txn.receiverID);

            cout << "  [+] Transaction " << txn.transactionID << " - SUCCESS!" << endl;
            processedCount++;
        }

        cout << "\n  ======== PROCESSING COMPLETE ========" << endl;
        cout << "  Successful: " << processedCount << endl;
        cout << "  Failed: " << failedCount << endl;
        saveData();
    }

    void viewTransactions() {
        cout << "\n  ======== ALL TRANSACTIONS ========" << endl;
        if (allTransactions.empty()) {
            cout << "  [!] No transactions in the system." << endl;
            return;
        }

        cout << "  +--------+----------+----------+-------------+--------------+" << endl;
        cout << "  | TxnID  | Sender   | Receiver | Amount      | Status       |" << endl;
        cout << "  +--------+----------+----------+-------------+--------------+" << endl;
        for (int i = 0; i < (int)allTransactions.size(); i++) {
            allTransactions[i].display();
        }
        cout << "  +--------+----------+----------+-------------+--------------+" << endl;
        cout << "  Total Transactions: " << allTransactions.size() << endl;
    }

    // MAIN TRANSACTION SEARCH EXPOSED TO ADMIN (Hash Search)
    void searchTransaction() {
        cout << "\n  ======== SEARCH TRANSACTION ========" << endl;
        int searchID;
        cout << "  Enter Transaction ID to search: ";
        cin >> searchID;

        if (transactionMap.find(searchID) != transactionMap.end()) {
            cout << "  [+] FOUND in O(1) time using Hash Map!" << endl;
            cout << "  +--------+----------+----------+-------------+--------------+" << endl;
            transactionMap[searchID].display();
            cout << "  +--------+----------+----------+-------------+--------------+" << endl;
        } else {
            cout << "  [!] Transaction ID " << searchID << " NOT FOUND." << endl;
        }
    }

    // DSA DEMONSTRATION FUNCTIONS (Kept internal for Viva)
    void linearSearchTransaction(int searchID) {
        for (int i = 0; i < (int)allTransactions.size(); i++) {
            if (allTransactions[i].transactionID == searchID) return;
        }
    }
    void binarySearchTransaction(int searchID) {
        vector<Transaction> sorted = allTransactions;
        mergeSortByID(sorted, 0, sorted.size() - 1);
        int low = 0, high = sorted.size() - 1;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (sorted[mid].transactionID == searchID) return;
            else if (sorted[mid].transactionID < searchID) low = mid + 1;
            else high = mid - 1;
        }
    }

    void sortTransactions() {
        cout << "\n  ======== SORT TRANSACTIONS ========" << endl;
        if (allTransactions.empty()) {
            cout << "  [!] No transactions to sort." << endl;
            return;
        }

        cout << "  Sort by:" << endl;
        cout << "  1. Transaction Amount (ascending)" << endl;
        cout << "  2. Transaction ID (ascending)" << endl;
        cout << "  Enter choice: ";
        int choice;
        cin >> choice;

        cout << "\n  Using Custom Merge Sort algorithm (O(n log n))..." << endl;
        if (choice == 1) {
            mergeSortByAmount(allTransactions, 0, allTransactions.size() - 1);
            cout << "  [+] Sorted by Amount!" << endl;
        } else if (choice == 2) {
            mergeSortByID(allTransactions, 0, allTransactions.size() - 1);
            cout << "  [+] Sorted by Transaction ID!" << endl;
        } else {
            cout << "  [!] Invalid choice!" << endl;
            return;
        }

        viewTransactions();
    }

    void rollbackTransaction() {
        cout << "\n  ======== ROLLBACK TRANSACTION ========" << endl;
        if (rollbackStack.isEmpty()) {
            cout << "  [!] No transactions available for rollback!" << endl;
            return;
        }

        cout << "  Transaction to rollback:" << endl;
        rollbackStack.peek().displayCompact();

        cout << "  Are you sure? (y/n): ";
        char confirm;
        cin >> confirm;

        if (confirm != 'y' && confirm != 'Y') return;

        Transaction txn = rollbackStack.pop();

        Customer* sender = customerBST.search(txn.senderID);
        if (sender != nullptr) {
            sender->balance += txn.amount;
            cout << "  [+] Restored Rs." << fixed << setprecision(2) << txn.amount << " to sender (ID: " << txn.senderID << ")" << endl;
        }

        Customer* receiver = customerBST.search(txn.receiverID);
        if (receiver != nullptr) {
            receiver->balance -= txn.amount;
            cout << "  [+] Deducted Rs." << fixed << setprecision(2) << txn.amount << " from receiver (ID: " << txn.receiverID << ")" << endl;
        }

        txn.status = "Rolled Back";
        updateTransactionStatus(txn.transactionID, "Rolled Back");
        fraudGraph.removeEdge(txn.senderID, txn.receiverID);

        cout << "\n  [+] Transaction " << txn.transactionID << " has been ROLLED BACK successfully!" << endl;
        saveData();
    }

    void performBFS() {
        if (fraudGraph.isEmpty()) {
            cout << "  [!] Transaction graph is empty." << endl;
            return;
        }
        fraudGraph.displayGraph();
        int startNode;
        cout << "\n  Enter starting Customer ID for Network Analysis: ";
        cin >> startNode;
        fraudGraph.bfsTraversal(startNode);
    }

    void performDFS() {
        if (fraudGraph.isEmpty()) {
            cout << "  [!] Transaction graph is empty." << endl;
            return;
        }
        fraudGraph.displayGraph();
        int startNode;
        cout << "\n  Enter starting Customer ID for Investigation: ";
        cin >> startNode;
        fraudGraph.dfsTraversal(startNode);
    }

    void detectFraud() {
        cout << "\n  ======================================================" << endl;
        cout << "  |           FRAUD DETECTION SYSTEM                   |" << endl;
        cout << "  ======================================================" << endl;
        fraudGraph.displayGraph();
        cout << "\n  Running cycle detection (DFS-based 3-color algorithm)..." << endl;

        if (fraudGraph.detectCycle()) {
            cout << "\n  !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
            cout << "  !!       POTENTIAL FRAUD DETECTED                !!" << endl;
            cout << "  !!   Circular money flow detected in the         !!" << endl;
            cout << "  !!   transaction graph.                          !!" << endl;
            cout << "  !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!" << endl;
            fraudAlertCount++;
        } else {
            cout << "\n  [+] No fraudulent circular money flow found." << endl;
        }

        cout << "\n  --- High Value Transaction Check ---" << endl;
        int highValueCount = 0;
        for (int i = 0; i < (int)allTransactions.size(); i++) {
            if (allTransactions[i].amount > 50000) {
                cout << "  [!] HIGH VALUE: ";
                allTransactions[i].displayCompact();
                highValueCount++;
            }
        }
        if (highValueCount == 0) cout << "  [+] No high-value transactions found." << endl;

        cout << "\n  Total Fraud Alerts This Session: " << fraudAlertCount << endl;
    }

    void analyticsDashboard() {
        cout << "\n  ======================================================" << endl;
        cout << "  |          ANALYTICS DASHBOARD                       |" << endl;
        cout << "  ======================================================" << endl;

        int pending = 0, successful = 0, failed = 0, rolledBack = 0;
        double totalVolume = 0.0;

        for (int i = 0; i < (int)allTransactions.size(); i++) {
            if (allTransactions[i].status == "Pending") pending++;
            else if (allTransactions[i].status == "Success") successful++;
            else if (allTransactions[i].status == "Failed") failed++;
            else if (allTransactions[i].status == "Rolled Back") rolledBack++;
            totalVolume += allTransactions[i].amount;
        }
        pending += paymentQueue.getSize();

        cout << "  +----------------------------------------------+" << endl;
        cout << "  |  Metric                    |  Value           |" << endl;
        cout << "  +----------------------------------------------+" << endl;
        cout << "  |  Total Customers           |  " << setw(16) << left << customerBST.getCount() << " |" << endl;
        cout << "  |  Total Transactions        |  " << setw(16) << allTransactions.size() << " |" << endl;
        cout << "  |  Total Transaction Volume  |  Rs." << setw(12) << right << fixed << setprecision(2) << totalVolume << left << " |" << endl;
        cout << "  |  Pending Transactions      |  " << setw(16) << pending << " |" << endl;
        cout << "  |  Successful Transactions   |  " << setw(16) << successful << " |" << endl;
        cout << "  |  Failed Transactions       |  " << setw(16) << failed << " |" << endl;
        cout << "  |  Rolled Back Transactions  |  " << setw(16) << rolledBack << " |" << endl;
        cout << "  |  Fraud Alerts              |  " << setw(16) << fraudAlertCount << " |" << endl;
        cout << "  +----------------------------------------------+" << endl;
    }

    // ============================================================
    // DATA PERSISTENCE
    // ============================================================

    void saveData() {
        vector<Customer> customers = customerBST.getAllCustomers();
        fileManager.saveCustomers(customers);
        fileManager.saveTransactions(allTransactions);
    }

    void loadData() {
        vector<Customer> customers = fileManager.loadCustomers();
        for (int i = 0; i < (int)customers.size(); i++) {
            customerBST.insert(customers[i]);
            if (customers[i].customerID >= nextCustomerID) {
                nextCustomerID = customers[i].customerID + 1;
            }
        }

        allTransactions = fileManager.loadTransactions();
        for (int i = 0; i < (int)allTransactions.size(); i++) {
            Transaction& txn = allTransactions[i];
            transactionMap[txn.transactionID] = txn;
            if (txn.transactionID >= nextTransactionID) {
                nextTransactionID = txn.transactionID + 1;
            }
            if (txn.status == "Success") {
                fraudGraph.addEdge(txn.senderID, txn.receiverID);
                rollbackStack.push(txn);
            }
            if (txn.status == "Pending") {
                 paymentQueue.enqueue(txn); // Repopulate queue on restart
            }
        }
    }

    void updateTransactionStatus(int txnID, string newStatus) {
        for (int i = 0; i < (int)allTransactions.size(); i++) {
            if (allTransactions[i].transactionID == txnID) {
                allTransactions[i].status = newStatus;
                break;
            }
        }
        if (transactionMap.find(txnID) != transactionMap.end()) {
            transactionMap[txnID].status = newStatus;
        }
    }
};
