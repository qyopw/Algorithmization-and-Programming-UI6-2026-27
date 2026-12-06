#include <locale.h>
#include <stdio.h>
#include <cmath>
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include "../Header.h"
using namespace std;

struct node
{ // создаю список
	int a;
	char c;
	node *next; // указатель на следующий элемент
};

struct queue
{						   // отдельная структура для хранения указателей на первый и последний элемент очереди
	node *first = nullptr; // изначально очередь пуста
	node *last = nullptr;
};

struct stack
{
	node *first = nullptr;
	node *last = nullptr;
};

// ФУНКЦИИ ДЛЯ ОЧЕРЕДИ

void add_queue(queue &q, char c) // добавление элемента в конец существующей очереди
{

	node *n = new node{0, c, nullptr}; // выделение памяти под элемент

	if (q.first == nullptr)
		q.first = n; // если очередь пуста, то пишем элемент первым
	else
		q.last->next = n;

	q.last = n; // даже если список был пуст, добавленный элемент будет последним
}

char delete_queue(queue &q) // удаление первого элемента очереди
{

	if (q.first == nullptr)
		return '\0';	 // из пустой очереди нельзя удалить элемент
	node *buf = q.first; // буфер памяти

	char out = q.first->c; // вывод данных из удаляемого элемента
	if (q.first->next == nullptr)
		q.last = nullptr;	 // если мы удаляем последний элемент очереди, то делаем очередь пустой
	q.first = q.first->next; // переignated первый элемент

	delete buf; // чистка памяти от этого элемента
	return out;
}

int length_queue(queue q) // считает количество элементов в очереди
{
	int k = 0;
	node *temp = q.first;
	while (temp != nullptr)
	{
		k++;
		temp = temp->next;
	}
	return k;
}

void delete_node_queue(queue &q, node *before_target) // удаляет элемент по адресу before_target
{

	node *target = before_target->next;
	before_target->next = target->next; // перескакиваем удаляемый элемент
	if (q.last == target)
		q.last = before_target; // если удаляли последний, обновляем last
	delete target;
}

node *search_before_queue(queue q, node *target) // ищет предыдущий элемент очереди
{

	if (q.first == nullptr)
		return nullptr; // проверка не пустой ли список
	if (target == q.first)
		return nullptr; // цель — первый элемент, предыдущего нет

	node *temp = q.first->next;
	node *before_temp = q.first;
	while (temp != target && temp != nullptr)
	{
		before_temp = temp;
		temp = temp->next;
	}
	if (temp == target)
		return before_temp;
	else
		return nullptr; // если элемент не был найден
}

int delete_c_queue(queue &q, char c) // удаляет все элементы по значению
{

	if (q.first == nullptr)
		return 0; // если список пустой, то и удалять нечего
	int k = 0;
	node *temp = q.first;
	node *before_temp;

	// удаляем все элементы в начале очереди, равные c
	while (temp->c == c)
	{
		q.first = temp->next;
		if (q.first == nullptr)
			q.last = nullptr; // если по итогу не осталось элементов, то очередь будет пустой
		delete temp;
		temp = q.first;
		k++;
	}
	if (temp == nullptr)
		return k; // если все элементы были удалены

	before_temp = temp; // начальное смещение
	temp = temp->next;

	while (temp != nullptr)
	{
		if (temp->c == c)
		{
			before_temp->next = temp->next; // перескакиваем удаляемый элемент
			if (q.last == temp)
				q.last = before_temp; // если удаляли последний, обновляем last
			delete temp;
			temp = before_temp->next; // смещение если список меняется
			k++;
		}
		else
		{
			before_temp = temp; // смещение если список не меняется
			temp = temp->next;
		}
	}

	return k;

} // не использовал в данной функции delete_queue и delete_node_queue, т.к. из-за смещений адресов, вызываемых этими функциями было сложно прописать логику работы.

int count_c_queue(queue q, char c) // определяет количество элементов в очереди по значению
{
	cout << "\n\t\t\t Пока что пустая функция count_c_queue(q, c) \n\n";
	return 0;
}

