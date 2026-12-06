#include <iostream>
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
            cout << operations[i]->operation_date.day << ' ';
            cout << operations[i]->operation_date.month << ' ';
            cout << operations[i]->operation_date.year << '\n';
            cout << operations[i]->operation_time.hour << ' ';
            cout << operations[i]->operation_time.minute << ' ';
            cout << operations[i]->operation_time.second << '\n';
            cout << operations[i]->type << '\n';
            cout << operations[i]->account << '\n';
            cout << operations[i]->amount << '\n';
            cout << operations[i]->purpose << "\n\n";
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