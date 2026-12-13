#include <iostream>
#include <cstdlib>
#include <iomanip>
#include <clocale>
using namespace std;

const int MAX_R = 20;
const int MAX_C = 20;

bool hasNegative(const int row[], int cols)
{
    for (int j = 0; j < cols; j++)
        if (row[j] < 0)
            return true;
    return false;
}

void removeNegativeRows(int a[][MAX_C], int rows, int cols)
{
    int writeRow = 0;
    for (int i = 0; i < rows; i++)
    {
        if (!hasNegative(a[i], cols))
        {
            if (writeRow != i)
            {
                for (int j = 0; j < cols; j++)
                    a[writeRow][j] = a[i][j];
            }
            writeRow++;
        }
    }
    for (int i = writeRow; i < rows; i++)
        for (int j = 0; j < cols; j++)
            a[i][j] = 0;
}

void printMatrix(const int a[][MAX_C], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            cout << setw(4) << a[i][j];
        cout << endl;
    }
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    int a[MAX_R][MAX_C];
    int rows, cols;

    cout << "Введите число строк и столбцов (до 20): ";
    cin >> rows >> cols;
    if (rows < 1 || rows > MAX_R || cols < 1 || cols > MAX_C)
    {
        cout << "Некорректные размеры матрицы." << endl;
        return 1;
    }

    srand(10);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            a[i][j] = rand() % 16 - 3;

    cout << "Исходная матрица:" << endl;
    printMatrix(a, rows, cols);

    removeNegativeRows(a, rows, cols);

    cout << "Матрица после удаления строк с отрицательными элементами:" << endl;
    printMatrix(a, rows, cols);

    return 0;
}
