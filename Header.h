#pragma once // чтобы не было повторяющихся обращений к header.h

#include <iostream>
#include <string>

// Подключаемые библиотеки, используемые файлами реализации:
#include <clocale>   // setlocale
#include <fstream>   // ifstream, ofstream
#include <cmath>     // sin, cos, tan, pow, sqrt, abs и т.д.
#include <algorithm> // min, max, swap
#include <iomanip>   // setw, setprecision
#include <sstream>   // istringstream, ostringstream
#include <climits>   // INT_MIN

using namespace std;

// Общая часть
// int term_choice();
// void menuS1();
// void menuS2();
bool BackToMenu();

// 1 семестр
int HW1V8();
int HW2V8();
int HW3V8();
int LB1V8();
int LB2V8();
int LB3V8();
int LB4V8();
int RK1();
int RK2();
int RK3();

// 2 семеcтр
int HW1V8S2();
int LB1V8S2();
int LB2V8S2();
int LB3V8S2();
int LB4V8S2();
int RK1S2();
int RK2S2();

// Функции, которые могут пригодиться в будущем
bool selectionSort(int *arr, int n);                                             // сортировка выбором
double maxim(double (*f)(float), double (*g)(float), float a, float b, float h); // поиск наим. расстояния между функциями f,g на [a, b] с шагом h
bool checkSymbolBlackLine(string word, string black_line);                       // проверка наличия символа в строке

// Шаблон удаления элемента по индексу
template <typename T>
bool removeI_arr(T *arr, int i, int &n)
{
    if (i < 0 || i >= n)
    {
        std::cout << "\n\t\tОшибка функции removeI_arr \n";
        return false;
    }
    for (int j = i; j < n - 1; j++)
        arr[j] = arr[j + 1]; // перестановка
    n--;
    return true;
}
/* Из-за неявного инстанцирования (не определён тип данных на вход функции) функцию нельзя определить в
файле реализации, т.к. функция компилируется каждый раз при вызове в зависимости от входного типа данных.
Думаю стоит уточнить детали этой хероборы у препода.
*/
