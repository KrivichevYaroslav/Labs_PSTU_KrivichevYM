#include <iostream>
#include <cstdarg>
#include <clocale>
using namespace std;

// Задание 1: функция с параметрами по умолчанию
void printStudent(const char* name = "Кривичев Ярослав",
                  const char* group = "ИВТ-26-2б",
                  int course = 1)
{
    cout << "Студент: " << name
         << ", группа: " << group
         << ", курс: " << course << endl;
}

// Задание 2: максимум среди аргументов на чётных позициях (2, 4, 6, ...)
int maxEvenPos(int count, ...)
{
    if (count < 2)
    {
        return 0;
    }

    va_list args;
    va_start(args, count);

    int maxVal = 0;
    bool initialized = false;

    for (int i = 1; i <= count; i++)
    {
        int value = va_arg(args, int);
        if (i % 2 == 0)
        {
            if (!initialized || value > maxVal)
            {
                maxVal = value;
                initialized = true;
            }
        }
    }

    va_end(args);
    return maxVal;
}

// Задание 3: перегруженные функции удаления элемента по ключу
int* removeByKey(int* arr, int& size, int key)
{
    int idx = -1;
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == key)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        return arr;
    }

    int* res = (size > 1) ? new int[size - 1] : nullptr;
    for (int i = 0, j = 0; i < size; i++)
    {
        if (i != idx)
        {
            res[j++] = arr[i];
        }
    }

    delete[] arr;
    size--;
    return res;
}

double* removeByKey(double* arr, int& size, double key)
{
    int idx = -1;
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == key)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        return arr;
    }

    double* res = (size > 1) ? new double[size - 1] : nullptr;
    for (int i = 0, j = 0; i < size; i++)
    {
        if (i != idx)
        {
            res[j++] = arr[i];
        }
    }

    delete[] arr;
    size--;
    return res;
}

char* removeByKey(char* arr, int& size, char key)
{
    int idx = -1;
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == key)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        return arr;
    }

    char* res = (size > 1) ? new char[size - 1] : nullptr;
    for (int i = 0, j = 0; i < size; i++)
    {
        if (i != idx)
        {
            res[j++] = arr[i];
        }
    }

    delete[] arr;
    size--;
    return res;
}

// Задание 4: шаблон функции удаления элемента по ключу
template <typename T>
T* removeByKeyTemplate(T* arr, int& size, T key)
{
    int idx = -1;
    for (int i = 0; i < size; i++)
    {
        if (arr[i] == key)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        return arr;
    }

    T* res = (size > 1) ? new T[size - 1] : nullptr;
    for (int i = 0, j = 0; i < size; i++)
    {
        if (i != idx)
        {
            res[j++] = arr[i];
        }
    }

    delete[] arr;
    size--;
    return res;
}

template <typename T>
void printArray(const T* arr, int size)
{
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << (i + 1 < size ? " " : "");
    }
    cout << endl;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    cout << "=== Задание 1: параметры по умолчанию ===" << endl;
    printStudent();
    printStudent("Иванов Иван", "ИВТ-26-2б", 2);

    cout << "\n=== Задание 2: переменное число параметров ===" << endl;
    cout << "Максимум (5 аргументов: 10, 4, 20, 8, 30): "
         << maxEvenPos(5, 10, 4, 20, 8, 30) << endl;
    cout << "Максимум (7 аргументов: 1, 99, 2, 42, 3, 15, 4): "
         << maxEvenPos(7, 1, 99, 2, 42, 3, 15, 4) << endl;

    cout << "\n=== Задание 3: перегрузка функций ===" << endl;
    int sInt = 4;
    int* aInt = new int[sInt]{10, 20, 30, 40};
    aInt = removeByKey(aInt, sInt, 20);
    cout << "int после удаления 20: ";
    printArray(aInt, sInt);
    delete[] aInt;

    int sDbl = 3;
    double* aDbl = new double[sDbl]{1.5, 2.5, 3.5};
    aDbl = removeByKey(aDbl, sDbl, 2.5);
    cout << "double после удаления 2.5: ";
    printArray(aDbl, sDbl);
    delete[] aDbl;

    int sChr = 4;
    char* aChr = new char[sChr]{'a', 'b', 'c', 'd'};
    aChr = removeByKey(aChr, sChr, 'c');
    cout << "char после удаления 'c': ";
    printArray(aChr, sChr);
    delete[] aChr;

    cout << "\n=== Задание 4: шаблон функции ===" << endl;
    int sTpl = 4;
    int* aTpl = new int[sTpl]{5, 15, 25, 35};
    aTpl = removeByKeyTemplate(aTpl, sTpl, 15);
    cout << "template<int> после удаления 15: ";
    printArray(aTpl, sTpl);
    delete[] aTpl;

    return 0;
}
