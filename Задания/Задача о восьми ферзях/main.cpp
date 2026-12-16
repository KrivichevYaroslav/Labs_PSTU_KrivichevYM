#include <iostream>
#include <cstdlib>
#include <clocale>
using namespace std;

const int N = 8;
int queen[N];
int solutions = 0;

void printBoard(int row, int col, char mark, const char* text)
{
    cout << "\033[H\033[J";
    cout << "Пошаговая расстановка 8 ферзей (Q - ферзь, * - проверка, # - не подходит, - - откат):" << endl << endl;
    cout << "    a b c d e f g h" << endl;
    cout << "  +-----------------+" << endl;

    for (int r = 0; r < N; r++)
    {
        cout << (N - r) << " | ";
        for (int c = 0; c < N; c++)
        {
            if (queen[r] == c)
                cout << "Q ";
            else if (r == row && c == col)
                cout << mark << " ";
            else
                cout << ". ";
        }
        cout << "| " << (N - r) << endl;
    }

    cout << "  +-----------------+" << endl;
    cout << "    a b c d e f g h" << endl << endl;

    if (row >= 0)
    {
        char colLetter = static_cast<char>('a' + col);
        cout << "Строка " << row + 1 << ", столбец " << col + 1
             << " (" << colLetter << (N - row) << "): ";
    }
    cout << text << endl;

    if (row < 0)
    {
        cout << "Координаты ферзей: ";
        for (int r = 0; r < N; r++)
        {
            char colLetter = static_cast<char>('a' + queen[r]);
            cout << colLetter << (N - r) << " ";
        }
        cout << endl;
    }

    cout << "Решений найдено: " << solutions << endl;
    cout << "Нажмите Enter для продолжения...";
    cin.get();
}

// Можно ли поставить ферзя в клетку (row, col)
bool isSafe(int row, int col)
{
    for (int r = 0; r < row; r++)
    {
        if (queen[r] == col)
            return false;
        if (abs(queen[r] - col) == row - r)
            return false;
    }
    return true;
}

// Рекурсивный поиск с возвратом, начиная со строки row
void solve(int row)
{
    if (row == N)
    {
        solutions++;
        printBoard(-1, -1, ' ', "Решение подходит");
        return;
    }

    for (int col = 0; col < N; col++)
    {
        printBoard(row, col, '*', "проверяем клетку");
        if (isSafe(row, col))
        {
            queen[row] = col;
            printBoard(row, col, 'Q', "клетка подходит, ставим ферзя");
            solve(row + 1);
            queen[row] = -1;
            printBoard(row, col, '-', "откат: убираем ферзя");
        }
        else
        {
            printBoard(row, col, '#', "клетка не подходит");
        }
    }
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    for (int i = 0; i < N; i++)
        queen[i] = -1;

    solve(0);

    cout << endl << "Всего найдено решений: " << solutions << endl;
    return 0;
}
