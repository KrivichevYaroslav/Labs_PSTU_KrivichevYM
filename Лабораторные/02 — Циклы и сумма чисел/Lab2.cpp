#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");
    double sum = 0.0;
    double eps = 0.0001;
    double a = 0.5; // первый член ряда при n = 1 (1! / 2!)
    for (int n = 1; a >= eps; n++)
    {
        sum += a;
        a = a / (2.0 * (2.0 * n + 1.0)); // рекуррентный переход к a_{n+1}
    }
    cout << "Сумма ряда с точностью 1e-4: " << sum << endl;
    return 0;
}
