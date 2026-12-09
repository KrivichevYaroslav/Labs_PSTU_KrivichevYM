#include <iostream>
#include <clocale>
using namespace std;

struct Flat
{
    int price;
    double area;
};

int main()
{
    setlocale(LC_ALL, ".UTF8");
    const int n = 5;
    Flat flats[n] = {
        {3200000, 34.5},
        {4500000, 48.0},
        {2800000, 29.0},
        {5900000, 65.2},
        {4100000, 42.3}
    };

    int budget;
    cout << "Введите максимальный бюджет: ";
    cin >> budget;

    bool any = false;
    cout << "Подходящие варианты:" << endl;
    for (int i = 0; i < n; i++)
    {
        if (flats[i].price <= budget)
        {
            cout << "Квартира " << i + 1 << ": цена = " << flats[i].price
                 << ", площадь = " << flats[i].area << " м2" << endl;
            any = true;
        }
    }
    if (!any)
        cout << "Подходящих квартир нет." << endl;

    return 0;
}
