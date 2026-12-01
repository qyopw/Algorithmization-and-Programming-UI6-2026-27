#include "Header.h"
#include <iostream>
using namespace std;

bool rhomb_check(float x, float y)
{ // проверяет нахождение точки внутри ромба (считая границы)
    if (y > 1 || y < -1)
        return false; // мини-проверки перед полноценной
    if (x < 0 || x > 2)
        return false;

    if (abs(x - 1) + abs(y) <= 1)
        return true; // основная проверка согласно уравнению ромба

    return false;
}

int GCF(int n, int m)
{
    int max;
    return max;
}

int LB2V8()
{
    // ЧАСТЬ А
    cout << "\t\t Часть А\n\n";

    float x, y; // просто вводим числа
    cin >> x >> y;

    if (rhomb_check(x, y))
        cout << "\t Точка лежит внутри ромба или на его границах \n\n"; // та самая проверка + вывод
    else
        cout << "\t Точка НЕ лежит внутри ромба \n\n";

    // ЧАСТЬ Б
    cout << "\t\t Часть Б\n\n";

    int n, m;
    cin >> n >> m;
    cout << " НОД(" << n << ", " << m << ") = " << GCF(n, m) << "\n\n"; // НОД(n, m) =

    BackToMenu();
    return 1;
}