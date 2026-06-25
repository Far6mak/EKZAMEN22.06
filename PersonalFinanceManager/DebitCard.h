#pragma once

#include "Account.h"

using namespace std;

class DebitCard : public Account
{
public:
    DebitCard(const string& name, double balance = 0);
};