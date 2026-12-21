#include <iostream>   //СТЕК
#include <fstream>    //СТЕК
#include <windows.h>  //СТЕК

using namespace std;

struct StNode // узел стека
{
    int key;
    StNode* next;
};

void pushStack(StNode*& top, int val) // положить элемент на вершину стека
{
    StNode* node = new StNode;
    node->key = val;
    node->next = top;
    top = node;
}

bool popStack(StNode*& top, int& val) // снять элемент с вершины стека
{
    if (top == nullptr)
    {
        return false;
    }
    StNode* tmp = top;
    val = tmp->key;
    top = top->next;
    delete tmp;
    return true;
}

void destroyStack(StNode*& top) // полное удаление стека
{
    int dummy;
    while (popStack(top, dummy))
    {
    }
}

void createStack(StNode*& top, const int arr[], int n) // создание стека (arr[0] окажется на вершине)
{
    top = nullptr;
    for (int i = n - 1; i >= 0; i--)
    {
        pushStack(top, arr[i]);
    }
}

void printStack(StNode*& top) // вывод стека от вершины к дну через вспомогательный стек
{
    if (top == nullptr)
    {
        cout << "Стек пустой" << endl;
        return;
    }
    StNode* buf = nullptr;
    int x;
    while (popStack(top, x))
    {
        cout << x << " ";
        pushStack(buf, x);
    }
    while (popStack(buf, x))
    {
        pushStack(top, x);
    }
    cout << endl;
}

void pushBottomStack(StNode*& top, int val) // добавление элемента в конец (на дно) стека
{
    StNode* buf = nullptr;
    int x;
    while (popStack(top, x))
    {
        pushStack(buf, x);
    }
    pushStack(top, val);
    while (popStack(buf, x))
    {
        pushStack(top, x);
    }
}

void insertAtStack(StNode*& top, int idx, int val) // добавление элемента по индексу idx от вершины
{
    if (idx <= 0 || top == nullptr)
    {
        pushStack(top, val);
        return;
    }
    StNode* buf = nullptr;
    int x;
    int i = 0;
    while (i < idx && popStack(top, x))
    {
        pushStack(buf, x);
        i++;
    }
    pushStack(top, val);
    while (popStack(buf, x))
    {
        pushStack(top, x);
    }
}

void insertBeforeKeyStack(StNode*& top, int target, int val) // добавление элемента перед первым найденным ключом target
{
    StNode* buf = nullptr;
    int x;
    bool inserted = false;
    while (popStack(top, x))
    {
        if (!inserted && x == target)
        {
            pushStack(buf, val);
            inserted = true;
        }
        pushStack(buf, x);
    }
    while (popStack(buf, x))
    {
        pushStack(top, x);
    }
}

void insertAfterKeyStack(StNode*& top, int target, int val) // добавление элемента после первого найденного ключа target
{
    StNode* buf = nullptr;
    int x;
    bool inserted = false;
    while (popStack(top, x))
    {
        pushStack(buf, x);
        if (!inserted && x == target)
        {
            pushStack(buf, val);
            inserted = true;
        }
    }
    while (popStack(buf, x))
    {
        pushStack(top, x);
    }
}

void deleteKAtStack(StNode*& top, int idx, int k) // удаление k элементов начиная с индекса idx от вершины
{
    if (top == nullptr || k <= 0 || idx < 0)
    {
        return;
    }
    StNode* buf = nullptr;
    int x;
    int i = 0;
    while (i < idx && popStack(top, x))
    {
        pushStack(buf, x);
        i++;
    }
    for (int j = 0; j < k && popStack(top, x); j++)
    {
    }
    while (popStack(buf, x))
    {
        pushStack(top, x);
    }
}

void insertKAtStack(StNode*& top, int idx, const int vals[], int k) // добавление k элементов начиная с индекса idx от вершины
{
    for (int i = 0; i < k; i++)
    {
        insertAtStack(top, idx + i, vals[i]);
    }
}

