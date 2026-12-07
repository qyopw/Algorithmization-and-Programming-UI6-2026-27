#include "Header.h"
#include <iostream>
using namespace std;

bool rhomb_check(float x, float y) // проверяет нахождение точки внутри ромба (считая границы)
{
    if (y > 1 || y < -1)
        return false; // мини-проверки перед полноценной
    if (x < 0 || x > 2)
        return false;

    if (abs(x - 1) + abs(y) <= 1)
        return true; // основная проверка согласно уравнению ромба

    return false;
}

int GCF(int n, int m) // Поиск НОД
{
    // Перебираем возможные делители от меньшего числа вниз до 1.
    // Первое число, которое делит и n, и m без остатка — и есть НОД.
    int buf = min(n, m);
    for (int i = buf; i >= 1; i--)
    {
        if (n % i == 0 && m % i == 0)
            return i;
    }
    return 1; // Единица всегда делитель, если других нет - её и выводим
}

int LB2V8()
{
    // ЧАСТЬ А
    cout << "\n\t\t Часть А\n\n";

    float x, y; // просто вводим числа
    cout << " Введите координаты точки: ";
    cin >> x >> y;

    if (rhomb_check(x, y))
        cout << " Точка лежит внутри ромба или на его границах \n\n"; // та самая проверка + вывод
    else
        cout << " Точка НЕ лежит внутри ромба \n\n";

    // ЧАСТЬ Б
    cout << "\t\t Часть Б\n\n";

    int n, m;
    cout << " Введите 2 числа для поиска НОД: ";
    cin >> n >> m;
    cout << " НОД(" << n << ", " << m << ") = " << GCF(n, m) << "\n\n"; // НОД(n, m) =

    BackToMenu();
    return 1;
}