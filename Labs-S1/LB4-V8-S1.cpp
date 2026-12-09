#include "Header.h"
#include <iostream>
using namespace std;

struct toy
{
    string name;
    int price;
    toy *next;
    toy *before;
}; // элемент двусвязного списка

struct list
{
    toy *first = nullptr;
    toy *last = nullptr;
}; // собственно сам список

void add_toy(list &l, string name, int price) // добавляет игрушку в список
{
    toy *newToy = new toy; // выделяем память, вписываем значения в игрушку
    newToy->name = name;
    newToy->price = price;
    newToy->next = nullptr;
    newToy->before = nullptr;

    if (l.first == nullptr) // если это первый элемент, то указываем это (он же и последний)
    {
        l.first = newToy;
        l.last = newToy;
    }
    else
    {
        newToy->before = l.last; // иначе просто встраиваем элемент в
        l.last->next = newToy;
        l.last = newToy;
    }
}

void delete_toy(list &l, toy target) // удаляет игрушку из списка по её адресу
{
    toy *curr = l.first;
    while (curr != nullptr)
    {
        if (curr->name == target.name)
        {
            if (curr->before != nullptr)
                curr->before->next = curr->next;
            else
                l.first = curr->next;

            if (curr->next != nullptr)
                curr->next->before = curr->before;
            else
                l.last = curr->before;

            toy *toDelete = curr;
            delete toDelete;
            return;
        }
        curr = curr->next;
    }
}

toy search_toy(list l, string name) // ищет первое включение игрушки по заданному имени
{
    toy *curr = l.first;
    while (curr != nullptr)
    {
        if (curr->name == name)
            return *curr;
        curr = curr->next;
    }
    return toy();
}

void delete_toy(list &l, string name) // удаляет все игрушки из списка по имени
{
    toy *curr = l.first;
    while (curr != nullptr)
    {
        if (curr->name == name)
        {
            if (curr->before != nullptr)
                curr->before->next = curr->next;
            else
                l.first = curr->next;

            if (curr->next != nullptr)
                curr->next->before = curr->before;
            else
                l.last = curr->before;

            toy *toDelete = curr;
            curr = curr->next;
            delete toDelete;
        }
        else
        {
            curr = curr->next;
        }
    }
}

void sort_list(list &l) // сортировка списка игрушек по возрастанию цены
{
    if (l.first == nullptr || l.first == l.last)
        return;

    bool swapped = true;
    while (swapped)
    {
        swapped = false;
        toy *curr = l.first;
        while (curr->next != nullptr)
        {
            if (curr->price > curr->next->price)
            {
                string tempName = curr->name;
                int tempPrice = curr->price;
                curr->name = curr->next->name;
                curr->price = curr->next->price;
                curr->next->name = tempName;
                curr->next->price = tempPrice;
                swapped = true;
            }
            curr = curr->next;
        }
    }
}

void delete_list(list &l) // удаляет список и очищает память всех элементов
{
    toy *curr = l.first;
    while (curr != nullptr)
    {
        toy *toDelete = curr;
        curr = curr->next;
        delete toDelete;
    }
    l.first = nullptr;
    l.last = nullptr;
}

void output_list(list &l) // выводит все элементы списка
{
    toy *curr = l.first;
    while (curr != nullptr)
    {
        cout << curr->name << ": " << curr->price << "\n";
        curr = curr->next;
    }
}

int LB4V8()
{
    string name;
    int price;
    list list;

    cout << "\n Введите игрушки: (чтобы остановиться введите вместо имени stop) \n";
    cin >> name;
    while (name != "stop")
    {
        cin >> price;
        add_toy(list, name, price);
        cin >> name;
    }

    cout << "\n\n Дикий список: \n";
    output_list(list); // вывод списка

    sort_list(list); // сортировка

    cout << "\n Список сейчас: \n";
    output_list(list); // вывод списка

    delete_list(list); // очищаем память и удаляем список

    BackToMenu();
    return 1;
}