void delete_all_queue(queue &q) // удаляет всю очередь и очищает память
{

	int n = length_queue(q);
	for (int i = 0; i < n; i++)
		delete_queue(q); // можно сделать быстрее, но сложность O(n)
}

void print_queue(queue q) // выводит очередь на экран
{
	cout << "\n Очередь сейчас:";
	node *temp = q.first;
	while (temp != nullptr)
	{
		cout << " " << temp->c;
		temp = temp->next;
	}
	cout << "\n";
}

// ФУНКЦИИ ДЛЯ СТЕКА

void add_stack(stack &s, int n) // добавление элемента в стек
{
	node *new_node = new node{n, '\0', nullptr}; // выделение памяти под элемент

	if (s.first == nullptr)
	{
		s.first = new_node; // если стек пуст, новый элемент — и первый, и последний
		s.last = new_node;
	}
	else
	{
		new_node->next = s.first; // новый элемент ссылается на бывшую вершину
		s.first = new_node;		  // новый элемент становится вершиной стека
	}
}

int delete_stack(stack &s) // удаление последнего элемента стека (с вершины)
{
	if (s.first == nullptr)
		return INT_MIN; // из пустого стека нельзя удалить элемент

	node *buf = s.first;
	int out = s.first->a; // значение удаляемого элемента

	s.first = s.first->next; // вершина смещается на следующий элемент

	if (s.first == nullptr)
		s.last = nullptr; // если стек стал пустым, обнуляем last

	delete buf; // чистка памяти от удалённого элемента
	return out;
}

int length_stack(stack s) // считает количество элементов в стеке
{
	int k = 0;
	node *temp = s.first;
	while (temp != nullptr)
	{
		k++;
		temp = temp->next;
	}
	return k;
}

void delete_all_stack(stack &s) // удаляет весь стек и очищает память
{
	while (s.first != nullptr)
		delete_stack(s);
}

void print_stack(stack s) // выводит стек на экран
{
}

int HW3V8()
{

	// ЧАСТЬ 1

	ifstream fin("Homeworks-S1/input-hw3.txt"); // создаём объект fin, читаем файл, проверяем открылся ли файл
	if (!fin.is_open())
	{
		cout << "\t не удалось открыть файл \n";
		return -1;
	}

	queue q; // создаём очередь q
	char c;
	while (fin >> c)
		add_queue(q, c); // заполняем очередь элементами

	print_queue(q); // выводим очередь после чтения

	cout << "\n Удаляемые символы: '&' и '#' \n";
	delete_c_queue(q, '#'); // удаляем элементы с определёнными символами
	delete_c_queue(q, '&');

	print_queue(q); // выводим очередь после удаления элементов

	delete_all_queue(q); // удаляем очередь и освобождают память

	fin.close(); // закрываем файл с которого читали очередь

	// ЧАСТЬ 2

	// 1. Читаем файл f, выводим его содержимое на экран и заполняем стек (для разворота порядка)

	ifstream f("Homeworks-S1/f.txt");
	if (!f.is_open())
	{
		cout << "\t не удалось открыть файл \n";
		return -2;
	}

	stack s; // создаём стек
	int a;
	cout << "\n Содержимое файла F:";
	while (f >> a)
	{
		cout << " " << a;
		add_stack(s, a); // кладем в стек — при извлечении порядок будет обратным
	}
	f.close();

	// 2. Извлекаем из стека и пишем в файл g

	ofstream g("Homeworks-S1/g.txt");
	if (!g.is_open())
	{
		cout << "\t не удалось открыть файл на запись \n";
		return -3;
	}

	cout << "\n\n Содержимое файла G: ";
	while (s.first != nullptr)
	{
		a = delete_stack(s);
		g << a << " "; // разделяем числа пробелами
		cout << " " << a;
	}
	g.close();
	cout << "\n";

	BackToMenu();
	return 1;
}