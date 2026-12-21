#include <iostream>  //МЕТОД ИТЕРАЦИЙ
#include <iomanip>   //МЕТОД ИТЕРАЦИЙ
#include <windows.h> //МЕТОД ИТЕРАЦИЙ

using namespace std;

typedef double (*FuncPtr)(double); // тип указатель на функцию уравнения

double F(double x) // функция F(x) = x - 2 + sin(1 / x)

{
    return x - 2.0 + sin(1.0 / x);
}

// принимает указатель на функцию f, границы отрезка [a; b], коэффициент lambda и точность eps
double solveIteration(FuncPtr f, double a, double b, double lambda, double eps, int& iterCount)
{
    double xPrev = (a + b) / 2.0; // начальное приближение x0 из отрезка [1; 2]
    double xNext = xPrev;
    int maxIter = 10000;
    iterCount = 0;

    cout << "\nПошаговый ход вычислений:" << endl;
    cout << "-----------------------------------------------------------------" << endl;
    cout << left << setw(8) << "Шаг"
        << setw(18) << "x_prev"
        << setw(18) << "x_next"
        << setw(18) << "|x_next - x_prev|" << endl;
    cout << "-----------------------------------------------------------------" << endl;
    cout << fixed << setprecision(6);

    do {
        xPrev = xNext;
        xNext = xPrev + lambda * f(xPrev);
        iterCount++;

        cout << left << setw(8) << iterCount
            << setw(18) << xPrev
            << setw(18) << xNext
            << setw(18) << fabs(xNext - xPrev) << endl;
    } while (fabs(xNext - xPrev) >= eps && iterCount < maxIter);

    cout << "-----------------------------------------------------------------" << endl;

    return xNext;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    double a = 1.0;          // левая граница отрезка [1; 2]
    double b = 2.0;          // правая граница отрезка [1; 2]
    double lambda = -1.0;    // параметр сходимости (при lambda = -1: |f'(x)| < 1)
    double eps = 0.0001;     // точность (по условию не менее 0.001)
    double exact = 1.3077;   // точное значение из таблицы вариантов
    int iterations = 0;

    cout << "=== МЕТОД ИТЕРАЦИЙ (Вар. 25) ===" << endl;
    cout << "Уравнение: x - 2 + sin(1/x) = 0 на отрезке [" << a << "; " << b << "]" << endl;
    cout << "Введите точность eps (например, 0.0001): ";
    cin >> eps;

    double root = solveIteration(F, a, b, lambda, eps, iterations);

    cout << fixed << setprecision(6);
    cout << "\nРезультаты вычислений:" << endl;
    cout << "Найденный корень x     = " << root << endl;
    cout << "Точное значение (табл.) = " << exact << endl;
    cout << "Абсолютная погрешность  = " << fabs(root - exact) << endl;
    cout << "Невязка F(x)            = " << scientific << setprecision(2) << F(root) << endl;
    cout << "Количество итераций     = " << iterations << endl;

    return 0;
}
