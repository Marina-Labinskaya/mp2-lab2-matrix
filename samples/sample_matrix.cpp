// ННГУ, ИИТММ, Курс "Алгоритмы и структуры данных"
//
// Copyright (c) Сысоев А.В.
//
// Тестирование матриц

#include <iostream>
#include <exception>
#include "tmatrix.h"
//---------------------------------------------------------------------------

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Тестирование класса работы с матрицами" << endl;

    try
    {
        int mode = 0;
        cout << "Выберите режим:\n"
             << "1 - автоматическое заполнение (как в примере)\n"
             << "2 - ввод матриц с клавиатуры\n"
             << "> ";
        cin >> mode;

        size_t n = 5;
        if (mode == 2)
        {
            cout << "Введите размер квадратных матриц: ";
            cin >> n;
        }

        TDynamicMatrix<int> a(n), b(n), c(n);
        TDynamicVector<int> v(n);
        int scalar = 2;

        if (mode == 2)
        {
            cout << "Введите элементы матрицы A (" << n << "x" << n << "):\n";
            cin >> a;
            cout << "Введите элементы матрицы B (" << n << "x" << n << "):\n";
            cin >> b;
            cout << "Введите вектор v (" << n << " элементов):\n";
            cin >> v;
            cout << "Введите скаляр: ";
            cin >> scalar;
        }
        else
        {
            for (size_t i = 0; i < n; i++)
            {
                v[i] = static_cast<int>(i + 1);
                for (size_t j = i; j < n; j++)
                {
                    a[i][j] = static_cast<int>(i * 10 + j);
                    b[i][j] = static_cast<int>((i * 10 + j) * 100);
                }
            }
        }

        cout << "\nMatrix a:\n" << a << endl;
        cout << "Matrix b:\n" << b << endl;

        c = a + b;
        cout << "a + b:\n" << c << endl;

        c = a - b;
        cout << "a - b:\n" << c << endl;

        c = a * b;
        cout << "a * b:\n" << c << endl;

        c = a * scalar;
        cout << "a * " << scalar << ":\n" << c << endl;

        cout << "Vector v: " << v << endl;
        cout << "a * v: " << (a * v) << endl;

        TDynamicMatrix<int> aCopy(a);
        cout << "\na == aCopy: " << (a == aCopy ? "true" : "false") << endl;
        cout << "a == b: " << (a == b ? "true" : "false") << endl;
    }
    catch (const exception& e)
    {
        cerr << "Ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}
//---------------------------------------------------------------------------