#include <iostream>
#include <clocale>
using namespace std;

int main()
{
    setlocale(LC_ALL, ".UTF8");
    int n;
    cout << "Введите размер массива: ";
    cin >> n;
    if (n <= 0 || n > 100)
        return 1;

    int a[100];
    cout << "Введите элементы массива: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    int minVal = a[0], maxVal = a[0];
    int minIdx = 0, maxIdx = 0;
    for (int i = 1; i < n; i++)
    {
        if (a[i] < minVal)
        {
            minVal = a[i];
            minIdx = i;
        }
        if (a[i] > maxVal)
        {
            maxVal = a[i];
            maxIdx = i;
        }
    }

    int minCount = 0, maxCount = 0;
    for (int i = 0; i < n; i++)
    {
        if (a[i] == minVal) minCount++;
        if (a[i] == maxVal) maxCount++;
    }

    cout << "Минимум: " << minVal << " (первый индекс: " << minIdx << ", вхождений: " << minCount << ")" << endl;
    cout << "Максимум: " << maxVal << " (первый индекс: " << maxIdx << ", вхождений: " << maxCount << ")" << endl;
    return 0;
}
