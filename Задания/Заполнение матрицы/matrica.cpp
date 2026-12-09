#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");
    const int N = 5;
    int a[N][N];

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (i < j && i + j < N - 1)
                a[i][j] = 0;
            else
                a[i][j] = 1;
        }
    }

    cout << "Матрица 5x5:" << endl;
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
            cout << a[i][j] << " ";
        cout << endl;
    }
    return 0;
}
