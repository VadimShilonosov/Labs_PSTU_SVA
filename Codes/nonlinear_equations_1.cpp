#include <iostream>
#include <iomanip>
#include <windows.h>

using namespace std;

double F(double x)
{
    return x * x * x + x - 1.0;
}

double phi(double x)
{
    return 1.0 / (x * x + 1.0);
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    double x0 = 0.5;
    double eps = 1e-6;
    int maxIter = 10000;

    cout << "Введите начальное приближение x0 и точность eps: ";
    cin >> x0 >> eps;

    double xPrev = x0;
    double xNext = x0;
    int iter = 0;

    do
    {
        xPrev = xNext;
        xNext = phi(xPrev);
        iter++;
    } while (fabs(xNext - xPrev) >= eps && iter < maxIter);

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
