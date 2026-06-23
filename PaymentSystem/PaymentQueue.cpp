// ============================================================
// PaymentQueue.cpp
// Queue implementation for pending payment requests
//
// DSA Concept: Queue (FIFO - First In First Out)
// - New payment requests are added to the back (enqueue)
// - Payments are processed from the front (dequeue)
// - Implements a linked-list based queue
//
// Time Complexities:
//   Enqueue:  O(1) - Add to rear
//   Dequeue:  O(1) - Remove from front
//   Display:  O(n) - Traverse all elements
//   isEmpty:  O(1) - Check front pointer
// ============================================================

#pragma once

#include <iostream>
#include "Transaction.cpp"

using namespace std;

// ============================================================
// QueueNode Structure
// Each node holds a Transaction and a pointer to the next node
// ============================================================
struct QueueNode {
    Transaction data;    // The pending transaction
    QueueNode* next;     // Pointer to the next node in queue

    QueueNode(Transaction t) {
        data = t;
        next = nullptr;
    }
};

// ============================================================
// PaymentQueue Class
// Manages pending payment requests using FIFO principle
//
// How it works:
//   1. When a user creates a transaction, it goes into the queue
//   2. When "Process Payments" is selected, transactions are
//      dequeued one by one from the front
//   3. Each dequeued transaction is validated and processed
// ============================================================
class PaymentQueue {
private:
    QueueNode* front;   // Points to the first element (processed next)
    QueueNode* rear;    // Points to the last element (most recently added)
    int size;           // Number of elements currently in the queue

public:
    // Constructor: Initialize an empty queue
    PaymentQueue() {
        front = nullptr;
        rear = nullptr;
        size = 0;
    }

    // --------------------------------------------------------
    // Enqueue: Add a new transaction to the back of the queue
    //
    // Algorithm:
    //   1. Create a new node with the transaction
    //   2. If queue is empty, both front and rear point to it
    //   3. Otherwise, link after rear and update rear
    //
    // Time Complexity: O(1)
    // --------------------------------------------------------
    void enqueue(Transaction txn) {
        QueueNode* newNode = new QueueNode(txn);

        if (rear == nullptr) {
            // Queue is empty
            front = newNode;
            rear = newNode;
        }
        else {
            rear->next = newNode;
            rear = newNode;
        }

        size++;
        cout << "  [+] Transaction " << txn.transactionID
             << " added to payment queue." << endl;
    }

    // --------------------------------------------------------
    // Dequeue: Remove and return the front transaction
    //
    // Algorithm:
    //   1. If queue is empty, return empty transaction
    //   2. Save front data, move front to next
    //   3. If queue becomes empty, reset rear to nullptr
    //   4. Delete old front node
    //
    // Time Complexity: O(1)
    // --------------------------------------------------------
    Transaction dequeue() {
        if (front == nullptr) {
            cout << "  [!] Payment queue is empty!" << endl;
            return Transaction();
        }

        QueueNode* temp = front;
        Transaction txn = temp->data;
        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
        size--;
        return txn;
    }

    // Display all pending transactions in the queue
    void display() {
        if (front == nullptr) {
            cout << "  [!] No pending payments in queue." << endl;
            return;
        }

        cout << "\n  =============== PENDING PAYMENT QUEUE ===============" << endl;
        cout << "  (Front of queue -> processed first)" << endl;
        cout << "  ----------------------------------------------------" << endl;

        QueueNode* current = front;
        int position = 1;

        while (current != nullptr) {
            cout << "  [" << position << "] ";
            current->data.displayCompact();
            current = current->next;
            position++;
        }

        cout << "  ----------------------------------------------------" << endl;
        cout << "  Total pending payments: " << size << endl;
    }

    // Check if the queue is empty
    bool isEmpty() {
        return front == nullptr;
    }

    // Get the number of pending payments
    int getSize() {
        return size;
    }
};
