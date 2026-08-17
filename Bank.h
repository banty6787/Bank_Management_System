#ifndef BANK_H
#define BANK_H

#include <string>
using namespace std;

class Bank
{
private:
    int accountNo;
    string name;
    double balance;

    bool accountExists(int accNo);
    bool validName(const string& customerName);
    void clearInput();

public:
    Bank();

    void createAccount();
    void deposit();
    void withdraw();
    void checkBalance();
    void displayAccount();
};

#endif