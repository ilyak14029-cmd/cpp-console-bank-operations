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

    TEST_CLASS(unittestproject)
    {
    public:
        TEST_METHOD(TestSingleIncome)
        {
            bank_operation* array[1];
            array[0] = build_operation("приход", 100);
            Assert::AreEqual(100.0, process(array, 1));
            delete array[0];
        }
    };
}