#include <iostream>
#include <string>
#include <clocale>
using namespace std;

const int N = 5;
int rods[3][N];
int topIdx[3] = {N, 0, 0};
int stepNum = 0;

void printDisk(int disk)
{
    int slotWidth = 2 * N + 3; // при N = 5 ширина одного стержня = 13
    if (disk == 0)
    {
        int side = (slotWidth - 1) / 2;
        cout << string(side, ' ') << '|' << string(side, ' ');
        return;
    }

    string core = "[";
    core += string(disk - 1, '=');
    core += to_string(disk);
    core += string(disk - 1, '=');
    core += "]";

    int pad = slotWidth - (int)core.size();
    int leftPad = pad / 2;
    int rightPad = pad - leftPad;
    cout << string(leftPad, ' ') << core << string(rightPad, ' ');
}

void printTowers(int movedDisk = 0, int from = -1, int to = -1)
{
    if (stepNum == 0)
        cout << "Начальное состояние (N = " << N << "):" << endl;
    else
        cout << "Шаг " << stepNum << ": диск " << movedDisk
             << " со стержня " << from + 1 << " -> на стержень " << to + 1 << endl;

    for (int level = N - 1; level >= 0; level--)
    {
        for (int r = 0; r < 3; r++)
        {
            if (level < topIdx[r])
                printDisk(rods[r][level]);
            else
                printDisk(0);
            if (r < 2)
                cout << "  ";
        }
        cout << endl;
    }

    int baseHalf = N;
    for (int r = 0; r < 3; r++)
    {
        cout << " " << string(baseHalf, '-') << "+" << string(baseHalf, '-') << " ";
        if (r < 2)
            cout << "  ";
    }
    cout << endl;

    int side = N + 1;
    for (int r = 0; r < 3; r++)
    {
        cout << string(side, ' ') << (r + 1) << string(side, ' ');
        if (r < 2)
            cout << "  ";
    }
    cout << endl << endl;
}

void moveDisk(int from, int to)
{
    int disk = rods[from][--topIdx[from]];
    rods[to][topIdx[to]++] = disk;
    stepNum++;
    printTowers(disk, from, to);
}

void hanoi(int count, int from, int to, int aux)
{
    if (count == 0)
        return;
    hanoi(count - 1, from, aux, to);
    moveDisk(from, to);
    hanoi(count - 1, aux, to, from);
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    for (int i = 0; i < N; i++)
        rods[0][i] = N - i;

    printTowers();
    hanoi(N, 0, 2, 1);

    cout << "Готово! Всего ходов: " << stepNum << endl;
    return 0;
}
