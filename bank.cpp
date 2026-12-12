
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

class BankAccount
{
private:
    int accountNumber;
    string accountName;
    double balance;

public:

    // Read an integer safely
    int getNumber(string message)
    {
        int value;

        while (true)
        {
            cout << message;
            cin >> value;

            if (cin.fail())
            {
                cout << "Invalid input! Enter a number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
    }

    // Read an amount safely
    double getAmount(string message)
    {
        double value;

        while (true)
        {
            cout << message;
            cin >> value;

            if (cin.fail())
            {
                cout << "Invalid input! Try again.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            else
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
        }
    }

    // Create a new account
    void createAccount()
    {
        cout << "\n===== CREATE ACCOUNT =====\n";

        accountNumber = getNumber("Enter account number: ");

        cout << "Enter account holder name: ";
        getline(cin, accountName);

        balance = getAmount("Enter opening balance: ");

        while (balance < 0)
        {
            cout << "Balance cannot be negative!\n";
            balance = getAmount("Enter opening balance: ");
        }

        saveDetails();

        cout << "Account created successfully!\n";
    }

    // Save account details in a file
    void saveDetails()
    {
        ofstream file("account.txt");

        if (!file)
        {
            cout << "Unable to save account details!\n";
            return;
        }

        file << accountNumber << endl;
        file << accountName << endl;
        file << fixed << setprecision(2) << balance << endl;

        file.close();
    }

    // Load previously saved account details
    bool loadDetails()
    {
        ifstream file("account.txt");

        if (!file)
        {
            return false;
        }

        if (!(file >> accountNumber))
        {
            file.close();
            return false;
        }

        file.ignore(numeric_limits<streamsize>::max(), '\n');

        getline(file, accountName);

        if (accountName.empty() || !(file >> balance) || balance < 0)
        {
            file.close();
            return false;
        }

        file.close();
        return true;
    }

    // Deposit money
    void deposit()
    {
        double amount = getAmount("Enter amount to deposit: ");

        if (amount <= 0)
        {
            cout << "Enter a valid amount!\n";
        }
        else
        {
            balance += amount;
            saveDetails();

            cout << "Amount deposited successfully!\n";
            cout << "Current balance: "
                 << fixed << setprecision(2) << balance << endl;
        }
    }

    // Withdraw money
    void withdraw()
    {
        double amount = getAmount("Enter amount to withdraw: ");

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

    // Check whether an account already exists
    if (account.loadDetails())
    {
        cout << "\nWelcome back!\n";
        cout << "Previous account details loaded successfully.\n";
    }
    else
    {
        cout << "\nNo saved account found.\n";
        account.createAccount();
    }

    do
    {
        cout << "\n========== BANK MENU ==========\n";
        cout << "1. Deposit Money\n";
        cout << "2. Withdraw Money\n";
        cout << "3. Display Balance\n";
        cout << "4. Exit\n";
        cout << "===============================\n";

        choice = account.getNumber("Enter your choice: ");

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
