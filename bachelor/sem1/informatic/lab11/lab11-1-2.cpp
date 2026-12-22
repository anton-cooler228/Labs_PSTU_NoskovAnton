#include <iostream>
#include <clocale>
using namespace std;

struct Node1
{
    int data;
    Node1* next;
};

// Добавление в начало
Node1* pushFront(Node1* head, int value)
{
    Node1* newNode = new Node1;
    newNode->data = value;
    newNode->next = head;
    return newNode;
}

// Добавление в конец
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
        cout << "Список пуст, удалять нечего" << endl;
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

// Добавление k элементов в конец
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


struct Node2
{
    int data;
    Node2* prev;
    Node2* next;
};

// Добавление в начало
Node2* pushFront2(Node2* head, int value)
{
    Node2* newNode = new Node2;
    newNode->data = value;
    newNode->prev = nullptr;
    newNode->next = head;
    if (head != nullptr)
    {
        head->prev = newNode;
    }
    return newNode;
}

// Добавление в конец
Node2* pushBack2(Node2* head, int value)
{
    Node2* newNode = new Node2;
    newNode->data = value;
    newNode->prev = nullptr;
    newNode->next = nullptr;
    if (head == nullptr)
    {
        return newNode;
    }
    Node2* temp = head;
    while (temp->next != nullptr)
    {
        temp = temp->next;
    }
    temp->next = newNode;
    newNode->prev = temp;
    return head;
}

// Добавление по индексу
Node2* pushIndex2(Node2* head, int value, int pos)
{
    if (pos == 0)
    {
        return pushFront2(head, value);
    }
    Node2* temp = head;
    for (int i = 0; i < pos - 1 && temp != nullptr; i++)
    {
        temp = temp->next;
    }
    if (temp != nullptr)
    {
        Node2* newNode = new Node2;
        newNode->data = value;
        newNode->prev = temp;
        newNode->next = temp->next;
        if (temp->next != nullptr)
        {
            temp->next->prev = newNode;
        }
        temp->next = newNode;
    }
    return head;
}

// Добавление перед заданным элементом
Node2* pushBefore2(Node2* head, int value, int goal)
{
    Node2* temp = head;
    while (temp != nullptr && temp->data != goal)
    {
        temp = temp->next;
    }
    if (temp != nullptr)
    {
        Node2* newNode = new Node2;
        newNode->data = value;
        newNode->prev = temp->prev;
        newNode->next = temp;
        if (temp->prev != nullptr)
        {
            temp->prev->next = newNode;
        }
        else
        {
            head = newNode;
        }
        temp->prev = newNode;
    }
    return head;
}

// Добавление после заданного элемента
Node2* pushAfter2(Node2* head, int value, int goal)
{
    Node2* temp = head;
    while (temp != nullptr && temp->data != goal)
    {
        temp = temp->next;
    }
    if (temp != nullptr)
    {
        Node2* newNode = new Node2;
        newNode->data = value;
        newNode->prev = temp;
        newNode->next = temp->next;
        if (temp->next != nullptr)
        {
            temp->next->prev = newNode;
        }
        temp->next = newNode;
    }
    return head;
}

// Удаление по индексу
Node2* deleteIndex2(Node2* head, int pos)
{
    if (head == nullptr)
    {
        return nullptr;
    }
    if (pos == 0)
    {
        Node2* temp = head;
        head = head->next;
        if (head != nullptr)
        {
            head->prev = nullptr;
        }
        delete temp;
        return head;
    }
    Node2* temp = head;
    for (int i = 0; i < pos && temp != nullptr; i++)
    {
        temp = temp->next;
    }
    if (temp != nullptr)
    {
        if (temp->prev != nullptr)
        {
            temp->prev->next = temp->next;
        }
        if (temp->next != nullptr)
        {
            temp->next->prev = temp->prev;
        }
        delete temp;
    }
    return head;
}

// Удаление элемента с заданным ключом (первое вхождение)
Node2* deleteKey2(Node2* head, int key)
{
    if (head == nullptr)
    {
        cout << "Список пуст, удалять нечего" << endl;
        return nullptr;
    }
    Node2* temp = head;
    while (temp != nullptr && temp->data != key)
    {
        temp = temp->next;
    }
    if (temp != nullptr)
    {
        if (temp->prev != nullptr)
        {
            temp->prev->next = temp->next;
        }
        else
        {
            head = temp->next;
        }
        if (temp->next != nullptr)
        {
            temp->next->prev = temp->prev;
        }
        delete temp;
    }
    else
    {
        cout << "Элемент с ключом " << key << " не найден" << endl;
    }
    return head;
}

// Удаление k элементов
Node2* deleteK2(Node2* head, int start, int k)
{
    for (int i = 0; i < k; i++)
    {
        head = deleteIndex2(head, start);
    }
    return head;
}

// Добавление k элементов в конец
Node2* addKEnd2(Node2* head, int k)
{
    for (int i = 0; i < k; i++)
    {
        int val;
        cout << "Значение " << i + 1 << " из " << k << ": ";
        cin >> val;
        head = pushBack2(head, val);
    }
    return head;
}

// Добавление k элементов по индексу
Node2* addK2(Node2* head, int start, int k)
{
    for (int i = 0; i < k; i++)
    {
        int val;
        cout << "Значение на позицию " << start + i << ": ";
        cin >> val;
        head = pushIndex2(head, val, start + i);
    }
    return head;
}

