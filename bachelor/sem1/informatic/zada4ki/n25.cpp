#include <iostream>
#include <clocale>
using namespace std;

struct Node
{
    char data;
    Node* head;
};

void Push(char data, Node* stack)
{
    Node* tmp = new Node;
    tmp->data = data;
    tmp->head = stack->head;
    stack->head = tmp;
}

void Pop(Node* stack)
{
    Node* tmp = stack->head;
    stack->head = tmp->head;
    delete tmp;
}

void ClearStack(Node* stack)
{
    while (stack->head != NULL)
    {
        Node* tmp = stack->head;
        stack->head = tmp->head;
        delete tmp;
    }
}

int main()
{
    setlocale(LC_ALL, ".65001");

    Node* MyNode = new Node;
    MyNode->head = NULL;

    char data;
    int n;
    bool f = false;

    cout << "Кол-во символов: ";
    cin >> n;
    cout << "Ввод символов: ";

    for (int i = 1; i <= n; i++)
    {
        cin >> data;

        if (data == '(' || data == '[' || data == '{')
        {
            Push(data, MyNode);
            f = true;
        }
        else
        {
            if (MyNode->head != NULL)
            {
                if ((data == ')' && MyNode->head->data == '(') ||
                    (data == ']' && MyNode->head->data == '[') ||
                    (data == '}' && MyNode->head->data == '{'))
                {
                    Pop(MyNode);
                }
            }
        }
    }

    if (MyNode->head == NULL && f == true)
    {
        cout << "Все скобки расположены верно!";
    }
    else
    {
        cout << "Ошибка!";
    }

    ClearStack(MyNode);
    delete MyNode;

    return 0;
}