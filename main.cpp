#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

class Account {
    int accountNumber;
    char name[50];
    double balance;

public:
    void createAccount();
    void showAccount() const;
    void modify();
    void deposit(double amount);
    void withdraw(double amount);
    int getAccountNumber() const;
    double getBalance() const;
    void displaySummary() const;
};

void Account::createAccount() {
    cout << "\nEnter Account Number: ";
    cin >> accountNumber;
    cout << "Enter Account Holder Name: ";
    cin.ignore();
    cin.getline(name, 50);
    cout << "Enter Initial Deposit: ";
    cin >> balance;
    cout << "\n✅ Account Created Successfully!\n";
}

void Account::showAccount() const {
    cout << "\nAccount Number: " << accountNumber;
    cout << "\nAccount Holder Name: " << name;
    cout << "\nBalance: Rs. " << fixed << setprecision(2) << balance << endl;
}

void Account::modify() {
    cout << "\nModify Account Holder Name: ";
    cin.ignore();
    cin.getline(name, 50);
    cout << "Modify Balance: ";
    cin >> balance;
}

void Account::deposit(double amount) { balance += amount; }

void Account::withdraw(double amount) {
    if (amount > balance)
        cout << "❌ Insufficient Balance!\n";
    else
        balance -= amount;
}

int Account::getAccountNumber() const { return accountNumber; }
double Account::getBalance() const { return balance; }

void Account::displaySummary() const {
    cout << accountNumber << setw(15) << name << setw(15) << fixed << setprecision(2) << balance << endl;
}

// ---------------- File Handling Functions ----------------
void writeAccount();
void displayAccount(int);
void modifyAccount(int);
void deleteAccount(int);
void displayAll();
void depositWithdraw(int, int);

// ---------------- Admin Login ----------------
bool adminLogin() {
    string username, password;
    const string ADMIN_USER = "admin";
    const string ADMIN_PASS = "12345";

    int attempts = 3;
    while (attempts--) {
        cout << "\n====== ADMIN LOGIN ======\n";
        cout << "Username: ";
        cin >> username;
        cout << "Password: ";
        cin >> password;

        if (username == ADMIN_USER && password == ADMIN_PASS) {
            cout << "\n✅ Login Successful! Welcome, Admin.\n";
            return true;
        } else {
            cout << "❌ Invalid Credentials. Attempts left: " << attempts << "\n";
        }
    }
    cout << "\n⚠️ Too many failed attempts. Exiting...\n";
    return false;
}

// ---------------- Main Menu ----------------
void adminMenu() {
    int choice, num;
    do {
        cout << "\n\n==== Bank Management System ====\n";
        cout << "1. Create New Account\n";
        cout << "2. Deposit Amount\n";
        cout << "3. Withdraw Amount\n";
        cout << "4. Balance Enquiry\n";
        cout << "5. All Account Holder List\n";
        cout << "6. Close an Account\n";
        cout << "7. Modify an Account\n";
        cout << "8. Logout\n";
        cout << "=================================\n";
        cout << "Select an option (1-8): ";
        cin >> choice;

        switch (choice) {
            case 1: writeAccount(); break;
            case 2:
                cout << "\nEnter Account Number: ";
                cin >> num;
                depositWithdraw(num, 1);
                break;
            case 3:
                cout << "\nEnter Account Number: ";
                cin >> num;
                depositWithdraw(num, 2);
                break;
            case 4:
                cout << "\nEnter Account Number: ";
                cin >> num;
                displayAccount(num);
                break;
            case 5: displayAll(); break;
            case 6:
                cout << "\nEnter Account Number: ";
                cin >> num;
                deleteAccount(num);
                break;
            case 7:
                cout << "\nEnter Account Number: ";
                cin >> num;
                modifyAccount(num);
                break;
            case 8:
                cout << "\n👋 Logged out successfully.\n";
                break;
            default:
                cout << "\nInvalid Option! Try again.\n";
        }
    } while (choice != 8);
}

