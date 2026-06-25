#pragma once

#include <vector>
#include <memory>

#include "Account.h"
#include "Expense.h"

using namespace std;

class FinanceManager
{
private:
    vector<shared_ptr<Account>> accounts;
    vector<Expense> expenses;
    bool isExpenseInLastDays(
        const Expense& expense,
        int days) const;

public:

    void generateTopCategoriesWeek() const;

    void generateTopCategoriesMonth() const;

    void generateDailyReport() const;

    void generateWeeklyReport() const;

    void generateMonthlyReport() const;

    void addAccount(shared_ptr<Account> account);

    void showAccounts() const;

    void depositToAccount(
        const string& accountName,
        double amount);

    void addExpense(
        const string& accountName,
        double amount,
        Category category,
        const string& description);

    const vector<Expense>& getExpenses() const;
};