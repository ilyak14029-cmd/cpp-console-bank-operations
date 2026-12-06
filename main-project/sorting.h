#ifndef SORTING_H
#define SORTING_H

#include "bank_operation.h"

typedef int (*compare_function)(bank_operation* first, bank_operation* second);

void selection_sort(bank_operation* array[], int size, compare_function compare);
void quick_sort(bank_operation* array[], int size, compare_function compare);

int compare_by_purpose(bank_operation* first, bank_operation* second);

int compare_by_account_type_amount(bank_operation* first, bank_operation* second);

#endif