int main() {
    cout << "====================================\n";
    cout << "  🏦 WELCOME TO BANK MANAGEMENT SYSTEM\n";
    cout << "====================================\n";

    if (adminLogin()) {
        adminMenu();
    }

    cout << "\nThank you for using the system.\n";
    return 0;
}

// ---------------- Function Definitions ----------------

void writeAccount() {
    Account ac;
    ofstream outFile;
    outFile.open("bank.dat", ios::binary | ios::app);
    ac.createAccount();
    outFile.write(reinterpret_cast<char *>(&ac), sizeof(Account));
    outFile.close();
}

void displayAccount(int n) {
    Account ac;
    bool flag = false;
    ifstream inFile("bank.dat", ios::binary);
    if (!inFile) {
        cout << "❌ File could not be opened!\n";
        return;
    }

    while (inFile.read(reinterpret_cast<char *>(&ac), sizeof(Account))) {
        if (ac.getAccountNumber() == n) {
            ac.showAccount();
            flag = true;
        }
    }
    inFile.close();
    if (!flag)
        cout << "\n❌ Account number does not exist.\n";
}

void modifyAccount(int n) {
    bool found = false;
    Account ac;
    fstream File("bank.dat", ios::binary | ios::in | ios::out);
    if (!File) {
        cout << "❌ File could not be opened!\n";
        return;
    }

    while (!File.eof() && !found) {
        streampos pos = File.tellg();
        File.read(reinterpret_cast<char *>(&ac), sizeof(Account));
        if (ac.getAccountNumber() == n) {
            ac.showAccount();
            cout << "\nEnter New Details:\n";
            ac.modify();
            File.seekp(pos);
            File.write(reinterpret_cast<char *>(&ac), sizeof(Account));
            cout << "\n✅ Account Updated Successfully.\n";
            found = true;
        }
    }
    File.close();
    if (!found)
        cout << "\n❌ Account not found.\n";
}

void deleteAccount(int n) {
    Account ac;
    ifstream inFile("bank.dat", ios::binary);
    if (!inFile) {
        cout << "❌ File could not be opened!\n";
        return;
    }

    ofstream outFile("Temp.dat", ios::binary);
    while (inFile.read(reinterpret_cast<char *>(&ac), sizeof(Account))) {
        if (ac.getAccountNumber() != n)
            outFile.write(reinterpret_cast<char *>(&ac), sizeof(Account));
    }
    inFile.close();
    outFile.close();
    remove("bank.dat");
    rename("Temp.dat", "bank.dat");
    cout << "\n✅ Account Deleted Successfully.\n";
}

void displayAll() {
    Account ac;
    ifstream inFile("bank.dat", ios::binary);
    if (!inFile) {
        cout << "❌ File could not be opened!\n";
        return;
    }

    cout << "\n\nACCOUNT HOLDER LIST\n";
    cout << "=========================================\n";
    cout << "A/c No." << setw(15) << "Name" << setw(15) << "Balance\n";
    cout << "=========================================\n";

    while (inFile.read(reinterpret_cast<char *>(&ac), sizeof(Account))) {
        ac.displaySummary();
    }
    inFile.close();
}

void depositWithdraw(int n, int option) {
    double amount;
    bool found = false;
    Account ac;
    fstream File("bank.dat", ios::binary | ios::in | ios::out);
    if (!File) {
        cout << "❌ File could not be opened!\n";
        return;
    }

    while (!File.eof() && !found) {
        streampos pos = File.tellg();
        File.read(reinterpret_cast<char *>(&ac), sizeof(Account));
        if (ac.getAccountNumber() == n) {
            ac.showAccount();
            if (option == 1) {
                cout << "\nEnter amount to deposit: ";
                cin >> amount;
                ac.deposit(amount);
            } else if (option == 2) {
                cout << "\nEnter amount to withdraw: ";
                cin >> amount;
                ac.withdraw(amount);
            }
            File.seekp(pos);
            File.write(reinterpret_cast<char *>(&ac), sizeof(Account));
            cout << "\n✅ Transaction Successful.\n";
            found = true;
        }
    }
    File.close();
    if (!found)
        cout << "\n❌ Account not found.\n";
}
