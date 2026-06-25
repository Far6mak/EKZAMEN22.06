#include "FinanceManager.h"
#include "CategoryHelper.h"
#include <map>
#include <algorithm>
#include "FileManager.h"
#include <iostream>

using namespace std;

void FinanceManager::addAccount(
    shared_ptr<Account> account)
{
    accounts.push_back(account);
}

void FinanceManager::showAccounts() const
{
    cout << "\nSpisok schetov:\n";

    for (const auto& account : accounts)
    {
        cout << account->getName()
            << " | Balance: "
            << account->getBalance()
            << endl;
    }
}

void FinanceManager::depositToAccount(
    const string& accountName,
    double amount)
{
    for (auto& account : accounts)
    {
        if (account->getName() == accountName)
        {
            account->deposit(amount);

            cout << "Schet popolnen na "
                << amount
                << endl;

            return;
        }
    }

    cout << "Schet ne naiden"
        << endl;
}

void FinanceManager::addExpense(
    const string& accountName,
    double amount,
    Category category,
    const string& description)
{
    for (auto& account : accounts)
    {
        if (account->getName() == accountName)
        {
            if (account->withdraw(amount))
            {
                expenses.push_back(
                    Expense(
                        amount,
                        category,
                        description
                    )
                );

                cout << "Rashod uspeshno dobavlen"
                    << endl;
            }
            else
            {
                cout << "Nedostatochn sredtsv"
                    << endl;
            }

            return;
        }
    }

    cout << "Schet ne naiden."
        << endl;
}

const vector<Expense>& FinanceManager::getExpenses() const
{
    return expenses;
}

bool FinanceManager::isExpenseInLastDays(
    const Expense& expense,
    int days) const
{
    time_t currentTime = time(nullptr);

    double difference =
        difftime(
            currentTime,
            expense.getDate());

    return difference <= days * 24 * 60 * 60;
}

void FinanceManager::generateDailyReport() const
{
    string result = "\notchet za den'\n\n";

    double total = 0;

    for (const auto& expense : expenses)
    {
        if (isExpenseInLastDays(expense, 1))
        {
            result += expense.getDescription() + " | ";
            result += categoryToString(expense.getCategory()) + " | ";
            result += to_string(expense.getAmount()) + "\n";

            total += expense.getAmount();
        }
    }

    result += "\nItogo: " + to_string(total) + "\n";

    cout << result;

    FileManager::saveToFile("report_day.txt", result);
}

void FinanceManager::generateWeeklyReport() const
{
    string result = "\notchet za nedelu\n\n";

    double total = 0;

    for (const auto& expense : expenses)
    {
        if (isExpenseInLastDays(expense, 7))
        {
            result += expense.getDescription() + " | ";
            result += categoryToString(expense.getCategory()) + " | ";
            result += to_string(expense.getAmount()) + "\n";

            total += expense.getAmount();
        }
    }

    result += "\nItogo: " + to_string(total) + "\n";

    cout << result;

    FileManager::saveToFile("report_week.txt", result);
    FileManager::saveToFile("top_expenses_week.txt", result);
}

void FinanceManager::generateMonthlyReport() const
{
    string result = "\notchet za  mesyats\n\n";

    double total = 0;

    for (const auto& expense : expenses)
    {
        if (isExpenseInLastDays(expense, 30))
        {
            result += expense.getDescription() + " | ";
            result += categoryToString(expense.getCategory()) + " | ";
            result += to_string(expense.getAmount()) + "\n";

            total += expense.getAmount();
        }
    }

    result += "\nItogo: " + to_string(total) + "\n";

    cout << result;

    FileManager::saveToFile("report_month.txt", result);
    FileManager::saveToFile("top_expenses_month.txt", result);
}

void FinanceManager::generateTopCategoriesWeek() const
{
    cout << "\nTop-3 kategoriy za nedelu\n";

    map<Category, double> totals;

    for (const auto& expense : expenses)
    {
        if (isExpenseInLastDays(expense, 7))
        {
            totals[expense.getCategory()] += expense.getAmount();
        }
    }

    vector<pair<Category, double>> sorted(
        totals.begin(),
        totals.end()
    );

    sort(sorted.begin(), sorted.end(),
        [](const auto& a, const auto& b)
        {
            return a.second > b.second;
        });

    int count = 0;

    for (const auto& item : sorted)
    {
        cout << categoryToString(item.first)
            << " | "
            << item.second
            << endl;

        if (++count == 3) break;
    }
}

void FinanceManager::generateTopCategoriesMonth() const
{
    cout << "\nTop-3 kategoriy za mesyats\n";

    map<Category, double> totals;

    for (const auto& expense : expenses)
    {
        if (isExpenseInLastDays(expense, 30))
        {
            totals[expense.getCategory()] += expense.getAmount();
        }
    }

    vector<pair<Category, double>> sorted(
        totals.begin(),
        totals.end()
    );

    sort(sorted.begin(), sorted.end(),
        [](const auto& a, const auto& b)
        {
            return a.second > b.second;
        });

    int count = 0;

    for (const auto& item : sorted)
    {
        cout << categoryToString(item.first)
            << " | "
            << item.second
            << endl;

        if (++count == 3) break;
    }
}