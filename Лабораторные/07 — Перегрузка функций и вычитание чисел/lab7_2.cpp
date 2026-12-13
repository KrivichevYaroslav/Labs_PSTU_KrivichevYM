#include <iostream>
#include <cstdarg>
#include <cmath>
#include <clocale>
using namespace std;

int kvadr(int count, ...)
{
    va_list args;
    va_start(args, count);
    int res = 0;
    for (int i = 0; i < count; i++)
    {
        int val = va_arg(args, int);
        if (val > 0)
        {
            int r = static_cast<int>(round(sqrt(static_cast<double>(val))));
            if (r * r == val)
                res++;
        }
    }
    va_end(args);
    return res;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    cout << "kvadr(3, 4, 5, 9) = " << kvadr(3, 4, 5, 9) << endl;
    cout << "kvadr(7, 1, 2, 4, 7, 9, 12, 16) = " << kvadr(7, 1, 2, 4, 7, 9, 12, 16) << endl;
    cout << "kvadr(11, 1, 3, 4, 8, 9, 15, 16, 20, 25, 30, 36) = "
         << kvadr(11, 1, 3, 4, 8, 9, 15, 16, 20, 25, 30, 36) << endl;

    return 0;
}
