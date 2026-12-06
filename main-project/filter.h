#ifndef FILTER_H
#define FILTER_H

#include "bank_operation.h"

bank_operation * *filter(bank_operation * array[], int size, bool (*check)(bank_operation * element), int& result_size);

bool check_bank_operation_by_income(bank_operation* element);

bool check_bank_operation_by_date(bank_operation* element);

#endif