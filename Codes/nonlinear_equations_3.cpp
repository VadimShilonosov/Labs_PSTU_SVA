#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

double F(double x)
{
    return x * x * x + x - 1.0;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    double a = 0.0;
    double b = 1.0;
    double eps = 1e-6;

    cout << "Введите границы отрезка a, b и точность eps: ";
    cin >> a >> b >> eps;

    if (F(a) * F(b) > 0)
    {
        cout << "На концах отрезка функция имеет одинаковый знак." << endl;
        return 1;
    }

    int iter = 0;
    while ((b - a) / 2.0 > eps)
    {
        double c = (a + b) / 2.0;
        iter++;

        if (F(c) == 0.0)
        {
            a = c;
            b = c;
            break;
        }

        if (F(a) * F(c) < 0)
        {
            b = c;
        }
        else
        {
            a = c;
        }
    }

    double root = (a + b) / 2.0;

    cout << fixed << setprecision(8);
    cout << "Корень x = " << root << endl;
    cout << "Значение F(x) = " << scientific << setprecision(2) << F(root) << endl;
    cout << "Число итераций: " << iter << endl;

    return 0;
}
