#pragma once

#include "Account.h"

using namespace std;

class Wallet : public Account
{
public:
    Wallet(const string& name, double balance = 0);
};