// Вывод в квадратных скобках
void printSkobki2(Node2* head)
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
Node2* sortList2(Node2* head)
{
    cout << endl;
    cout << "Сортировка вставкой" << endl;
    cout << "Исходный: ";
    printSkobki2(head);
    cout << endl;

    Node2* sorted = nullptr;
    Node2* ostat = head;
    int step = 1;

    while (ostat != nullptr)
    {
        Node2* next = ostat->next;
        cout << endl;
        cout << "Шаг " << step++ << ": берем " << ostat->data << " -> ";

        Node2** pos = &sorted;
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
        if (*pos != nullptr)
        {
            (*pos)->prev = ostat;
        }
        ostat->prev = nullptr;
        *pos = ostat;
        ostat = next;

        cout << "Отсортировано: ";
        printSkobki2(sorted);
        cout << "   Осталось: ";
        if (ostat == nullptr)
        {
            cout << " ";
        }
        else
        {
            Node2* t = ostat;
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
void print2(Node2* head)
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

    cout << "ОДНОНАПРАВЛЕННЫЙ СПИСОК" << endl;
    Node1* h1 = nullptr;

    int n, val, pos, start, k, goal;
    cout << "Сколько элементов в списке? ";
    cin >> n;
    cout << "Введите " << n << " элементов: ";
    for (int i = 0; i < n; i++)
    {
        cin >> val;
        h1 = pushBack(h1, val);
    }
    cout << "Список: ";
    print(h1);
    cout << endl;

    cout << "Добавление в начало. Введите число: ";
    cin >> val;
    h1 = pushFront(h1, val);
    cout << "Список: ";
    print(h1);
    cout << endl;

    cout << "Добавление в конец. Введите число: ";
    cin >> val;
    h1 = pushBack(h1, val);
    cout << "Список: ";
    print(h1);
    cout << endl;

    cout << "Добавление по индексу. Введите индекс и число: ";
    cin >> pos >> val;
    h1 = pushIndex(h1, val, pos);
    cout << "Список: ";
    print(h1);
    cout << endl;

    cout << "Добавление перед заданным элементом. Введите число и цель: ";
    cin >> val >> goal;
    h1 = pushBefore(h1, val, goal);
    cout << "Список: ";
    print(h1);
    cout << endl;

    cout << "Добавление после заданного элемента. Введите число и цель: ";
    cin >> val >> goal;
    h1 = pushAfter(h1, val, goal);
    cout << "Список: ";
    print(h1);
    cout << endl;

    cout << "Добавление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    h1 = addK(h1, start, k);
    cout << "Список: ";
    print(h1);
    cout << endl;

    cout << "Добавление k элементов в конец. Введите k: ";
    cin >> k;
    h1 = addKEnd(h1, k);
    cout << "Список: ";
    print(h1);
    cout << endl;

    cout << "Удаление элемента с заданным ключом. Введите ключ: ";
    cin >> val;
    h1 = deleteKey(h1, val);
    cout << "Список: ";
    print(h1);
    cout << endl;

    cout << "Удаление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    h1 = deleteK(h1, start, k);
    cout << "Список: ";
    print(h1);
    cout << endl;

    h1 = sortList(h1);
    cout << "Отсортированный: ";
    print(h1);
    cout << endl;

    cout << "ДВУНАПРАВЛЕННЫЙ СПИСОК" << endl;
    Node2* h2 = nullptr;

    cout << "Сколько элементов в списке? ";
    cin >> n;
    cout << "Введите " << n << " элементов: ";
    for (int i = 0; i < n; i++)
    {
        cin >> val;
        h2 = pushBack2(h2, val);
    }
    cout << "Список: ";
    print2(h2);
    cout << endl;

    cout << "Добавление в начало. Введите число: ";
    cin >> val;
    h2 = pushFront2(h2, val);
    cout << "Список: ";
    print2(h2);
    cout << endl;

    cout << "Добавление в конец. Введите число: ";
    cin >> val;
    h2 = pushBack2(h2, val);
    cout << "Список: ";
    print2(h2);
    cout << endl;

    cout << "Добавление по индексу. Введите индекс и число: ";
    cin >> pos >> val;
    h2 = pushIndex2(h2, val, pos);
    cout << "Список: ";
    print2(h2);
    cout << endl;

    cout << "Добавление перед заданным элементом. Введите число и цель: ";
    cin >> val >> goal;
    h2 = pushBefore2(h2, val, goal);
    cout << "Список: ";
    print2(h2);
    cout << endl;

    cout << "Добавление после заданного элемента. Введите число и цель: ";
    cin >> val >> goal;
    h2 = pushAfter2(h2, val, goal);
    cout << "Список: ";
    print2(h2);
    cout << endl;

    cout << "Добавление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    h2 = addK2(h2, start, k);
    cout << "Список: ";
    print2(h2);
    cout << endl;

    cout << "Добавление k элементов в конец. Введите k: ";
    cin >> k;
    h2 = addKEnd2(h2, k);
    cout << "Список: ";
    print2(h2);
    cout << endl;

    cout << "Удаление элемента с заданным ключом. Введите ключ: ";
    cin >> val;
    h2 = deleteKey2(h2, val);
    cout << "Список: ";
    print2(h2);
    cout << endl;

    cout << "Удаление k элементов. Введите индекс и k: ";
    cin >> start >> k;
    h2 = deleteK2(h2, start, k);
    cout << "Список: ";
    print2(h2);
    cout << endl;

    h2 = sortList2(h2);
    cout << "Отсортированный: ";
    print2(h2);

    return 0;
}
