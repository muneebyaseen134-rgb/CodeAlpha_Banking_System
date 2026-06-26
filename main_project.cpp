#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

// 1. Transaction Class
class Transaction {
private:
    string type;
    double amount;
    
public:
    Transaction(string t, double a) {
        type = t;
        amount = a;
    }
    
    string getType() const { return type; }
    double getAmount() const { return amount; }
};

// 2. Account Class
class Account {
private:
    string accountNumber;
    double balance;
    vector<Transaction> transactionHistory;

    void saveToFile() {
        ofstream outFile(accountNumber + ".txt");
        if (outFile.is_open()) {
            outFile << balance << "\n";
            for (const auto &txn : transactionHistory) {
                outFile << txn.getType() << " " << txn.getAmount() << "\n";
            }
            outFile.close();
        }
    }

    void loadFromFile() {
        ifstream inFile(accountNumber + ".txt");
        if (inFile.is_open()) {
            inFile >> balance;
            string t_type;
            double t_amount;
            while (inFile >> t_type >> t_amount) {
                transactionHistory.push_back(Transaction(t_type, t_amount));
            }
            inFile.close();
        } else {
            balance = 0.0;
        }
    }

public:
    Account(string accNum) {
        accountNumber = accNum;
        loadFromFile(); 
    }

    string getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            transactionHistory.push_back(Transaction("Deposit", amount));
            saveToFile();
            cout << "[Success] Deposited $" << fixed << setprecision(2) << amount << " into " << accountNumber << "\n";
        } else {
            cout << "[Error] Deposit amount must be positive.\n";
        }
    }

    bool withdraw(double amount) {
        if (amount > 0 && balance >= amount) {
            balance -= amount;
            transactionHistory.push_back(Transaction("Withdrawal", amount));
            saveToFile();
            cout << "[Success] Withdrew $" << fixed << setprecision(2) << amount << " from " << accountNumber << "\n";
            return true;
        }
        cout << "[Error] Insufficient balance or invalid amount!\n";
        return false;
    }

    bool transfer(Account &toAccount, double amount) {
        if (amount > 0 && balance >= amount) {
            balance -= amount;
            transactionHistory.push_back(Transaction("Transfer_Out", amount));
            saveToFile();
            
            toAccount.deposit(amount); 
            
            cout << "[Success] Transferred $" << fixed << setprecision(2) << amount << " to " << toAccount.getAccountNumber() << "\n";
            return true;
        }
        cout << "[Error] Transfer failed. Insufficient balance.\n";
        return false;
    }

    void displayTransactionHistory() {
        cout << "\n--- Transaction History: " << accountNumber << " ---\n";
        if (transactionHistory.empty()) {
            cout << "No recent transactions.\n";
        } else {
            for (const auto &txn : transactionHistory) {
                string displayType = txn.getType();
                if (displayType == "Transfer_Out") displayType = "Transfer Out";
                cout << "Type: " << left << setw(15) << displayType 
                     << " | Amount: $" << fixed << setprecision(2) << txn.getAmount() << "\n";
            }
        }
        cout << "Current Balance: $" << fixed << setprecision(2) << balance << "\n";
    }
};

// 3. Customer Class
class Customer {
private:
    string name;
    string customerID;
    vector<Account*> accounts; 

public:
    Customer(string n, string id) {
        name = n;
        customerID = id;
    }

    string getCustomerID() const { return customerID; }
    string getName() const { return name; }

    void addAccount(Account* acc) {
        accounts.push_back(acc);
        cout << "[Success] Account " << acc->getAccountNumber() << " linked to Customer " << name << " (" << customerID << ")\n";
    }

    Account* getAccount(string accNum) {
        for (auto acc : accounts) {
            if (acc->getAccountNumber() == accNum) {
                return acc;
            }
        }
        return nullptr;
    }

    void displayCustomerInfo() {
        cout << "\n========================================\n";
        cout << "Profile: " << name << " (ID: " << customerID << ")\n";
        cout << "========================================\n";
        if (accounts.empty()) {
            cout << "No accounts linked to this profile yet.\n";
        } else {
            for (auto acc : accounts) {
                cout << "-> Account: " << acc->getAccountNumber() 
                     << " | Balance: $" << fixed << setprecision(2) << acc->getBalance() << "\n";
            }
        }
    }
};

// Global Vectors to store dynamically created records
vector<Customer*> bankCustomers;
vector<Account*> bankAccounts;

// Helper function to find a customer by ID
Customer* findCustomer(string id) {
    for (auto c : bankCustomers) {
        if (c->getCustomerID() == id) return c;
    }
    return nullptr;
}

// Helper function to find an account by Number
Account* findAccount(string accNum) {
    for (auto a : bankAccounts) {
        if (a->getAccountNumber() == accNum) return a;
    }
    return nullptr;
}

