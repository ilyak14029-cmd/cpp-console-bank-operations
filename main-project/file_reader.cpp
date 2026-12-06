#include "file_reader.h"
#include "constants.h"

#include <fstream>
#include <cstring>
#include <cstdlib>

date convert_date(char* str)
{
    date result;
    char* context = NULL;
    char* part = strtok_s(str, ".", &context);
    result.day = atoi(part);
    part = strtok_s(NULL, ".", &context);
    result.month = atoi(part);
    part = strtok_s(NULL, ".", &context);
    result.year = atoi(part);
    return result;
}

day_time convert_time(char* str)
{
    day_time result;
    char* context = NULL;
    char* part = strtok_s(str, ":", &context);
    result.hour = atoi(part);
    part = strtok_s(NULL, ":", &context);
    result.minute = atoi(part);
    part = strtok_s(NULL, ":", &context);
    result.second = atoi(part);
    return result;
}

void read(const char* file_name, bank_operation* array[], int& size)
{
    std::ifstream file(file_name);
    if (!file.is_open())
    {
        throw "Ошибка открытия файла";
    }
    size = 0;
    char buffer[MAX_STRING_SIZE];
    while (size < MAX_FILE_ROWS_COUNT && file >> buffer)
    {
        bank_operation* item = new bank_operation;
        item->operation_date = convert_date(buffer);
        file >> buffer;
        item->operation_time = convert_time(buffer);
        file >> item->type;
        file >> item->account;
        file >> buffer;
        item->amount = atof(buffer);
        file.get(); // пропуск пробела перед назначением
        file.getline(item->purpose, MAX_STRING_SIZE);
        array[size++] = item;
    }
    file.close();
}