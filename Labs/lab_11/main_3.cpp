#include <iostream>   //ОЧЕРЕДЬ
#include <fstream>    //ОЧЕРЕДЬ
#include <windows.h>  //ОЧЕРЕДЬ

using namespace std;

struct QNode // узел очереди
{
    int key;
    QNode* next;
};

struct Queue // очередь с указателями на начало и конец
{
    QNode* front;
    QNode* back;
};

void initQueue(Queue& q) // инициализация пустой очереди
{
    q.front = nullptr;
    q.back = nullptr;
}

void pushQueue(Queue& q, int val) // добавить элемент в конец очереди
{
    QNode* node = new QNode;
    node->key = val;
    node->next = nullptr;
    if (q.back == nullptr)
    {
        q.front = q.back = node;
    }
    else
    {
        q.back->next = node;
        q.back = node;
    }
}

bool popQueue(Queue& q, int& val) // извлечь элемент из начала очереди
{
    if (q.front == nullptr)
    {
        return false;
    }
    QNode* tmp = q.front;
    val = tmp->key;
    q.front = q.front->next;
    if (q.front == nullptr)
    {
        q.back = nullptr;
    }
    delete tmp;
    return true;
}

void destroyQueue(Queue& q) // полное удаление очереди
{
    int dummy;
    while (popQueue(q, dummy))
    {
    }
}

void createQueue(Queue& q, const int arr[], int n) // создание очереди по массиву
{
    initQueue(q);
    for (int i = 0; i < n; i++)
    {
        pushQueue(q, arr[i]);
    }
}

void printQueue(Queue& q) // вывод очереди от начала к концу через вспомогательную очередь
{
    if (q.front == nullptr)
    {
        cout << "Очередь пустая" << endl;
        return;
    }
    Queue buf;
    initQueue(buf);
    int x;
    while (popQueue(q, x))
    {
        cout << x << " ";
        pushQueue(buf, x);
    }
    while (popQueue(buf, x))
    {
        pushQueue(q, x);
    }
    cout << endl;
}

void pushFrontQueue(Queue& q, int val) // добавление элемента в начало очереди
{
    Queue buf;
    initQueue(buf);
    pushQueue(buf, val);
    int x;
    while (popQueue(q, x))
    {
        pushQueue(buf, x);
    }
    while (popQueue(buf, x))
    {
        pushQueue(q, x);
    }
}

void insertAtQueue(Queue& q, int idx, int val) // добавление элемента по индексу idx от начала очереди
{
    if (idx <= 0 || q.front == nullptr)
    {
        pushFrontQueue(q, val);
        return;
    }
    Queue buf;
    initQueue(buf);
    int x;
    int i = 0;
    bool inserted = false;
    while (popQueue(q, x))
    {
        if (!inserted && i == idx)
        {
            pushQueue(buf, val);
            inserted = true;
        }
        pushQueue(buf, x);
        i++;
    }
    if (!inserted)
    {
        pushQueue(buf, val);
    }
    while (popQueue(buf, x))
    {
        pushQueue(q, x);
    }
}

void insertBeforeKeyQueue(Queue& q, int target, int val) // добавление элемента перед первым найденным ключом target
{
    Queue buf;
    initQueue(buf);
    int x;
    bool inserted = false;
    while (popQueue(q, x))
    {
        if (!inserted && x == target)
        {
            pushQueue(buf, val);
            inserted = true;
        }
        pushQueue(buf, x);
    }
    while (popQueue(buf, x))
    {
        pushQueue(q, x);
    }
}

void insertAfterKeyQueue(Queue& q, int target, int val) // добавление элемента после первого найденного ключа target
{
    Queue buf;
    initQueue(buf);
    int x;
    bool inserted = false;
    while (popQueue(q, x))
    {
        pushQueue(buf, x);
        if (!inserted && x == target)
        {
            pushQueue(buf, val);
            inserted = true;
        }
    }
    while (popQueue(buf, x))
    {
        pushQueue(q, x);
    }
}

void deleteKAtQueue(Queue& q, int idx, int k) // удаление k элементов начиная с индекса idx
{
    if (q.front == nullptr || k <= 0 || idx < 0)
    {
        return;
    }
    Queue buf;
    initQueue(buf);
    int x;
    int i = 0;
    while (popQueue(q, x))
    {
        if (i < idx || i >= idx + k)
        {
            pushQueue(buf, x);
        }
        i++;
    }
    while (popQueue(buf, x))
    {
        pushQueue(q, x);
    }
}

