#include <iostream>
#include <vector>
using namespace std;

class BankAccount {
protected:
    int accountNumber;
    string accountHolderName;

private:
    double balance;
public:
    BankAccount(int accNo, string name, double bal) {
        accountNumber = accNo;
        accountHolderName = name;
        balance = bal;
    }

    virtual ~BankAccount() {}

    // Deposit
    virtual void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Amount Deposited Successfully.\n";
        } else {
            cout << "Invalid Amount!\n";
        }
    }

    // Withdraw
    virtual void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Amount Withdrawn Successfully.\n";
        } else {
            cout << "Insufficient Balance!\n";
        }
    }

    // Get Balance
    double getBalance() const {
        return balance;
    }

    // Display Info
    virtual void displayAccountInfo() {
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nHolder Name    : " << accountHolderName;
        cout << "\nBalance        : " << balance << endl;
    }

    virtual void calculateInterest() = 0;
};

class SavingsAccount : public BankAccount {
private:
    double interestRate;

public:
    SavingsAccount(int accNo, string name, double bal, double rate)
        : BankAccount(accNo, name, bal) {
        interestRate = rate;
    }

    void calculateInterest() override {
        double interest = getBalance() * interestRate / 100;
        cout << "Savings Interest: " << interest << endl;
    }
};

class CheckingAccount : public BankAccount {
private:
    double overdraftLimit;

public:
    CheckingAccount(int accNo, string name, double bal, double limit)
        : BankAccount(accNo, name, bal) {
        overdraftLimit = limit;
    }

    void withdraw(double amount) override {
        if (amount <= getBalance() + overdraftLimit) {
            double newBalance = getBalance() - amount;
            deposit(-amount); 
            cout << "Withdrawal Successful.\n";
        } else {
            cout << "Overdraft Limit Exceeded!\n";
        }
    }

    void calculateInterest() override {
        cout << "Checking Account has no interest.\n";
    }

    void checkOverdraft() {
        cout << "Overdraft Limit: " << overdraftLimit << endl;
    }
};

class FixedDepositAccount : public BankAccount {
private:
    int term;     
    double rate;

public:
    FixedDepositAccount(int accNo, string name, double bal, int t, double r)
        : BankAccount(accNo, name, bal) {
        term = t;
        rate = r;
    }

    void calculateInterest() override {
        double interest = (getBalance() * rate * term) / (100 * 12);
        cout << "Fixed Deposit Interest: " << interest << endl;
    }
};

int main() {

    vector<BankAccount*> accounts;
    int choice;

    do {
        cout << "\n===== BANK MANAGEMENT SYSTEM =====\n";
        cout << "1. Create Savings Account\n";
        cout << "2. Create Checking Account\n";
        cout << "3. Create Fixed Deposit Account\n";
        cout << "4. Deposit\n";
        cout << "5. Withdraw\n";
        cout << "6. Display Account Info\n";
        cout << "7. Calculate Interest\n";
        cout << "0. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        int accNo;
        string name;
        double bal, amt, rate, limit;
        int term;
        int index;

        switch (choice) {

        case 1:
            cout << "Enter Account No: ";
            cin >> accNo;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Balance: ";
            cin >> bal;
            cout << "Enter Interest Rate: ";
            cin >> rate;

            accounts.push_back(new SavingsAccount(accNo, name, bal, rate));
            cout << "Savings Account Created.\n";
            break;

        case 2:
            cout << "Enter Account No: ";
            cin >> accNo;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Balance: ";
            cin >> bal;
            cout << "Enter Overdraft Limit: ";
            cin >> limit;

            accounts.push_back(new CheckingAccount(accNo, name, bal, limit));
            cout << "Checking Account Created.\n";
            break;

        case 3:
            cout << "Enter Account No: ";
            cin >> accNo;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Balance: ";
            cin >> bal;
            cout << "Enter Term (Months): ";
            cin >> term;
            cout << "Enter Interest Rate: ";
            cin >> rate;

            accounts.push_back(new FixedDepositAccount(accNo, name, bal, term, rate));
            cout << "Fixed Deposit Account Created.\n";
            break;

        case 4:
            cout << "Enter Account Index: ";
            cin >> index;
            cout << "Enter Amount: ";
            cin >> amt;

            if (index < accounts.size()) {
                accounts[index]->deposit(amt);
            } else {
                cout << "Invalid Index!\n";
            }
            break;

        case 5:
            cout << "Enter Account Index: ";
            cin >> index;
            cout << "Enter Amount: ";
            cin >> amt;

            if (index < accounts.size()) {
                accounts[index]->withdraw(amt);
            } else {
                cout << "Invalid Index!\n";
            }
            break;

        case 6:
            cout << "Enter Account Index: ";
            cin >> index;

            if (index < accounts.size()) {
                accounts[index]->displayAccountInfo();
            } else {
                cout << "Invalid Index!\n";
            }
            break;

        case 7:
            cout << "Enter Account Index: ";
            cin >> index;

            if (index < accounts.size()) {
                accounts[index]->calculateInterest();
            } else {
                cout << "Invalid Index!\n";
            }
            break;

        case 0:
            cout << "Exiting Program...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 0);

    for (auto acc : accounts) {
        delete acc;
    }

    return 0;
}
