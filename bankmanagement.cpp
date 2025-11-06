#include <iostream>      // For std::cout, std::cerr, std::cin
#include <string>        // For std::string
#include <stdexcept>     // For std::exception
#include <unordered_map> // For std::unordered_map
#include <memory>        // For std::unique_ptr, std::make_unique
#include <utility>       // For std::move
#include <limits>        // For std::numeric_limits
#include <ios>           // For std::streamsize

// =======================================
// 1. Content from BankExceptions.h
// =======================================

// A base exception for our bank
class BankException : public std::exception {
protected:
    std::string msg;
public:
    explicit BankException(const std::string& message) : msg(message) {}
    virtual const char* what() const noexcept override {
        return msg.c_str();
    }
};

// Specific exception for when funds are not sufficient
class InsufficientFundsException : public BankException {
public:
    InsufficientFundsException(const std::string& accNum, double balance, double withdrawAmount)
        : BankException("Insufficient funds in account " + accNum +
                        ". Balance: $" + std::to_string(balance) +
                        ", Attempted: $" + std::to_string(withdrawAmount)) {}
};

// Specific exception for invalid (e.g., negative) amounts
class InvalidAmountException : public BankException {
public:
    explicit InvalidAmountException(const std::string& message = "Invalid transaction amount")
        : BankException(message) {}
};

// Specific exception for when an account number doesn't exist
class AccountNotFoundException : public BankException {
public:
    explicit AccountNotFoundException(const std::string& accNum)
        : BankException("Account not found: " + accNum) {}
};


// =======================================
// 2. Content from Account.h
// =======================================

class Account {
protected:
    std::string accountNumber;
    std::string ownerName;
    double balance;

public:
    // Constructor
    Account(std::string accNum, std::string owner, double initialBalance)
        : accountNumber(accNum), ownerName(owner), balance(initialBalance) {
        if (initialBalance < 0) {
            throw InvalidAmountException("Initial balance cannot be negative.");
        }
    }

    // Virtual destructor
    virtual ~Account() {}

    // Common functions
    virtual void deposit(double amount) {
        if (amount <= 0) {
            throw InvalidAmountException("Deposit amount must be positive.");
        }
        balance += amount;
    }

    // Pure virtual function - must be implemented by derived classes
    virtual void withdraw(double amount) = 0;

    // Virtual function that can be overridden
    virtual void displayDetails() const {
        std::cout << "Account Number: " << accountNumber << "\n"
                  << "Owner:          " << ownerName << "\n"
                  << "Balance:        $" << balance << "\n";
    }

    // Getters
    double getBalance() const {
        return balance;
    }

    std::string getAccountNumber() const {
        return accountNumber;
    }
};


// =======================================
// 3. Content from DerivedAccounts.h
// =======================================

// ----------------------
// Savings Account
// ----------------------
class SavingsAccount : public Account {
private:
    double interestRate; // e.g., 0.02 for 2%

public:
    SavingsAccount(std::string accNum, std::string owner, double initialBalance, double rate)
        : Account(accNum, owner, initialBalance), interestRate(rate) {
        if (rate < 0) {
            throw InvalidAmountException("Interest rate cannot be negative.");
        }
    }

    void withdraw(double amount) override {
        if (amount <= 0) {
            throw InvalidAmountException("Withdrawal amount must be positive.");
        }
        if (amount > balance) {
            throw InsufficientFundsException(accountNumber, balance, amount);
        }
        balance -= amount;
    }

    void applyInterest() {
        double interest = balance * interestRate;
        deposit(interest); // Use the base class deposit
    }

    void displayDetails() const override {
        Account::displayDetails(); // Call base class version
        std::cout << "Type:           Savings Account\n"
                  << "Interest Rate:  " << (interestRate * 100) << "%\n";
    }
};

// ----------------------
// Checking Account
// ----------------------
class CheckingAccount : public Account {
private:
    double overdraftLimit;

public:
    CheckingAccount(std::string accNum, std::string owner, double initialBalance, double limit)
        : Account(accNum, owner, initialBalance), overdraftLimit(limit) {
         if (limit < 0) {
            throw InvalidAmountException("Overdraft limit cannot be negative.");
        }
    }

    void withdraw(double amount) override {
        if (amount <= 0) {
            throw InvalidAmountException("Withdrawal amount must be positive.");
        }
        if (amount > (balance + overdraftLimit)) {
            throw InsufficientFundsException(accountNumber, balance + overdraftLimit, amount);
        }
        balance -= amount;
    }

    void displayDetails() const override {
        Account::displayDetails(); // Call base class version
        std::cout << "Type:           Checking Account\n"
                  << "Overdraft Limit: $" << overdraftLimit << "\n";
    }
};

