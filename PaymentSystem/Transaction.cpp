// ============================================================
// Transaction.cpp
// Defines the Transaction class for the Payment System
// Each transaction records a payment between two customers
// ============================================================

#pragma once  // Prevents multiple inclusion

#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>    // For generating timestamps

using namespace std;

// ============================================================
// Transaction Class
// Represents a single payment/transaction in the system
//
// Transaction Status can be:
//   "Pending"     - Created but not yet processed
//   "Success"     - Processed successfully
//   "Failed"      - Processing failed (insufficient balance, etc.)
//   "Rolled Back" - Was successful but later reversed
// ============================================================
class Transaction {
public:
    int transactionID;    // Unique identifier for the transaction
    int senderID;         // Customer ID of the sender (payer)
    int receiverID;       // Customer ID of the receiver (payee)
    double amount;        // Transaction amount in Rupees
    string status;        // Current status of the transaction
    string timestamp;     // Date and time when transaction was created

    // Default Constructor
    Transaction() {
        transactionID = 0;
        senderID = 0;
        receiverID = 0;
        amount = 0.0;
        status = "Pending";
        timestamp = getCurrentTime();
    }

    // Parameterized Constructor
    // Creates a transaction with given sender, receiver, and amount
    Transaction(int tid, int sid, int rid, double amt) {
        transactionID = tid;
        senderID = sid;
        receiverID = rid;
        amount = amt;
        status = "Pending";
        timestamp = getCurrentTime();
    }

    // Full Constructor (used when loading from file)
    Transaction(int tid, int sid, int rid, double amt, string stat, string ts) {
        transactionID = tid;
        senderID = sid;
        receiverID = rid;
        amount = amt;
        status = stat;
        timestamp = ts;
    }

    // Get current date and time as a readable string
    string getCurrentTime() {
        time_t now = time(0);           // Get current time
        string timeStr = ctime(&now);   // Convert to readable string
        // Remove trailing newline that ctime adds
        if (!timeStr.empty() && timeStr.back() == '\n') {
            timeStr.pop_back();
        }
        return timeStr;
    }

    // Display transaction details in a formatted table row
    void display() {
        cout << "  | " << setw(6) << transactionID
             << " | " << setw(8) << senderID
             << " | " << setw(8) << receiverID
             << " | Rs." << setw(10) << right << fixed << setprecision(2) << amount
             << " | " << setw(12) << left << status
             << " |" << endl;
    }

    // Display transaction in compact single-line format
    void displayCompact() {
        cout << "  [TxnID: " << transactionID << "] "
             << senderID << " -> " << receiverID
             << " | Rs." << fixed << setprecision(2) << amount
             << " | " << status << endl;
    }
};
