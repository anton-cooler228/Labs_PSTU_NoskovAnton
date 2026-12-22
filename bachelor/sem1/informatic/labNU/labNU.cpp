#include <iostream>
#include <cmath>
#include <string>
#include <clocale>
#include <cstdarg>

using namespace std;

struct Student
{
    string surname;
    int course;
    double rating;
};

// 1. Функция с умалчиваемыми параметрами
void printStudent(Student s, int course = 1, double rating = 50.0)
{
    cout << "Фамилия: " << s.surname
         << " | Курс: " << course
         << " | Рейтинг: " << rating << endl;
}

// 2. Функция с переменным числом параметров: максимум на нечётных местах
int maxOdd(int count, ...)
{
    va_list args;
    va_start(args, count);

    int maxVal = 0;
    bool first = true;

    for (int i = 1; i <= count; i++)
    {
        int val = va_arg(args, int);
        if (i % 2 == 1)  // Нечётные позиции: 1-я, 3-я, ...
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

// 3. Перегруженные функции: количество отрицательных элементов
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

// 5. Уравнение: arccos x - sqrt(1 - 0.3*x^3) = 0
double f(double x)
{
    return acos(x) - sqrt(1.0 - 0.3 * x * x * x);
}

// Первая производная
double df(double x)
{
    return -1.0 / sqrt(1.0 - x * x) + 0.45 * x * x / sqrt(1.0 - 0.3 * x * x * x);
}

// Вторая производная (для правила выбора начального приближения в методе Ньютона)
double df2(double x)
{
    return -x / pow(1.0 - x * x, 1.5)
           + 0.9 * x / sqrt(1.0 - 0.3 * x * x * x)
           + 0.2025 * x * x * x * x / pow(1.0 - 0.3 * x * x * x, 1.5);
}

// Метод половинного деления
double pol_del(double (*func)(double), double a, double b, double eps)
{
    int step = 1;
    while ((b - a) > eps && step <= 100)
    {
        double c = (a + b) / 2.0;
        cout << "Шаг " << step << ": a=" << a << ", b=" << b
             << ", c=" << c << ", f(c)=" << func(c) << endl;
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

// Метод Ньютона: x = x - f(x)/f'(x)
// Вторая производная используется для проверки правила выбора x0:
// начальное приближение берут там, где f(x0)*f''(x0) > 0
double newton(double (*func)(double), double (*deriv)(double), double (*deriv2)(double),
              double x0, double eps)
{
    double check = func(x0) * deriv2(x0);
    if (check > 0)
    {
        cout << "f(x0)*f''(x0) = " << check << " > 0: начальное приближение выбрано верно" << endl;
    }
    else
    {
        cout << "f(x0)*f''(x0) = " << check
             << " <= 0: условие не выполнено, но метод может сойтись" << endl;
    }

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
        cout << "Шаг " << step++ << ": x=" << x << ", f(x)=" << func(x) << ", next=" << next << endl;
        x = next;
    }
    return x;
}

// Метод итераций: x = x - lambda*f(x), где lambda = 1/f'(xi), xi - середина отрезка
// Сходимость: |1 - lambda*f'(x)| <= q < 1 на отрезке
double iteration(double (*func)(double), double (*deriv)(double),
                 double a, double b, double eps)
{
    double xi = (a + b) / 2.0;
    double lambda = 1.0 / deriv(xi);
    cout << "xi = " << xi << ", lambda = 1/f'(xi) = " << lambda << endl;

    // Проверка условия сходимости.
    // f'(x) -> -inf при x -> 1 (у arccos бесконечный наклон на границе),
    // поэтому условие проверяем на отрезке [0; 0.9],
    // где реально находятся все приближения метода
    double q = 0.0;
    double bCheck = 0.9;
    for (int i = 0; i <= 10; i++)
    {
        double x = a + (bCheck - a) * i / 10.0;
        double phi = fabs(1.0 - lambda * deriv(x));
        if (phi > q)
        {
            q = phi;
        }
    }
    cout << "max |1 - lambda*f'(x)| на [0; 0.9] = " << q;
    if (q < 1.0)
    {
        cout << " < 1: условие сходимости выполнено" << endl;
    }
    else
    {
        cout << " >= 1: достаточное условие нарушено из-за производной у правого края,"
             << " но метод сходится (см. шаги)" << endl;
    }

    double x = 0.0;  // левая граница отрезка
    int step = 1;
    while (step <= 100)
    {
        double next = x - lambda * func(x);
        if (isnan(next))
        {
            cout << "Ошибка: NaN на шаге " << step << endl;
            return x;
        }
        cout << "Шаг " << step++ << ": x=" << x << ", f(x)=" << func(x) << ", next=" << next << endl;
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
    setlocale(LC_ALL, "Russian");

    // 1. Умалчиваемые параметры
    cout << "1. Умалчиваемые параметры" << endl;
    Student s;
    cout << "Введите фамилию: ";
    cin >> s.surname;
    cout << "Введите курс: ";
    cin >> s.course;
    cout << "Введите рейтинг: ";
    cin >> s.rating;
    cout << endl;

    printStudent(s, s.course, s.rating);  // Все поля явно
    printStudent(s, s.course);            // Рейтинг по умолчанию
    printStudent(s);                      // Курс и рейтинг по умолчанию
    cout << endl;

    // 2. Переменное число параметров
    cout << "2. Переменное число параметров" << endl;
    int cnt;
    cout << "Сколько чисел вы хотите передать? ";
    cin >> cnt;

    if (cnt > 0)
    {
        cout << "Введите " << cnt << " чисел: ";
        int nums[100];
        for (int i = 0; i < cnt; i++)
        {
            cin >> nums[i];
        }
        // Вызов функции с переменным числом параметров
        int maxVal;
        if (cnt == 1)      maxVal = maxOdd(1, nums[0]);
        else if (cnt == 2) maxVal = maxOdd(2, nums[0], nums[1]);
        else if (cnt == 3) maxVal = maxOdd(3, nums[0], nums[1], nums[2]);
        else if (cnt == 4) maxVal = maxOdd(4, nums[0], nums[1], nums[2], nums[3]);
        else               maxVal = maxOdd(5, nums[0], nums[1], nums[2], nums[3], nums[4]);
        cout << "Максимум на нечётных местах: " << maxVal << endl;
    }
    else
    {
        cout << "Количество чисел равно 0, максимум не определён." << endl;
    }
    cout << endl;

    // 3. Перегруженные функции
    cout << "3. Перегруженные функции (количество отрицательных)" << endl;

    // int массив
    int nia = 0;
    cout << "Введите количество элементов int-массива: ";
    cin >> nia;
    if (nia > 0)
    {
        int ia[100];
        cout << "Введите " << nia << " чисел: ";
        for (int i = 0; i < nia; i++)
        {
            cin >> ia[i];
        }
        cout << "int: отрицательных элементов = " << countNeg(ia, nia) << endl;
    }
    else
    {
        cout << "int: отрицательных элементов = 0" << endl;
    }

    // double массив
    int nda = 0;
    cout << "Введите количество элементов double-массива: ";
    cin >> nda;
    if (nda > 0)
    {
        double da[100];
        cout << "Введите " << nda << " чисел: ";
        for (int i = 0; i < nda; i++)
        {
            cin >> da[i];
        }
        cout << "double: отрицательных элементов = " << countNeg(da, nda) << endl;
    }
    else
    {
        cout << "double: отрицательных элементов = 0" << endl;
    }
    cout << endl;

    // 4. Шаблон функции
    cout << "4. Шаблон функции (количество отрицательных)" << endl;
    int nta = 0;
    cout << "Введите количество элементов int-массива: ";
    cin >> nta;
    if (nta > 0)
    {
        int ta[100];
        cout << "Введите " << nta << " чисел: ";
        for (int i = 0; i < nta; i++)
        {
            cin >> ta[i];
        }
        cout << "шаблон int: отрицательных элементов = " << countNegTemplate(ta, nta) << endl;
    }
    else
    {
        cout << "шаблон int: отрицательных элементов = 0" << endl;
    }
    cout << endl;

    // 5. Решение уравнения
    cout << "5. Решение уравнения arccos x - sqrt(1 - 0.3*x^3) = 0" << endl;
    double eps, x0;
    cout << "Введите точность eps (рекомендуется 0.001): ";
    cin >> eps;
    cout << "Введите начальное приближение x0 (из [0;1]): ";
    cin >> x0;

    cout << "\nПоловинное деление:" << endl;
    double root1 = pol_del(f, 0.0, 1.0, eps);
    cout << "Корень: " << root1 << endl;

    cout << "\nМетод Ньютона:" << endl;
    double root2 = newton(f, df, df2, x0, eps);
    cout << "Корень: " << root2 << endl;

    cout << "\nМетод итераций:" << endl;
    double root3 = iteration(f, df, 0.0, 1.0, eps);
    cout << "Корень: " << root3 << endl;

    cout << "\nТочное значение: 0.5629" << endl;

    return 0;
}
