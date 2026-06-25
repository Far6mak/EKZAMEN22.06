#pragma once

#include <string>

using namespace std;

class Account
{
protected:
    string name;
    double balance;

public:
    Account(const string& name, double balance = 0);

    virtual ~Account() = default;

    virtual void deposit(double amount);

    virtual bool withdraw(double amount);

    string getName() const;

    double getBalance() const;
};