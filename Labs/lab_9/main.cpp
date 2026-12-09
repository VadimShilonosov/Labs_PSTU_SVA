#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <windows.h>

using namespace std;

const int MAXLINE = 256;

int countWords(const char* str)
{
    int count = 0;
    bool inWord = false;

    for (int i = 0; str[i] != '\0'; i++)
    {
        unsigned char ch = (unsigned char)str[i];
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r')
        {
            inWord = false;
        }
        else if (!inWord)
        {
            inWord = true;
            count++;
        }
    }
    return count;
}

bool createFileF1(const char* filename)
{
    FILE* f = fopen(filename, "w");
    if (f == NULL)
    {
        cout << "Ошибка при открытии файла " << filename << " для записи!" << endl;
        return false;
    }

    const char* lines[10] = {
        "Язык программирования Си был создан Деннисом Ритчи в лабораториях Белла.\n",
        "Строковый ввод и вывод осуществляется с помощью стандартных функций.\n",
        "Функция fgets считывает строку текста из файла.\n",
        "Функция fputs записывает строку символов в выходной поток.\n",
        "Работа с текстовыми файлами требует обязательного закрытия потока.\n",
        "Каждый файл в операционной системе имеет свой дескриптор.\n",
        "Буферизация ускоряет операции обмена данными с внешними носителями.\n",
        "Алгоритм подсчитывает количество слов в каждой прочитанной строке.\n",
        "В результирующий файл попадают только строки с чётным числом слов.\n",
        "Проверка работы программы выполнена на тестовом наборе из десяти строк.\n"
    };

    for (int i = 0; i < 10; i++)
    {
        fputs(lines[i], f);
    }

    fclose(f);
    return true;
}

void printFile(const char* filename, const char* title)
{
    FILE* f = fopen(filename, "r");
    if (f == NULL)
    {
        cout << "Ошибка при открытии файла " << filename << " для чтения!" << endl;
        return;
    }

    cout << "=== " << title << " (" << filename << ") ===" << endl;
    char buf[MAXLINE];
    int lineNum = 1;

    while (fgets(buf, MAXLINE, f) != NULL)
    {
        cout << lineNum << ": " << buf;
        if (buf[strlen(buf) - 1] != '\n')
        {
            cout << endl;
        }
        lineNum++;
    }
    cout << endl;
    fclose(f);
}

bool copyEvenWordLines(const char* fileIn, const char* fileOut)
{
    FILE* in = fopen(fileIn, "r");
    if (in == NULL)
    {
        cout << "Ошибка при открытии входного файла " << fileIn << "!" << endl;
        return false;
    }

    FILE* out = fopen(fileOut, "w");
    if (out == NULL)
    {
        cout << "Ошибка при открытии выходного файла " << fileOut << "!" << endl;
        fclose(in);
        return false;
    }

    char buf[MAXLINE];
    while (fgets(buf, MAXLINE, in) != NULL)
    {
        if (countWords(buf) % 2 == 0)
        {
            fputs(buf, out);
        }
    }

    fclose(in);
    fclose(out);
    return true;
}

int countWordsInLastLine(const char* filename)
{
    FILE* f = fopen(filename, "r");
    if (f == NULL)
    {
        cout << "Ошибка при открытии файла " << filename << "!" << endl;
        return -1;
    }

    char buf[MAXLINE];
    char lastLine[MAXLINE] = "";
    bool hasLines = false;

    while (fgets(buf, MAXLINE, f) != NULL)
    {
        strcpy(lastLine, buf);
        hasLines = true;
    }

    fclose(f);

    if (!hasLines)
    {
        return 0;
    }
    return countWords(lastLine);
}

int main()
{
    SetConsoleOutputCP(CP_UTF8);

    const char* file1 = "F1.txt";
    const char* file2 = "F2.txt";

    if (!createFileF1(file1)) return 1;

    printFile(file1, "Содержимое исходного файла F1");

    if (!copyEvenWordLines(file1, file2)) return 1;

    printFile(file2, "Содержимое результирующего файла F2");

    int lastLineWords = countWordsInLastLine(file2);
    if (lastLineWords >= 0) cout << "Количество слов в последней строке файла F2: " << lastLineWords << endl;

    return 0;
}