// ----------------------
// Student Account
// ----------------------
class StudentAccount : public Account {
private:
    double annualInterestBonus;

public:
    StudentAccount(std::string accNum, std::string owner, double initialBalance, double bonus)
        : Account(accNum, owner, initialBalance), annualInterestBonus(bonus) {
        if (bonus < 0) {
            throw InvalidAmountException("Interest bonus cannot be negative.");
        }
    }

    void withdraw(double amount) override {
        if (amount <= 0) {
            throw InvalidAmountException("Withdrawal amount must be positive.");
        }
        if (amount > balance) {
            throw InsufficientFundsException(accountNumber, balance, amount);
        }
        balance -= amount;
    }

    void applyAnnualBonus() {
        std::cout << "Applying $" << annualInterestBonus << " bonus to account " << accountNumber << "...\n";
        deposit(annualInterestBonus);
    }

    void displayDetails() const override {
        Account::displayDetails(); // Call base class version
        std::cout << "Type:           Student Account\n"
                  << "Annual Bonus:   $" << annualInterestBonus << "\n";
    }
};


// =======================================
// 4. Content from Bank.h
// =======================================

class Bank {
private:
    // The core data structure
    std::unordered_map<std::string, std::unique_ptr<Account>> accounts;

    // Helper function to find an account safely (it's private)
    Account* getAccount(const std::string& accNum) {
        // Check if account number is empty
        if (accNum.empty()) {
             throw InvalidAmountException("Account number cannot be empty.");
        }
        auto it = accounts.find(accNum);
        if (it == accounts.end()) {
            throw AccountNotFoundException(accNum);
        }
        return it->second.get();
    }

public:
    Bank() {}

    void createSavingsAccount(std::string accNum, std::string owner, double balance, double rate) {
        auto account = std::make_unique<SavingsAccount>(accNum, owner, balance, rate);
        accounts[accNum] = std::move(account);
    }

    void createCheckingAccount(std::string accNum, std::string owner, double balance, double limit) {
        auto account = std::make_unique<CheckingAccount>(accNum, owner, balance, limit);
        accounts[accNum] = std::move(account);
    }

    void createStudentAccount(std::string accNum, std::string owner, double balance, double bonus) {
        auto account = std::make_unique<StudentAccount>(accNum, owner, balance, bonus);
        accounts[accNum] = std::move(account);
    }

    void deposit(const std::string& accNum, double amount) {
        getAccount(accNum)->deposit(amount);
    }

    void withdraw(const std::string& accNum, double amount) {
        getAccount(accNum)->withdraw(amount);
    }

    void transfer(const std::string& fromAccNum, const std::string& toAccNum, double amount) {
        Account* fromAcc = getAccount(fromAccNum);
        Account* toAcc = getAccount(toAccNum);
        fromAcc->withdraw(amount);
        toAcc->deposit(amount);
    }

    void displayAccountDetails(const std::string& accNum) {
        getAccount(accNum)->displayDetails();
    }

    // --- ADD THIS NEW FUNCTION ---
    void displayAllAccounts() const {
        std::cout << "\n--- Displaying All Accounts (" << accounts.size() << " total) ---\n";
        if (accounts.empty()) {
            std::cout << "There are no accounts in the bank.\n";
            return;
        }

        std::string separator = "---------------------------------";
        for (auto const& [accNum, accountPtr] : accounts) {
            std::cout << separator << "\n";
            accountPtr->displayDetails();
        }
        std::cout << separator << "\n";
    }
    // ----------------------------

    double getBalance(const std::string& accNum) {
        return getAccount(accNum)->getBalance();
    }

    void applyInterestToAllSavings() {
        std::cout << "--- Applying Interest to All Savings Accounts ---\n";
        for (auto const& [accNum, accountPtr] : accounts) {
            SavingsAccount* sa = dynamic_cast<SavingsAccount*>(accountPtr.get());
            if (sa) {
                std::cout << "Applying interest to " << accNum << "...\n";
                sa->applyInterest();
            }
        }
        std::cout << "--------------------------------------------------\n";
    }
};


// =======================================
// 5. NEW Interactive main() function
// =======================================

// --- Helper Functions for User Input ---

// Helper to get a non-empty string
std::string getString(const std::string& prompt) {
    std::string input;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, input);
        if (!input.empty()) {
            return input;
        }
        std::cout << "Input cannot be empty. Please try again.\n";
    }
}

