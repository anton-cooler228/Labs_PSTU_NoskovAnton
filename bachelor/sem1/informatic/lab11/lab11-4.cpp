#include <iostream>
#include <cstdlib>

using namespace std;

// Структура узла очереди
struct Node {
    int data;
    Node* next;
};

// Указатели на начало (front) и конец (rear) очереди
Node* front = nullptr;
Node* rear = nullptr;

// 1. Создание очереди
void createQueue() {
    front = nullptr;
    rear = nullptr;
    cout << "Очередь создана." << endl;
}

// Вывод очереди в консоль (от начала к концу)
void printQueue() {
    if (front == nullptr) {
        cout << "Очередь пуста." << endl;
        return;
    }
    cout << "Очередь (от начала к концу): ";
    Node* current = front;
    while (current != nullptr) {
        cout << current->data;
        if (current->next != nullptr) cout << " -> ";
        current = current->next;
    }
    cout << endl;
}

// Получение размера очереди
int getSize() {
    int count = 0;
    Node* current = front;
    while (current != nullptr) {
        count++;
        current = current->next;
    }
    return count;
}

// 2. Добавление элемента в начало очереди (нестандартная операция)
void addToFront(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    
    if (front == nullptr) {
        front = newNode;
        rear = newNode;
        newNode->next = nullptr;
    } else {
        newNode->next = front;
        front = newNode;
    }
    cout << "Добавлен элемент " << value << " в начало очереди." << endl;
}

// Добавление в конец очереди (стандартная операция enqueue)
void enqueue(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->next = nullptr;

    if (rear == nullptr) {
        front = newNode;
        rear = newNode;
    } else {
        rear->next = newNode;
        rear = newNode;
    }
    cout << "Добавлен элемент " << value << " в конец очереди." << endl;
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
        addToFront(value);
    } else if (index == size) {
        enqueue(value);
    } else {
        Node* current = front;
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
    if (front == nullptr) {
        cout << "Очередь пуста." << endl;
        return;
    }

    if (front->data == target) {
        addToFront(value);
        return;
    }

    Node* current = front;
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
    if (front == nullptr) {
        cout << "Очередь пуста." << endl;
        return;
    }

    Node* current = front;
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

    if (current == rear) {
        rear = newNode;
    }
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
        for (int i = 0; i < k && front != nullptr; i++) {
            Node* temp = front;
            front = front->next;
            if (front == nullptr) rear = nullptr;
            delete temp;
        }
    } else {
        Node* prev = nullptr;
        Node* current = front;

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
        if (current == nullptr) rear = prev;
    }
    cout << "Удалено " << k << " элементов с индекса " << index << "." << endl;
}

// Добавление k элементов с заданного индекса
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

    if (front == nullptr || front->next == nullptr) return;

    Node* sorted = nullptr;
    Node* current = front;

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

    // Перестраиваем очередь
    front = sorted;
    // Обновляем rear
    rear = sorted;
    while (rear->next != nullptr) rear = rear->next;
}

// Сортировка методом вставки (по убыванию)
void insertionSortDescending() {
    cout << "Сортировка по убыванию методом вставки:" << endl;

    if (front == nullptr || front->next == nullptr) return;

    Node* sorted = nullptr;
    Node* current = front;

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

    // Перестраиваем очередь
    front = sorted;
    // Обновляем rear
    rear = sorted;
    while (rear->next != nullptr) rear = rear->next;
}

// 7. Удаление очереди
void clearQueue() {
    while (front != nullptr) {
        Node* temp = front;
        front = front->next;
        delete temp;
    }
    rear = nullptr;
    cout << "Очередь удалена." << endl;
}

// 8. Удаление элемента с заданным ключом
bool removeByKey(int key) {
    if (front == nullptr) {
        cout << "Очередь пуста." << endl;
        return false;
    }

    if (front->data == key) {
        Node* temp = front;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete temp;
        cout << "Элемент " << key << " удалён." << endl;
        return true;
    }

    Node* current = front;
    while (current->next != nullptr && current->next->data != key) {
        current = current->next;
    }

    if (current->next == nullptr) {
        cout << "Элемент " << key << " не найден." << endl;
        return false;
    }

    Node* temp = current->next;
    current->next = temp->next;
    if (temp == rear) rear = current;
    delete temp;
    cout << "Элемент " << key << " удалён." << endl;
    return true;
}

// Добавление K элементов в конец очереди
void addKElementsToEnd(int k, int startValue) {
    for (int i = 0; i < k; i++) {
        enqueue(startValue + i);
    }
}
