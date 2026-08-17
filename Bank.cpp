#include <iostream>
#include <fstream>
#include <cstdio>
#include <limits>
#include <cctype>
#include "Bank.h"

using namespace std;

Bank::Bank()
{
    accountNo = 0;
    name = "";
    balance = 0.0;
}

void Bank::clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool Bank::validName(const string& customerName)
{
    if (customerName.empty())
        return false;

    bool hasLetter = false;

    for (char ch : customerName)
    {
        if (isalpha(static_cast<unsigned char>(ch)))
        {
            hasLetter = true;
        }
        else if (ch != ' ')
        {
            return false;
        }
    }

    return hasLetter;
}

bool Bank::accountExists(int accNo)
{
    ifstream file("accounts.txt");

    if (!file)
        return false;

    int storedAccountNo;
    string storedName;
    double storedBalance;

    while (file >> storedAccountNo)
    {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, storedName);
        file >> storedBalance;

        if (storedAccountNo == accNo)
        {
            file.close();
            return true;
        }
    }

    file.close();
    return false;
}

void Bank::createAccount()
{
    int newAccountNo;

    cout << "\n-------- CREATE ACCOUNT --------\n";

    // Account number validation
    while (true)
    {
        cout << "Enter Account Number: ";

        if (!(cin >> newAccountNo))
        {
            cout << "Invalid account number. Please enter numbers only.\n";
            clearInput();
            continue;
        }

        if (newAccountNo <= 0)
        {
            cout << "Account number must be greater than 0.\n";
            continue;
        }

        if (accountExists(newAccountNo))
        {
            cout << "Account number already exists!\n";
            cout << "Please enter a different account number.\n";
            continue;
        }

        break;
    }

    accountNo = newAccountNo;

    // Customer name validation
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    while (true)
    {
        cout << "Enter Customer Name: ";
        getline(cin, name);

        if (!validName(name))
        {
            cout << "Invalid name! Please use letters and spaces only.\n";
            continue;
        }

        break;
    }

    // Initial balance validation
    while (true)
    {
        cout << "Enter Initial Balance: ";

        if (!(cin >> balance))
        {
            cout << "Invalid amount. Please enter a number.\n";
            clearInput();
            continue;
        }

        if (balance < 0)
        {
            cout << "Balance cannot be negative.\n";
            continue;
        }

        break;
    }

    ofstream file("accounts.txt", ios::app);

    if (!file)
    {
        cout << "\nError: Unable to save account information.\n";
        return;
    }

    file << accountNo << endl;
    file << name << endl;
    file << balance << endl;

    file.close();

    cout << "\nAccount created successfully!\n";
}

void Bank::deposit()
{
    int accNo;
    double amount;
    double updatedBalance = 0;
    bool found = false;

    cout << "\n========== DEPOSIT MONEY ==========\n";

    cout << "Enter Account Number: ";

    if (!(cin >> accNo))
    {
        cout << "Invalid account number.\n";
        clearInput();
        return;
    }

    // Deposit amount validation
    while (true)
    {
        cout << "Enter Amount to Deposit: ";

        if (!(cin >> amount))
        {
            cout << "Invalid amount. Please enter a number.\n";
            clearInput();
            continue;
        }

        if (amount <= 0)
        {
            cout << "Deposit amount must be greater than 0.\n";
            continue;
        }

        break;
    }

    ifstream file("accounts.txt");
    ofstream temp("temp.txt");

    if (!file)
    {
        cout << "No account records found.\n";
        return;
    }

    if (!temp)
    {
        cout << "Error creating temporary file.\n";
        file.close();
        return;
    }

    int storedAccountNo;
    string storedName;
    double storedBalance;

    while (file >> storedAccountNo)
    {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, storedName);
        file >> storedBalance;

        if (storedAccountNo == accNo)
        {
            storedBalance += amount;
            updatedBalance = storedBalance;
            found = true;
        }

        temp << storedAccountNo << endl;
        temp << storedName << endl;
        temp << storedBalance << endl;
    }

    file.close();
    temp.close();

    remove("accounts.txt");
    rename("temp.txt", "accounts.txt");

    if (found)
    {
        cout << "\nAmount deposited successfully!\n";
        cout << "New Balance: " << updatedBalance << endl;
    }
    else
    {
        cout << "\nAccount not found!\n";
    }
}

void Bank::withdraw()
{
    int accNo;
    double amount;
    double updatedBalance = 0;
    bool found = false;
    bool successful = false;

    cout << "\n-------- WITHDRAW MONEY --------\n";

    cout << "Enter Account Number: ";

    if (!(cin >> accNo))
    {
        cout << "Invalid account number.\n";
        clearInput();
        return;
    }

    // Withdrawal amount validation
    while (true)
    {
        cout << "Enter Amount to Withdraw: ";

        if (!(cin >> amount))
        {
            cout << "Invalid amount. Please enter a number.\n";
            clearInput();
            continue;
        }

        if (amount <= 0)
        {
            cout << "Withdrawal amount must be greater than 0.\n";
            continue;
        }

        break;
    }

    ifstream file("accounts.txt");
    ofstream temp("temp.txt");

    if (!file)
    {
        cout << "No account records found.\n";
        return;
    }

    if (!temp)
    {
        cout << "Error creating temporary file.\n";
        file.close();
        return;
    }

    int storedAccountNo;
    string storedName;
    double storedBalance;

    while (file >> storedAccountNo)
    {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, storedName);
        file >> storedBalance;

        if (storedAccountNo == accNo)
        {
            found = true;

            if (storedBalance >= amount)
            {
                storedBalance -= amount;
                updatedBalance = storedBalance;
                successful = true;
            }
            else
            {
                cout << "\nInsufficient balance!\n";
            }
        }

        temp << storedAccountNo << endl;
        temp << storedName << endl;
        temp << storedBalance << endl;
    }

    file.close();
    temp.close();

    remove("accounts.txt");
    rename("temp.txt", "accounts.txt");

    if (!found)
    {
        cout << "\nAccount not found!\n";
    }
    else if (successful)
    {
        cout << "\nWithdrawal successful!\n";
        cout << "New Balance: " << updatedBalance << endl;
    }
}

void Bank::checkBalance()
{
    int accNo;
    bool found = false;

    cout << "\n-------- CHECK BALANCE --------\n";

    cout << "Enter Account Number: ";

    if (!(cin >> accNo))
    {
        cout << "Invalid account number.\n";
        clearInput();
        return;
    }

    ifstream file("accounts.txt");

    if (!file)
    {
        cout << "No account records found.\n";
        return;
    }

    int storedAccountNo;
    string storedName;
    double storedBalance;

    while (file >> storedAccountNo)
    {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, storedName);
        file >> storedBalance;

        if (storedAccountNo == accNo)
        {
            cout << "\nAccount Number : " << storedAccountNo;
            cout << "\nCustomer Name  : " << storedName;
            cout << "\nCurrent Balance: " << storedBalance << endl;

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
    {
        cout << "\nAccount not found!\n";
    }
}

void Bank::displayAccount()
{
    ifstream file("accounts.txt");

    if (!file)
    {
        cout << "\nNo account records found!\n";
        return;
    }

    cout << "\n-------- ALL ACCOUNT DETAILS --------\n";

    int storedAccountNo;
    string storedName;
    double storedBalance;

    while (file >> storedAccountNo)
    {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, storedName);
        file >> storedBalance;

        cout << "\nAccount Number : " << storedAccountNo;
        cout << "\nCustomer Name  : " << storedName;
        cout << "\nBalance        : " << storedBalance;
        cout << "\n-----------------------------------------\n";
    }

    file.close();
}