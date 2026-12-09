#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");
    int n;
    cout << "Введите количество элементов: ";
    cin >> n;
    if (n <= 1)
        return 0;

    int* a = new int[n];
    cout << "Введите элементы: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    cout << "Отрицательные суммы соседних элементов:" << endl;
    for (int i = 0; i < n - 1; i++)
    {
        long long s = (long long)a[i] + a[i + 1];
        if (s < 0)
            cout << s << endl;
    }

    delete[] a;
    return 0;
}
