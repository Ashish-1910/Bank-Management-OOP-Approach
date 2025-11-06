Bank Management: An Object-Oriented Approach

This is a console-based Bank Management System written in modern C++. It provides a simulation of core banking operations, allowing users to create different types of accounts, deposit funds, withdraw money, and transfer funds between accounts.

The primary goal of this project is to demonstrate a clean, object-oriented design using key C++ features like polymorphism, smart pointers, and custom exception handling.

Key Features

Object-Oriented Design: Uses Inheritance (an abstract Account base class) and Polymorphism (a virtual withdraw() method).

Multiple Account Types: Includes SavingsAccount, CheckingAccount (with overdraft), and StudentAccount.

Modern C++: Manages all accounts using std::unique_ptr for automatic memory management (RAII) and std::unordered_map for fast O(1) average-case lookups.

Robust Error Handling: Implements a custom exception hierarchy (InsufficientFundsException, AccountNotFoundException, InvalidAmountException) to handle all runtime errors gracefully.

Interactive UI: A simple and user-friendly console menu for all operations.

Code Architecture

The design is centered around a few key class types:

Account (Abstract Base Class): This class defines the common interface for all account types. It holds shared data (accountNumber, ownerName, balance) and provides a pure virtual function withdraw(double amount) = 0, forcing derived classes to implement their own logic.

SavingsAccount, CheckingAccount, StudentAccount (Derived Classes): These classes inherit from Account and provide their own specific implementations of the withdraw() method. For example, CheckingAccount's logic includes an overdraftLimit, while the others do not.

Bank (Manager Class): This class acts as the main controller. It holds all account objects in an std::unordered_map<std::string, std::unique_ptr<Account>>. This structure allows for fast account lookups by accountNumber and automatic memory management via smart pointers.

BankException (Exception Hierarchy): A custom exception hierarchy (inheriting from std::exception) is used to handle specific errors like "account not found" or "insufficient funds" in a clean, structured way.

How to Compile and Run

This project is written in standard C++ and has no external dependencies.

Get the code:

git clone [your-repo-url]
cd [your-repo-name]


Compile:
You will need a C++ compiler that supports at least the C++11 standard (for smart pointers, override, etc.).

# On Linux/macOS with g++
g++ -std=c++17 -o bank_system main.cpp

# On Windows with MSVC (from a developer command prompt)
cl /EHsc /std:c++17 main.cpp /Fe:bank_system.exe


(Note: Assuming your code is in a single main.cpp file)

Run:

# On Linux/macOS
./bank_system

# On Windows
.\bank_system.exe


Usage Example

Upon running, you will be presented with the main menu. The system comes pre-loaded with three accounts.

Welcome! 3 accounts pre-loaded.

=========================================
          MAIN MENU - C++ BANK
=========================================
  1. Create a New Account
  2. Deposit Funds
  3. Withdraw Funds
  4. Transfer Funds
  5. View Account Details
  6. Display All Accounts
  0. Exit
-----------------------------------------
Enter your choice (0-6): 1

--- Create New Account ---
  1. Savings Account
  2. Checking Account
  3. Student Account
Enter account type (1-3): 2
Enter new account number: C-2002
Enter owner's name: David
Enter initial deposit amount: 1000
Enter overdraft limit: 500
Successfully created new account!
Account Number: C-2002
Owner:          David
Balance:        $1000
Type:           Checking Account
Overdraft Limit: $500

=========================================
          MAIN MENU - C++ BANK
...
Enter your choice (0-6): 3

--- Withdraw Funds ---
Enter account number to withdraw from: C-2002
Enter amount to withdraw: 1200
Withdrawal successful.
New balance: $-200

=========================================
          MAIN MENU - C++ BANK
...
Enter your choice (0-6): 3

--- Withdraw Funds ---
Enter account number to withdraw from: C-2002
Enter amount to withdraw: 400
Error: Insufficient funds in account C-2002. Balance: $300.000000, Attempted: $400.000000

=========================================
          MAIN MENU - C++ BANK
...
Enter your choice (0-6): 0
Thank you for using C++ Bank. Goodbye!


Future Scope

This project serves as a strong foundation. Future enhancements could include:

Database Integration: Connect the system to a database (like SQLite or MySQL) for persistent data storage.

GUI: Build a graphical user interface using a framework like Qt.

User Authentication: Add a secure login system for customers and bank administrators.

Client-Server Model: Refactor the application into a client-server architecture to allow for networked access.