// Main Interactive Program
int main() {
    int choice;
    
    do {
        cout << "\n========================================\n";
        cout << "              BANKING SYSTEM         \n";
        cout << "========================================\n";
        cout << "1. Register New Customer\n";
        cout << "2. Open New Bank Account\n";
        cout << "3. Link Account to Customer\n";
        cout << "4. Deposit Funds\n";
        cout << "5. Withdraw Funds\n";
        cout << "6. Transfer Funds\n";
        cout << "7. View Customer Profile\n";
        cout << "8. View Account History\n";
        cout << "9. Exit\n";
        cout << "Enter your choice (1-9): ";
        
        cin >> choice;

        // Clear input buffer safely if user enters text instead of number
        if(cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;
        }

        string custName, custID, accNum, toAccNum;
        double amount;
        Customer* cust = nullptr;
        Account* acc = nullptr;
        Account* toAcc = nullptr;

        switch(choice) {
            case 1:
                cout << "\n--- Register Customer ---\n";
                cout << "Enter Customer ID (e.g., CUST01): ";
                cin >> ws; getline(cin, custID);
                if (findCustomer(custID) != nullptr) {
                    cout << "[Error] Customer ID already exists!\n";
                    break;
                }
                cout << "Enter Full Name: ";
                getline(cin, custName);
                bankCustomers.push_back(new Customer(custName, custID));
                cout << "[Success] Customer registered successfully!\n";
                break;

            case 2:
                cout << "\n--- Open Account ---\n";
                cout << "Enter new Account Number (e.g., ACC-101): ";
                cin >> ws; getline(cin, accNum);
                if (findAccount(accNum) != nullptr) {
                    cout << "[Error] Account Number already exists in the system!\n";
                    break;
                }
                bankAccounts.push_back(new Account(accNum));
                cout << "[Success] Bank Account created!\n";
                break;

            case 3:
                cout << "\n--- Link Account ---\n";
                cout << "Enter Customer ID: ";
                cin >> ws; getline(cin, custID);
                cout << "Enter Account Number: ";
                getline(cin, accNum);
                
                cust = findCustomer(custID);
                acc = findAccount(accNum);
                
                if (cust && acc) {
                    cust->addAccount(acc);
                } else {
                    cout << "[Error] Invalid Customer ID or Account Number.\n";
                }
                break;

            case 4:
                cout << "\n--- Deposit ---\n";
                cout << "Enter Account Number: ";
                cin >> ws; getline(cin, accNum);
                acc = findAccount(accNum);
                if (acc) {
                    cout << "Enter amount to deposit: $";
                    cin >> amount;
                    acc->deposit(amount);
                } else { cout << "[Error] Account not found.\n"; }
                break;

            case 5:
                cout << "\n--- Withdraw ---\n";
                cout << "Enter Account Number: ";
                cin >> ws; getline(cin, accNum);
                acc = findAccount(accNum);
                if (acc) {
                    cout << "Enter amount to withdraw: $";
                    cin >> amount;
                    acc->withdraw(amount);
                } else { cout << "[Error] Account not found.\n"; }
                break;

            case 6:
                cout << "\n--- Transfer Funds ---\n";
                cout << "Enter Sender Account Number: ";
                cin >> ws; getline(cin, accNum);
                cout << "Enter Receiver Account Number: ";
                getline(cin, toAccNum);
                
                acc = findAccount(accNum);
                toAcc = findAccount(toAccNum);
                
                if (acc && toAcc && acc != toAcc) {
                    cout << "Enter amount to transfer: $";
                    cin >> amount;
                    acc->transfer(*toAcc, amount);
                } else { cout << "[Error] Invalid Accounts or trying to transfer to the same account.\n"; }
                break;

            case 7:
                cout << "\n--- View Profile ---\n";
                cout << "Enter Customer ID: ";
                cin >> ws; getline(cin, custID);
                cust = findCustomer(custID);
                if (cust) {
                    cust->displayCustomerInfo();
                } else { cout << "[Error] Customer not found.\n"; }
                break;

            case 8:
                cout << "\n--- View Account History ---\n";
                cout << "Enter Account Number: ";
                cin >> ws; getline(cin, accNum);
                acc = findAccount(accNum);
                if (acc) {
                    acc->displayTransactionHistory();
                } else { cout << "[Error] Account not found.\n"; }
                break;

            case 9:
                cout << "Exiting  Banking System. Goodbye!\n";
                break;

            default:
                cout << "[Error] Invalid choice. Please select from the menu.\n";
        }
    } while (choice != 9);

    // Free dynamically allocated memory before exiting
    for (auto c : bankCustomers) delete c;
    for (auto a : bankAccounts) delete a;

    return 0;
}