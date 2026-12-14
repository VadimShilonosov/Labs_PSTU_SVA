#include <iostream>
#include <windows.h>

using namespace std;

int* make_mas(int n)
{
    int* mas = new int[n];
    for (int i = 0; i < n; i++)
    {
        mas[i] = rand() % 71 - 20;
    }
    return mas;
}

void print_mas(int* mas, int n)
{
    if (n <= 0 || mas == NULL)
    {
        cout << "Массив пуст" << endl;
        return;
    }
    for (int i = 0; i < n; i++)
    {
        cout << mas[i] << " ";
    }
    cout << endl;
}

int* transform_mas(int* mas, int n, int key, int& new_n)
{
    double sum = 0.0;
    for (int i = 0; i < n; i++)
    {
        sum += mas[i];
    }
    double avg = sum / n;
    cout << "Среднее арифметическое: " << avg << endl;

    int cnt = 0;
    for (int i = 0; i < n; i++)
    {
        if (mas[i] >= avg) cnt++;
    }

    new_n = cnt + 1;
    int* res = new int[new_n];
    res[0] = key;

    int j = 1;
    for (int i = 0; i < n; i++)
    {
        if (mas[i] >= avg) res[j++] = mas[i];
    }

    return res;
}

void delete_mas(int* mas)
{
    delete[] mas;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    srand((unsigned int)time(NULL));

    int n;
    cout << "Введите размер массива: ";
    cin >> n;
    if (n <= 0)
    {
        cout << "Размер массива должен быть положительным" << endl;
        return 1;
    }

    int key;
    cout << "Введите значение ключа для добавления в начало: ";
    cin >> key;

    int* mas = make_mas(n);
    cout << "Исходный массив: ";
    print_mas(mas, n);

    int new_n = 0;
    int* res = transform_mas(mas, n, key, new_n);

    cout << "Результирующий массив: ";
    print_mas(res, new_n);

    delete_mas(mas);
    delete_mas(res);

    return 0;
}
