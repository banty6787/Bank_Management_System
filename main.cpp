#include <iostream>
#include <limits>
#include "Bank.h"

using namespace std;

int main()
{
    Bank bank;
    int choice;

    do
    {
        cout << "\n\n-----------------------------------";
        cout << "\n       BANK MANAGEMENT SYSTEM";
        cout << "\n-----------------------------------";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. Display All Accounts";
        cout << "\n6. Exit";
        cout << "\n-----------------------------------";
        cout << "\nEnter your choice: ";

        if (!(cin >> choice))
        {
            cout << "\nInvalid choice! Please enter a number.\n";

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            continue;
        }

        switch (choice)
        {
        case 1:
            bank.createAccount();
            break;

        case 2:
            bank.deposit();
            break;

        case 3:
            bank.withdraw();
            break;

        case 4:
            bank.checkBalance();
            break;

        case 5:
            bank.displayAccount();
            break;

        case 6:
            cout << "\nThank you for using Bank Management System!\n";
            break;

        default:
            cout << "\nInvalid choice! Please select 1 to 6.\n";
        }

    } while (choice != 6);

    return 0;
}