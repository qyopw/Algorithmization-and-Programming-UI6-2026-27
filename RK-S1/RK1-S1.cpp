#include "Header.h"
#include <iostream>
using namespace std;

int RK1()
{
    cout << "Вариант № 17 \n";
    double x = 1, y = 1, buf;
    int n = 20;
    for (int i = 2; i < n; i++)
    {
        buf = x;
        x += y / pow(i, 2);
        y += buf / i;
        if (i == 12)
            cout << " x_12 = " << x << "\n";
        if (i == 18)
            cout << " y_18 = " << y << "\n";
    }

    BackToMenu();
    return 1;
}