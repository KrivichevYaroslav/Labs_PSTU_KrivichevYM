#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <clocale>
using namespace std;

struct Node
{
    int key;
    Node* next;
};

struct Stack
{
    Node* head;
    int size;
};

void initStack(Stack& st)
{
    st.head = nullptr;
    st.size = 0;
}

bool isEmpty(const Stack& st)
{
    return st.head == nullptr;
}

void push(Stack& st, int value)
{
    Node* node = new Node{value, st.head};
    st.head = node;
    st.size++;
}

bool pop(Stack& st, int& value)
{
    if (isEmpty(st))
        return false;
    Node* victim = st.head;
    value = victim->key;
    st.head = victim->next;
    delete victim;
    st.size--;
    return true;
}

void createStack(Stack& st, int n)
{
    initStack(st);
    for (int i = 0; i < n; i++)
    {
        int val;
        cin >> val;
        push(st, val);
    }
}

void printStack(const Stack& st)
{
    if (isEmpty(st))
    {
        cout << "Стек пустой" << endl;
        return;
    }
    const Node* p = st.head;
    while (p != nullptr)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

void insertAt(Stack& st, int pos, int value)
{
    Stack tmp;
    initStack(tmp);
    int limit = pos - 1;
    if (limit < 0) limit = 0;
    if (limit > st.size) limit = st.size;

    int x;
    for (int i = 0; i < limit; i++)
    {
        pop(st, x);
        push(tmp, x);
    }
    push(st, value);
    while (pop(tmp, x))
        push(st, x);
}

void removeTopK(Stack& st, int k)
{
    int x;
    for (int i = 0; i < k && !isEmpty(st); i++)
        pop(st, x);
}

void clearStack(Stack& st)
{
    int x;
    while (pop(st, x));
}

bool saveToFile(const Stack& st, const char* filename)
{
    FILE* f = fopen(filename, "w");
    if (!f)
    {
        perror("Ошибка открытия файла для записи");
        return false;
    }
    const Node* p = st.head;
    while (p != nullptr)
    {
        fprintf(f, "%d\n", p->key);
        p = p->next;
    }
    fclose(f);
    return true;
}

void loadFromFile(Stack& st, const char* filename)
{
    FILE* f = fopen(filename, "r");
    if (!f)
    {
        perror("Ошибка открытия файла для чтения");
        return;
    }
    Stack tmp;
    initStack(tmp);
    int val;
    while (fscanf(f, "%d", &val) == 1)
        push(tmp, val);
    fclose(f);

    clearStack(st);
    while (pop(tmp, val))
        push(st, val);
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    const char* filename = "stack.txt";

    int n;
    cout << "Введите количество элементов стека: ";
    cin >> n;
    if (n <= 0)
    {
        cout << "Количество элементов должно быть положительным." << endl;
        return 1;
    }

    Stack st;
    cout << "Введите " << n << " целых чисел: ";
    createStack(st, n);
    cout << "Исходный стек (от вершины): ";
    printStack(st);

    int pos, newVal;
    cout << "Введите номер позиции от вершины (1..) и значение для добавления: ";
    cin >> pos >> newVal;
    insertAt(st, pos, newVal);
    cout << "После добавления: ";
    printStack(st);

    int k;
    cout << "Введите количество удаляемых элементов с вершины стека (K): ";
    cin >> k;
    removeTopK(st, k);
    cout << "После удаления " << k << " элементов: ";
    printStack(st);

    if (saveToFile(st, filename))
        cout << "Стек записан в файл " << filename << "." << endl;

    clearStack(st);
    cout << "После уничтожения: ";
    printStack(st);

    loadFromFile(st, filename);
    cout << "После восстановления из файла: ";
    printStack(st);

    clearStack(st);
    return 0;
}
