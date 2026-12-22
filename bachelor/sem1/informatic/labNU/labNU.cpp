#include <iostream>
#include <cmath>
#include <string>
#include <clocale>
#include <cstdarg>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

struct Student
{
    string surname;
    int course;
    int rating;
};

// 1. Функция с умалчиваемыми параметрами: печать фамилии, курса и рейтинга
void printStudent(Student s, int course = 1, int rating = 50)
{
    cout << "Фамилия: " << s.surname
         << " | Курс: " << course
         << " | Рейтинг: " << rating << endl;
}

// 2. Функция с переменным числом параметров:
// максимум из элементов, стоящих на нечётных местах (1-й, 3-й, 5-й, ...)
int maxOdd(int count, ...)
{
    va_list args;
    va_start(args, count);

    int maxVal = 0;
    bool first = true;

    for (int i = 1; i <= count; i++)
    {
        int val = va_arg(args, int);
        if (i % 2 == 1)
        {
            if (first || val > maxVal)
            {
                maxVal = val;
                first = false;
            }
        }
    }
    va_end(args);
    return maxVal;
}

// 3. Перегруженные функции: количество отрицательных элементов в массиве
int countNeg(int a[], int n)
{
    int cnt = 0;
    for (int i = 0; i < n; i++)
    {
        if (a[i] < 0)
        {
            cnt++;
        }
    }
    return cnt;
}

int countNeg(double a[], int n)
{
    int cnt = 0;
    for (int i = 0; i < n; i++)
    {
        if (a[i] < 0)
        {
            cnt++;
        }
    }
    return cnt;
}

// 4. Шаблон функции: количество отрицательных элементов
template <typename T>
int countNegTemplate(T a[], int n)
{
    int cnt = 0;
    for (int i = 0; i < n; i++)
    {
        if (a[i] < 0)
        {
            cnt++;
        }
    }
    return cnt;
}

// 5. Уравнение: arccos x - sqrt(1 - 0.3*x^3) = 0, отрезок [0;1], точное значение 0.5629
double f(double x)
{
    return acos(x) - sqrt(1.0 - 0.3 * x * x * x);
}

double df(double x)
{
    return -1.0 / sqrt(1.0 - x * x) + 0.45 * x * x / sqrt(1.0 - 0.3 * x * x * x);
}

// Метод половинного деления
double pol_del(double (*func)(double), double a, double b, double eps)
{
    int step = 1;
    while ((b - a) > eps && step <= 100)
    {
        double c = (a + b) / 2.0;
        cout << "Шаг " << step << ": c=" << c << ", f(c)=" << func(c) << endl;
        if (func(a) * func(c) <= 0)
        {
            b = c;
        }
        else
        {
            a = c;
        }
        step++;
    }
    return (a + b) / 2.0;
}

// Метод Ньютона
double newton(double (*func)(double), double (*deriv)(double), double x0, double eps)
{
    double x = x0;
    int step = 1;
    while (fabs(func(x)) > eps && step <= 100)
    {
        double d = deriv(x);
        if (fabs(d) < 1e-12)
        {
            cout << "Ошибка: нулевая производная на шаге " << step << endl;
            return x;
        }
        double next = x - func(x) / d;
        if (isnan(next))
        {
            cout << "Ошибка: получено NaN на шаге " << step << endl;
            return x;
        }
        cout << "Шаг " << step++ << ": x=" << x << ", next=" << next << endl;
        x = next;
    }
    return x;
}

// Метод итераций: x = cos(sqrt(1 - 0.3*x^3))
double iteration(double x0, double eps)
{
    double x = x0;
    int step = 1;
    while (step <= 100)
    {
        double arg = 1.0 - 0.3 * x * x * x;
        if (arg < 0)
        {
            cout << "Ошибка: подкоренное выражение отрицательное на шаге " << step << endl;
            return x;
        }
        double next = cos(sqrt(arg));
        if (isnan(next))
        {
            cout << "Ошибка: NaN на шаге " << step << endl;
            return x;
        }
        cout << "Шаг " << step++ << ": x=" << x << ", next=" << next << endl;
        if (fabs(next - x) < eps)
        {
            return next;
        }
        x = next;
    }
    cout << "Метод итераций не сошелся за 100 шагов." << endl;
    return x;
}

int main()
{
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
#endif
    setlocale(LC_ALL, "Russian");

    cout << "1. Умалчиваемые параметры" << endl;
    Student s;
    cout << "Введите фамилию: ";
    cin >> s.surname;
    cout << "Введите курс: ";
    cin >> s.course;
    cout << "Введите рейтинг: ";
    cin >> s.rating;
    cout << endl;
    printStudent(s);                      // курс и рейтинг по умолчанию
    printStudent(s, s.course);            // рейтинг по умолчанию
    printStudent(s, s.course, s.rating);  // всё явно
    cout << endl;

    cout << "2. Переменное число параметров" << endl;
    int cnt;
    cout << "Сколько чисел вы хотите передать? ";
    cin >> cnt;
    cout << "Введите " << cnt << " чисел: ";
    int first = 0;
    cin >> first;
    int result = first;  // первый элемент стоит на 1-м (нечётном) месте
    for (int i = 2; i <= cnt; i++)
    {
        int val;
        cin >> val;
        if (i % 2 == 1 && val > result)
        {
            result = val;
        }
    }
    cout << "Максимум на нечётных местах: " << result << endl;
    // Демонстрация самой функции с переменным числом параметров:
    cout << "Проверка maxOdd(5, 10, -3, 7, 2, 4) = " << maxOdd(5, 10, -3, 7, 2, 4) << endl;
    cout << endl;

    cout << "3. Перегруженные функции (количество отрицательных)" << endl;
    // int
    int nia;
    cout << "Введите количество элементов int-массива: ";
    cin >> nia;
    int ia[100];
    cout << "Введите " << nia << " чисел: ";
    for (int i = 0; i < nia; i++)
    {
        cin >> ia[i];
    }
    cout << "int: отрицательных элементов = " << countNeg(ia, nia) << endl;

    // double
    int nda;
    cout << "Введите количество элементов double-массива: ";
    cin >> nda;
    double da[100];
    cout << "Введите " << nda << " чисел: ";
    for (int i = 0; i < nda; i++)
    {
        cin >> da[i];
    }
    cout << "double: отрицательных элементов = " << countNeg(da, nda) << endl;
    cout << endl;

    // 4. Шаблон функции
    cout << "4. Шаблон функции (количество отрицательных)" << endl;
    int nta;
    cout << "Введите количество элементов int-массива: ";
    cin >> nta;
    int ta[100];
    cout << "Введите " << nta << " чисел: ";
    for (int i = 0; i < nta; i++)
    {
        cin >> ta[i];
    }
    cout << "шаблон int: отрицательных элементов = " << countNegTemplate(ta, nta) << endl;
    cout << endl;

    // 5. Решение уравнения arccos x - sqrt(1 - 0.3*x^3) = 0 на [0;1]
    cout << "5. Решение уравнения arccos x - sqrt(1 - 0.3*x^3) = 0" << endl;
    double eps, x0;
    cout << "Введите точность eps: ";
    cin >> eps;
    cout << "Введите начальное приближение x0 (из [0;1]): ";
    cin >> x0;
    cout << "Половинное деление: " << pol_del(f, 0.0, 1.0, eps) << endl;
    cout << "Метод Ньютона: " << newton(f, df, x0, eps) << endl;
    cout << "Метод итераций: " << iteration(x0, eps) << endl;
    cout << "Точное значение: 0.5629" << endl;

    return 0;
}
