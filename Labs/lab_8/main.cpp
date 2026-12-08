#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <windows.h>

using namespace std;

struct Train 
{
    int number;             //номер поезда
    char destination[40];   //пункт назначения
    char departureTime[10]; //время отправления
    int wagonsCount;        //количество вагонов
};

//ввод записи
Train inputTrain() 
{
    Train t;
    cout << "Введите номер поезда: ";
    cin >> t.number;
    cin.ignore();
    cout << "Введите пункт назначения: ";
    cin.getline(t.destination, 40);
    cout << "Введите время отправления (ЧЧ:ММ): ";
    cin.getline(t.departureTime, 10);
    cout << "Введите количество вагонов: ";
    cin >> t.wagonsCount;
    return t;
}

//формирования двоичного файла
void createFile(const char* filename, int n) 
{
    FILE* f = fopen(filename, "wb");
    if (f == NULL) 
    {
        perror("Ошибка при открытии файла для записи");
        exit(1);
    }

    for (int i = 0; i < n; i++) 
    {
        cout << "\n--- Запись №" << i + 1 << " ---\n";
        Train t = inputTrain();
        if (fwrite(&t, sizeof(Train), 1, f) != 1) 
        {
            perror("Ошибка при записи в файл");
            fclose(f);
            exit(2);
        }
    }
    fclose(f);
}

void printFile(const char* filename) 
{
    FILE* f = fopen(filename, "rb");
    if (f == NULL) 
    {
        perror("Ошибка при открытии файла для чтения");
        exit(3);
    }

    Train t;
    int i = 1;
    cout << "\nСодержимое файла:\n";
    cout << "-------------------------------------------------------------------\n";
    cout << "№  | Номер | Пункт назначения         | Время отпр. | Вагонов\n";
    cout << "-------------------------------------------------------------------\n";

    while (fread(&t, sizeof(Train), 1, f) == 1) 
    {
        printf("%-2d | %-5d | %-24s | %-11s | %d\n",
            i++, t.number, t.destination, t.departureTime, t.wagonsCount);
    }

    if (ferror(f)) 
    {
        perror("Ошибка при чтении файла");
    }
    cout << "-------------------------------------------------------------------\n";
    fclose(f);
}

//поиск и удаление элемемнтов
void deleteTrainByNumber(const char* filename, int targetNumber) 
{
    FILE* f = fopen(filename, "rb");
    if (f == NULL) 
    {
        perror("Ошибка при открытии исходного файла");
        exit(4);
    }

    FILE* temp = fopen("temp.dat", "wb");
    if (temp == NULL) 
    {
        perror("Ошибка при создании временного файла");
        fclose(f);
        exit(5);
    }

    Train t;
    bool found = false;
    while (fread(&t, sizeof(Train), 1, f) == 1) 
    {
        if (t.number == targetNumber && !found) 
        {
            found = true;
            continue;
        }
        if (fwrite(&t, sizeof(Train), 1, temp) != 1) 
        {
            perror("Ошибка записи во временный файл");
            fclose(f);
            fclose(temp);
            exit(6);
        }
    }

    fclose(f);
    fclose(temp);

    if (found) 
    {
        remove(filename);
        rename("temp.dat", filename);
        cout << "\nПоезд №" << targetNumber << " успешно удален.\n";
    }
    else 
    {
        remove("temp.dat");
        cout << "\nПоезд №" << targetNumber << " не найден.\n";
    }
}

void addTwoTrainsToBeginning(const char* filename) 
{
    FILE* temp = fopen("temp.dat", "wb");
    if (temp == NULL) 
    {
        perror("Ошибка при создании временного файла");
        exit(7);
    }

    cout << "\nВведите данные для 2 новых поездов (в начало файла):\n";
    for (int i = 0; i < 2; i++) {
        cout << "\n--- Новый поезд №" << i + 1 << " ---\n";
        Train t = inputTrain();
        if (fwrite(&t, sizeof(Train), 1, temp) != 1) 
        {
            perror("Ошибка записи во временный файл");
            fclose(temp);
            exit(8);
        }
    }

    FILE* f = fopen(filename, "rb");
    if (f == NULL) 
    {
        perror("Ошибка при открытии исходного файла");
        fclose(temp);
        exit(9);
    }

    Train t;
    while (fread(&t, sizeof(Train), 1, f) == 1) 
    {
        if (fwrite(&t, sizeof(Train), 1, temp) != 1) 
        {
            perror("Ошибка копирования записей");
            fclose(f);
            fclose(temp);
            exit(10);
        }
    }

    fclose(f);
    fclose(temp);

    remove(filename);
    rename("temp.dat", filename);
    cout << "\nДва элемента успешно добавлены в начало файла.\n";
}

int main() 
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(CP_UTF8);

    const char* filename = "trains.dat";
    int n;

    cout << "Введите начальное количество поездов (не менее 5): ";
    cin >> n;

    createFile(filename, n);
    printFile(filename);

    int delNum;
    cout << "\nВведите номер поезда для удаления: ";
    cin >> delNum;
    deleteTrainByNumber(filename, delNum);
    printFile(filename);

    addTwoTrainsToBeginning(filename);
    printFile(filename);

    return 0;
}
