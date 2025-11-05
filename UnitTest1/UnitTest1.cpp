#include "pch.h"
#include "CppUnitTest.h"
#include "../../lab_7_3_rec/lab_7_3_rec.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:
        TEST_METHOD(TestMethod1)
        {
            int mult;

            int** matr = new int* [3];
            for (int i = 0; i < 3; i++)
                matr[i] = new int[3];


            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    matr[i][j] = i + 1;


            mult = Mult_Rows(matr, 3, 2, 0, 1);
            Assert::AreEqual(27, mult);

        }
    };
}