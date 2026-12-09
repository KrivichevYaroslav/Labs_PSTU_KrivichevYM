#include <iostream>
#include <clocale>
using namespace std;

const int N = 8;
int board[N][N]{};
int totalSolutions = 0;
bool firstFound = false;
int stepCount = 0;

bool underAttack(int row, int col)
{
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (board[i][j] == 1)
            {
                if (i == row || j == col || (i - j == row - col) || (i + j == row + col))
                    return true;
            }
        }
    }
    return false;
}

bool isSafe(int row, int col)
{
    for (int i = 0; i < row; i++)
        if (board[i][col] == 1)
            return false;

    for (int i = 1; row - i >= 0 && col - i >= 0; i++)
        if (board[row - i][col - i] == 1)
            return false;

    for (int i = 1; row - i >= 0 && col + i < N; i++)
        if (board[row - i][col + i] == 1)
            return false;

    return true;
}

void printBoard(bool showAttacks)
{
    cout << "    a b c d e f g h" << endl;
    cout << "  +-----------------+" << endl;
    for (int i = 0; i < N; i++)
    {
        cout << (N - i) << " | ";
        for (int j = 0; j < N; j++)
        {
            if (board[i][j] == 1)
                cout << "Q ";
            else if (showAttacks && underAttack(i, j))
                cout << "x ";
            else
                cout << ". ";
        }
        cout << "| " << (N - i) << endl;
    }
    cout << "  +-----------------+" << endl;
    cout << "    a b c d e f g h" << endl;
}

void printFinalResult()
{
    cout << "========================================" << endl;
    cout << "Итоговая доска (первая найденная расстановка):" << endl << endl;
    printBoard(false);
    cout << endl << "Координаты ферзей: ";
    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (board[i][j] == 1)
            {
                char colLetter = 'a' + j;
                cout << colLetter << (N - i) << " ";
            }
        }
    }
    cout << endl << "========================================" << endl << endl;
}

void solve(int row)
{
    if (row == N)
    {
        totalSolutions++;
        if (!firstFound)
        {
            firstFound = true;
            printFinalResult();
        }
        return;
    }

    bool placedAny = false;
    for (int col = 0; col < N; col++)
    {
        if (isSafe(row, col))
        {
            placedAny = true;
            board[row][col] = 1;

            if (!firstFound)
            {
                stepCount++;
                char colLetter = 'a' + col;
                cout << "Шаг " << stepCount << ": ставим ферзя на " << colLetter << (N - row)
                     << " (строка " << row + 1 << ", столбец " << col + 1 << ")" << endl;
                printBoard(true);
                cout << endl;
            }

            solve(row + 1);

            board[row][col] = 0;
            if (!firstFound)
            {
                char colLetter = 'a' + col;
                cout << "Откат: убираем ферзя с " << colLetter << (N - row)
                     << " (тупик на следующих строках)" << endl << endl;
            }
        }
    }

    if (!placedAny && !firstFound)
    {
        cout << "Строка " << row + 1 << ": свободных клеток нет, возврат на строку выше." << endl << endl;
    }
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    cout << "Пошаговая визуализация поиска с возвратом (Задача о 8 ферзях):" << endl;
    cout << "Q - ферзь, x - клетка под боем, . - безопасная клетка" << endl << endl;

    solve(0);

    cout << "Всего существует различных расстановок для доски 8x8: " << totalSolutions << endl;
    return 0;
}
