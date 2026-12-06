#include <cmath>	 //для pow, tan, acos
#include <iostream>	 //для потокового вывода
#include <fstream>	 //для ifstream (чтения файла)
#include <algorithm> //для max
#ifdef _WIN32
#include <Windows.h>
#endif
#include <iomanip>
#include "../Header.h"
using namespace std;

/* // проверка ввода
bool checkin_xyz(float x, float y, float z)
{
	if (x == 30 && y == 5 && z == 2005)
		cout << "\t Пасхалка! \n";
	// Я ХЗ ЧТО ТУТ ПИСАТЬ ЧЕСТНО ГОВОРЯ
	return true;
}
*/

float equation(float x, float y, float z)
{
	float g = max(x, max(y, z)) + pow(y, 2) * z; // какого чёрта нельзя было сделать ф-ию max с 3+ аргумента
	return g;
}

double f(double x)
{ // это сделано чтобы функцию можно было менять
	return pow(tan(x), 2);
}

double square(double a, double b, int n)
{ // функция поиска площади под кривой f
	double h = (b - a) / n, sum = (f(a) + f(b)) / 2;
	for (int i = 0; i <= n - 1; i++)
	{
		sum += f(a + i * h);
	}
	return h * sum;
}

void task1() // Часть 1 Задание 1
{
	cout << "\t Часть 1 Задание 1 \n\n";
	float y;
	cout << " До инициализации y = " << y << endl;
	y = 1;
	cout << " После инициализации y = " << y << endl;
	y = y / 6000;
	y = exp(y);
	y = sqrt(y);
	y = y / 14;
	y = 14 * y;
	y = y * y;
	y = log(y);
	y = 6000 * y;
	cout << " После преобразований y = " << y << "\n\n";
}

float sh(float x)
{
	return (exp(x) - exp(-x)) / 2;
}

float ch(float x)
{
	return (exp(x) + exp(-x)) / 2;
}

void task2() // Часть 1 Задание 2
{
	cout << "\t Часть 1 Задание 2 \n\n";
	float x, y, y1, y2;
	for (int i = 5; i <= 25; i += 5)
	{
		x = i;
		y1 = sh(x), y2 = ch(x);
		y = y2 * y2 - y1 * y1;
		cout.precision(16);
		cout << " x = " << setw(20) << x << " y1 = " << setw(20) << y1 << " y2 = " << setw(20) << y2 << endl;
		cout << " y = " << setw(20) << y << endl;
		cout << " Абсолютная погрешность = " << abs(1 - y) << "\n Относительная погрешность = " << abs(1 - y) / 1 << "\n\n";
	}
}

void task3() // Часть 1 Задание 3
{
	cout << "\t Часть 1 Задание 3 \n\n";
	long double x, y;
	cout << " Введите x: ";
	x = 1;
	cout << "\n"; // чтобы не вводить число каждый раз
	// cin >> x;
	y = pow(sin(x), 2) + pow(cos(x), 2);
	cout.precision(8);
	cout << " Абсолютная погрешность: " << abs(1 - y) << "\n Относительная погрешность: " << abs(1 - y) / y << "\n\n";
}

int HW1V8()
{
	cout << "\n";

	// ЧАСТЬ 1

	task1();
	task2();
	task3();

	// ЧАСТЬ 2

	cout << "\n Части 2 и 3 \n";

	ifstream f("Homeworks-S1/input-hw1.txt"); // путь относительно корня проекта
	if (!f.is_open())
	{
		cout << "\t не удалось открыть файл \n";
		return -1;
	}

	float x, y, z;
	int n;

	f >> x >> y >> z >> n; // читаем
	// if (!checkin_xyz(x, y, z)) return -2; // проверка ввода
	cout << " X = " << x << " Y = " << y << " Z = " << z << " n = " << n << endl; // показ введённых чисел

	cout << "\t\t Итог вычислений: " << equation(x, y, z) << endl; // ответ на Часть 2

	// ЧАСТЬ 3

	double pi = acos(-1);
	double a = pi / 4, b = pi / 3; // зашил отрезок интегрирования прям в программу

	cout << "\t\t Итого площадь: " << square(a, b, n) << endl;

	f.close();
	BackToMenu();
	return 1;
}

/*
	ЧТО ДОБАВИТЬ:
		1) Проверку ввода чисел
		2) Комментарии в текстовом файле
		3) Фильтр для мусора в текстовом файле
		4) Если ввод провалился - попросить внести данные с клавиатуры
		5) Перезаписать текстовый файл, если там есть мусор/неверные данные (при наличии введённых с клавиатуры)
*/