void insertKAtQueue(Queue& q, int idx, const int vals[], int k) // добавление k элементов начиная с индекса idx
{
    for (int i = 0; i < k; i++)
    {
        insertAtQueue(q, idx + i, vals[i]);
    }
}

void swapFirstLastQueue(Queue& q) // вариант 27: обмен первого и последнего элементов очереди
{
    if (q.front == nullptr || q.front == q.back)
    {
        return;
    }
    int firstVal;
    popQueue(q, firstVal);

    Queue mid;
    initQueue(mid);
    int x;
    int lastVal = 0;
    bool hasPrev = false;
    while (popQueue(q, x))
    {
        if (hasPrev)
        {
            pushQueue(mid, lastVal);
        }
        lastVal = x;
        hasPrev = true;
    }

    pushQueue(q, lastVal);
    while (popQueue(mid, x))
    {
        pushQueue(q, x);
    }
    pushQueue(q, firstVal);
}

void insertionSortQueue(Queue& q) // сортировка очереди вставками по возрастанию
{
    int counter = 0;
    cout << "--- СОРТИРОВКА ВСТАВКОЙ ---" << endl << endl;
    Queue sorted;
    initQueue(sorted);
    Queue tmp;
    initQueue(tmp);

    int cur;
    while (popQueue(q, cur))
    {
        counter++;
        int s;
        bool inserted = false;
        while (popQueue(sorted, s))
        {
            if (!inserted && cur < s)
            {
                pushQueue(tmp, cur);
                inserted = true;
            }
            pushQueue(tmp, s);
        }
        if (!inserted)
        {
            pushQueue(tmp, cur);
        }
        while (popQueue(tmp, s))
        {
            pushQueue(sorted, s);
        }
        cout << "Шаг " << counter << " -  неотсортированная очередь: ";
        printQueue(q);
        cout << "          отсортированная очередь: ";
        printQueue(sorted);
    }
    int x;
    while (popQueue(sorted, x))
    {
        pushQueue(q, x);
    }
    cout << endl;
}

void saveQueue(Queue& q, const char* filename) // сохранение очереди в файл от начала к концу
{
    ofstream fout(filename);
    Queue buf;
    initQueue(buf);
    int x;
    while (popQueue(q, x))
    {
        fout << x << " ";
        pushQueue(buf, x);
    }
    while (popQueue(buf, x))
    {
        pushQueue(q, x);
    }
    fout.close();
}

void loadQueue(Queue& q, const char* filename) // восстановление очереди из файла
{
    destroyQueue(q);
    ifstream fin(filename);
    int x;
    while (fin >> x)
    {
        pushQueue(q, x);
    }
    fin.close();
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    int initArr[6] = { 24, 7, 15, 3, 19, 11 };
    int addBatch[2] = { 42, 8 };

    cout << "=== ОЧЕРЕДЬ (принцып FIFO) ===" << endl;
    Queue q;
    createQueue(q, initArr, 6);
    cout << "Исходная очередь: ";
    printQueue(q);

    pushFrontQueue(q, 50);
    cout << "После добавления 50 в начало: ";
    printQueue(q);

    pushQueue(q, 60);
    cout << "После добавления 60 в конец: ";
    printQueue(q);

    insertAtQueue(q, 3, 77);
    cout << "После добавления 77 по индексу 3: ";
    printQueue(q);

    insertBeforeKeyQueue(q, 15, 88);
    cout << "После добавления 88 перед элементом 15: ";
    printQueue(q);

    insertAfterKeyQueue(q, 15, 99);
    cout << "После добавления 99 после элемента 15: ";
    printQueue(q);

    deleteKAtQueue(q, 2, 2);
    cout << "После удаления k=2 элементов с индекса 2: ";
    printQueue(q);

    insertKAtQueue(q, 2, addBatch, 2);
    cout << "После добавления k=2 элементов (42, 8) с индекса 2: ";
    printQueue(q);

    swapFirstLastQueue(q);
    cout << "Обмен первого и последнего: ";
    printQueue(q);

    insertBeforeKeyQueue(q, 19, 55);
    cout << "Добавление 55 перед ключом 19: ";
    printQueue(q);

    insertionSortQueue(q);
    cout << "После сортировки вставками по возрастанию: ";
    printQueue(q);

    saveQueue(q, "queue.txt");
    destroyQueue(q);
    cout << "После уничтожения очереди: ";
    printQueue(q);

    loadQueue(q, "queue.txt");
    cout << "После восстановления из файла queue.txt: ";
    printQueue(q);

    destroyQueue(q);
    return 0;
}
