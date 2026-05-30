#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Bank {
public:
    int accNo;
    char name[50];
    float balance;

    void createAccount() {
        cout << "Enter Account Number: ";
        cin >> accNo;
        cout << "Enter Name: ";
        cin.ignore();
        cin.getline(name, 50);
        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void display() {
        cout << "\nAccount No: " << accNo;
        cout << "\nName: " << name;
        cout << "\nBalance: " << balance << endl;
    }

    int getAccNo() {
        return accNo;
    }

    void deposit(float amount) {
        balance += amount;
    }

    void withdraw(float amount) {
        if (amount <= balance)
            balance -= amount;
        else
            cout << "❌ Insufficient Balance!\n";
    }
};

// Create account
void createAccount() {
    Bank b;
    ofstream file("bank.dat", ios::binary | ios::app);

    b.createAccount();
    file.write((char*)&b, sizeof(b));

    file.close();
    cout << "✅ Account created successfully!\n";
}

// Display all accounts
void displayAll() {
    Bank b;
    ifstream file("bank.dat", ios::binary);

    if (!file) {
        cout << "No records found.\n";
        return;
    }

    while (file.read((char*)&b, sizeof(b))) {
        b.display();
        cout << "-------------------";
    }

    file.close();
}

// Search account
bool searchAccount(int accNo, Bank &b) {
    ifstream file("bank.dat", ios::binary);

    while (file.read((char*)&b, sizeof(b))) {
        if (b.getAccNo() == accNo) {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

// Deposit
void depositMoney() {
    int accNo;
    float amount;
    Bank b;
    bool found = false;

    cout << "Enter Account No: ";
    cin >> accNo;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    while (file.read((char*)&b, sizeof(b))) {
        if (b.getAccNo() == accNo) {
            cout << "Enter amount to deposit: ";
            cin >> amount;

            b.deposit(amount);

            file.seekp(-sizeof(b), ios::cur);
            file.write((char*)&b, sizeof(b));

            cout << "✅ Amount deposited!\n";
            found = true;
            break;
        }
    }

    if (!found)
        cout << "❌ Account not found!\n";

    file.close();
}

// Withdraw
void withdrawMoney() {
    int accNo;
    float amount;
    Bank b;
    bool found = false;

    cout << "Enter Account No: ";
    cin >> accNo;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    while (file.read((char*)&b, sizeof(b))) {
        if (b.getAccNo() == accNo) {
            cout << "Enter amount to withdraw: ";
            cin >> amount;

            if (amount > b.balance) {
                cout << "❌ Insufficient Balance!\n";
            } else {
                b.withdraw(amount);

                file.seekp(-sizeof(b), ios::cur);
                file.write((char*)&b, sizeof(b));

                cout << "✅ Amount withdrawn!\n";
            }

            found = true;
            break;
        }
    }

    if (!found)
        cout << "❌ Account not found!\n";

    file.close();
}

// Balance check
void checkBalance() {
    int accNo;
    Bank b;
    bool found = false;

    cout << "Enter Account No: ";
    cin >> accNo;

    ifstream file("bank.dat", ios::binary);

    while (file.read((char*)&b, sizeof(b))) {
        if (b.getAccNo() == accNo) {
            cout << "💰 Current Balance: " << b.balance << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "❌ Account not found!\n";

    file.close();
}

// Main menu
int main() {
    int choice;

    do {
        cout << "\n===== Bank Management System =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Check Balance\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: createAccount(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: checkBalance(); break;
            case 5: displayAll(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}