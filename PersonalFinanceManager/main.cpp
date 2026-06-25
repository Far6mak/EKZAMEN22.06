#include <iostream>
#include <memory>

#include "FinanceManager.h"
#include "Wallet.h"
#include "DebitCard.h"
#include "CreditCard.h"

using namespace std;

int main()
{

    setlocale(LC_ALL, "Russian");
    FinanceManager manager;

    int choice;

    do
    {
        cout << "\nМЕНЮ\n";
        cout << "1. Показать счета\n";
        cout << "2. Пополнить счет\n";
        cout << "3. Добавить расход\n";
        cout << "4. Отчет за день\n";
        cout << "5. Отчет за неделю\n";
        cout << "6. Отчет за месяц\n";
        cout << "7. ТОП-3 расходов (неделя)\n";
        cout << "8. ТОП-3 расходов (месяц)\n";
        cout << "9. ТОП-3 категорий (неделя)\n";
        cout << "10. ТОП-3 категорий (месяц)\n";
        cout << "11. Создать счет\n";
        cout << "12. Показать названия счетов\n";
        cout << "0. Выход\n";

        cout << "Выбор: ";
        cin >> choice;

        if (choice == 1)
        {
            manager.showAccounts();
        }
        else if (choice == 2)
        {
            string name;
            double amount;

            cout << "Введите название счета: ";
            cin.ignore();
            getline(cin, name);

            cout << "Сумма: ";
            cin >> amount;

            manager.depositToAccount(name, amount);
        }
        else if (choice == 3)
        {
            string name, desc;
            double amount;
            int cat;

            cout << "Название счета: ";
            cin.ignore();
            getline(cin, name);

            cout << "Сумма: ";
            cin >> amount;

            cout << "Категория (0-Producti,1-Transport,2-razvlechenia,3-pokupki,4-Kommunalnie uslugi,5-drugoe): ";
            cin >> cat;

            cout << "Описание: ";
            cin.ignore();
            getline(cin, desc);

            manager.addExpense(
                name,
                amount,
                (Category)cat,
                desc
            );
        }
        else if (choice == 4)
        {
            manager.generateDailyReport();
        }
        else if (choice == 5)
        {
            manager.generateWeeklyReport();
        }
        else if (choice == 6)
        {
            manager.generateMonthlyReport();
        }
        else if (choice == 7)
        {
            manager.generateTopCategoriesWeek();
        }
        else if (choice == 8)
        {
            manager.generateTopCategoriesMonth();
        }
        else if (choice == 9)
        {
            manager.generateTopCategoriesWeek();
        }
        else if (choice == 10)
        {
            manager.generateTopCategoriesMonth();
        }
        else if (choice == 11)
        {
            string name;
            double balance;
            int type;

            cout << "Введите название счета: ";
            cin.ignore();
            getline(cin, name);

            cout << "Начальный баланс: ";
            cin >> balance;

            cout << "Тип счета:\n";
            cout << "1 - Кошелек\n";
            cout << "2 - Дебетовая карта\n";
            cout << "3 - Кредитная карта\n";
            cout << "Ваш выбор: ";
            cin >> type;

            if (type == 1)
            {
                manager.addAccount(make_shared<Wallet>(name, balance));
            }
            else if (type == 2)
            {
                manager.addAccount(make_shared<DebitCard>(name, balance));
            }
            else if (type == 3)
            {
                double limit;

                cout << "Введите кредитный лимит: ";
                cin >> limit;

                manager.addAccount(make_shared<CreditCard>(name, balance, limit));
            }

            cout << "Счет создан!\n";
        }
        else if (choice == 12)
        {
            manager.showAccounts();
        }

    } while (choice != 0);

    cout << "Выход из программы.\n";

    return 0;
}