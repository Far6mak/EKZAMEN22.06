#pragma once

#include "Account.h"

using namespace std;

class CreditCard : public Account
{
private:
    double creditLimit;

public:
    CreditCard(
        const string& name,
        double balance,
        double creditLimit);

    bool withdraw(double amount) override;

    double getCreditLimit() const;
};