#include <iostream>
#include <cstdlib>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");
    const int N = 100;
    int a[N];
    int len;

    cout << "Введите длину массива (от 5 до " << N - 3 << "): ";
    cin >> len;
    if (len < 1 || len > N - 3)
    {
        cout << "Некорректная длина массива." << endl;
        return 1;
    }

    srand(10);
    for (int i = 0; i < len; i++)
        a[i] = rand() % 101 - 50;

    cout << "Исходный массив (" << len << "): ";
    for (int i = 0; i < len; i++)
        cout << a[i] << " ";
    cout << endl;

    int delCount = (len < 5) ? len : 5;
    for (int i = 0; i < len - delCount; i++)
        a[i] = a[i + delCount];
    len -= delCount;

    cout << "Введите 3 новых элемента: ";
    for (int i = 0; i < 3; i++)
    {
        cin >> a[len];
        len++;
    }

    cout << "Итоговый массив (" << len << "): ";
    for (int i = 0; i < len; i++)
        cout << a[i] << " ";
    cout << endl;

    return 0;
}
