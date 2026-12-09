#include <iostream>
#include <clocale>
using namespace std;

long long fib(int n, long long a = 0, long long b = 1)
{
    if (n == 1)
        return a;
    if (n == 2)
        return b;
    return fib(n - 1, b, a + b);
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    int n;
    cout << "Введите количество чисел Фибоначчи (от 1 до 93): ";
    if (!(cin >> n) || n <= 0 || n > 93)
    {
        cout << "Ошибка: нужно ввести целое число от 1 до 93." << endl;
        return 1;
    }

    cout << "Последовательность Фибоначчи: ";
    for (int i = 1; i <= n; i++)
        cout << fib(i) << (i < n ? " " : "");
    cout << endl;

    cout << n << "-й элемент последовательности: " << fib(n) << endl;
    return 0;
}
