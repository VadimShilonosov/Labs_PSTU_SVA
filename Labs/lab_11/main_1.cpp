#include <iostream>   //СТРОКИ
#include <fstream>    //СТРОКИ
#include <windows.h>  //СТРОКИ

using namespace std;

struct SNode // создаём структуру для однонаправленного списка
{
    int key;
    SNode* next;
};

struct DNode // создаём структуру для двунаправленного списка
{
    int key;
    DNode* prev;
    DNode* next;
};

SNode* createSList(const int arr[], int n) // создаём однонаправленный список по заданому массиву
{
    SNode* head = nullptr;
    SNode* tail = nullptr;
    for (int i = 0; i < n; i++)
    {
        SNode* node = new SNode;
        node->key = arr[i];
        node->next = nullptr;
        if (head == nullptr)
        {
            head = tail = node;
        }
        else
        {
            tail->next = node;
            tail = node;
        }
    }
    return head;
}

void printSList(SNode* head) // выводим в кносоль список SNode
{
    if (head == nullptr)
    {
        cout << "Список пустой" << endl;
        return;
    }
    SNode* p = head;
    while (p != nullptr)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

void pushFrontS(SNode*& head, int val) // добавляем число в начало списка
{
    SNode* node = new SNode;
    node->key = val;
    node->next = head;
    head = node;
}

void pushBackS(SNode*& head, int val) // добавляем число в конец списка
{
    SNode* node = new SNode;
    node->key = val;
    node->next = nullptr;
    if (head == nullptr)
    {
        head = node;
        return;
    }
    SNode* p = head;
    while (p->next != nullptr)
    {
        p = p->next;
    }
    p->next = node;
}

void insertAtS(SNode*& head, int idx, int val) // добавление числа по заданому индексу
{
    if (idx <= 0 || head == nullptr) // если добавляем по индексу 0 или список пустой
    {
        pushFrontS(head, val); // то просто добавляем заданый элемент в начало
        return;
    }
    SNode* p = head;
    int i = 0;
    while (p->next != nullptr && i < idx - 1) // доходим до нужного места
    {
        p = p->next;
        i++;
    }
    SNode* node = new SNode; // вставляем нужный узел в список
    node->key = val;
    node->next = p->next;
    p->next = node;
}

void insertBeforeKeyS(SNode*& head, int target, int val) // добавление числа перед заданным
{
    if (head == nullptr)
    {
        return;
    }
    if (head->key == target) // если искомое значение первое
    {
        pushFrontS(head, val); // то просто вставляем заданое число в начало     
        return;
    }
    SNode* p = head;
    while (p->next != nullptr && p->next->key != target) // ищем искомое значение
    {
        p = p->next;
    }
    if (p->next != nullptr) // если нашли такое значение вставляем заданое число 
    {
        SNode* node = new SNode;
        node->key = val;
        node->next = p->next;
        p->next = node;
    }
}

void insertAfterKeyS(SNode* head, int target, int val) // добавление числа после заданного
{
    SNode* p = head;
    while (p != nullptr && p->key != target) // поиск искомого значения
    {
        p = p->next;
    }
    if (p != nullptr) // если нашли такое значение 
    {
        SNode* node = new SNode;
        node->key = val;
        node->next = p->next;
        p->next = node;
    }
}

void deleteKAtS(SNode*& head, int idx, int k) // удаление k элементов начиная с индекса idx
{
    if (head == nullptr || k <= 0 || idx < 0) // если не подходит под условие => пропускаем
    {
        return;
    }
    if (idx == 0) // если удалить надо с самого начала
    {
        for (int i = 0; i < k && head != nullptr; i++)
        {
            SNode* tmp = head;
            head = head->next;
            delete tmp;
        }
        return;
    }
    SNode* p = head;
    int i = 0;
    while (p != nullptr && i < idx - 1) // ищем нужный индекс
    {
        p = p->next;
        i++;
    }
    if (p == nullptr) // если дощли до конца то больше удалять нечего
    {
        return;
    }
    for (int j = 0; j < k && p->next != nullptr; j++) // удаляем заданое количество элементов
    {
        SNode* tmp = p->next;
        p->next = tmp->next;
        delete tmp;
    }
}

void insertKAtS(SNode*& head, int idx, const int vals[], int k) // добавление k элементов после индкеса idx
{
    for (int i = 0; i < k; i++) // добавляем числа по заданнному индексу необходимое количество раз
    {
        insertAtS(head, idx + i, vals[i]);
    }
}

void swapFirstLastS(SNode*& head) // меняет местами первый и последний элементы списка
{
    if (head == nullptr || head->next == nullptr) // проверка подходящий ли список
    {
        return;
    }
    if (head->next->next == nullptr) // если в списке всего 2 элемента
    {
        SNode* second = head->next;
        second->next = head;
        head->next = nullptr;
        head = second;
        return;
    }
    SNode* prevLast = head;
    while (prevLast->next->next != nullptr) // ищем предпоследний элемент
    {
        prevLast = prevLast->next;
    }
    SNode* first = head;
    SNode* last = prevLast->next;
    last->next = first->next;
    prevLast->next = first;
    first->next = nullptr;
    head = last;
}

void insertionSortS(SNode*& head) // сортировка по возрастанию
{
    cout << "--- СОРТИРОВКА ВСТАВКОЙ ---" << endl << endl;
    int counter = 0;
    SNode* sorted = nullptr;
    SNode* cur = head;
    while (cur != nullptr) // пока не дошли до конца списка
    {
        counter++;
        SNode* nextNode = cur->next;
        if (sorted == nullptr || cur->key <= sorted->key) // проверка надо ли сортировать
        {
            cur->next = sorted;
            sorted = cur;
        }
        else
        {
            SNode* s = sorted;
            while (s->next != nullptr && s->next->key < cur->key)
            {
                s = s->next;
            }
            cur->next = s->next;
            s->next = cur;
        }
        cur = nextNode;
        cout << "Шаг " << counter << " -  исходный массив: ";
        printSList(cur);
        cout << "          отсортированный массив: ";
        printSList(sorted);
    }
    head = sorted;
    cout << endl;
}

void saveSList(SNode* head, const char* filename) // сохранение списка в файл
{
    ofstream fout(filename); // создание файла и открытие на запись
    SNode* p = head;
    while (p != nullptr) //  пока не дошли до конца списка
    {
        fout << p->key << " "; // пишем через пробел значения узлов в файл
        p = p->next;
    }
    fout.close(); // закрываем файл
}

SNode* loadSList(const char* filename) // загрузка списка из файла
{
    ifstream fin(filename); // открывает файл для чтения
    SNode* head = nullptr;
    int x;
    while (fin >> x) // берёт значения из файла отделяя пробелом (как cin >>)
    {
        pushBackS(head, x); // добавляет следующее число в конец списка
    }
    fin.close(); // закрывает файл
    return head;
}

void destroySList(SNode*& head) // удаление списка 
{
    while (head != nullptr) // пока не дошли до конца удаляем элементы
    {
        SNode* tmp = head;
        head = head->next;
        delete tmp;
    }
}

void createDList(DNode*& head, DNode*& tail, const int arr[], int n) // создаём двунаправленный список
{
    head = nullptr;
    tail = nullptr;
    for (int i = 0; i < n; i++) // перебираем массив и создаём указатели в обе стороны 
    {
        DNode* node = new DNode;
        node->key = arr[i];
        node->prev = tail;
        node->next = nullptr;
        if (head == nullptr)
        {
            head = tail = node; // первый узел и начало и конец (только первый шаг цикла)
        }
        else
        {
            tail->next = node; // добавлени связи на последний узел
            tail = node;
        }
    }
}

void printDList(DNode* head) // вывод в консоль двунаправленного списка
{
    if (head == nullptr)
    {
        cout << "Список пустой" << endl;
        return;
    }
    DNode* p = head;
    while (p != nullptr)
    {
        cout << p->key << " "; // перебирает элементы и выписывает через пробел
        p = p->next;
    }
    cout << endl;
}

void pushFrontD(DNode*& head, DNode*& tail, int val) // добавление значения в начало списка
{
    DNode* node = new DNode;
    node->key = val;
    node->prev = nullptr;
    node->next = head;
    if (head != nullptr)
    {
        head->prev = node;
    }
    else
    {
        tail = node;
    }
    head = node;
}

void pushBackD(DNode*& head, DNode*& tail, int val) // добавление значения в конец списка
{
    DNode* node = new DNode;
    node->key = val;
    node->prev = tail;
    node->next = nullptr;
    if (tail != nullptr)
    {
        tail->next = node;
    }
    else
    {
        head = node;
    }
    tail = node;
}

void insertAtD(DNode*& head, DNode*& tail, int idx, int val) // добавлдение значения после указанного индекса
{
    if (idx <= 0 || head == nullptr) // если список пустой или индекс 0
    {
        pushFrontD(head, tail, val); // то просто добавить в начало
        return;
    }
    DNode* p = head;
    int i = 0;
    while (p != nullptr && i < idx) // ищем искомый индекс
    {
        p = p->next;
        i++;
    }
    if (p == nullptr) // если искомый индекс в конце
    {
        pushBackD(head, tail, val); // то просто добавить в конец
        return;
    }
    DNode* node = new DNode; // иначе добавлем значение после индекса и переназначаем все указатели
    node->key = val;
    node->prev = p->prev;
    node->next = p;
    p->prev->next = node;
    p->prev = node;
}

void insertBeforeKeyD(DNode*& head, DNode*& tail, int target, int val) // добваление значения перед элементом 
{
    DNode* p = head;
    while (p != nullptr && p->key != target) // ищем нужный элемент
    {
        p = p->next;
    }
    if (p == nullptr) // не нашли элемент
    {
        return;
    }
    if (p == head)  // если искомый элемент первый
    {
        pushFrontD(head, tail, val); // то просто вставляем значение в начало
        return;
    }
    DNode* node = new DNode; // иначе добавлем значение перед искомым числом и переназначаем все указатели
    node->key = val;
    node->prev = p->prev;
    node->next = p;
    p->prev->next = node;
    p->prev = node;
}

void insertAfterKeyD(DNode*& head, DNode*& tail, int target, int val) // добваление значения после элемента
{
    DNode* p = head;
    while (p != nullptr && p->key != target) // ищем нужный элемент
    {
        p = p->next;
    }
    if (p == nullptr) // не нашли элемент
    {
        return;
    }
    if (p == tail) // если искомый элемент последний
    {
        pushBackD(head, tail, val); // то просто вставляем значение в конец
        return;
    }
    DNode* node = new DNode; // иначе добавлем значение после искомого числоа и переназначаем все указатели
    node->key = val;
    node->prev = p;
    node->next = p->next;
    p->next->prev = node;
    p->next = node;
}

void deleteKAtD(DNode*& head, DNode*& tail, int idx, int k) // удаление k элементов после индекса idx
{
    if (head == nullptr || k <= 0 || idx < 0) // проверка на подходящие условия
    {
        return;
    }
    DNode* p = head;
    int i = 0;
    while (p != nullptr && i < idx) // поиск индекса
    {
        p = p->next;
        i++;
    }
    for (int j = 0; j < k && p != nullptr; j++) // удаление нужного количества элементов (с проверкой на крайние элементы)
    {
        DNode* nextNode = p->next;
        if (p->prev != nullptr)
        {
            p->prev->next = p->next;
        }
        else
        {
            head = p->next;
        }
        if (p->next != nullptr)
        {
            p->next->prev = p->prev;
        }
        else
        {
            tail = p->prev;
        }
        delete p;
        p = nextNode;
    }
}

void insertKAtD(DNode*& head, DNode*& tail, int idx, const int vals[], int k) // добавление k элементов после индекса idx
{
    for (int i = 0; i < k; i++) // вставляем элементы необходимое количество раз
    {
        insertAtD(head, tail, idx + i, vals[i]);
    }
}

void swapFirstLastD(DNode*& head, DNode*& tail) // меняем местами первый и последний элементы
{
    if (head == nullptr || head == tail) // проверка на подходящие условия
    {
        return;
    }
    int tmp = head->key; // меняем значения местами
    head->key = tail->key;
    tail->key = tmp;
}

void insertionSortD(DNode*& head, DNode*& tail) // сортировка по возрастанию
{
    int counter = 0;
    cout << "---  СОРТИРОВКА ВСТАВКОЙ ---" << endl << endl;
    DNode* sHead = nullptr;
    DNode* sTail = nullptr;
    DNode* cur = head;
    while (cur != nullptr) // пока не дошли до конца списка
    {
        counter++;
        DNode* nextNode = cur->next;
        cur->prev = nullptr;
        cur->next = nullptr;
        if (sHead == nullptr)
        {
            sHead = sTail = cur;
        }
        else if (cur->key <= sHead->key)
        {
            cur->next = sHead;
            sHead->prev = cur;
            sHead = cur;
        }
        else
        {
            DNode* s = sHead;
            while (s->next != nullptr && s->next->key < cur->key)
            {
                s = s->next;
            }
            cur->next = s->next;
            cur->prev = s;
            if (s->next != nullptr)
            {
                s->next->prev = cur;
            }
            else
            {
                sTail = cur;
            }
            s->next = cur;
        }
        cur = nextNode;
        cout << "Шаг " << counter << " -  неотсортированный список: ";
        printDList(cur);
        cout << "          отсортированный список: ";
        printDList(sHead);
    }
    head = sHead;
    tail = sTail;
    cout << endl;
}

void saveDList(DNode* head, const char* filename) // сохранение списка в файле
{
    ofstream fout(filename); // создание и открытие файла для записи
    DNode* p = head;
    while (p != nullptr)
    {
        fout << p->key << " "; // запись значений элементов через пробел
        p = p->next;
    }
    fout.close(); // закрытие файла
}

void loadDList(DNode*& head, DNode*& tail, const char* filename) // восстановление списка из файла
{
    ifstream fin(filename); // открытие файла для чтения
    head = nullptr;
    tail = nullptr;
    int x;
    while (fin >> x) // поочерёдное чтение значений через пробел и добавление их в конец
    {
        pushBackD(head, tail, x);
    }
    fin.close(); // закрытие файла
}

void destroyDList(DNode*& head, DNode*& tail) // удаление списка
{
    while (head != nullptr) // пока не дошли до конца удаляем по одному элементу
    {
        DNode* tmp = head;
        head = head->next;
        delete tmp;
    }
    tail = nullptr;
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    int initArr[6] = { 24, 7, 15, 3, 19, 11 };
    int addBatch[2] = { 42, 8 };

    cout << "=== ОДНОНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
    SNode* sHead = createSList(initArr, 6); //создаём указатель на первый элемент списка (+ весь однонаправленный список)

    cout << "Исходный список: ";
    printSList(sHead);

    pushFrontS(sHead, 50);
    cout << "После добавления 50 в начало: ";
    printSList(sHead);

    pushBackS(sHead, 60);
    cout << "После добавления 60 в конец: ";
    printSList(sHead);

    insertAtS(sHead, 3, 77);
    cout << "После добавления 77 по индексу 3: ";
    printSList(sHead);

    insertBeforeKeyS(sHead, 15, 88);
    cout << "После добавления 88 перед элементом 15: ";
    printSList(sHead);

    insertAfterKeyS(sHead, 15, 99);
    cout << "После добавления 99 после элемента 15: ";
    printSList(sHead);

    deleteKAtS(sHead, 2, 2);
    cout << "После удаления k=2 элементов с индекса 2: ";
    printSList(sHead);

    insertKAtS(sHead, 2, addBatch, 2);
    cout << "После добавления k=2 элементов (42, 8) с индекса 2: ";
    printSList(sHead);

    swapFirstLastS(sHead);
    cout << "Обмен первого и последнего элементов: ";
    printSList(sHead);

    insertBeforeKeyS(sHead, 19, 55); // уже описанная ранее функция (см. стр. 586)
    cout << "Добавление 55 перед ключом 19: ";
    printSList(sHead);

    insertionSortS(sHead);
    cout << "После сортировки вставками по возрастанию: ";
    printSList(sHead);

    saveSList(sHead, "slist.txt");
    destroySList(sHead);
    cout << "После уничтожения списка: ";
    printSList(sHead);

    sHead = loadSList("slist.txt");
    cout << "После восстановления из файла slist.txt: ";
    printSList(sHead);
    destroySList(sHead);


    cout << endl << endl << "=== ДВУНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
    DNode* dHead = nullptr;
    DNode* dTail = nullptr;
    createDList(dHead, dTail, initArr, 6);
    // создаём указатели на первый и последний элементы списка (+ весь двунаправленный список)

    cout << "Исходный список: ";
    printDList(dHead);

    pushFrontD(dHead, dTail, 50);
    cout << "После добавления 50 в начало: ";
    printDList(dHead);

    pushBackD(dHead, dTail, 60);
    cout << "После добавления 60 в конец: ";
    printDList(dHead);

    insertAtD(dHead, dTail, 3, 77);
    cout << "После добавления 77 по индексу 3: ";
    printDList(dHead);

    insertBeforeKeyD(dHead, dTail, 15, 88);
    cout << "После добавления 88 перед элементом 15: ";
    printDList(dHead);

    insertAfterKeyD(dHead, dTail, 15, 99);
    cout << "После добавления 99 после элемента 15: ";
    printDList(dHead);

    deleteKAtD(dHead, dTail, 2, 2);
    cout << "После удаления k=2 элементов с индекса 2: ";
    printDList(dHead);

    insertKAtD(dHead, dTail, 2, addBatch, 2);
    cout << "После добавления k=2 элементов (42, 8) с индекса 2: ";
    printDList(dHead);

    swapFirstLastD(dHead, dTail);
    cout << "Обмен первого и последнего: ";
    printDList(dHead);

    insertBeforeKeyD(dHead, dTail, 19, 55); // уже описанная ранее функция (см. стр. 646)
    cout << "Добавление 55 перед ключом 19: ";
    printDList(dHead);

    insertionSortD(dHead, dTail);
    cout << "После сортировки вставками по возрастанию: ";
    printDList(dHead);

    saveDList(dHead, "dlist.txt");
    destroyDList(dHead, dTail);
    cout << "После уничтожения списка: ";
    printDList(dHead);

    loadDList(dHead, dTail, "dlist.txt");
    cout << "После восстановления из файла dlist.txt: ";
    printDList(dHead);
    destroyDList(dHead, dTail);

    return 0;
}
