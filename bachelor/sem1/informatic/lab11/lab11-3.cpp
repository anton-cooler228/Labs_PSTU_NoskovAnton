#include <iostream>
#include <clocale>
using namespace std;

struct Node1
{
    int data;
    Node1* next;
};

// Добавление на вершину (в начало)
Node1* pushFront(Node1* top, int value)
{
    Node1* newNode = new Node1;
    newNode->data = value;
    newNode->next = top;
    return newNode;
}

// Добавление на дно (в конец)
Node1* pushBack(Node1* top, int value)
{
    Node1* newNode = new Node1;
    newNode->data = value;
    newNode->next = nullptr;
    if (top == nullptr)
    {
        return newNode;
    }
    Node1* temp = top;
    while (temp->next != nullptr)
    {
        temp = temp->next;
    }
    temp->next = newNode;
    return top;
}

// Добавление по индексу
Node1* pushIndex(Node1* top, int value, int pos)
{
    if (pos == 0)
    {
        return pushFront(top, value);
    }
    Node1* temp = top;
    for (int i = 0; i < pos - 1 && temp != nullptr; i++)
    {
        temp = temp->next;
    }
    if (temp != nullptr)
    {
        Node1* newNode = new Node1;
        newNode->data = value;
        newNode->next = temp->next;
        temp->next = newNode;
    }
    return top;
}

// Добавление перед заданным элементом
Node1* pushBefore(Node1* top, int value, int goal)
{
    if (top == nullptr)
    {
        return top;
    }
    if (top->data == goal)
    {
        return pushFront(top, value);
    }
    Node1* temp = top;
    while (temp->next != nullptr && temp->next->data != goal)
    {
        temp = temp->next;
    }
    if (temp->next != nullptr)
    {
        Node1* newNode = new Node1;
        newNode->data = value;
        newNode->next = temp->next;
        temp->next = newNode;
    }
    return top;
}

// Добавление после заданного элемента
Node1* pushAfter(Node1* top, int value, int goal)
{
    Node1* temp = top;
    while (temp != nullptr && temp->data != goal)
    {
        temp = temp->next;
    }
    if (temp != nullptr)
    {
        Node1* newNode = new Node1;
        newNode->data = value;
        newNode->next = temp->next;
        temp->next = newNode;
    }
    return top;
}

// Удаление по индексу
Node1* deleteIndex(Node1* top, int pos)
{
    if (top == nullptr)
    {
        return nullptr;
    }
    if (pos == 0)
    {
        Node1* temp = top;
        top = top->next;
        delete temp;
        return top;
    }
    Node1* temp = top;
    for (int i = 0; i < pos - 1 && temp != nullptr; i++)
    {
        temp = temp->next;
    }
    if (temp != nullptr && temp->next != nullptr)
    {
        Node1* del = temp->next;
        temp->next = del->next;
        delete del;
    }
    return top;
}

// Удаление элемента с заданным ключом (первое вхождение)
Node1* deleteKey(Node1* top, int key)
{
    if (top == nullptr)
    {
        cout << "Стек пуст, удалять нечего" << endl;
        return nullptr;
    }
    if (top->data == key)
    {
        Node1* temp = top;
        top = top->next;
        delete temp;
        return top;
    }
    Node1* temp = top;
    while (temp->next != nullptr && temp->next->data != key)
    {
        temp = temp->next;
    }
    if (temp->next != nullptr)
    {
        Node1* del = temp->next;
        temp->next = del->next;
        delete del;
    }
    else
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;
    }
    return top;
}

// Удаление k элементов
Node1* deleteK(Node1* top, int start, int k)
{
    for (int i = 0; i < k; i++)
    {
        top = deleteIndex(top, start);
    }
    return top;
}

// Добавление k элементов на дно (в конец)
Node1* addKEnd(Node1* top, int k)
{
    for (int i = 0; i < k; i++)
    {
        int val;
        cout << "Значение " << i + 1 << " из " << k << ": ";
        cin >> val;
        top = pushBack(top, val);
    }
    return top;
}

