#include <iostream>
#include <cstdlib>
#include <clocale>
using namespace std;

int gcd(int a, int b)
{
    a = abs(a);
    b = abs(b);
    while (b != 0)
    {
        int t = a % b;
        a = b;
        b = t;
    }
    return a == 0 ? 1 : a;
}

double sub(double a, double b)
{
    return a - b;
}

void sub(int n1, int d1, int n2, int d2, int& resN, int& resD)
{
    resN = n1 * d2 - n2 * d1;
    resD = d1 * d2;
    if (resD < 0)
    {
        resN = -resN;
        resD = -resD;
    }
    int g = gcd(resN, resD);
    resN /= g;
    resD /= g;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    double x = 12.75, y = 4.3;
    cout << "Вычитание десятичных дробей: " << x << " - " << y << " = " << sub(x, y) << endl;

    int n1 = 5, d1 = 6;
    int n2 = 1, d2 = 4;
    int resN = 0, resD = 1;
    sub(n1, d1, n2, d2, resN, resD);
    cout << "Вычитание обыкновенных дробей: " << n1 << "/" << d1 << " - " << n2 << "/" << d2
         << " = " << resN << "/" << resD << endl;

    return 0;
}
