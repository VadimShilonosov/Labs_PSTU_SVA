#include <iostream>
#include <cstdarg>
#include <windows.h>

using namespace std;

int count(int k, ...)
{
    va_list args;
    va_start(args, k);

    int total = 0;

    for (int i = 0; i < k; i++)
    {
        int num = va_arg(args, int);
        if (num % 3 == 0) total++;
    }

    va_end(args);
    return total;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    int res1 = count(4, 3, 7, 9, 10);
    cout << "Для 4 параметров (3, 7, 9, 10) кратных 3: " << res1 << endl;

    int res2 = count(8, 1, 2, 3, 4, 5, 6, 12, 15);
    cout << "Для 8 параметров (1, 2, 3, 4, 5, 6, 12, 15) кратных 3: " << res2 << endl;

    int res3 = count(12, 0, -3, -6, 8, 11, 14, 18, 21, 22, 27, 30, 31);
    cout << "Для 12 параметров (0, -3, -6, 8, 11, 14, 18, 21, 22, 27, 30, 31) кратных 3: " << res3 << endl;

    return 0;
}
