#include <iostream>
#include <clocale>
using namespace std;

const int N = 5;
int rods[3][N];
int topIdx[3] = {N, 0, 0};
int stepNum = 0;

void printRods()
{
    cout << "Шаг " << stepNum << ":" << endl;
    for (int r = 0; r < 3; r++)
    {
        cout << "Стержень " << r + 1 << ": ";
        for (int i = 0; i < topIdx[r]; i++)
            cout << rods[r][i] << " ";
        cout << endl;
    }
    cout << endl;
}

void moveDisk(int from, int to)
{
    int disk = rods[from][--topIdx[from]];
    rods[to][topIdx[to]++] = disk;
    stepNum++;
    printRods();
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

    printRods();
    hanoi(N, 0, 2, 1);
    return 0;
}
