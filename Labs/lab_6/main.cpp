#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h>

using namespace std;

extern "C" char* gets(char* str);

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    char s[256];
    char target[64];
    char replacement[64];
    char result[512] = "";

    cout << "Введите строку (до 255 символов, в конце точка): ";
    gets(s);

    cout << "Введите искомое слово: ";
    gets(target);

    cout << "Введите слово-замену: ";
    gets(replacement);

    int len = strlen(s);
    int i = 0;

    while (i < len)
    {
        if (s[i] == ' ' || s[i] == '.')
        {
            int r_len = strlen(result);
            result[r_len] = s[i];
            result[r_len + 1] = '\0';
            i++;
        }
        else
        {
            char word[64];
            int w = 0;

            while (i < len && s[i] != ' ' && s[i] != '.')
            {
                word[w++] = s[i++];
            }
            word[w] = '\0';

            if (strcmp(word, target) == 0)
            {
                strcat(result, replacement);
            }
            else
            {
                strcat(result, word);
            }
        }
    }

    cout << "Результат: " << result << endl;

    return 0;
}
