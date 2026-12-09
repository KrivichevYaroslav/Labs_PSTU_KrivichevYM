#include <iostream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");
    srand((unsigned)time(nullptr));

    int n;
    cout << "Введите размер квадратной матрицы: ";
    cin >> n;
    if (n <= 0)
        return 0;

    int** m = new int*[n];
    for (int i = 0; i < n; i++)
    {
        m[i] = new int[n];
        for (int j = 0; j < n; j++)
            m[i][j] = rand() % 90 + 10;
    }

    cout << "Исходная матрица:" << endl;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << setw(4) << m[i][j];
        cout << endl;
    }

    for (int i = 0; i < n; i++)
    {
        m[i][i] = 0;
        m[i][n - 1 - i] = 0;
    }

    cout << "После обнуления диагоналей:" << endl;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << setw(4) << m[i][j];
        cout << endl;
    }

    for (int i = 0; i < n; i++)
        delete[] m[i];
    delete[] m;
    return 0;
}
