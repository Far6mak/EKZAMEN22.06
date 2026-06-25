#include "Account.h"

Account::Account(const string& name, double balance)
{
    this->name = name;
    this->balance = balance;
}

void Account::deposit(double amount)
{
    if (amount > 0)
    {
        balance += amount;
    }
}

bool Account::withdraw(double amount)
{
    if (amount <= balance)
    {
        balance -= amount;
        return true;
    }

    return false;
}

string Account::getName() const
{
    return name;
}

double Account::getBalance() const
{
    return balance;
}