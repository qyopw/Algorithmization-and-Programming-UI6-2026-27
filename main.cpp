/*

⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⣹⣆⠀
⠀⠀⠀⠀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡤⣿⡿⠀
⠀⡴⡟⠃⠂⠀⠀⠀⠀⠀⠀⠀⠀⢀⣔⣿⣿⣿⣯⡙⡄				Если ВЫ читаете это, то мой репозиторий был создан не зря)
⢸⡃⣇⣀⣄⣤⡄⠀⠀⠀⠀⢀⣔⣿⠏⠁⠀⠀⠘⣿⣼			    Если Ваш вариант отличен от №8, чьи задания представлены в данном проекте,
⠸⡼⣿⣿⡿⠭⣎⡗⣆⡀⠀⣾⣿⠏⠀⠀⠀⠀⠀⣿⡟				  то Вы можете попробовать найти козера 26/27 учебного года с Вашим вариантом через меня t.me/qyopw
⢸⡜⣿⡟⠉⠀⠀⠉⠧⣵⣤⣿⡇⠀⠀⠀⠀⠀⠀⣿⠃
⢸⡇⣿⡇⠀⠀B⠀⠀⠠⢹⣿⠀⠀⠀U ⠀⣀⣾⠃⠀			 Проект был создан в 2026/2027 учебном году с любовью.
⠈⠻⣿⡗⡀⠀⠀M⠀⠀⢸⠇⠀ T ⣠⡿⠁⠀⠀
⠀⠀⠙⣟⡷⡄⣀⠀⠀⠀⠀S ⠀⠀⣼⡟⠁⠀⠀⠀
⠀⠀⠀⠀⠉⠉⠓⠬⣅⡱⣂⢄⠀⠀⡞⡟⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠛⢗⣼⣁⡇⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢹⣽⠄⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⢿⡆⠀⠀⠀⠀⠀
⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠃⠀



*/

#include <clocale>	// для выбора языка
#include <iostream> // для потокового вывода
#include <fstream>	// работа с файлом
#include <string>	// работа со строками
#include "Header.h"
using namespace std;

// Инициализация нулями, чтобы при пустом или неполном файле в переменных был не мусор
int term = 0, status = 0;
int exit_code = 0;

// Выбор семестра. Возвращает номер семестра.
int term_choice()
{
	cout << "\n\t\t Выберите семестр (1 или 2): ";
	cin >> term;
	while (term != 1 && term != 2)
	{
		cout << "Ошибка, введите 1 или 2: ";
		cin >> term;
	}
	return term;
}

// Меню для 1-го семестра
void menuS1()
{
	if (status == 0)
	{
		cout << "\n\t\t Введите номер задания: (0 - выход, 1-3 - ДЗ, 11-14 - лабы, 21-23 - РК) ";
		cin >> status;
	}
	switch (status)
	{
	case 0:
		break;
	case 1:
		cout << "\n\t\t\t Домашнее Задание №1 \n";
		exit_code = HW1V8();
		break;
	case 2:
		cout << "\n\t\t\t Домашнее Задание №2 \n";
		exit_code = HW2V8();
		break;
	case 3:
		cout << "\n\t\t\t Домашнее Задание №3 \n";
		exit_code = HW3V8();
		break;
	case 11:
		cout << "\n\t\t\t Лабораторная №1 \n";
		exit_code = LB1V8();
		break;
	case 12:
		cout << "\n\t\t\t Лабораторная №2 \n";
		exit_code = LB2V8();
		break;
	case 13:
		cout << "\n\t\t\t Лабораторная №3 \n";
		exit_code = LB3V8();
		break;
	case 14:
		cout << "\n\t\t\t Лабораторная №4 \n";
		exit_code = LB4V8();
		break;
	case 21:
		cout << "\n\t\t\t Рубежный контроль №1 ";
		exit_code = RK1();
		break;
	case 22:
		cout << "\n\t\t\t Рубежный контроль №2 ";
		exit_code = RK2();
		break;
	case 23:
		cout << "\n\t\t\t Рубежный контроль №3 ";
		exit_code = RK3();
		break;
	default:
		cout << "Ошибка ввода";
		status = 0;
		menuS1();
		break;
	}
}

// Меню для 2-го семестра
void menuS2()
{
	if (status == 0)
	{
		cout << "\n\t\t Введите номер задания: (0 - выход, 1-* - ДЗ, 11-14 - лабы, 21-22 - РК) ";
		cin >> status;
	}
	switch (status)
	{
	case 0:
		break;
	case 1:
		cout << "\n\t\t\t Домашнее Задание №1 \n";
		exit_code = HW1V8S2();
		break;
	case 11:
		cout << "\n\t\t\t Лабораторная №1 \n";
		exit_code = LB1V8S2();
		break;
	case 12:
		cout << "\n\t\t\t Лабораторная №2 \n";
		exit_code = LB2V8S2();
		break;
	case 13:
		cout << "\n\t\t\t Лабораторная №3 \n";
		exit_code = LB3V8S2();
		break;
	case 14:
		cout << "\n\t\t\t Лабораторная №4 \n";
		exit_code = LB4V8S2();
		break;
	case 21:
		cout << "\n\t\t\t Рубежный контроль №1 ";
		exit_code = RK1S2();
		break;
	case 22:
		cout << "\n\t\t\t Рубежный контроль №2 ";
		exit_code = RK2S2();
		break;
	default:
		cout << "Ошибка ввода";
		status = 0;
		menuS2();
		break;
	}
}

// Общая точка входа
void menu()
{
	if (term == 0)
		term_choice();
	else if (term == 1)
		menuS1();
	else if (term == 2)
		menuS2();
}

// --- КОНЕЦ НОВОЙ ЛОГИКИ ---

bool BackToMenu()
{
	cout << "\n\n M - меню \n E - выйти \n R - повторить \n\t\t\t";
	string choose;
	bool key = true;
	while (key)
	{
		cin >> choose;
		if (choose == "M" || choose == "m")
		{
			status = 0;
			key = false;
			menu();
		}
		else if (choose == "E" || choose == "e")
			key = false;
		else if (choose == "R" || choose == "r")
		{
			key = false;
			menu();
		}
		else
			cout << "Ошибка, введите данные снова.";
	}
	return 1;
}

int main()
{
	setlocale(LC_ALL, "");

	// Чтение: сначала term, затем status
	ifstream fin("Input-Main.txt");
	if (!fin.is_open())
	{
		cout << "\t не удалось открыть файл на чтение \n";
		return -1;
	}

	if (!(fin >> term >> status))
	{
		cout << "\t ошибка чтения данных из файла \n";
		fin.close();
		return -3;
	}
	fin.close();

	cout << "Автор: Иванов Егор \t Учебная группа:ИУ6-" << term << "3/4 \t Выполненно в 26/27 учебном году\nВыбранный семестр: " << term << " \t Выбранное задание: " << status << "\n\n";
	menu();

	// Запись: term и status обязательно через пробел, иначе при чтении слипнутся
	ofstream fout("Input-Main.txt");
	if (!fout.is_open())
	{
		cout << "\t не удалось открыть файл на запись \n";
		return -2;
	}

	fout << term << " " << status << endl;
	fout.close();

	return 0;
}
