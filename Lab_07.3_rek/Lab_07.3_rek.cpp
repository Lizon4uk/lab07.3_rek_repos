// Lab_07.3_rek.cpp
// Лука Єлизавета
// Лабораторна робота №7.3 рек
// Опрацювання динамічних багатовимірних масивів. Рекурсивний спосіб.
// Варіант 17

#include <iostream>
#include <iomanip>
#include <ctime>
#include <windows.h>
using namespace std;

void createRow(double** a, const int rowNo, const int n, const double Low, const double High, int colNo);
void createRows(double** a, const int n, const double Low, const double High, int rowNo);
void printRow(double** a, const int rowNo, const int n, int colNo);
void printRows(double** a, const int n, int rowNo);
void findMaxForDiagonal(double** a, int n, int d, int i, int j, double& maxVal, int& maxRow, int& maxCol);
void rearrangeDiagonal(double** a, const int n, int d = 0);
void firstNonPositiveRow(double** a, const int n, int& rowNo, int i = 0, int j = 0, bool hasPositive = false);

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    wcout.imbue(locale(".UTF8"));

    srand((unsigned)time(NULL));

    int n;
    wcout << L"Введіть розмір квадратної матриці n = ";
    wcin >> n;

    double Low = -25.0, High = 25.0;

    // Динамічне виділення пам’яті для квадратної матриці
    double** a = new double* [n];
    for (int i = 0; i < n; i++)
        a[i] = new double[n];

    // Створення матриці випадковими числами (рекурсивно)
    createRows(a, n, Low, High, 0);
    wcout << L"\nПочаткова матриця:\n\n";
    printRows(a, n, 0);

    // Перестановка максимальних елементів на головній діагоналі (рекурсивно)
    rearrangeDiagonal(a, n);
    wcout << L"\nМатриця після перестановки головної діагоналі:\n\n";
    printRows(a, n, 0);

    // Пошук першого рядка без додатніх елементів (рекурсивно)
    int rowNo = -1;
    firstNonPositiveRow(a, n, rowNo);
    if (rowNo != -1)
        wcout << L"\nПерший рядок без додатніх елементів: " << rowNo << endl;
    else
        wcout << L"\nУсі рядки містять додатні елементи.";

    // Звільнення пам’яті
    for (int i = 0; i < n; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}

// Рекурсивна функція створення одного рядка матриці випадкових чисел
void createRow(double** a, const int rowNo, const int n, const double Low, const double High, int colNo)
{
    a[rowNo][colNo] = Low + (High - Low) * (rand() / double(RAND_MAX));
    if (colNo < n - 1)
        createRow(a, rowNo, n, Low, High, colNo + 1);
}

// Рекурсивна функція створення усіх рядків матриці випадкових чисел
void createRows(double** a, const int n, const double Low, const double High, int rowNo)
{
    createRow(a, rowNo, n, Low, High, 0);
    if (rowNo < n - 1)
        createRows(a, n, Low, High, rowNo + 1);
}

// Рекурсивна функція виведення одного рядка матриці на екран
void printRow(double** a, const int rowNo, const int n, int colNo)
{
    wcout << fixed << setprecision(2) << setw(8) << a[rowNo][colNo];
    if (colNo < n - 1)
        printRow(a, rowNo, n, colNo + 1);
    else
        wcout << endl << endl;
}

// Рекурсивна функція виведення усіх рядків матриці на екран
void printRows(double** a, const int n, int rowNo)
{
    printRow(a, rowNo, n, 0);
    if (rowNo < n - 1)
        printRows(a, n, rowNo + 1);
}

// Рекурсивна функція пошуку максимального елемента серед невикористаних для діагоналі
void findMaxForDiagonal(double** a, int n, int d, int i, int j, double& maxVal, int& maxRow, int& maxCol)
{
    if (i == n) return;

    if (j == n)
    {
        findMaxForDiagonal(a, n, d, i + 1, 0, maxVal, maxRow, maxCol);
        return;
    }
    // Пропускаємо вже розміщені елементи на попередніх діагоналях
    if (!(i == j && i < d))
    {
        if (a[i][j] > maxVal)
        {
            maxVal = a[i][j];
            maxRow = i;
            maxCol = j;
        }
    }
    findMaxForDiagonal(a, n, d, i, j + 1, maxVal, maxRow, maxCol);
}

// Рекурсивна функція перестановки максимальних елементів на головній діагоналі
void rearrangeDiagonal(double** a, const int n, int d)
{
    if (d == n) return;

    double maxVal = a[d][d];
    int maxRow = d, maxCol = d;

    findMaxForDiagonal(a, n, d, 0, 0, maxVal, maxRow, maxCol);

    swap(a[d][d], a[maxRow][maxCol]);

    rearrangeDiagonal(a, n, d + 1);
}

// Рекурсивна функція пошуку першого рядка без додатніх елементів
void firstNonPositiveRow(double** a, const int n, int& rowNo, int i, int j, bool hasPositive)
{
    if (i == n) return;

    if (a[i][j] > 0) hasPositive = true;

    if (j < n - 1)
        firstNonPositiveRow(a, n, rowNo, i, j + 1, hasPositive);
    else
    {
        if (!hasPositive && rowNo == -1) rowNo = i;
        firstNonPositiveRow(a, n, rowNo, i + 1, 0, false);
    }
}