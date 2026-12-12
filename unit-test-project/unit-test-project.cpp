#include "pch.h"
#include "CppUnitTest.h"
#include "../main-project/bank_operation.h"
#include "../main-project/processing.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace unittestproject
{
    bank_operation* build_operation(const char* type, double amount)
    {
        bank_operation* result = new bank_operation;
        strcpy_s(result->type, type);
        result->amount = amount;
        return result;
    }

    void delete_operations(bank_operation* array[], int size)
    {
        for (int i = 0; i < size; i++)
        {
            delete array[i];
        }
    }

    TEST_CLASS(unittestproject)
    {
    public:
        TEST_METHOD(TestSingleIncome)
        {
            bank_operation* array[1];
            array[0] = build_operation("приход", 100);
            Assert::AreEqual(100.0, process(array, 1));
            delete_operations(array, 1);
        }

        TEST_METHOD(TestIncomeAndExpense)
        {
            bank_operation* array[2];
            array[0] = build_operation("приход", 500);
            array[1] = build_operation("расход", 200);
            Assert::AreEqual(300.0, process(array, 2));
            delete_operations(array, 2);
        }

        TEST_METHOD(TestNegativeBalance)
        {
            bank_operation* array[3];
            array[0] = build_operation("приход", 100);
            array[1] = build_operation("расход", 150.5);
            array[2] = build_operation("расход", 50);
            Assert::AreEqual(-100.5, process(array, 3));
            delete_operations(array, 3);
        }

        TEST_METHOD(TestOnlyExpense)
        {
            bank_operation* array[1];
            array[0] = build_operation("расход", 50);
            Assert::AreEqual(-50.0, process(array, 1));
            delete_operations(array, 1);
        }
        TEST_METHOD(TestEmpty)
        {
            bank_operation* array[1];
            Assert::AreEqual(0.0, process(array, 0));
        }
    };
}