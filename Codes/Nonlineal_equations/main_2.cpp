#include <iostream>  //МЕТОД НЬЮТОНА
#include <iomanip>   //МЕТОД НЬЮТОНА
#include <windows.h> //МЕТОД НЬЮТОНА

using namespace std;

typedef double (*FuncPtr)(double); // тип указатель на функцию уравнения

// функция F(x) = x - 2 + sin(1 / x)
double F(double x) 
{
    return x - 2.0 + sin(1.0 / x);
}

// первая производная F'(x) = 1 - cos(1 / x) / (x * x)
double dF(double x) 
{
    return 1.0 - cos(1.0 / x) / (x * x);
}

// принимает указатели на функцию f и её производную df, отрезок [a; b] и точность eps
double solveNewton(FuncPtr f, FuncPtr df, double a, double b, double eps, int& iterCount) 
{
    // Выбираем начальное приближение x0 = b = 2.0, так как выполняется условие F(x0) * F''(x0) > 0
    double xPrev = b;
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
        // Формула метода Ньютона: x_{n+1} = x_n - F(x_n) / F'(x_n)
        xNext = xPrev - f(xPrev) / df(xPrev);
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
    double eps = 0.0001;     // точность (по условию не менее 0.001)
    double exact = 1.3077;   // точное значение из таблицы вариантов
    int iterations = 0;

    cout << "=== МЕТОД НЬЮТОНА (Вар. 25) ===" << endl;
    cout << "Уравнение: x - 2 + sin(1/x) = 0 на отрезке [" << a << "; " << b << "]" << endl;
    cout << "Введите точность eps (например, 0.0001): ";
    cin >> eps;

    double root = solveNewton(F, dF, a, b, eps, iterations);

    cout << fixed << setprecision(6);
    cout << "\nРезультаты вычислений:" << endl;
    cout << "Найденный корень x      = " << root << endl;
    cout << "Точное значение (табл.) = " << exact << endl;
    cout << "Абсолютная погрешность  = " << fabs(root - exact) << endl;
    cout << "Невязка F(x)            = " << scientific << setprecision(2) << F(root) << endl;
    cout << "Количество итераций     = " << iterations << endl;

    return 0;
}
