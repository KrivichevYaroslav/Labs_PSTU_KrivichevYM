#include <iostream>
#include <string>
#include <clocale>
using namespace std;

struct Node
{
    char data;
    Node* next;
};

struct Stack
{
    Node* head;
    int size;
};

void InitStack(Stack& stack)
{
    stack.head = nullptr;
    stack.size = 0;
}

void Push(Stack& stack, char data)
{
    Node* newNode = new Node;
    newNode->data = data;
    newNode->next = stack.head;
    stack.head = newNode;
    stack.size++;
}

char Pop(Stack& stack)
{
    if (stack.head == nullptr)
    {
        return '\0';
    }
    Node* temp = stack.head;
    char ch = temp->data;
    stack.head = stack.head->next;
    delete temp;
    stack.size--;
    return ch;
}

void ClearStack(Stack& stack)
{
    while (stack.head != nullptr)
    {
        Node* temp = stack.head;
        stack.head = stack.head->next;
        delete temp;
    }
    stack.size = 0;
}

bool isMatching(char open, char close)
{
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    string s;
    if (!getline(cin, s))
    {
        return 0;
    }

    Stack stack;
    InitStack(stack);

    bool ok = true;
    for (char c : s)
    {
        if (c == '(' || c == '[' || c == '{')
        {
            Push(stack, c);
        }
        else if (c == ')' || c == ']' || c == '}')
        {
            if (stack.head == nullptr || !isMatching(Pop(stack), c))
            {
                ok = false;
                break;
            }
        }
    }

    if (stack.head != nullptr)
    {
        ok = false;
    }

    ClearStack(stack);
    cout << (ok ? "YES" : "NO") << endl;
    return 0;
}
