// ============================================================
// Customer.cpp
// Defines the Customer class for the Payment System
// Each customer has an ID, name, phone number, password, and balance
// ============================================================

#pragma once  // Prevents this file from being included multiple times

#include <iostream>
#include <string>
#include <iomanip>  // For formatted output (setw, setprecision)

using namespace std;

// ============================================================
// Customer Class
// Represents a user in the digital payment system
// Stored in a Binary Search Tree (BST) sorted by customerID
// ============================================================
class Customer {
public:
    int customerID;       // Unique identifier for the customer
    string name;          // Full name of the customer
    string phone;         // 10-digit phone number
    string password;      // Password for authentication
    double balance;       // Current account balance in Rupees

    // Default Constructor
    // Initializes all fields to default values
    Customer() {
        customerID = 0;
        name = "";
        phone = "";
        password = "";
        balance = 0.0;
    }

    // Parameterized Constructor
    // Creates a customer with given details
    Customer(int id, string n, string p, string pass, double b) {
        customerID = id;
        name = n;
        phone = p;
        password = pass;
        balance = b;
    }

    // Display customer details in a formatted table row (Password hidden)
    void display() {
        cout << "  | " << setw(6) << customerID
             << " | " << setw(20) << left << name
             << " | " << setw(12) << phone
             << " | Rs. " << setw(10) << right << fixed << setprecision(2) << balance
             << " |" << endl;
    }

    // Display customer details in a single compact line (Password hidden)
    void displayCompact() {
        cout << "  [ID: " << customerID << "] " << name
             << " | Phone: " << phone
             << " | Balance: Rs." << fixed << setprecision(2) << balance << endl;
    }
};
