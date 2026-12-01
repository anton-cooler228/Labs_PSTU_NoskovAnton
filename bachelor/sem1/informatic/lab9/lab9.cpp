#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
#include <clocale>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// Слово — это подряд идущие буквы/цифры (однобайтовые символы)
// или кириллица (в UTF-8 она занимает 2 байта и начинается с D0/D1).
int cntWrds(const string& ln)
{
    int cnt = 0;
    bool inWrd = false;

    for (size_t i = 0; i < ln.size(); )
    {
        unsigned char c = (unsigned char)ln[i];

        bool wrd;
        if (c < 0x80)                        // обычный ASCII
        {
            wrd = isalnum(c) != 0;
            i += 1;
        }
        else if ((c & 0xE0) == 0xC0)         // 2-байтовый символ UTF-8
        {
            wrd = (c == 0xD0 || c == 0xD1);  // русские буквы
            i += 2;
        }
        else if ((c & 0xF0) == 0xE0)         // 3-байтовый: тире, кавычки и пр.
        {
            wrd = false;
            i += 3;
        }
        else                                 // 4-байтовый
        {
            wrd = false;
            i += 4;
        }

        if (wrd)
        {
            if (!inWrd)
            {
                inWrd = true;
                cnt++;
            }
        }
        else
        {
            inWrd = false;
        }
    }
    return cnt;
}

bool startsWith(const string& s, const string& p)
{
    return s.rfind(p, 0) == 0;
}

bool endsWith(const string& s, const string& p)
{
    return s.size() >= p.size() &&
           s.compare(s.size() - p.size(), p.size(), p) == 0;
}

int main()
{
    #ifdef _WIN32
        // Консоль работает в UTF-8 (именно в этой кодировке сохранён файл)
        SetConsoleCP(65001);
        SetConsoleOutputCP(65001);
    #endif
    setlocale(LC_ALL, ".65001");

    const string f1 = "F1.txt";
    const string f2 = "F2.txt";

    ofstream of(f1);
    if (!of.is_open())
    {
        cerr << "Ошибка: не удалось создать файл " << f1 << "\n";
        return 1;
    }

    cout << "Введите не менее 10 строк для файла F1 (пустая строка завершит ввод):\n";
    string l;
    int lc = 0;

    while (getline(cin, l))
    {
        if (l.empty() && lc >= 10)
        {
            break;
        }
        of << l << "\n";
        lc++;
    }

    of.close();
    if (lc < 10)
    {
        cerr << "Предупреждение: введено меньше 10 строк. Файл всё равно создан.\n";
    }
    else
    {
        cout << "Файл F1 успешно создан: " << lc << " строк.\n";
    }

    ifstream inf(f1);
    if (!inf.is_open())
    {
        cerr << "Ошибка: не удалось открыть файл " << f1 << "\n";
        return 1;
    }

    cout << "\nВведите номера строк N1 и N2 (N1 <= N2), между которыми искать строки:\n";
    int n1, n2;
    cin >> n1 >> n2;

    if (n1 < 1 || n2 < n1)
    {
        cerr << "Ошибка: некорректные номера строк.\n";
        inf.close();
        return 1;
    }

    ofstream of2(f2);
    if (!of2.is_open())
    {
        cerr << "Ошибка: не удалось создать файл " << f2 << "\n";
        inf.close();
        return 1;
    }

    string cl;
    int ln = 1;
    int copied = 0;

    cout << "\nПроверка строк в диапазоне [" << n1 << ", " << n2 << "]:\n";

    while (getline(inf, cl))
    {
        if (ln >= n1 && ln <= n2 && !cl.empty())
        {
            bool sA = startsWith(cl, "А") || startsWith(cl, "а");
            bool eC = endsWith(cl, "С") || endsWith(cl, "с");

            cout << "Строка " << ln << ": \"" << cl << "\" -> ";
            if (sA && eC)
            {
                cout << "ПОДХОДИТ\n";
                of2 << cl << "\n";
                copied++;
            }
            else
            {
                cout << "НЕ ПОДХОДИТ";
                if (!sA) cout << " (не начинается на А/а)";
                if (!eC) cout << " (не заканчивается на С/с)";
                cout << "\n";
            }
        }
        ln++;
    }

    inf.close();
    of2.close();

    cout << "\nСкопировано строк в F2: " << copied << "\n";

    ifstream inf2(f2);
    if (!inf2.is_open())
    {
        cerr << "Ошибка: не удалось открыть файл " << f2 << "\n";
        return 1;
    }

    string fl;
    if (getline(inf2, fl))
    {
        int wc = cntWrds(fl);
        cout << "\nПервая строка файла F2: \"" << fl << "\"\n";
        cout << "Количество слов в первой строке файла F2: " << wc << "\n";
    }
    else
    {
        cout << "\nФайл F2 пуст, нет первой строки.\n";
    }
    inf2.close();

    return 0;
}
