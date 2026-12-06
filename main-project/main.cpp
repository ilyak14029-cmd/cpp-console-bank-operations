#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

#include "bank_operation.h"
#include "file_reader.h"
#include "constants.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    cout << "Лабораторная работа №8. GIT\n";
    cout << "Вариант №7. Банковские операции\n";
    cout << "Автор: Илья Кожемякин\n\n";
    bank_operation* operations[MAX_FILE_ROWS_COUNT];
    int size;
    try
    {
        read("data.txt", operations, size);
        for (int i = 0; i < size; i++)
        {
            bank_operation* op = operations[i];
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