#include <iostream>
#include <clocale>
using namespace std;

struct Node1
{
    int data;
    Node1* next;
};

// Добавление в начало (голова очереди)
Node1* pushFront(Node1* head, int value)
{
    Node1* newNode = new Node1;
    newNode->data = value;
    newNode->next = head;
    return newNode;
}

// Добавление в конец (хвост очереди — классическая enqueue)
Node1* pushBack(Node1* head, int value)
{
    Node1* newNode = new Node1;
    newNode->data = value;
    newNode->next = nullptr;
    if (head == nullptr)
    {
        return newNode;
    }
    Node1* temp = head;
    while (temp->next != nullptr)
    {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

// Добавление по индексу
Node1* pushIndex(Node1* head, int value, int pos)
{
    if (pos == 0)
    {
        return pushFront(head, value);
    }
    Node1* temp = head;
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
    return head;
}

// Добавление перед заданным элементом
Node1* pushBefore(Node1* head, int value, int goal)
{
    if (head == nullptr)
    {
        return head;
    }
    if (head->data == goal)
    {
        return pushFront(head, value);
    }
    Node1* temp = head;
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
    return head;
}

// Добавление после заданного элемента
Node1* pushAfter(Node1* head, int value, int goal)
{
    Node1* temp = head;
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
    return head;
}

// Удаление по индексу
Node1* deleteIndex(Node1* head, int pos)
{
    if (head == nullptr)
    {
        return nullptr;
    }
    if (pos == 0)
    {
        Node1* temp = head;
        head = head->next;
        delete temp;
        return head;
    }
    Node1* temp = head;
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
    return head;
}

// Удаление элемента с заданным ключом (первое вхождение)
Node1* deleteKey(Node1* head, int key)
{
    if (head == nullptr)
    {
        cout << "Очередь пуста, удалять нечего" << endl;
        return nullptr;
    }
    if (head->data == key)
    {
        Node1* temp = head;
        head = head->next;
        delete temp;
        return head;
    }
    Node1* temp = head;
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
    return head;
}

// Удаление k элементов
Node1* deleteK(Node1* head, int start, int k)
{
    for (int i = 0; i < k; i++)
    {
        head = deleteIndex(head, start);
    }
    return head;
}

// Добавление k элементов в конец (в хвост очереди)
Node1* addKEnd(Node1* head, int k)
{
    for (int i = 0; i < k; i++)
    {
        int val;
        cout << "Значение " << i + 1 << " из " << k << ": ";
        cin >> val;
        head = pushBack(head, val);
    }
    return head;
}

// Добавление k элементов по индексу
Node1* addK(Node1* head, int start, int k)
{
    for (int i = 0; i < k; i++)
    {
        int val;
        cout << "Значение на позицию " << start + i << ": ";
        cin >> val;
        head = pushIndex(head, val, start + i);
    }
    return head;
}

// Вывод в квадратных скобках
void printSkobki(Node1* head)
{
    if (head == nullptr)
    {
        cout << " ";
        return;
    }
    cout << "[ ";
    while (head != nullptr)
    {
        cout << head->data << " ";
        head = head->next;
    }
    cout << "]";
}

// Сортировка вставкой с визуализацией
Node1* sortList(Node1* head)
{
    cout << endl;
    cout << "Сортировка вставкой" << endl;
    cout << "Исходный: ";
    printSkobki(head);
    cout << endl;

    Node1* sorted = nullptr;
    Node1* ostat = head;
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
void print(Node1* head)
{
    while (head != nullptr)
    {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}


int main()
{
    setlocale(LC_ALL, "Russian");

    cout << "ОДНОНАПРАВЛЕННАЯ ОЧЕРЕДЬ" << endl;
    Node1* q1 = nullptr;

    int n, val, pos, start, k, goal;
    cout << "Сколько элементов в очереди? ";
    cin >> n;
    cout << "Введите " << n << " элементов: ";
    for (int i = 0; i < n; i++)
    {
        cin >> val;
        q1 = pushBack(q1, val);
    }
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Добавление в начало. Введите число: ";
    cin >> val;
    q1 = pushFront(q1, val);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Добавление в конец. Введите число: ";
    cin >> val;
    q1 = pushBack(q1, val);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Добавление по индексу. Введите индекс и число: ";
    cin >> pos >> val;
    q1 = pushIndex(q1, val, pos);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Добавление перед заданным элементом. Введите число и цель: ";
    cin >> val >> goal;
    q1 = pushBefore(q1, val, goal);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Добавление после заданного элемента. Введите число и цель: ";
    cin >> val >> goal;
    q1 = pushAfter(q1, val, goal);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Добавление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    q1 = addK(q1, start, k);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Добавление k элементов в конец. Введите k: ";
    cin >> k;
    q1 = addKEnd(q1, k);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Удаление элемента с заданным ключом. Введите ключ: ";
    cin >> val;
    q1 = deleteKey(q1, val);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    cout << "Удаление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    q1 = deleteK(q1, start, k);
    cout << "Очередь: ";
    print(q1);
    cout << endl;

    q1 = sortList(q1);
    cout << "Отсортированная: ";
    print(q1);

    return 0;
}
