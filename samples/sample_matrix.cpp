#include <iostream>
#include "tmatrix.h"

int main()
{
  setlocale(LC_ALL, "Russian");
  try
  {
    size_t n;
    cout << "Размер матриц: ";
    if (!(cin >> n)) return 1;

    TDynamicMatrix<double> a(n), b(n);
    cout << "Матрица A по строкам:" << endl;
    cin >> a;
    cout << "Матрица B по строкам:" << endl;
    cin >> b;

    int op;
    while (true)
    {
      cout << "1) A+B  2) A-B  3) A*B  4) A*число  5) A*вектор  6) A==B  0) выход: ";
      if (!(cin >> op) || op == 0) break;
      if (op == 1) cout << a + b;
      else if (op == 2) cout << a - b;
      else if (op == 3) cout << a * b;
      else if (op == 4)
      {
        double x;
        cout << "Число: ";
        cin >> x;
        cout << a * x;
      }
      else if (op == 5)
      {
        TDynamicVector<double> v(n);
        cout << "Вектор: ";
        cin >> v;
        cout << a * v << endl;
      }
      else if (op == 6) cout << (a == b ? "равны" : "не равны") << endl;
      else cout << "Нет такой операции" << endl;
    }
  }
  catch (const exception& e)
  {
    cout << "Ошибка: " << e.what() << endl;
    return 1;
  }
  return 0;
}
