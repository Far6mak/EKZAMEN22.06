#include "Expense.h"

Expense::Expense(
    double amount,
    Category category,
    const string& description)
{
    this->amount = amount;
    this->category = category;
    this->description = description;

    date = time(nullptr);
}

double Expense::getAmount() const
{
    return amount;
}

Category Expense::getCategory() const
{
    return category;
}

string Expense::getDescription() const
{
    return description;
}

time_t Expense::getDate() const
{
    return date;
}