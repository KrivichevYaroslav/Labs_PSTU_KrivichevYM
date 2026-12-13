#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    double a = 0.1;
    double b = 1.0;
    int k = 10;
    int n = 20;
    double eps = 0.0001;
    double h = (b - a) / k;
    double x = a;
    for (int i = 0; i <= k; i++)
    {
        double SN = 1.0, fact = 1.0; // сумма для заданного n
        for (int j = 1; j <= n; j++)
        {
            fact *= j;
            SN += cos(j * x) / fact;
        }
        double SE = 1.0, fact_m = 1.0; // сумма для точности eps
        int m = 1;
        double an = cos(m * x) / fact_m;
        while (fabs(an) >= eps)
        {
            SE += an;
            m++;
            fact_m *= m;
            an = cos(m * x) / fact_m;
        }
        double Y = exp(cos(x)) * cos(sin(x)); // контрольное значение
        cout << "X=" << x << "  SN=" << SN << "  SE=" << SE << "  Y=" << Y << endl;
        x += h;
    }
    return 0;
}
