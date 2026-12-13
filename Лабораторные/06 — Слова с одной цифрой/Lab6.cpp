#include <iostream>
#include <cstdio>
#include <cstring>
#include <clocale>
using namespace std;

bool isPalindrome(const char* word, int len)
{
    for (int i = 0; i < len / 2; i++)
        if (word[i] != word[len - 1 - i])
            return false;
    return len > 0;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    char s[256];

    cout << "Введите строку (в конце точка): ";
    if (!fgets(s, sizeof(s), stdin))
        return 1;

    cout << "Слова-палиндромы: ";
    bool found = false;
    int i = 0;
    while (s[i] != '\0' && s[i] != '.')
    {
        while (s[i] == ' ' || s[i] == '\t' || s[i] == '\n' || s[i] == '\r')
            i++;
        if (s[i] == '\0' || s[i] == '.')
            break;

        int start = i;
        while (s[i] != '\0' && s[i] != '.' && s[i] != ' ' && s[i] != '\t' && s[i] != '\n' && s[i] != '\r')
            i++;
        int len = i - start;

        if (isPalindrome(s + start, len))
        {
            for (int k = 0; k < len; k++)
                cout << s[start + k];
            cout << " ";
            found = true;
        }
    }
    if (!found)
        cout << "нет";
    cout << endl;

    return 0;
}
