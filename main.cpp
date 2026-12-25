#include <iostream>
#include <cmath>
#include <Windows.h>
using namespace std;
//
// исходные данные: месяцы и прибыль
double t[4] = { 0, 1, 2, 3 };
double P[4] = { -10, 5, 12, 11 };
double a[4];    // коэффициенты многочлена Ньютона

// значение многочлена в точке x
double newton(double x)
{
    double result = 0;
    double mult = 1;    // скобки (x - t0)(x - t1)...
    for (int i = 0; i < 4; i++)
    {
        result = result + a[i] * mult;
        mult = mult * (x - t[i]);
    }
    return result;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    // ЗАДАНИЕ 1
    // сначала копируем прибыль в массив a
    for (int i = 0; i < 4; i++)
        a[i] = P[i];

    // считаем разделенные разности (идем с конца массива)
    for (int k = 1; k < 4; k++)
        for (int i = 3; i >= k; i--)
            a[i] = (a[i] - a[i - 1]) / (t[i] - t[i - k]);

    cout << "Задание 1" << endl;
    for (int i = 0; i < 4; i++)
        cout << "a" << i << " = " << a[i] << endl;
    cout << "P(1.5) = " << newton(1.5) << endl;
    cout << "Отличие от ручного: " << fabs(newton(1.5) - 9.5) << endl;

    // ЗАДАНИЕ 2
    double left = 0, right = 1;    // отрезок, где прибыль меняет знак
    double eps = 0.001;            // нужная точность
    int count = 0;                 // число итераций

    // делим отрезок пополам, пока погрешность больше eps
    while ((right - left) / 2 > eps)
    {
        double middle = (left + right) / 2;

        if (newton(left) * newton(middle) < 0)
            right = middle;    // корень в левой половине
        else
            left = middle;     // корень в правой половине

        count++;
    }

    double root = (left + right) / 2;

    cout << endl << "Задание 2" << endl;
    cout << "Корень: " << root << endl;
    cout << "Погрешность: " << (right - left) / 2 << endl;
    cout << "Итераций: " << count << endl;
    cout << "Отличие от ручного: " << fabs(root - 0.5625) << endl;

    return 0;
}