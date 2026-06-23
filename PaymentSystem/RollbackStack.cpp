
// ============================================================
// RollbackStack.cpp
// Stack implementation for transaction rollback (undo)
//
// DSA Concept: Stack (LIFO - Last In First Out)
// - Successfully processed transactions are pushed onto stack
// - Rollback pops the most recent transaction and reverses it
//
// Time Complexities:
//   Push:     O(1)
//   Pop:      O(1)
//   Peek:     O(1)
//   Display:  O(n)
//   isEmpty:  O(1)
// ============================================================

#pragma once

#include "Transaction.cpp"
#include <iostream>

using namespace std;

// Transaction.cpp is already included via PaymentQueue.cpp
// #pragma once in Transaction.cpp prevents double inclusion

// ============================================================
// StackNode Structure
// Each node holds a Transaction and pointer to node below
// ============================================================
struct StackNode {
  Transaction data; // The processed transaction
  StackNode *next;  // Pointer to the node below in stack

  StackNode(Transaction t) {
    data = t;
    next = nullptr;
  }
};

// ============================================================
// RollbackStack Class
// Manages transaction history for undo/rollback functionality
//
// How it works:
//   1. Successful transaction -> push onto stack
//   2. Rollback -> pop from stack and reverse effects
//   3. LIFO ensures most recent transaction is undone first
// ============================================================
class RollbackStack {
private:
  StackNode *top; // Points to the top of the stack
  int size;       // Number of elements in the stack

public:
  // Constructor: Initialize an empty stack
  RollbackStack() {
    top = nullptr;
    size = 0;
  }

  // --------------------------------------------------------
  // Push: Add a processed transaction to the top
  //
  // Algorithm:
  //   1. Create new node
  //   2. Point new node's next to current top
  //   3. Update top to new node
  //
  // Time Complexity: O(1)
  // --------------------------------------------------------
  void push(Transaction txn) {
    StackNode *newNode = new StackNode(txn);
    newNode->next = top;
    top = newNode;
    size++;
  }

  // --------------------------------------------------------
  // Pop: Remove and return the top transaction
  //
  // Algorithm:
  //   1. If empty, return default transaction
  //   2. Save top's data, move top to next
  //   3. Delete old top, return data
  //
  // Time Complexity: O(1)
  // --------------------------------------------------------
  Transaction pop() {
    if (top == nullptr) {
      cout << "  [!] Rollback stack is empty! No transactions to undo." << endl;
      return Transaction();
    }

    StackNode *temp = top;
    Transaction txn = temp->data;
    top = top->next;
    delete temp;
    size--;
    return txn;
  }

  // View the top transaction without removing it
  Transaction peek() {
    if (top == nullptr) {
      return Transaction();
    }
    return top->data;
  }

  // Display all transactions in the rollback stack
  void display() {
    if (top == nullptr) {
      cout << "  [!] Rollback stack is empty." << endl;
      return;
    }

    cout << "\n  =============== ROLLBACK STACK ===============" << endl;
    cout << "  (Top -> rolled back first)" << endl;
    cout << "  ----------------------------------------------" << endl;

    StackNode *current = top;
    int position = 1;

    while (current != nullptr) {
      cout << "  [" << position << "] ";
      current->data.displayCompact();
      current = current->next;
      position++;
    }

    cout << "  ----------------------------------------------" << endl;
    cout << "  Total in stack: " << size << endl;
  }

  bool isEmpty() { return top == nullptr; }

  int getSize() { return size; }
};
