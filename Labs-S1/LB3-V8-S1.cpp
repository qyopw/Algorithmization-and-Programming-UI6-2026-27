#include "Header.h"
#include <iostream>
using namespace std;

// Передаю ссылку на указатель, т.к. иначе мы будем работать с копией указателя, а его натуральная версия останется без изменений, ровно как с обычными переменными.
// Копия указателя указывает на тот же адрес, так что мы сможем менять данные в массиве даже если работаем с копией передаваемого указателя.
void x_expansion(int *&arr, int &n) // Авторасширение массива
{
    int *arr2 = new int[3 * (n + 2)]; // выделение новой памяти
    for (int i = 0; i < n; i++)       // заполняем новую память
        arr2[i] = arr[i];

    delete[] arr; // очищаем память по адресу до того, как изменим адрес указателя arr, т.к. после уже не сможем его почистить.
    arr = arr2;
    n += 2;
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

void output_mat(char **arr, int n) // Вывод матрицы
{

    // cout << " Матрица: \n";
    for (int i = 0; i < n; i++)
    {
        cout << " ";
        for (int j = 0; j < n; j++)
        {
            cout << " " << arr[i][j];
        }
        cout << "\n";
    }
    cout << "\n";
}

void output_mat(double **arr, int n, int m) // Вывод матрицы
{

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

void cut_corners(char **mat, int m, int k) // обрезает углы по катету k у квадратной матрицы
{
    /*                  ЛОГИКА ПРОЦЕДУРЫ
                    Матрица при m = 6 и k = 2.
    i \ j:    0 1 2 3 4 5                                                           Тут пишу элементы,  в которые пишется пробел
    0         - - * * - -         d = 0. Отсекаем j < k-d = 2 и j > m-k+d-1 = 3     ----> {0,1} U {4,5}
    1         - * * * * -         d = 1. Отсекаем j < 1 и j > 4                     ----> {0} U {5}
    2         * * * * * *         d = k = 2. Отсечения нет                          ----> пустое множество
    3         * * * * * *         d = k = 2. Отсечения нет                          ----> пустое множество
    4         - * * * * -         d = 1. Отсекаем j < 1 и j > 4                     ----> {0} U {5}
    5         - - * * - -         d = 0. Отсекаем j < 2 и j > 3                     ----> {0,1} U {4,5}
    */
    for (int i = 0; i < m; i++)
    {
        // Глубина отсечения d для текущей строки:
        // d = 0 — для первой и последней строки (максимальное отсечение),
        // d растёт к центру, пока не достигнет k.
        int d;
        if (i < k)
            d = i; // верхняя часть: расстояние от верхнего края
        else if (i >= m - k)
            d = m - 1 - i; // нижняя часть: расстояние от нижнего края
        else
            d = k; // средняя часть: отсечения нет

        for (int j = 0; j < m; j++)
        {
            if (d < k && (j < k - d || j > m - k + d - 1))
                mat[i][j] = ' ';
            else
                mat[i][j] = '*';
        }
    }
}

void input_mat(double **arr, int n, int m) // Заполнение матрицы
{

    cout << " Введите " << n * m << " вещественных чисел для заполнения матрицы \n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cout << " ";
            cin >> arr[i][j];
        }
    }
    cout << "\n";
}

bool delete_row(double **&arr, int &n, int row) // удаление строки по индексу (row), без очистки памяти
{
    if (row == -1)
        return false;

    for (int i = row; i < n - 1; i++)
        arr[i] = arr[i + 1]; // сдвиг указателей
    n--;                     // уменьшаем количество строк
    return true;
}

int count_negative_num_in_row(double **arr, int m, int row) // выводит количество отрицательных элементов в матрице
{
    int k = 0;
    for (int i = 0; i < m; i++)
        if (arr[row][i] <= 0)
            k++;
    return k;
}

int max_count_negative_num_in_rows(double **arr, int n, int m) // выводит индекс первой строки с наибольшим количеством отрицательных элементов
{
    int max = 0, buf, i_max = -1;
    for (int i = 0; i < n; i++)
    {
        buf = count_negative_num_in_row(arr, m, i);
        if (buf > max)
        {
            max = buf;
            i_max = i;
        }
    }

    if (i_max == -1)
        cout << "\n Не было найдено строки с неположительными элементами\n\n";

    return i_max;
}

int LB3V8()
{
    // ЧАСТЬ А
    cout << "\n\t\t Часть А\n\n";

    int x, y, l, n, ns = 0, p, q;

    cout << " Введите количество квадратов: ";
    cin >> n;
    cout << "\n";

    int *arr = new int[3 * n]; // выделение памяти, вау

    // int buf = n; // вот эта строчка тут нужна, т.к. n меняется при расширении массива двигая границы цикла-счётчика до бесконечности... ну точнее в данном случае не нужна, но на всякий оставлю это тут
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
        cout << "\n Данная точка принадлежит квадратам под номерами";
        for (int i = 0; i < in_x_count; i++)
            cout << " " << square_index[i] + 1; // индексы квадратов начинаются с 0, а в выводе - с 1
        break;
    case 0:
        cout << "\n Данная точка не принадлежит ни одному из квадратов";
        break;
    case 1:
        cout << "\n Данная точка принадлежит квадрату под номером";
        cout << " " << square_index[0] + 1; // индексы квадратов начинаются с 0, а в выводе - с 1
        break;
    }
    delete[] square_index;
    delete[] arr;

    // ЧАСТЬ Б
    cout << "\n\n\t\t Часть Б\n\n";

    int m, k;
    cout << " Введите размер квадратной матрицы и длину катета, отсекаемого от углов матрицы: ";
    cin >> m >> k;
    // m = 5; k = 2; // ну я вот вместо ввода решил вот так сделать ну вот да
    while (k > m) // проверка длины катета
    {
        cout << " Невозможная длина катета, введите длину катета повторно: ";
        cin >> k;
    }
    cout << "\n";

    char **mat = new char *[m]; // выделяем память под матрицу и сразу заполняем её символами
    for (int i = 0; i < m; i++)
    {
        mat[i] = new char[m];
        for (int j = 0; j < m; j++)
            mat[i][j] = '*';
    }

    cout << " Дикая Матрица \n\n";
    output_mat(mat, m);

    cut_corners(mat, m, k);

    cout << " Матрица Сейчас \n\n";
    output_mat(mat, m);

    for (int i = 0; i < m; i++)
        delete[] mat[i];
    delete[] mat;

    // ЧАСТЬ В
    cout << "\n\n\t\t Часть В\n\n";

    int ne, me;
    cout << " Введите размер матрицы E(n, m): ";
    cin >> ne >> me;
    while (ne > 11 && me > 11) // проверка длины катета
    {
        cout << " Некорректный размер матрицы (по условию n, m < 11), введите другой размер матрицы: ";
        cin >> ne >> me;
    }
    cout << "\n";

    double **E = new double *[ne]; // выделяем память под матрицу
    for (int i = 0; i < ne; i++)
        E[i] = new double[me];

    input_mat(E, ne, me);

    cout << " Дикая матрица E: \n";
    output_mat(E, ne, me);

    delete_row(E, ne, max_count_negative_num_in_rows(E, ne, me)); // вот тут выполняется всё что нужно ахахах

    cout << " Матрица E сейчас: \n";
    output_mat(E, ne, me);

    BackToMenu();
    return 1;
}