#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");
    int rows, cols;
    cout << "Введите количество строк и столбцов: ";
    cin >> rows >> cols;
    if (rows <= 0 || cols <= 0 || rows > 50 || cols > 50)
        return 1;

    int a[50][50];
    cout << "Введите элементы матрицы:" << endl;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            cin >> a[i][j];

    int maxVal = a[0][0], maxR = 0, maxC = 0;
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (a[i][j] > maxVal)
            {
                maxVal = a[i][j];
                maxR = i;
                maxC = j;
            }
        }
    }

    cout << "Максимум: " << maxVal << " (строка " << maxR << ", столбец " << maxC << ")" << endl;
    return 0;
}
