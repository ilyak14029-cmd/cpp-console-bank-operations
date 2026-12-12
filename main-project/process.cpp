#include "processing.h"
#include <cstring>

double process(bank_operation* array[], int size)
{
    double total = 0;
    for (int i = 0; i < size; i++)
    {
        if (strcmp(array[i]->type, "приход") == 0)
        {
            total += array[i]->amount;
        }
        else if (strcmp(array[i]->type, "расход") == 0)
        {
            total -= array[i]->amount;
        }
    }
    return total;
}