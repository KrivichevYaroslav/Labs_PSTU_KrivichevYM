#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");
    int n;
    cout << "Введите размер массива: ";
    cin >> n;
    if (n <= 0 || n > 100)
        return 1;

    int a[100];
    cout << "Введите элементы массива: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    bool inc = true;
    for (int i = 1; i < n; i++)
    {
        if (a[i] <= a[i - 1])
        {
            inc = false;
            break;
        }
    }

    cout << (inc ? "Массив строго возрастает" : "Массив не является строго возрастающим") << endl;
    return 0;
}
