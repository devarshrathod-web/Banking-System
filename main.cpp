#include <iostream>
using namespace std;

// Base Class
class BankAccount {
protected:
    int accountNumber;
    string name;
    double balance;

public:
    BankAccount(int accNo, string n, double bal) {
        accountNumber = accNo;
        name = n;
        balance = bal;
    }

    void deposit(double amount) {
        balance += amount;
        cout << "Amount deposited successfully\n";
    }

    void withdraw(double amount) {
        if(amount <= balance) {
            balance -= amount;
            cout << "Amount withdrawn successfully\n";
        } else {
            cout << "Insufficient balance\n";
        }
    }

    double getBalance() {
        return balance;
    }

    virtual void display() {
        cout << "\nAccount No: " << accountNumber;
        cout << "\nName: " << name;
        cout << "\nBalance: " << balance << endl;
    }

    virtual void calculateInterest() {
        cout << "No interest for base account\n";
    }
};

// Derived Class 1
class SavingsAccount : public BankAccount {
    double interestRate;

public:
    SavingsAccount(int accNo, string n, double bal, double rate)
        : BankAccount(accNo, n, bal) {
        interestRate = rate;
    }

    void calculateInterest() {
        double interest = balance * interestRate / 100;
        cout << "Interest: " << interest << endl;
    }
};

// Derived Class 2
class CheckingAccount : public BankAccount {
    double overdraftLimit;

public:
    CheckingAccount(int accNo, string n, double bal, double limit)
        : BankAccount(accNo, n, bal) {
        overdraftLimit = limit;
    }

    void withdraw(double amount) {
        if(amount <= balance + overdraftLimit) {
            balance -= amount;
            cout << "Withdrawn with overdraft\n";
        } else {
            cout << "Overdraft limit exceeded\n";
        }
    }
};

// Derived Class 3
class FixedDepositAccount : public BankAccount {
    int term;

public:
    FixedDepositAccount(int accNo, string n, double bal, int t)
        : BankAccount(accNo, n, bal) {
        term = t;
    }

    void calculateInterest() {
        double interest = (balance * 5 * term) / 100;
        cout << "FD Interest: " << interest << endl;
    }
};

int main() {
    int choice;

    // Create objects
    SavingsAccount s(101, "Shivam", 10000, 5);
    CheckingAccount c(102, "Rahul", 8000, 2000);
    FixedDepositAccount f(103, "Amit", 15000, 12);

    BankAccount* acc;

    while(true) {
        cout << "\n1. Savings Account";
        cout << "\n2. Checking Account";
        cout << "\n3. Fixed Deposit Account";
        cout << "\n0. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        if(choice == 0) break;

        switch(choice) {
            case 1: acc = &s; break;
            case 2: acc = &c; break;
            case 3: acc = &f; break;
            default: cout << "Invalid choice\n"; continue;
        }

        int op;
        cout << "\n1. Deposit\n2. Withdraw\n3. Check Balance\n4. Interest\n5. Display\n";
        cout << "Enter operation: ";
        cin >> op;

        double amt;

        switch(op) {
            case 1:
                cout << "Enter amount: ";
                cin >> amt;
                acc->deposit(amt);
                break;

            case 2:
                cout << "Enter amount: ";
                cin >> amt;
                acc->withdraw(amt);
                break;

            case 3:
                cout << "Balance: " << acc->getBalance() << endl;
                break;

            case 4:
                acc->calculateInterest();
                break;

            case 5:
                acc->display();
                break;

            default:
                cout << "Invalid operation\n";
        }
    }

    cout << "Program Ended\n";
    return 0;
}