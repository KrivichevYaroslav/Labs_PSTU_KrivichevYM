#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");

    int n;
    cout << "Введите размер массива: ";
    if (!(cin >> n) || n <= 0)
    {
        cout << "Размер массива должен быть положительным." << endl;
        return 1;
    }

    int* a = new int[n];
    cout << "Введите элементы массива: ";
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    bool replaced = false;
    for (int i = 0; i < n; i++)
    {
        if (a[i] % 2 == 0)
        {
            if (n == 1)
            {
                a[i] = 0;
            }
            else if (i == 0)
            {
                a[i] = a[1];
            }
            else if (i == n - 1)
            {
                a[i] = a[n - 2];
            }
            else
            {
                a[i] = a[i - 1] + a[i + 1];
            }
            replaced = true;
            break;
        }
    }

    if (!replaced)
    {
        cout << "Чётные элементы не найдены." << endl;
    }

    cout << "Результат: ";
    for (int i = 0; i < n; i++)
    {
        cout << a[i] << (i + 1 < n ? " " : "");
    }
    cout << endl;

    delete[] a;
    return 0;
}
