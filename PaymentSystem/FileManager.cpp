// ============================================================
// FileManager.cpp
// Handles file I/O for persistent data storage
//
// Uses fstream to read/write:
//   customers.txt   - All customer data
//   transactions.txt - All transaction data
//
// File Format (pipe-delimited):
//   customers.txt:    ID|Name|Phone|Password|Balance
//   transactions.txt: ID|SenderID|ReceiverID|Amount|Status|Timestamp
//
// Data persists between program runs (saved on exit,
// loaded on startup automatically)
// ============================================================

#pragma once

#include <iostream>
#include <fstream>    // For file I/O (ifstream, ofstream)
#include <sstream>    // For parsing strings (stringstream)
#include <vector>
#include <string>

#include "Customer.cpp"
#include "Transaction.cpp"

using namespace std;

// Customer.cpp and Transaction.cpp already included via other files
// #pragma once prevents double inclusion

// ============================================================
// FileManager Class
// Responsible for saving and loading all system data
// ============================================================
class FileManager {
public:
    // File names for data storage
    string customerFile;
    string transactionFile;

    // Constructor: Set default file names
    FileManager() {
        customerFile = "customers.txt";
        transactionFile = "transactions.txt";
    }

    // Constructor with custom file paths
    FileManager(string custFile, string txnFile) {
        customerFile = custFile;
        transactionFile = txnFile;
    }

    // --------------------------------------------------------
    // Save all customers to customers.txt
    //
    // Format per line: ID|Name|Phone|Password|Balance
    // Uses ofstream for output file stream
    //
    // Time Complexity: O(n) where n = number of customers
    // --------------------------------------------------------
    void saveCustomers(vector<Customer>& customers) {
        ofstream file(customerFile);  // Open file for writing

        if (!file.is_open()) {
            cout << "  [!] Error: Could not open " << customerFile
                 << " for writing!" << endl;
            return;
        }

        // Write each customer on a separate line
        for (int i = 0; i < (int)customers.size(); i++) {
            file << customers[i].customerID << "|"
                 << customers[i].name << "|"
                 << customers[i].phone << "|"
                 << customers[i].password << "|"
                 << customers[i].balance << endl;
        }

        file.close();
        // cout << "  [+] " << customers.size() << " customers saved to " << customerFile << endl;
    }

    // --------------------------------------------------------
    // Load all customers from customers.txt
    //
    // Reads pipe-delimited lines and creates Customer objects
    // Uses ifstream for input file stream
    // Uses getline with '|' delimiter for parsing
    //
    // Time Complexity: O(n)
    // --------------------------------------------------------
    vector<Customer> loadCustomers() {
        vector<Customer> customers;
        ifstream file(customerFile);  // Open file for reading

        if (!file.is_open()) {
            // File doesn't exist yet - that's okay on first run
            return customers;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;  // Skip empty lines

            // Parse pipe-delimited fields
            stringstream ss(line);
            string idStr, name, phone, password, balStr;

            getline(ss, idStr, '|');
            getline(ss, name, '|');
            getline(ss, phone, '|');
            getline(ss, password, '|');
            getline(ss, balStr, '|');

            // Convert strings to appropriate types
            int id = stoi(idStr);
            double balance = stod(balStr);

            // Create and store Customer object
            customers.push_back(Customer(id, name, phone, password, balance));
        }

        file.close();
        // cout << "  [+] " << customers.size() << " customers loaded from " << customerFile << endl;

        return customers;
    }

    // --------------------------------------------------------
    // Save all transactions to transactions.txt
    //
    // Format per line: ID|SenderID|ReceiverID|Amount|Status|Timestamp
    //
    // Time Complexity: O(n)
    // --------------------------------------------------------
    void saveTransactions(vector<Transaction>& transactions) {
        ofstream file(transactionFile);

        if (!file.is_open()) {
            cout << "  [!] Error: Could not open " << transactionFile
                 << " for writing!" << endl;
            return;
        }

        for (int i = 0; i < (int)transactions.size(); i++) {
            file << transactions[i].transactionID << "|"
                 << transactions[i].senderID << "|"
                 << transactions[i].receiverID << "|"
                 << transactions[i].amount << "|"
                 << transactions[i].status << "|"
                 << transactions[i].timestamp << endl;
        }

        file.close();
        // cout << "  [+] " << transactions.size() << " transactions saved to " << transactionFile << endl;
    }

    // --------------------------------------------------------
    // Load all transactions from transactions.txt
    //
    // Reads pipe-delimited lines and creates Transaction objects
    //
    // Time Complexity: O(n)
    // --------------------------------------------------------
    vector<Transaction> loadTransactions() {
        vector<Transaction> transactions;
        ifstream file(transactionFile);

        if (!file.is_open()) {
            return transactions;
        }

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string tidStr, sidStr, ridStr, amtStr, status, timestamp;

            getline(ss, tidStr, '|');
            getline(ss, sidStr, '|');
            getline(ss, ridStr, '|');
            getline(ss, amtStr, '|');
            getline(ss, status, '|');
            getline(ss, timestamp);  // Timestamp is the rest of the line

            int tid = stoi(tidStr);
            int sid = stoi(sidStr);
            int rid = stoi(ridStr);
            double amt = stod(amtStr);

            transactions.push_back(Transaction(tid, sid, rid, amt, status, timestamp));
        }

        file.close();
        // cout << "  [+] " << transactions.size() << " transactions loaded from " << transactionFile << endl;

        return transactions;
    }
};
