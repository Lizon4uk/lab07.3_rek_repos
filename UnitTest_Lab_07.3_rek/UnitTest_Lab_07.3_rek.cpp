#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_07.3_rek/Lab_07.3_rek.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab073rek
{
	TEST_CLASS(UnitTestLab073rek)
	{
	public:
		
        TEST_METHOD(TestRearrangeDiagonal)
        {
            const int n = 3;
            double** a = new double* [n];
            for (int i = 0; i < n; i++)
                a[i] = new double[n];

            a[0][0] = 1; a[0][1] = 2; a[0][2] = 3;
            a[1][0] = 4; a[1][1] = 5; a[1][2] = 6;
            a[2][0] = 7; a[2][1] = 8; a[2][2] = 9;

            rearrangeDiagonal(a, n);

            Assert::AreEqual(9.0, a[0][0], 1e-9);
            Assert::AreEqual(8.0, a[1][1], 1e-9);
            Assert::AreEqual(7.0, a[2][2], 1e-9);

            for (int i = 0; i < n; i++)
                delete[] a[i];
            delete[] a;
        }

        TEST_METHOD(TestFirstNonPositiveRow)
        {
            const int n = 3;
            double** a = new double* [n];
            for (int i = 0; i < n; i++)
                a[i] = new double[n];

            a[0][0] = 1;  a[0][1] = -1; a[0][2] = 0;
            a[1][0] = -3; a[1][1] = -2; a[1][2] = -1;
            a[2][0] = 2;  a[2][1] = 3;  a[2][2] = -1;

            int row = -1;
                firstNonPositiveRow(a, n, row);
            Assert::AreEqual(1, row);

            a[0][0] = 1; a[0][1] = 1; a[0][2] = 1;
            a[1][0] = 1; a[1][1] = 1; a[1][2] = 1;
            a[2][0] = 1; a[2][1] = 1; a[2][2] = 1;

            row = -1;
            firstNonPositiveRow(a, n, row);
            Assert::AreEqual(-1, row);

            for (int i = 0; i < n; i++)
                delete[] a[i];
            delete[] a;
        }
	};
}