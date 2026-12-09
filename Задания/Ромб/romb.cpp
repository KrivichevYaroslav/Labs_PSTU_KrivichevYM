#include <iostream>
#include <cstdlib>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");
    int d;
    cout << "Введите нечетный размер ромба: ";
    cin >> d;
    if (d <= 0 || d % 2 == 0)
    {
        cout << "Размер должен быть положительным нечетным числом." << endl;
        return 1;
    }

    int c = d / 2;
    char** m = new char*[d];
    for (int i = 0; i < d; i++)
    {
        m[i] = new char[d];
        for (int j = 0; j < d; j++)
        {
            int dist = abs(i - c) + abs(j - c);
            if (dist == c)
                m[i][j] = '1';
            else if (dist < c)
                m[i][j] = '0';
            else
                m[i][j] = ' ';
        }
    }

    for (int i = 0; i < d; i++)
    {
        for (int j = 0; j < d; j++)
            cout << m[i][j] << " ";
        cout << endl;
    }

    for (int i = 0; i < d; i++)
        delete[] m[i];
    delete[] m;
    return 0;
}
