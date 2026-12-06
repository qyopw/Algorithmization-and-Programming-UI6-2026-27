#include "Header.h"
#include <iostream>
using namespace std;

void input_arr(int **arr, int n, int m)
{ // Запонение матрицы

    cout << " Введите " << n * m << " целых чисел для заполнения матрицы \n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> arr[i][j];
        }
    }
    cout << "\n";
}

void output_arr(int **arr, int n, int m)
{ // Вывод матрицы

    // cout << " Матрица: \n";
    for (int i = 0; i < n; i++)
    {
        cout << " ";
        for (int j = 0; j < m; j++)
        {
            cout << " " << arr[i][j];
        }
        cout << "\n";
    }
    cout << "\n";
}

void delete_row(int **&arr, int &n, int row)
{ // удаление строки по индексу (row), без очистки памяти
    for (int i = row; i < n - 1; i++)
        arr[i] = arr[i + 1]; // сдвиг указателей
    n--;                     // уменьшаем количество строк
}

int RK2()
{
    cout << "Вариант № 21 \n";
    int n, m;
    cout << "\n Введите размер матрицы N = ";
    cin >> n;
    cout << "\n";
    m = n; // чтобы она была квадратной

    // Выделение памяти под двумерный массив
    int **arr = new int *[n];
    for (int i = 0; i < n; i++)
        arr[i] = new int[m];

    input_arr(arr, n, m); // заполнение марицы
    cout << "Исходная матрица \n";
    output_arr(arr, n, m); // вывод матрицы

    // Поиск максимума среди элементов в сроке до побочной диагонали + замена его на диагональный в этой строке
    int max, jmax, buf = 0;
    for (int i = 0; i < n; i++)
    {
        max = INT_MIN;
        jmax = 0;
        for (int j = 0; j < m; j++)
        {
            if ((arr[i][j] > max) && (j <= i - j))
            { // проверка положения элемента + поиск максимума
                max = arr[i][j];
                jmax = j;
            }
        }
        if (i != n - 1)
        { // проверка не с последней ли строкой мы работаем, затем меняем элементы местами
            buf = arr[i][i];
            arr[i][i] = max;
            arr[i][jmax] = buf;
        }
    }

    cout << "Матрица после свапа элементов побочной диагонали с максимумами до неё в той же сроке \n";
    output_arr(arr, n, m); // вывод матрицы

    // удаляем строки с отрицательными диагональными элементами
    for (int i = 0; i < n; i++)
    {
        if (arr[i][i] < 0)
        { // проверка диагонального элемента на отрицательность
            if (i != n - 1)
            { // проверка не работаем ли мы с последней строкой
                delete_row(arr, n, i);
            }
        }
    }

    cout << "Матрица после удаления строк с отрицательными диагональными элементами \n";
    output_arr(arr, n, m); // вывод матрицы

    // удаление двумерного массива
    for (int i = 0; i < n; i++)
        delete[] arr[i];
    delete[] arr;

    BackToMenu();
    return 1;
}