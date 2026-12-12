
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

class BankAccount
{
private:
    int accountNumber;
    string accountName;
    double balance;

public:

    // Get account details
    void createAccount()
    {
        cout << "Enter account number: ";
        cin >> accountNumber;

        cin.ignore();

        cout << "Enter account holder name: ";
        getline(cin, accountName);

        cout << "Enter opening balance: ";
        cin >> balance;

        if (balance < 0)
        {
            cout << "Invalid opening balance!\n";
            balance = 0;
        }

        saveDetails();
    }

    // Save account information in a file
    void saveDetails()
    {
        ofstream file("account.txt");

        if (!file)
        {
            cout << "Unable to open file!\n";
            return;
        }

        file << accountNumber << endl;
        file << accountName << endl;
        file << balance << endl;

        file.close();
    }

    // Deposit money
    void deposit()
    {
        double amount;

        cout << "Enter amount to deposit: ";
        cin >> amount;

        if (amount > 0)
        {
            balance += amount;
            saveDetails();

            cout << "Amount deposited successfully!\n";
            cout << "Current balance: "
                 << fixed << setprecision(2) << balance << endl;
        }
        else
        {
            cout << "Enter a valid amount!\n";
        }
    }

    // Withdraw money
    void withdraw()
    {
        double amount;

        cout << "Enter amount to withdraw: ";
        cin >> amount;

        if (amount <= 0)
        {
            cout << "Enter a valid amount!\n";
        }
        else if (amount <= balance)
        {
            balance -= amount;
            saveDetails();

            cout << "Amount withdrawn successfully!\n";
            cout << "Current balance: "
                 << fixed << setprecision(2) << balance << endl;
        }
        else
        {
            cout << "Insufficient balance!\n";
        }
    }

    // Display account details
    void displayBalance()
    {
        cout << "\n------ ACCOUNT DETAILS ------\n";
        cout << "Account Number : " << accountNumber << endl;
        cout << "Account Holder : " << accountName << endl;
        cout << "Balance        : "
             << fixed << setprecision(2) << balance << endl;
        cout << "-----------------------------\n";
    }
};

int main()
{
    BankAccount account;
    int choice;

    cout << "===== BANK MANAGEMENT SYSTEM =====\n";

    account.createAccount();

    do
    {
        cout << "\n========== BANK MENU ==========\n";
        cout << "1. Deposit Money\n";
        cout << "2. Withdraw Money\n";
        cout << "3. Display Balance\n";
        cout << "4. Exit\n";
        cout << "===============================\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                account.deposit();
                break;

            case 2:
                account.withdraw();
                break;

            case 3:
                account.displayBalance();
                break;

            case 4:
                cout << "Thank you for using our bank system!\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 4);

    return 0;
}
