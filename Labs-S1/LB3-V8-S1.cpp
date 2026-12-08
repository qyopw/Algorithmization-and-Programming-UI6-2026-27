#include "Header.h"
#include <iostream>
using namespace std;

// Передаю ссылку на указатель, т.к. иначе мы будем работать с копией указателя, а его натуральная версия останется без изменений, ровно как с обычными переменными.
// Копия указателя указывает на тот же адрес, так что мы сможем менять данные в массиве даже если работаем с копией передаваемого указателя.
void x_expansion(int *&arr, int &n)
{
    int *arr2 = new int[3 * (n + 2)]; // выделение новой памяти
    for (int i = 0; i < n; i++)       // заполняем новую память
        arr2[i] = arr[i];

    delete[] arr; // очищаем память по адресу до того, как изменим адрес указателя arr, т.к. после уже не сможем его почистить.
    arr = arr2;
}

bool x_add(int *&arr, int x, int y, int l, int n, int &ns) // нужно передавать ссылку на указатель, т.к. функция x_expansion() перезаписывает сам указатель. См. логику в описании функции x_expansion() выше
{
    bool was_expansion = false;
    if (ns == n) // есть нет места в массиве - расширяем
    {
        x_expansion(arr, n);
        was_expansion = true;
    }

    // Индекс элементов в массиве: [ 012 345 678 xyl ]
    arr[ns * 3] = x;
    arr[ns * 3 + 1] = y;
    arr[ns * 3 + 2] = l;

    ns++;
    return was_expansion;
}

bool does_in_square(int *arr, int p, int q, int i) // проверяет входит ли точка с квадрат с заданным индексом
{
    int x = arr[3 * i], y = arr[3 * i + 1], l = arr[3 * i + 2]; // получение данных из массива (для удобства)
    bool abscissa = false, ordinate = false;                    // ввожу булианы для проверки принадлежности точкам интервалам по осям абсциис и ординат (тоже для удобства)

    if (p <= x + l && p >= x) // p должна лежать на [x, x+l]
        abscissa = true;

    if (q <= y && q >= y - l) // q должна лежать на[y, y-l]
        ordinate = true;

    if (abscissa && ordinate)
        return true;
    else
        return false;
}

int LB3V8()
{
    // ЧАСТЬ А
    cout << "\n\t\t Часть А\n\n";

    int x, y, l, n, ns = 0, p, q;

    cout << " Введите начальный размер массива: ";
    cin >> n;
    cout << "\n";

    int *arr = new int[3 * n]; // выделение памяти
    for (int i = 0; i < n; i++)
    {
        cout << " Квадрат № " << ns + 1 << ": ";
        cin >> x >> y >> l;
        x_add(arr, x, y, l, n, ns);
    }

    cout << "\n Введите координаты точки: ";
    cin >> p >> q;

    int *square_index = new int[ns], in_x_count = 0; // крч тут я создаю массив, включающий только индексы квадратов, в которые входит точка (p, q)

    for (int i = 0; i < ns; i++) // массив имеет размер равный общему количеству элементов, но количество заполненных элементов равно количеству "подходящих" квадратов и все они - в начале массива
        if (does_in_square(arr, p, q, i))
        {
            square_index[in_x_count] = i;
            in_x_count++;
        }

    int *square_index2 = new int[in_x_count]; // этот массив нужен чтобы удалить все ненужные элементы из массива square_index и сократить его размер
    for (int i = 0; i < in_x_count; i++)
    {
        square_index2[i] = square_index[i];
    }

    delete[] square_index;
    square_index = square_index2;

    switch (in_x_count)
    {
    default:
        cout << " Данная точка принадлежит квадратам под номерами";
        for (int i = 0; i < in_x_count; i++)
            cout << " " << square_index[i] + 1; // индексы квадратов начинаются с 0, а в выводе - с 1
        break;
    case 0:
        cout << " Данная точка не принадлежит ни одному из квадратов";
        break;
    case 1:
        cout << " Данная точка принадлежит квадрату под номером";
        cout << " " << square_index[0] + 1; // индексы квадратов начинаются с 0, а в выводе - с 1
        break;
    }

    delete[] square_index;
    delete[] arr;
    BackToMenu();
    return 1;
}