#include <iostream>
#include <clocale>
using namespace std;

int main() {
    setlocale(LC_ALL, ".UTF8");
    int n, m;

    cout << "Введите n, m: ";
    cin >> n >> m;

    cout << endl << "Первое выражение: n---m" << endl;
    cout << "Результат: " << n-- - m << endl; // n уменьшится после вычитания
    cout << "n = " << n << ", m = " << m << endl;

    cout << endl << "Второе выражение: m-- < n" << endl;
    cout << "Результат: " << (m-- < n) << endl; // m уменьшится после сравнения
    cout << "n = " << n << ", m = " << m << endl;

    cout << endl << "Третье выражение: n++ > m" << endl;
    cout << "Результат: " << (n++ > m) << endl; // n увеличится после сравнения
    cout << "n = " << n << ", m = " << m << endl;

    return 0;
}
