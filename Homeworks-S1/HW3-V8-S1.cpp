#include <locale.h> 
#include <stdio.h>  
#include <cmath>
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include "../Header.h"
using namespace std;

struct node { //создаю список
	char c; 
	node* next; //указатель на следующий элемент
};

struct queue { //сделал отдельную структуру для хранения указателей на первый и последний элемент очереди
	node* first = nullptr; //изначально очередь пуста
	node* last = nullptr;
};

void add_queue(queue& q, char c) { // добавление элемента в конец существующей очереди

	node* n = new node{c, nullptr}; //выделение памяти под элемент

	if (q.first == nullptr) q.first = n; //если очередь пуста, то пишем элемент первым 
	else q.last.next = n;

	q.last = n; //даже если список был пуст, добавленный элемент будет последним

}

char delete_queue(queue& q) { // удаление первого элемента очереди

	if (q.fist == nullptr) return '\0'; // из пустой очереди нельзя удалить элемент
	node* buf = q.first; // буфер памяти

	char out = q.first.c; //вывод данных из удаляемого элемента 
	if (q.first.next == nullptr) q.tail = nullptr; // если мы удаляем последний элемент очереди, то делаем очередь пустой
	q.first = q.first.next; //перезначаем первый элемент

	delete buf; // чистка памяти от этого элемента
	return out;

}

int length_queue(queue q) { // считает количество элементов в очереди
	int k = 0;
	node* temp = q.first;
	while (q.temp != nullptr) {
		k++;
		q.temp = q.temp.next;
	}
	return k;
}

void delete_node_queue(queue& q, node* before_target) { // удаляет элемент по адресу

	node* target = q.before_target.next;
	q.before_target.next =  q.target.next; //перескакиваем удаляемый элемент
	delete target;

}

node* search_before_queue(queue q, node* target) { // ищет предыдущий элемент очереди

	if (q.first == nullptr) return nullptr; // проверка не пустой ли список
	if (q.target == q.first) return nullptr; // проверка не один ли элемент в списке

	node* temp = q.first.next, before_temp = q.first;
	while (q.temp != q.target || q.temp != nullptr) {
		q.before_temp = q.temp;
		q.temp = q.temp.next;
	}
	if (q.temp == q.target) return q.before_temp;
	else return nullptr; //если элемент не был найден
}

int delete_c_queue(queue& q, char c, node* left, node* right) { // удаляет все элементы по значению 

	if (q.first = nullptr) return 0; //если список пустой то и удалять нечего
	int k = 0;
	node* temp = q.first, before_temp;

	while(q.temp.c == c) { // если первые несколько элементов нужно удалить
		q.temp = q.temp.next;
		delete_queue(q); 
	}

	q.before_temp = q.temp; // начальное смещение
	q.temp = q.temp.next;

	while(q.temp != nullptr) { // a b c m n 0
		if (q.temp.c == c) {
			q.temp = q.temp.next; // смещение если список меняеся
			delete_node_queue(q, q.before_temp);
			k++;
		} else {
			q.before_temp = q.temp; // смещение если список не меняеся
			q.temp = q.temp.next;
		}
	}

	return k;

}

int couth_c_queue(queue q, char c) { // определяет количество элементов в очереди по значению
	cout << "\n\t\t\t Пока что пустая функция couth_c_queue(q, c) \n\n";
	return 0;
}

void delete_all_queue(queue& q) { // удаляет всю очередь и очищает память

	int n = length_queue(q);
	for (int i = 0; i < n; i++) delete_queue(q); //вообще можно сделать быстрее, но вычислительная сложность в любом случае O(n)

}

void print_queue(queue q) { // выводит очередь на экран
	cout << "\n Очередь сейчас:";
	node* temp = q.first;
	while (q.temp != nullptr) {
		cout << " " << q.temp.c;
		q.temp = q.temp.next;
	}
	cout << "\n";
}


int HW3V8() {

	// ЧАСТЬ 1

	ifstream fin("Homeworks-S1/input-hw3.txt"); // создаём объект fin, читаем файл, проверяем открылся ли файл
	if (!fin.is_open())
	{
		cout << "\t не удалось открыть файл \n";
		return -1;
	}

	queue q; // создаём очередь q
	char c;
	while (fin >> c) add_queue(q, c); //заполняем очередь элементами 

	print_queue(q); // выводим очередь после чтения;

	couth_c_queue(q, '#'); // удаляем элементы с определёнными символами
	couth_c_queue(q, '&');

	print_queue(q); // выводим очередь после удаления элементов

	delete_all_queue(q); //удаляем очередь и освобождаем память
	
	fin.close(); //закрываем файл с которого читали очередь

	// ЧАСТЬ 2


	BackToMenu();
	return 1;
}