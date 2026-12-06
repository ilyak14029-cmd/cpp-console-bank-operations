#ifndef BANK_OPERATION_H
#define BANK_OPERATION_H

#include "constants.h"

struct date
{
    int day;
    int month;
    int year;
};

struct day_time
{
    int hour;
    int minute;
    int second;
};

struct bank_operation
{
    date operation_date;
    day_time operation_time;
    char type[MAX_STRING_SIZE];
    char account[MAX_STRING_SIZE];
    double amount;
    char purpose[MAX_STRING_SIZE];
};

#endif