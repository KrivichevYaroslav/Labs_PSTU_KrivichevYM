#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <cstring>
#include <clocale>
using namespace std;

struct Information
{
    char media[40];
    int size;
    char title[60];
    char author[50];
};

Information inputInfo()
{
    Information item{};
    cout << "  Носитель: ";
    cin >> item.media;
    cout << "  Объем (МБ): ";
    cin >> item.size;
    cout << "  Название: ";
    cin >> item.title;
    cout << "  Автор: ";
    cin >> item.author;
    return item;
}

bool createFile(const char* filename, int count)
{
    FILE* f = fopen(filename, "wb");
    if (!f)
    {
        perror("Ошибка открытия файла для записи");
        return false;
    }
    for (int i = 0; i < count; i++)
    {
        cout << "Запись #" << (i + 1) << ":" << endl;
        Information item = inputInfo();
        if (fwrite(&item, sizeof(Information), 1, f) != 1)
        {
            perror("Ошибка записи в файл");
            fclose(f);
            return false;
        }
    }
    fclose(f);
    return true;
}

bool printFile(const char* filename)
{
    FILE* f = fopen(filename, "rb");
    if (!f)
    {
        perror("Ошибка открытия файла для чтения");
        return false;
    }
    Information item{};
    int idx = 1;
    while (fread(&item, sizeof(Information), 1, f) == 1)
    {
        cout << idx++ << ") " << item.media
             << " | " << item.size << " MB"
             << " | " << item.title
             << " | " << item.author << endl;
    }
    if (ferror(f))
    {
        perror("Ошибка чтения файла");
        fclose(f);
        return false;
    }
    fclose(f);
    return true;
}

int findFirstBySize(const char* filename, int targetSize)
{
    FILE* f = fopen(filename, "rb");
    if (!f)
    {
        perror("Ошибка открытия файла при поиске");
        return -1;
    }
    Information item{};
    int idx = 0;
    int found = -1;
    while (fread(&item, sizeof(Information), 1, f) == 1)
    {
        if (item.size == targetSize)
        {
            found = idx;
            break;
        }
        idx++;
    }
    if (ferror(f))
        perror("Ошибка чтения при поиске");
    fclose(f);
    return found;
}

bool deleteFirstBySize(const char* filename, int targetSize)
{
    int pos = findFirstBySize(filename, targetSize);
    if (pos < 0)
    {
        cout << "Элемент с объемом " << targetSize << " не найден." << endl;
        return false;
    }

    FILE* in = fopen(filename, "rb");
    FILE* tmp = fopen("temp.dat", "wb");
    if (!in || !tmp)
    {
        perror("Ошибка открытия файла при удалении");
        if (in) fclose(in);
        if (tmp) fclose(tmp);
        return false;
    }

    Information item{};
    int idx = 0;
    while (fread(&item, sizeof(Information), 1, in) == 1)
    {
        if (idx != pos)
        {
            if (fwrite(&item, sizeof(Information), 1, tmp) != 1)
            {
                perror("Ошибка записи во временный файл");
                fclose(in);
                fclose(tmp);
                return false;
            }
        }
        idx++;
    }
    fclose(in);
    fclose(tmp);

    if (remove(filename) != 0 || rename("temp.dat", filename) != 0)
    {
        perror("Ошибка замены файла");
        return false;
    }
    return true;
}

bool insertBeforeIndex(const char* filename, int targetPos, const Information& newItem)
{
    FILE* in = fopen(filename, "rb");
    FILE* tmp = fopen("temp.dat", "wb");
    if (!in || !tmp)
    {
        perror("Ошибка открытия файла при добавлении");
        if (in) fclose(in);
        if (tmp) fclose(tmp);
        return false;
    }

    Information item{};
    int idx = 1;
    bool inserted = false;
    while (fread(&item, sizeof(Information), 1, in) == 1)
    {
        if (idx == targetPos && !inserted)
        {
            if (fwrite(&newItem, sizeof(Information), 1, tmp) != 1)
            {
                perror("Ошибка записи нового элемента");
                fclose(in);
                fclose(tmp);
                return false;
            }
            inserted = true;
        }
        if (fwrite(&item, sizeof(Information), 1, tmp) != 1)
        {
            perror("Ошибка копирования записи");
            fclose(in);
            fclose(tmp);
            return false;
        }
        idx++;
    }
    if (!inserted)
    {
        if (fwrite(&newItem, sizeof(Information), 1, tmp) != 1)
        {
            perror("Ошибка дозаписи элемента");
            fclose(in);
            fclose(tmp);
            return false;
        }
    }
    fclose(in);
    fclose(tmp);

    if (remove(filename) != 0 || rename("temp.dat", filename) != 0)
    {
        perror("Ошибка замены файла");
        return false;
    }
    return true;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    const char* filename = "info.dat";
    int n;

    cout << "Введите количество записей (не менее 5): ";
    cin >> n;
    if (n < 5)
    {
        cout << "Нужно не менее 5 записей." << endl;
        return 1;
    }

    if (!createFile(filename, n))
        return 1;

    cout << "\nИсходное содержимое файла:" << endl;
    printFile(filename);

    int delSize;
    cout << "\nВведите объем для удаления первого совпадения: ";
    cin >> delSize;
    if (deleteFirstBySize(filename, delSize))
    {
        cout << "После удаления:" << endl;
        printFile(filename);
    }

    int insertPos;
    cout << "\nПеред каким номером (1..N) добавить элемент: ";
    cin >> insertPos;
    cout << "Данные нового элемента:" << endl;
    Information newItem = inputInfo();
    if (insertBeforeIndex(filename, insertPos, newItem))
    {
        cout << "После добавления:" << endl;
        printFile(filename);
    }

    return 0;
}
