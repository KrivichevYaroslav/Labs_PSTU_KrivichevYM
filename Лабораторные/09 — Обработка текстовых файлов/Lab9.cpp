#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>
#include <cctype>
#include <clocale>
using namespace std;

const int MAX_LINE = 256;

bool createF1(const char* filename)
{
    FILE* f = fopen(filename, "w");
    if (!f)
    {
        perror("Ошибка создания F1");
        return false;
    }
    const char* lines[10] = {
        "alpha beta gamma delta\n",
        "apple apricot orange\n",
        "red green blue yellow\n",
        "cat dog bird fish\n",
        "code compile debug deploy\n",
        "sun moon star\n",
        "one two three four\n",
        "book pen lamp desk\n",
        "silver stone river\n",
        "tree cloud rain wind\n"
    };
    for (int i = 0; i < 10; i++)
        fputs(lines[i], f);
    fclose(f);
    return true;
}

void printFile(const char* filename)
{
    FILE* f = fopen(filename, "r");
    if (!f)
    {
        perror("Ошибка чтения файла");
        return;
    }
    char buf[MAX_LINE];
    while (fgets(buf, MAX_LINE, f) != nullptr)
        cout << buf;
    fclose(f);
}

bool hasSameInitialLetter(const char* line)
{
    bool seen[26] = {false};
    int i = 0;
    while (line[i] != '\0')
    {
        while (line[i] != '\0' && !isalpha(static_cast<unsigned char>(line[i])))
            i++;
        if (line[i] == '\0')
            break;

        char ch = static_cast<char>(tolower(static_cast<unsigned char>(line[i])));
        int idx = ch - 'a';
        if (idx >= 0 && idx < 26)
        {
            if (seen[idx])
                return true;
            seen[idx] = true;
        }
        while (line[i] != '\0' && isalpha(static_cast<unsigned char>(line[i])))
            i++;
    }
    return false;
}

bool copyFiltered(const char* srcName, const char* dstName)
{
    FILE* in = fopen(srcName, "r");
    FILE* out = fopen(dstName, "w");
    if (!in || !out)
    {
        perror("Ошибка открытия файлов при копировании");
        if (in) fclose(in);
        if (out) fclose(out);
        return false;
    }
    char buf[MAX_LINE];
    while (fgets(buf, MAX_LINE, in) != nullptr)
    {
        if (!hasSameInitialLetter(buf))
            fputs(buf, out);
    }
    fclose(in);
    fclose(out);
    return true;
}

bool findShortestWord(const char* filename, char* shortest, int maxLen)
{
    FILE* f = fopen(filename, "r");
    if (!f)
    {
        perror("Ошибка открытия файла для поиска слова");
        return false;
    }
    char buf[MAX_LINE];
    int bestLen = MAX_LINE;
    bool found = false;
    while (fgets(buf, MAX_LINE, f) != nullptr)
    {
        int i = 0;
        while (buf[i] != '\0')
        {
            while (buf[i] != '\0' && !isalpha(static_cast<unsigned char>(buf[i])))
                i++;
            if (buf[i] == '\0')
                break;
            int start = i;
            while (buf[i] != '\0' && isalpha(static_cast<unsigned char>(buf[i])))
                i++;
            int len = i - start;
            if (len > 0 && len < bestLen && len < maxLen)
            {
                bestLen = len;
                strncpy(shortest, buf + start, len);
                shortest[len] = '\0';
                found = true;
            }
        }
    }
    fclose(f);
    return found;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    const char* f1 = "F1.txt";
    const char* f2 = "F2.txt";

    if (!createF1(f1))
        return 1;

    cout << "Содержимое F1.txt:" << endl;
    printFile(f1);

    if (!copyFiltered(f1, f2))
        return 1;

    cout << "\nСодержимое F2.txt (строки без слов на одну букву):" << endl;
    printFile(f2);

    char shortest[MAX_LINE];
    if (findShortestWord(f2, shortest, MAX_LINE))
        cout << "\nСамое короткое слово в F2.txt: " << shortest
             << " (длина " << strlen(shortest) << ")" << endl;
    else
        cout << "\nВ F2.txt слова не найдены." << endl;

    return 0;
}
