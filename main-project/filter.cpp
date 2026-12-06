#include "filter.h"
#include <cstring>

bank_operation** filter(bank_operation* array[], int size, bool (*check)(bank_operation* element), int& result_size)
{
    bank_operation** result = new bank_operation * [size];
    result_size = 0;
    for (int i = 0; i < size; i++)
    {
        if (check(array[i]))
        {
            result[result_size++] = array[i];
        }
    }
    return result;
}

bool check_bank_operation_by_income(bank_operation* element)
{
    return strcmp(element->type, "приход") == 0;
}

bool check_bank_operation_by_date(bank_operation* element)
{
    return element->operation_date.month == 11 && element->operation_date.year == 21;
}