// Helper to get a valid number (double)
double getDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            // Clear the newline character from the input buffer
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        } else {
            std::cout << "Invalid input. Please enter a number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

// Helper to get a valid number (int)
int getInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            // Clear the newline character from the input buffer
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        } else {
            std::cout << "Invalid input. Please enter a whole number.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}

// --- Helper Functions for Menu Actions ---

void handleCreateAccount(Bank& bank) {
    std::cout << "\n--- Create New Account ---\n";
    std::cout << "  1. Savings Account\n";
    std::cout << "  2. Checking Account\n";
    std::cout << "  3. Student Account\n";
    int choice = getInt("Enter account type (1-3): ");

    std::string accNum = getString("Enter new account number: ");
    std::string owner = getString("Enter owner's name: ");
    double balance = getDouble("Enter initial deposit amount: ");

    try {
        switch (choice) {
            case 1: {
                double rate = getDouble("Enter interest rate (e.g., 0.05 for 5%): ");
                bank.createSavingsAccount(accNum, owner, balance, rate);
                break;
            }
            case 2: {
                double limit = getDouble("Enter overdraft limit: ");
                bank.createCheckingAccount(accNum, owner, balance, limit);
                break;
            }
            case 3: {
                double bonus = getDouble("Enter annual bonus: ");
                bank.createStudentAccount(accNum, owner, balance, bonus);
                break;
            }
            default:
                std::cout << "Invalid choice. Returning to main menu.\n";
                return;
        }
        std::cout << "Successfully created new account!\n";
        bank.displayAccountDetails(accNum);
    } catch (const std::exception& e) {
        std::cerr << "Error creating account: " << e.what() << "\n";
    }
}

void handleDeposit(Bank& bank) {
    std::cout << "\n--- Deposit Funds ---\n";
    std::string accNum = getString("Enter account number to deposit into: ");
    double amount = getDouble("Enter amount to deposit: ");

    try {
        bank.deposit(accNum, amount);
        std::cout << "Deposit successful.\n";
        std::cout << "New balance: $" << bank.getBalance(accNum) << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}

void handleWithdraw(Bank& bank) {
    std::cout << "\n--- Withdraw Funds ---\n";
    std::string accNum = getString("Enter account number to withdraw from: ");
    double amount = getDouble("Enter amount to withdraw: ");

    try {
        bank.withdraw(accNum, amount);
        std::cout << "Withdrawal successful.\n";
        std::cout << "New balance: $" << bank.getBalance(accNum) << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}

void handleTransfer(Bank& bank) {
    std::cout << "\n--- Transfer Funds ---\n";
    std::string fromAcc = getString("Enter *your* account number (from): ");
    std::string toAcc = getString("Enter the *destination* account number (to): ");
    double amount = getDouble("Enter amount to transfer: ");

    try {
        bank.transfer(fromAcc, toAcc, amount);
        std::cout << "Transfer successful.\n";
        std::cout << "Your new balance: $" << bank.getBalance(fromAcc) << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}

void handleViewDetails(Bank& bank) {
    std::cout << "\n--- View Account Details ---\n";
    std::string accNum = getString("Enter account number to view: ");

    try {
        bank.displayAccountDetails(accNum);
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}

void printMainMenu() {
    std::cout << "\n=========================================\n";
    std::cout << "           MAIN MENU - C++ BANK\n";
    std::cout << "=========================================\n";
    std::cout << "  1. Create a New Account\n";
    std::cout << "  2. Deposit Funds\n";
    std::cout << "  3. Withdraw Funds\n";
    std::cout << "  4. Transfer Funds\n";
    std::cout << "  5. View Account Details\n";
    std::cout << "  6. Display All Accounts\n"; // <-- ADD THIS LINE
    std::cout << "  0. Exit\n";
    std::cout << "-----------------------------------------\n";
}

int main() {
    Bank myBank;

    // --- Pre-load some accounts as requested ---
    try {
        myBank.createSavingsAccount("S-1001", "Alice", 1000.0, 0.05);
        myBank.createCheckingAccount("C-2001", "Bob", 500.0, 200.0);
        myBank.createStudentAccount("E-3001", "Charlie", 100.0, 25.0);
        std::cout << "Welcome! 3 accounts pre-loaded.\n";
    } catch (const std::exception& e) {
        std::cerr << "Error pre-loading accounts: " << e.what() << "\n";
        return 1; // Exit if pre-loading fails
    }
    // -------------------------------------------

    int choice;
    while (true) {
        printMainMenu();
        choice = getInt("Enter your choice (0-6): "); // <-- CHANGE 5 to 6

        switch (choice) {
            case 1:
                handleCreateAccount(myBank);
                break;
            case 2:
                handleDeposit(myBank);
                break;
            case 3:
                handleWithdraw(myBank);
                break;
            case 4:
                handleTransfer(myBank);
                break;
            case 5:
                handleViewDetails(myBank);
                break;
            case 6: // <-- ADD THIS CASE
                myBank.displayAllAccounts();
                break;
            case 0:
                std::cout << "Thank you for using C++ Bank. Goodbye!\n";
                return 0;
            default:
                std::cout << "Invalid choice. Please try again.\n";
        }
    }

    return 0;
}