void swapFirstLastStack(StNode*& top) // вариант 27: обмен первого (верхнего) и последнего (нижнего) элементов
{
    if (top == nullptr || top->next == nullptr)
    {
        return;
    }
    int firstVal;
    popStack(top, firstVal);

    StNode* buf = nullptr;
    int x;
    while (popStack(top, x))
    {
        pushStack(buf, x);
    }

    int lastVal;
    popStack(buf, lastVal);

    pushStack(top, firstVal);
    while (popStack(buf, x))
    {
        pushStack(top, x);
    }
    pushStack(top, lastVal);
}

void insertionSortStack(StNode*& top) // сортировка стека вставками по возрастанию (минимум на вершине)
{
    int counter = 0;
    cout << "--- СОРТИРОВКА ВСТАВКОЙ ---" << endl << endl;
    StNode* sorted = nullptr; // держим отсортированные элементы так, чтобы максимум был на вершине sorted
    int cur;
    while (popStack(top, cur))
    {
        counter++;
        int s;
        int moved = 0;
        while (popStack(sorted, s))
        {
            if (s > cur)
            {
                pushStack(top, s);
                moved++;
            }
            else
            {
                pushStack(sorted, s);
                break;
            }
        }
        pushStack(sorted, cur);
        for (int i = 0; i < moved; i++)
        {
            popStack(top, s);
            pushStack(sorted, s);
        }
        cout << "Шаг " << counter << " -  неотсортированный стек: ";
        printStack(top);
        cout << "          отсортированный стек: ";
        printStack(sorted);
    }
    int x;
    while (popStack(sorted, x))
    {
        pushStack(top, x); // разворачиваем стек
    }
    cout << endl;
}

void saveStack(StNode*& top, const char* filename) // сохранение стека в файл (от вершины к дну)
{
    ofstream fout(filename);
    StNode* buf = nullptr;
    int x;
    while (popStack(top, x))
    {
        fout << x << " ";
        pushStack(buf, x);
    }
    while (popStack(buf, x))
    {
        pushStack(top, x);
    }
    fout.close();
}

void loadStack(StNode*& top, const char* filename) // восстановление стека из файла с сохранением порядка
{
    destroyStack(top);
    ifstream fin(filename);
    StNode* buf = nullptr;
    int x;
    while (fin >> x)
    {
        pushStack(buf, x);
    }
    fin.close();
    while (popStack(buf, x))
    {
        pushStack(top, x);
    }
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    int initArr[6] = { 24, 7, 15, 3, 19, 11 };
    int addBatch[2] = { 42, 8 };

    cout << "=== СТЕК (принцып LIFO) ===" << endl;
    StNode* stTop = nullptr;
    createStack(stTop, initArr, 6);
    cout << "Исходный стек: ";
    printStack(stTop);

    pushStack(stTop, 50);
    cout << "После добавления 50 в начало (на вершину): ";
    printStack(stTop);

    pushBottomStack(stTop, 60);
    cout << "После добавления 60 в конец (на дно): ";
    printStack(stTop);

    insertAtStack(stTop, 3, 77);
    cout << "После добавления 77 по индексу 3: ";
    printStack(stTop);

    insertBeforeKeyStack(stTop, 15, 88);
    cout << "После добавления 88 перед элементом 15: ";
    printStack(stTop);

    insertAfterKeyStack(stTop, 15, 99);
    cout << "После добавления 99 после элемента 15: ";
    printStack(stTop);

    deleteKAtStack(stTop, 2, 2);
    cout << "После удаления k=2 элементов с индекса 2: ";
    printStack(stTop);

    insertKAtStack(stTop, 2, addBatch, 2);
    cout << "После добавления k=2 элементов (42, 8) с индекса 2: ";
    printStack(stTop);

    swapFirstLastStack(stTop);
    cout << "Обмен первого и последнего: ";
    printStack(stTop);

    insertBeforeKeyStack(stTop, 19, 55);
    cout << "Добавление 55 перед ключом 19: ";
    printStack(stTop);

    insertionSortStack(stTop);
    cout << "После сортировки вставками по возрастанию: ";
    printStack(stTop);

    saveStack(stTop, "stack.txt");
    destroyStack(stTop);
    cout << "После уничтожения стека: ";
    printStack(stTop);

    loadStack(stTop, "stack.txt");
    cout << "После восстановления из файла stack.txt: ";
    printStack(stTop);

    destroyStack(stTop);
    return 0;
}
