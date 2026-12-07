#include "Header.h"
#include <iostream>
using namespace std;

struct node
{ // создаю список
	char c;
	node *next; // указатель на следующий элемент
};

struct Stack
{
	node *first = nullptr;
	node *last = nullptr;
};

void add_stackk(Stack &s, char c) // добавление элемента в стек
{
	node *new_node = new node{c, nullptr}; // выделение памяти под элемент

	if (s.first == nullptr)
	{
		s.first = new_node; // если стек пуст, новый элемент — и первый, и последний
		s.last = new_node;
	}
	else
	{
		new_node->next = s.first; // новый элемент ссылается на бывшую вершину
		s.first = new_node;       // новый элемент становится вершиной стека
	}
}

char delete_stackk(Stack &s) // удаление последнего элемента стека (с вершины)
{
	if (s.first == nullptr)
		return '\0'; // из пустого стека нельзя удалить элемент

	node *buf = s.first;
	char out = s.first->c; // значение удаляемого элемента

	s.first = s.first->next; // вершина смещается на следующий элемент

	if (s.first == nullptr)
		s.last = nullptr; // если стек стал пустым, обнуляем last

	delete buf; // чистка памяти от удалённого элемента
	return out;
}

int length_stackk(Stack s) // считает количество элементов в стеке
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

void delete_all_stackk(Stack &s) // удаляет весь стек и очищает память
{
	while (s.first != nullptr)
		delete_stackk(s);
}

void print_stackk(Stack s) // выводит стек на экран
{
	node *temp = s.first;
	while (temp != nullptr)
	{
		cout << " " << temp->c;
		temp = temp->next;
	}
	cout << "\n";
}

void add_node_stackk(Stack &s, char c, node *temp)
{
	node *new_node = new node{c, nullptr};

	if (temp == s.last)
		s.last = new_node; // вставка после последнего элемента: новый узел становится последним

	new_node->next = temp->next; // новый узел ссылается на бывший следующий после temp
	temp->next = new_node;       // temp теперь ссылается на новый узел
}

int RK3()
{
	cout << "Вариант № 8 \n";

	Stack s;
	char c;
	cout << "\n Введите символы через пробел: (0 - конец ввода)";
	cin >> c;
	while (c != '0') // заполняем стек символами
	{
		add_stackk(s, c);
		cin >> c;
	}

	cout << "\n Дикий стек: ";
	print_stackk(s);

	// Вставляем '?' после элементов с чётными номерами (считаем с вершины стека, начиная с 1)
	node *temp = s.first;
	int pos = 1;
	while (temp != nullptr)
	{
		if (pos % 2 == 0) // чётная позиция — вставляем '?' после этого элемента
		{
			add_node_stackk(s, '?', temp);
			temp = temp->next->next; // пропускаем только что вставленный узел '?'
		}
		else
		{
			temp = temp->next;
		}
		pos++;
	}

	cout << "\n Стек сейчас: ";
	print_stackk(s);

	delete_all_stackk(s); // освобождаем динамическую память

	BackToMenu();
	return 1;
}
