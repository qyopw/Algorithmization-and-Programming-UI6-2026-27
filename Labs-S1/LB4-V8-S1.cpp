#include "Header.h"
#include <iostream>
using namespace std;

struct toy
{
    string name;
    int price;
    toy *next;
    toy *before;
};

struct list
{
    toy *first = nullptr;
    toy *last = nullptr;
};

int LB4V8()
{
    cout << "\n Лабораторная №4 ещё не реализована \n";
    BackToMenu();
    return 1;
}