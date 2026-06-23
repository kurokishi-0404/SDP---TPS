// ============================================================
// main.cpp
// Entry point for the Smart Digital Payment System
//
// This file contains ONLY:
//   - The main() function
//   - The top-level Authentication Portal
// ============================================================

#include "PaymentSystem.cpp"
#include <limits>

void displayPortalMenu() {
  cout << "\n  =====================================================" << endl;
  cout << "  |                                                   |" << endl;
  cout << "  |     SMART DIGITAL PAYMENT & TRANSACTION SYSTEM    |" << endl;
  cout << "  |                                                   |" << endl;
  cout << "  =====================================================" << endl;
  cout << "  |  1. Customer Login                                |" << endl;
  cout << "  |  2. Customer Registration                         |" << endl;
  cout << "  |  3. Admin Login                                   |" << endl;
  cout << "  |  4. Exit System                                   |" << endl;
  cout << "  =====================================================" << endl;
  cout << "  Enter your choice: ";
}

int main() {
  PaymentSystem system;
  int choice;

  cout << "\n  Welcome to the Smart Digital Payment System!" << endl;

  while (true) {
    displayPortalMenu();
    cin >> choice;

    if (cin.fail()) {
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      cout << "  [!] Invalid input! Please enter a number (1-4)." << endl;
      continue;
    }

    switch (choice) {
    case 1:
      if (system.customerLogin()) {
        system.customerDashboard();
      }
      break;

    case 2:
      system.registerCustomer();
      break;

    case 3:
      if (system.adminLogin()) {
        system.adminDashboard();
      }
      break;

    case 4:
      system.saveData();
      cout << "\n  ====================================================="
           << endl;
      cout << "  |  Thank you for using the Payment System!           |"
           << endl;
      cout << "  |  All data has been saved. Goodbye!                 |"
           << endl;
      cout << "  =====================================================" << endl;
      return 0;

    default:
      cout << "  [!] Invalid choice! Please enter 1-4." << endl;
    }
  }

  return 0;
}
