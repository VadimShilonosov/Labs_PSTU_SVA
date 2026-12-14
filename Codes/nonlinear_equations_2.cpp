#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

double F(double x)
{
    return x * x * x + x - 1.0;
}

double dF(double x)
{
    return 3.0 * x * x + 1.0;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    double x0 = 1.0;
    double eps = 1e-6;
    int maxIter = 1000;

    cout << "Введите начальное приближение x0 и точность eps: ";
    cin >> x0 >> eps;

    double xPrev = x0;
    double xNext = x0;
    int iter = 0;

    do
    {
        double deriv = dF(xPrev);
        if (fabs(deriv) < 1e-12)
        {
            cout << "Производная близка к нулю, деление невозможно." << endl;
            return 1;
        }

        xNext = xPrev - F(xPrev) / deriv;
        iter++;

        if (fabs(xNext - xPrev) < eps)
        {
            break;
        }
        xPrev = xNext;
    } while (iter < maxIter);

    cout << fixed << setprecision(8);
    if (iter == maxIter && fabs(xNext - xPrev) >= eps)
    {
        cout << "Метод не сошелся за " << maxIter << " итераций." << endl;
    }
    else
    {
        cout << "Корень x = " << xNext << endl;
        cout << "Значение F(x) = " << scientific << setprecision(2) << F(xNext) << endl;
        cout << "Число итераций: " << iter << endl;
    }

    return 0;
}
