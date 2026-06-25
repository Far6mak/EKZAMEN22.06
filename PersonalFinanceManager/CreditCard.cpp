#include "CreditCard.h"

CreditCard::CreditCard(
    const string& name,
    double balance,
    double creditLimit)
    : Account(name, balance)
{
    this->creditLimit = creditLimit;
}

bool CreditCard::withdraw(double amount)
{
    if (balance + creditLimit >= amount)
    {
        balance -= amount;
        return true;
    }

    return false;
}

double CreditCard::getCreditLimit() const
{
    return creditLimit;
}