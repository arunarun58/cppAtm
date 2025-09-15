#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// ------------------------
// Structure to hold account info
// ------------------------
struct Account {
    string cardNumber; // ATM card number
    string pin;        // PIN for authentication
    double balance;    // Account balance
};

// ------------------------
// Load all accounts from a file
// ------------------------
vector<Account> loadAccounts(const string& filename) {
    vector<Account> accounts;
    ifstream file(filename);
    string line;

    while (getline(file, line)) {
        stringstream ss(line);
        Account acc;
        ss >> acc.cardNumber >> acc.pin >> acc.balance;
        accounts.push_back(acc);
    }

    file.close();
    return accounts;
}

// ------------------------
// Save all accounts back to file
// ------------------------
void saveAccounts(const string& filename, const vector<Account>& accounts) {
    ofstream file(filename);
    for (const auto& acc : accounts) {
        file << acc.cardNumber << " " << acc.pin << " " << acc.balance << "\n";
    }
    file.close();
}

// ------------------------
// Find an account by card number and PIN
// Returns pointer to account if found, else nullptr
// ------------------------
Account* login(vector<Account>& accounts, const string& cardNumber, const string& pin) {
    for (auto& acc : accounts) {
        if (acc.cardNumber == cardNumber && acc.pin == pin) {
            return &acc;
        }
    }
    return nullptr; // No matching account found
}

// ------------------------
// ATM Menu: Check balance or withdraw
// ------------------------
void atmMenu(Account* acc) {
    int choice;

    do {
        cout << "\n===== ATM Menu =====\n";
        cout << "1. Check Balance\n";
        cout << "2. Withdraw\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Your balance: $" << acc->balance << "\n";
                break;

            case 2: {
                double amount;
                cout << "Enter amount to withdraw: ";
                cin >> amount;

                if (amount <= acc->balance) {
                    acc->balance -= amount;
                    cout << "Withdrawal successful! New balance: $" << acc->balance << "\n";
                } else {
                    cout << "Insufficient balance!\n";
                }
                break;
            }

            case 3:
                cout << "Exiting ATM. Thank you!\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 3);
}

// ------------------------
// Main program
// ------------------------
int main() {
    const string dbFile = "accounts.txt";        // Database file storing accounts
    vector<Account> accounts = loadAccounts(dbFile); // Load accounts from file

    string cardNumber, pin;

    // User login input
    cout << "Enter your ATM card number: ";
    cin >> cardNumber;
    cout << "Enter your PIN: ";
    cin >> pin;

    // Attempt to login
    Account* acc = login(accounts, cardNumber, pin);

    if (acc != nullptr) {
        cout << "Login successful!\n";
        atmMenu(acc);                   // Show ATM menu for logged-in user
        saveAccounts(dbFile, accounts); // Save any changes to the file
    } else {
        cout << "Invalid card number or PIN!\n";
    }

    return 0;
}
