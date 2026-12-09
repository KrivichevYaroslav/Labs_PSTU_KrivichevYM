#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");
    int oldSize = 5;
    int* a = new int[oldSize];
    for (int i = 0; i < oldSize; i++)
        a[i] = i;

    cout << "Исходный массив: ";
    for (int i = 0; i < oldSize; i++)
        cout << a[i] << " ";
    cout << endl;

    int newSize;
    cout << "Введите новый размер массива: ";
    cin >> newSize;
    if (newSize < 0)
    {
        delete[] a;
        return 1;
    }

    int* b = new int[newSize];
    int copyCount = (newSize < oldSize) ? newSize : oldSize;
    for (int i = 0; i < copyCount; i++)
        b[i] = a[i];
    for (int i = copyCount; i < newSize; i++)
        b[i] = 0;

    delete[] a;
    a = b;

    cout << "Новый массив: ";
    for (int i = 0; i < newSize; i++)
        cout << a[i] << " ";
    cout << endl;

    delete[] a;
    return 0;
}
