#include <iostream>
#include <cstdlib>
#include <iomanip>
#include <clocale>
using namespace std;

int** makeMatrix(int rows, int cols)
{
    int** m = new int*[rows];
    for (int i = 0; i < rows; i++)
        m[i] = new int[cols];
    return m;
}

void fillMatrix(int** m, int rows, int cols)
{
    srand(10);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            m[i][j] = rand() % 90 + 10;
}

void printMatrix(int** m, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            cout << setw(4) << m[i][j];
        cout << endl;
    }
}

int** removeRowAndCol(int** m, int rows, int cols, int delRow, int delCol)
{
    int** res = makeMatrix(rows - 1, cols - 1);
    int r = 0;
    for (int i = 0; i < rows; i++)
    {
        if (i == delRow) continue;
        int c = 0;
        for (int j = 0; j < cols; j++)
        {
            if (j == delCol) continue;
            res[r][c++] = m[i][j];
        }
        r++;
    }
    return res;
}

void freeMatrix(int** m, int rows)
{
    for (int i = 0; i < rows; i++)
        delete[] m[i];
    delete[] m;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    int rows, cols;
    cout << "Введите количество строк и столбцов: ";
    cin >> rows >> cols;
    if (rows < 2 || cols < 2)
    {
        cout << "Размер матрицы должен быть не меньше 2x2." << endl;
        return 1;
    }

    int** matr = makeMatrix(rows, cols);
    fillMatrix(matr, rows, cols);

    cout << "Исходная матрица:" << endl;
    printMatrix(matr, rows, cols);

    int delRow, delCol;
    cout << "Введите номер удаляемой строки (1.." << rows << ") и столбца (1.." << cols << "): ";
    cin >> delRow >> delCol;
    if (delRow < 1 || delRow > rows || delCol < 1 || delCol > cols)
    {
        cout << "Некорректные номера строки или столбца." << endl;
        freeMatrix(matr, rows);
        return 1;
    }

    int** res = removeRowAndCol(matr, rows, cols, delRow - 1, delCol - 1);

    cout << "Матрица после удаления строки " << delRow << " и столбца " << delCol << ":" << endl;
    printMatrix(res, rows - 1, cols - 1);

    freeMatrix(matr, rows);
    freeMatrix(res, rows - 1);

    return 0;
}