// Добавление k элементов по индексу
Node1* addK(Node1* top, int start, int k)
{
    for (int i = 0; i < k; i++)
    {
        int val;
        cout << "Значение на позицию " << start + i << ": ";
        cin >> val;
        top = pushIndex(top, val, start + i);
    }
    return top;
}

// Вывод в квадратных скобках
void printSkobki(Node1* top)
{
    if (top == nullptr)
    {
        cout << " ";
        return;
    }
    cout << "[ ";
    while (top != nullptr)
    {
        cout << top->data << " ";
        top = top->next;
    }
    cout << "]";
}

// Сортировка вставкой с визуализацией
Node1* sortList(Node1* top)
{
    cout << endl;
    cout << "Сортировка вставкой" << endl;
    cout << "Исходный: ";
    printSkobki(top);
    cout << endl;

    Node1* sorted = nullptr;
    Node1* ostat = top;
    int step = 1;

    while (ostat != nullptr)
    {
        Node1* next = ostat->next;
        cout << endl;
        cout << "Шаг " << step++ << ": берем " << ostat->data << " -> ";

        Node1** pos = &sorted;
        while (*pos != nullptr && (*pos)->data < ostat->data)
        {
            pos = &(*pos)->next;
        }

        if (*pos == nullptr)
        {
            cout << "в конец отсортированной части" << endl;
        }
        else
        {
            cout << "перед " << (*pos)->data << endl;
        }

        ostat->next = *pos;
        *pos = ostat;
        ostat = next;

        cout << "Отсортировано: ";
        printSkobki(sorted);
        cout << "   Осталось: ";
        if (ostat == nullptr)
        {
            cout << " ";
        }
        else
        {
            Node1* t = ostat;
            while (t != nullptr)
            {
                cout << t->data << " ";
                t = t->next;
            }
        }
        cout << endl;
    }
    cout << endl;
    cout << "Сортировка завершена!" << endl;
    return sorted;
}

// Обычный вывод
void print(Node1* top)
{
    while (top != nullptr)
    {
        cout << top->data << " ";
        top = top->next;
    }
    cout << endl;
}


int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "ОДНОНАПРАВЛЕННЫЙ СТЕК" << endl;
    Node1* stack1 = nullptr;

    int n, val, pos, start, k, goal;
    cout << "Сколько элементов в стеке? ";
    cin >> n;
    cout << "Введите " << n << " элементов: ";
    for (int i = 0; i < n; i++)
    {
        cin >> val;
        stack1 = pushFront(stack1, val);
    }
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    cout << "Добавление на вершину. Введите число: ";
    cin >> val;
    stack1 = pushFront(stack1, val);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    cout << "Добавление на дно. Введите число: ";
    cin >> val;
    stack1 = pushBack(stack1, val);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    cout << "Добавление по индексу. Введите индекс и число: ";
    cin >> pos >> val;
    stack1 = pushIndex(stack1, val, pos);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    cout << "Добавление перед заданным элементом. Введите число и цель: ";
    cin >> val >> goal;
    stack1 = pushBefore(stack1, val, goal);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    cout << "Добавление после заданного элемента. Введите число и цель: ";
    cin >> val >> goal;
    stack1 = pushAfter(stack1, val, goal);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    cout << "Добавление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    stack1 = addK(stack1, start, k);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    cout << "Добавление k элементов на дно. Введите k: ";
    cin >> k;
    stack1 = addKEnd(stack1, k);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    cout << "Удаление элемента с заданным ключом. Введите ключ: ";
    cin >> val;
    stack1 = deleteKey(stack1, val);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    cout << "Удаление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    stack1 = deleteK(stack1, start, k);
    cout << "Стек: ";
    print(stack1);
    cout << endl;

    stack1 = sortList(stack1);
    cout << "Отсортированный: ";
    print(stack1);

    return 0;
}
