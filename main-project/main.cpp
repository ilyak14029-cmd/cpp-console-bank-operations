#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

#include "bank_operation.h"
#include "file_reader.h"
#include "constants.h"
#include "filter.h"
#include "sorting.h"
#include "processing.h"


void output(bank_operation* op)
{
    cout << "Дата и время..: " << setfill('0')
        << setw(2) << op->operation_date.day << '.'
        << setw(2) << op->operation_date.month << '.'
        << setw(2) << op->operation_date.year << ' '
        << setw(2) << op->operation_time.hour << ':'
        << setw(2) << op->operation_time.minute << ':'
        << setw(2) << op->operation_time.second << '\n';
    cout << "Вид операции..: " << op->type << '\n';
    cout << "Счёт..........: " << op->account << '\n';
    cout << "Сумма.........: " << fixed << setprecision(2) << op->amount << '\n';
    cout << "Назначение....: " << op->purpose << "\n\n";
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    cout << "Лабораторная работа №8. GIT\n";
    cout << "Вариант №7. Банковские операции\n";
    cout << "Автор: Илья Кожемякин\n";
    cout << "Группа: 26Пинж1д\n\n";
    bank_operation* operations[MAX_FILE_ROWS_COUNT];
    int size;
    try
    {
        read("data.txt", operations, size);
        cout << "***** Банковские операции *****\n\n";
        for (int i = 0; i < size; i++)
        {
            output(operations[i]);
        }

        bool (*check_function)(bank_operation*) = NULL;
        cout << "\nВыберите действие:\n";
        cout << "1) Вывести все приходные операции\n";
        cout << "2) Вывести все операции за ноябрь 2021 года\n";
        cout << "3) Отсортировать операции\n";
        cout << "4) Вывести текущую сумму на счёте\n";
        cout << "\nНомер выбранного пункта: ";
        int item;
        if (!(cin >> item))
        {
            throw "Нужно ввести число";
        }
        cout << '\n';
        switch (item)
        {
        case 1:
            check_function = check_bank_operation_by_income;
            cout << "***** Приходные операции *****\n\n";
            break;
        case 2:
            check_function = check_bank_operation_by_date;
            cout << "***** Операции за ноябрь 2021 *****\n\n";
            break;
        case 3:
        {
            void (*sorts[2])(bank_operation * [], int, compare_function) = { selection_sort, quick_sort };
            compare_function compares[2] = { compare_by_purpose, compare_by_account_type_amount };

            cout << "Метод сортировки:\n";
            cout << "1) Сортировка выбором\n";
            cout << "2) Быстрая сортировка\n";
            cout << "\nНомер метода: ";
            int method;
            cin >> method;
            cout << "\nКритерий сортировки:\n";
            cout << "1) По возрастанию назначения платежа\n";
            cout << "2) По возрастанию номера счёта, затем по возрастанию вида операции,\n";
            cout << "   затем по убыванию суммы\n";
            cout << "\nНомер критерия: ";
            int criterion;
            cin >> criterion;
            cout << '\n';
            if (method < 1 || method > 2 || criterion < 1 || criterion > 2)
            {
                throw "Такого пункта нет";
            }
            sorts[method - 1](operations, size, compares[criterion - 1]);
            cout << "***** Отсортированные операции *****\n\n";
            for (int i = 0; i < size; i++)
            {
                output(operations[i]);
            }
            break;
        }
        case 4:
            cout << "***** Сумма на счёте *****\n\n";
            cout << fixed << setprecision(2) << process(operations, size) << "\n\n";
            break;

        default:
            throw "Такого пункта нет";
        }
        if (check_function)
        {
            int new_size;
            bank_operation** filtered = filter(operations, size, check_function, new_size);
            for (int i = 0; i < new_size; i++)
            {
                output(filtered[i]);
            }
            delete[] filtered;
        }
        for (int i = 0; i < size; i++)
        {
            delete operations[i];
        }
    }
    catch (const char* error)
    {
        cout << error << '\n';
    }
    return 0;
}