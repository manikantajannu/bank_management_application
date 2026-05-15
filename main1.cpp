#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    string name;
    float balance;

public:
    // Create Account
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNumber;

        cin.ignore();

        cout << "Enter Customer Name: ";
        getline(cin, name);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        ofstream file("bank.txt", ios::app);

        file << accountNumber << endl;
        file << name << endl;
        file << balance << endl;

        file.close();

        cout << "\nAccount Created Successfully!\n";
    }

    // Deposit Money
    void deposit() {
        int accNo;
        float amount;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        cout << "Enter Amount to Deposit: ";
        cin >> amount;

        ifstream inFile("bank.txt");
        ofstream outFile("temp.txt");

        while (inFile >> accountNumber) {
            inFile.ignore();
            getline(inFile, name);
            inFile >> balance;

            if (accountNumber == accNo) {
                balance += amount;
                found = true;

                cout << "\nAmount Deposited Successfully!\n";
            }

            outFile << accountNumber << endl;
            outFile << name << endl;
            outFile << balance << endl;
        }

        inFile.close();
        outFile.close();

        remove("bank.txt");
        rename("temp.txt", "bank.txt");

        if (!found) {
            cout << "\nAccount Not Found!\n";
        }
    }

    // Withdraw Money
    void withdraw() {
        int accNo;
        float amount;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        cout << "Enter Amount to Withdraw: ";
        cin >> amount;

        ifstream inFile("bank.txt");
        ofstream outFile("temp.txt");

        while (inFile >> accountNumber) {
            inFile.ignore();
            getline(inFile, name);
            inFile >> balance;

            if (accountNumber == accNo) {
                if (balance >= amount) {
                    balance -= amount;
                    cout << "\nWithdrawal Successful!\n";
                } else {
                    cout << "\nInsufficient Balance!\n";
                }

                found = true;
            }

            outFile << accountNumber << endl;
            outFile << name << endl;
            outFile << balance << endl;
        }

        inFile.close();
        outFile.close();

        remove("bank.txt");
        rename("temp.txt", "bank.txt");

        if (!found) {
            cout << "\nAccount Not Found!\n";
        }
    }

    // Check Balance
    void checkBalance() {
        int accNo;
        bool found = false;

        cout << "\nEnter Account Number: ";
        cin >> accNo;

        ifstream file("bank.txt");

        while (file >> accountNumber) {
            file.ignore();
            getline(file, name);
            file >> balance;

            if (accountNumber == accNo) {
                cout << "\nAccount Number : " << accountNumber;
                cout << "\nCustomer Name  : " << name;
                cout << "\nBalance        : " << balance << endl;

                found = true;
                break;
            }
        }

        file.close();

        if (!found) {
            cout << "\nAccount Not Found!\n";
        }
    }
};

int main() {
    BankAccount b;
    int choice;

    do {
        cout << "\n====== BANK MANAGEMENT SYSTEM ======\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                b.createAccount();
                break;

            case 2:
                b.deposit();
                break;

            case 3:
                b.withdraw();
                break;

            case 4:
                b.checkBalance();
                break;

            case 5:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while (choice != 5);

    return 0;
}