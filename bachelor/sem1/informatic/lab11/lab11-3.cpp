#include <iostream>
#include <cstdlib>

using namespace std;

// Структура узла стека
struct Node {
    int data;
    Node* next;
};

// Указатель на вершину стека
Node* top = nullptr;

// 1. Создание стека (инициализация — уже выполнено выше)
void createStack() {
    top = nullptr;
    cout << "Стек создан." << endl;
}

// Вывод стека в консоль (сверху вниз)
void printStack() {
    if (top == nullptr) {
        cout << "Стек пуст." << endl;
        return;
    }
    cout << "Стек (сверху вниз): ";
    Node* current = top;
    while (current != nullptr) {
        cout << current->data;
        if (current->next != nullptr) cout << " -> ";
        current = current->next;
    }
    cout << endl;
}

// Получение размера стека
int getSize() {
    int count = 0;
    Node* current = top;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

// 2. Добавление элемента в начало (вершину) стека
void push(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = top;
    top = newNode;
    cout << "Добавлен элемент " << value << " в вершину стека." << endl;
}

// Добавление в конец (дно) стека
void addToBottom(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;

    if (top == nullptr) {
        top = newNode;
    } else {
        Node* current = top;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }
    cout << "Добавлен элемент " << value << " в дно стека." << endl;
}

// Добавление по заданному индексу
void insertAtIndex(int index, int value) {
    int size = getSize();
    if (index < 0 || index > size) {
        cout << "Ошибка: индекс вне диапазона [0, " << size << "]." << endl;
        return;
    }

    Node* newNode = new Node;
    newNode->data = value;

    if (index == 0) {
        newNode->next = top;
        top = newNode;
    } else {
        Node* current = top;
        for (int i = 0; i < index - 1; i++) {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
    cout << "Добавлен элемент " << value << " по индексу " << index << "." << endl;
}

// 3. Добавление перед заданным элементом
void insertBefore(int target, int value) {
    if (top == nullptr) {
        cout << "Стек пуст." << endl;
        return;
    }

    if (top->data == target) {
        push(value);
        return;
    }

    Node* current = top;
    while (current->next != nullptr && current->next->data != target) {
        current = current->next;
    }

    if (current->next == nullptr) {
        cout << "Элемент " << target << " не найден." << endl;
        return;
    }

    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = current->next;
    current->next = newNode;
    cout << "Добавлен элемент " << value << " перед элементом " << target << "." << endl;
}

// Добавление после заданного элемента
void insertAfter(int target, int value) {
    if (top == nullptr) {
        cout << "Стек пуст." << endl;
        return;
    }

    Node* current = top;
    while (current != nullptr && current->data != target) {
        current = current->next;
    }

    if (current == nullptr) {
        cout << "Элемент " << target << " не найден." << endl;
        return;
    }

    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = current->next;
    current->next = newNode;
    cout << "Добавлен элемент " << value << " после элемента " << target << "." << endl;
}

// 4. Удаление k элементов с заданного индекса
void removeKFromIndex(int index, int k) {
    int size = getSize();
    if (index < 0 || index >= size || k < 0) {
        cout << "Ошибка: некорректные параметры." << endl;
        return;
    }

    if (index == 0) {
        for (int i = 0; i < k && top != nullptr; i++) {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    } else {
        Node* prev = nullptr;
        Node* current = top;

        for (int i = 0; i < index; i++) {
            prev = current;
            current = current->next;
        }

        for (int i = 0; i < k && current != nullptr; i++) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }

        prev->next = current;
    }
    cout << "Удалено " << k << " элементов с индекса " << index << "." << endl;
}

// Добавление k элементов с заданного индекса (упрощённая версия — добавляем одинаковые значения)
void addKAtIndex(int index, int k, int value) {
    int size = getSize();
    if (index < 0 || index > size) {
        cout << "Ошибка: индекс вне диапазона." << endl;
        return;
    }

    for (int i = 0; i < k; i++) {
        insertAtIndex(index + i, value);
    }
    cout << "Добавлено " << k << " элементов со значением " << value
         << " начиная с индекса " << index << "." << endl;
}

// 6. Сортировка методом вставки (по возрастанию)
void insertionSortAscending() {
    cout << "Сортировка по возрастанию методом вставки:" << endl;

    if (top == nullptr || top->next == nullptr) return;

    Node* sorted = nullptr;
    Node* current = top;

    while (current != nullptr) {
        Node* next = current->next;

        if (sorted == nullptr || sorted->data >= current->data) {
            current->next = sorted;
            sorted = current;
        } else {
            Node* temp = sorted;
            while (temp->next != nullptr && temp->next->data < current->data) {
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
        current = next;

        // Вывод текущего состояния
        cout << "Шаг: ";
        Node* printTemp = sorted;
        while (printTemp != nullptr) {
            cout << printTemp->data;
            if (printTemp->next != nullptr) cout << " -> ";
            printTemp = printTemp->next;
        }
        cout << endl;
    }
    top = sorted;
}

// Сортировка методом вставки (по убыванию)
void insertionSortDescending() {
    cout << "Сортировка по убыванию методом вставки:" << endl;

    if (top == nullptr || top->next == nullptr) return;

    Node* sorted = nullptr;
    Node* current = top;

    while (current != nullptr) {
        Node* next = current->next;

        if (sorted == nullptr || sorted->data <= current->data) {
            current->next = sorted;
            sorted = current;
        } else {
            Node* temp = sorted;
            while (temp->next != nullptr && temp->next->data > current->data) {
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
        current = next;

        // Вывод текущего состояния
        cout << "Шаг: ";
        Node* printTemp = sorted;
        while (printTemp != nullptr) {
            cout << printTemp->data;
            if (printTemp->next != nullptr) cout << " -> ";
            printTemp = printTemp->next;
        }
        cout << endl;
    }
    top = sorted;
}

// 7. Удаление стека
void clearStack() {
    while (top != nullptr) {
        Node* temp = top;
        top = top->next;
        delete temp;
    }
    cout << "Стек удалён." << endl;
}

// 8. Удаление элемента с заданным ключом
bool removeByKey(int key) {
    if (top == nullptr) {
        cout << "Стек пуст." << endl;
        return false;
    }

    if (top->data == key) {
        Node* temp = top;
        top = top->next;
        delete temp;
        cout << "Элемент " << key << " удалён." << endl;
        return true;
    }

    Node* current = top;
    while (current->next != nullptr && current->next->data != key) {
        current = current->next;
    }

    if (current->next == nullptr) {
        cout << "Элемент " << key << " не найден." << endl;
        return false;
    }

    Node* temp = current->next;
    current->next = temp->next;
    delete temp;
    cout << "Элемент " << key << " удалён." << endl;
    return true;
}

// Добавление K элементов в конец стека
void addKElementsToEnd(int k, int startValue) {
    for (int i = 0; i < k; i++) {
        addToBottom(startValue + i);
    }
}

int main() {
    createStack();

    cout << "\n=== 1. Создание стека ===" << endl;
    printStack();

    cout << "\n=== 2. Добавление элементов ===" << endl;
    push(10);
    addToBottom(5);
    insertAtIndex(1, 7);
    printStack();

    cout << "\n=== 3. Добавление перед/после элемента ===" << endl;
    insertBefore(7, 6);
    insertAfter(10, 11);
    printStack();

    cout << "\n=== 4. Удаление и добавление k элементов ===" << endl;
    removeKFromIndex(2, 2);
    addKAtIndex(1, 3, 20);
    printStack();

    cout << "\n=== 6. Сортировка ===" << endl;
    insertionSortAscending();
    printStack();

    clearStack();

    push(30);
    push(20);
    push(40);
    cout << "\nДо сортировки: ";
    printStack();
    insertionSortDescending();
    cout << "После сортировки: ";
    printStack();

    cout << "\n=== 8. Удаление по ключу и добавление K элементов ===" << endl;
    removeByKey(20);
    addKElementsToEnd(3, 50);
    printStack();

    cout << "\n=== 7. Удаление стека ===" << endl;
    clearStack();
    printStack();

    return 0;
}
