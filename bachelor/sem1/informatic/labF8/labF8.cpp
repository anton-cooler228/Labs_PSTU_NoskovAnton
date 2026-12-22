#include <iostream>
#include <cstdlib>
#include <clocale>

using namespace std;

int pos[8];
int count_res = 0;
bool f = false;
int saved[92][8];  // храним все 92 решения
int step = 0;      // номер текущего шага пошагового решения

void draw()
{
    // Вывод компактный, без больших отступов
    cout << "Шаг " << step << ":" << endl;
    cout << "  1 2 3 4 5 6 7 8" << endl;
    for (int i = 0; i < 8; i++)
    {
        cout << i + 1 << " ";
        for (int j = 0; j < 8; j++)
        {
            if (pos[i] == j)
            {
                cout << "Q ";
            }
            else
            {
                bool is_attacked = false;
                for (int r = 0; r < 8; r++)
                {
                    if (pos[r] != -1)
                    {
                        if (pos[r] == j || r == i || abs(r - i) == abs(pos[r] - j))
                        {
                            is_attacked = true;
                        }
                    }
                }
                if (is_attacked)
                {
                    cout << "x ";
                }
                else
                {
                    cout << ". ";
                }
            }
        }
        cout << endl;
    }
    cout << endl;
}

void print(const int board[8], int num)
{
    cout << "Решение №" << num << ":" << endl;
    cout << "  1 2 3 4 5 6 7 8" << endl;
    for (int i = 0; i < 8; i++)
    {
        cout << i + 1 << " ";
        for (int j = 0; j < 8; j++)
        {
            if (board[i] == j)
            {
                cout << "Q ";
            }
            else
            {
                cout << ". ";
            }
        }
        cout << endl;
    }
    cout << endl;
}

bool safe(int row, int col)
{
    for (int i = 0; i < row; i++)
    {
        if (pos[i] == col || abs(i - row) == abs(pos[i] - col))
        {
            return false;
        }
    }
    return true;
}

void solve(int row)
{
    if (row == 8)
    {
        count_res++;
        // Сохраняем текущее решение
        for (int i = 0; i < 8; i++)
        {
            saved[count_res - 1][i] = pos[i];
        }
        // Первое решение показываем на доске
        if (count_res == 1)
        {
            f = true;
            cout << "\n=== Первое найденное решение ===" << endl;
            draw();
        }
        return;
    }

    for (int col = 0; col < 8; col++)
    {
        if (safe(row, col))
        {
            pos[row] = col;
            // Пока первое решение не найдено — показываем каждый шаг
            if (!f)
            {
                step++;
                draw();
            }

            solve(row + 1);

            if (!f && row > 0)
            {
                pos[row] = -1;
                step++;
                draw();  // показываем откат на шаг назад
            }
            else
            {
                pos[row] = -1;
            }
        }
    }
}

int main()
{
    setlocale(LC_ALL, ".65001");

    for (int i = 0; i < 8; i++)
    {
        pos[i] = -1;
    }

    cout << "Поиск решений задачи о 8 ферзях..." << endl;
    solve(0);

    // После завершения поиска выводим все решения
    cout << "\nВсего найдено решений: " << count_res << endl;
    cout << "Все решения:" << endl;

    for (int k = 0; k < count_res; k++)
    {
        print(saved[k], k + 1);
    }

    return 0;
}
