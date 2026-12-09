#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");

    const int MAX_N = 1000;
    int a[MAX_N];
    int n = 0;
    int x;

    cout << "Введите последовательность целых чисел (0 - конец ввода):" << endl;
    while (true)
    {
        if (!(cin >> x))
        {
            cout << "Ошибка ввода: ожидалось целое число." << endl;
            return 1;
        }
        if (x == 0)
            break;
        if (n >= MAX_N)
        {
            cout << "Достигнут предел массива (" << MAX_N << " элементов)." << endl;
            break;
        }
        a[n++] = x;
    }

    if (n == 0)
    {
        cout << "Последовательность пуста." << endl;
        return 0;
    }

    if (n == 1)
    {
        cout << "Введено одно число (" << a[0] << "). Для проверки возрастания нужно минимум два." << endl;
        return 0;
    }

    bool inc = true;
    for (int i = 1; i < n; i++)
    {
        if (a[i] <= a[i - 1])
        {
            inc = false;
            break;
        }
    }

    cout << "Введенная последовательность: ";
    for (int i = 0; i < n; i++)
        cout << a[i] << (i + 1 < n ? " " : "");
    cout << endl;

    if (inc)
        cout << "Последовательность строго возрастающая." << endl;
    else
        cout << "Последовательность не является строго возрастающей." << endl;

    return 0;
}
