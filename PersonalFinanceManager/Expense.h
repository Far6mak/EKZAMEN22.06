#pragma once

#include <string>
#include <ctime>

#include "Category.h"

using namespace std;

class Expense
{
private:
    double amount;
    Category category;
    string description;
    time_t date;

public:
    Expense(
        double amount,
        Category category,
        const string& description);

    double getAmount() const;

    Category getCategory() const;

    string getDescription() const;

    time_t getDate() const;
};