#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");
    int a[1000];
    int n = 0;
    int x;

    cout << "Введите последовательность (0 - конец ввода): ";
    while (n < 1000 && cin >> x && x != 0)
        a[n++] = x;

    if (n == 0)
    {
        cout << "Последовательность пуста" << endl;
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

    cout << (inc ? "Возрастающая" : "Не возрастающая") << endl;
    return 0;
}
