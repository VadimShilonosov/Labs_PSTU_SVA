#include <iostream>  //МЕТОД ПОЛОВИННОГО ДЕЛЕНИЯ
#include <iomanip>   //МЕТОД ПОЛОВИННОГО ДЕЛЕНИЯ
#include <windows.h> //МЕТОД ПОЛОВИННОГО ДЕЛЕНИЯ

using namespace std;

typedef double (*FuncPtr)(double); // тип указатель на функцию уравнения

double F(double x) // функция F(x) = x - 2 + sin(1 / x)
{
    return x - 2.0 + sin(1.0 / x);
}

// принимает указатель на функцию f, границы отрезка [a; b] и точность eps
double solveBisection(FuncPtr f, double a, double b, double eps, int& iterCount)
{
    double x0 = a;
    iterCount = 0;

    cout << "\nПошаговый ход вычислений:" << endl;
    cout << "-------------------------------------------------------------------------------------" << endl;
    cout << left << setw(7) << "Шаг"
        << setw(15) << "a"
        << setw(15) << "b"
        << setw(15) << "x0"
        << setw(16) << "F(x0)"
        << setw(15) << "|b - a|" << endl;
    cout << "-------------------------------------------------------------------------------------" << endl;
    cout << fixed << setprecision(6);

    do {
        x0 = (a + b) / 2.0;
        iterCount++;

        cout << left << setw(7) << iterCount
            << setw(15) << a
            << setw(15) << b
            << setw(15) << x0
            << setw(16) << f(x0)
            << setw(15) << fabs(b - a) << endl;

        if (f(a) * f(x0) < 0.0)
            b = x0;
        else
            a = x0;
    } while (fabs(f(x0)) > eps && fabs(b - a) > eps);

    cout << "-------------------------------------------------------------------------------------" << endl;

    return x0;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    double a = 1.0;          // левая граница отрезка [1; 2]
    double b = 2.0;          // правая граница отрезка [1; 2]
    double eps = 0.0001;     // точность (по условию не менее 0.001)
    double exact = 1.3077;   // точное значение из таблицы вариантов
    int iterations = 0;

    cout << "=== МЕТОД ПОЛОВИННОГО ДЕЛЕНИЯ (Вар. 25) ===" << endl;
    cout << "Уравнение: x - 2 + sin(1/x) = 0 на отрезке [" << a << "; " << b << "]" << endl;
    cout << "Введите точность eps (например, 0.0001): ";
    cin >> eps;

    double root = solveBisection(F, a, b, eps, iterations);

    cout << fixed << setprecision(6);
    cout << "\nРезультаты вычислений:" << endl;
    cout << "Найденный корень x      = " << root << endl;
    cout << "Точное значение (табл.) = " << exact << endl;
    cout << "Абсолютная погрешность  = " << fabs(root - exact) << endl;
    cout << "Невязка F(x)            = " << scientific << setprecision(2) << F(root) << endl;
    cout << "Количество итераций     = " << iterations << endl;

    return 0;
}
