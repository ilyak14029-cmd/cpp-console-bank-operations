#include "sorting.h"
#include <cstring>

void selection_sort(bank_operation* array[], int size, compare_function compare)
{
    for (int i = 0; i < size - 1; i++)
    {
        int min_index = i;
        for (int j = i + 1; j < size; j++)
        {
            if (compare(array[j], array[min_index]) < 0)
            {
                min_index = j;
            }
        }
        if (min_index != i)
        {
            bank_operation* tmp = array[i];
            array[i] = array[min_index];
            array[min_index] = tmp;
        }
    }
}

static void quick_sort_part(bank_operation* array[], int left, int right, compare_function compare)
{
    int i = left;
    int j = right;
    bank_operation* pivot = array[(left + right) / 2];
    while (i <= j)
    {
        while (compare(array[i], pivot) < 0)
        {
            i++;
        }
        while (compare(array[j], pivot) > 0)
        {
            j--;
        }
        if (i <= j)
        {
            bank_operation* tmp = array[i];
            array[i] = array[j];
            array[j] = tmp;
            i++;
            j--;
        }
    }
    if (left < j)
    {
        quick_sort_part(array, left, j, compare);
    }
    if (i < right)
    {
        quick_sort_part(array, i, right, compare);
    }
}

void quick_sort(bank_operation* array[], int size, compare_function compare)
{
    if (size > 1)
    {
        quick_sort_part(array, 0, size - 1, compare);
    }
}

int compare_by_purpose(bank_operation* first, bank_operation* second)
{
    return strcmp(first->purpose, second->purpose);
}

int compare_by_account_type_amount(bank_operation* first, bank_operation* second)
{
    int result = strcmp(first->account, second->account);
    if (result != 0)
    {
        return result;
    }
    result = strcmp(first->type, second->type);
    if (result != 0)
    {
        return result;
    }
    // сумма по убыванию: большая сумма считается "меньшей"
    if (first->amount > second->amount)
    {
        return -1;
    }
    if (first->amount < second->amount)
    {
        return 1;
    }
    return 0;
}