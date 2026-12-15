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

struct Queue
{
    Node* head;
    Node* tail;
    int size;
};

void initQueue(Queue& q)
{
    q.head = nullptr;
    q.tail = nullptr;
    q.size = 0;
}

bool isEmpty(const Queue& q)
{
    return q.size == 0;
}

void pushBack(Queue& q, int value)
{
    Node* node = new Node{value, nullptr};
    if (!isEmpty(q))
    {
        q.tail->next = node;
        q.tail = node;
    }
    else
    {
        q.head = node;
        q.tail = node;
    }
    q.size++;
}

bool popFront(Queue& q, int& value)
{
    if (isEmpty(q))
        return false;
    Node* victim = q.head;
    value = victim->key;
    q.head = victim->next;
    delete victim;
    q.size--;
    if (q.size == 0)
        q.tail = nullptr;
    return true;
}

void createQueue(Queue& q, int n)
{
    initQueue(q);
    for (int i = 0; i < n; i++)
    {
        int val;
        cin >> val;
        pushBack(q, val);
    }
}

void printQueue(const Queue& q)
{
    if (isEmpty(q))
    {
        cout << "Очередь пуста" << endl;
        return;
    }
    const Node* p = q.head;
    while (p != nullptr)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

void insertAt(Queue& q, int pos, int value)
{
    int oldSize = q.size;
    int before = pos - 1;
    if (before < 0) before = 0;
    if (before > oldSize) before = oldSize;

    int x;
    for (int i = 0; i < before; i++)
    {
        popFront(q, x);
        pushBack(q, x);
    }
    pushBack(q, value);
    for (int i = before; i < oldSize; i++)
    {
        popFront(q, x);
        pushBack(q, x);
    }
}

void removeLastK(Queue& q, int k)
{
    if (isEmpty(q) || k <= 0)
        return;

    int keep = q.size - k;
    int x;
    if (keep <= 0)
    {
        while (popFront(q, x));
        return;
    }

    for (int i = 0; i < keep; i++)
    {
        popFront(q, x);
        pushBack(q, x);
    }
    for (int i = 0; i < k; i++)
        popFront(q, x);
}

void clearQueue(Queue& q)
{
    int x;
    while (popFront(q, x));
}

bool saveToFile(const Queue& q, const char* filename)
{
    FILE* f = fopen(filename, "w");
    if (!f)
    {
        perror("Ошибка открытия файла для записи");
        return false;
    }
    const Node* p = q.head;
    while (p != nullptr)
    {
        fprintf(f, "%d\n", p->key);
        p = p->next;
    }
    fclose(f);
    return true;
}

void loadFromFile(Queue& q, const char* filename)
{
    FILE* f = fopen(filename, "r");
    if (!f)
    {
        perror("Ошибка открытия файла для чтения");
        return;
    }
    clearQueue(q);
    int val;
    while (fscanf(f, "%d", &val) == 1)
        pushBack(q, val);
    fclose(f);
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    const char* filename = "queue.txt";

    int n;
    cout << "Введите количество элементов очереди: ";
    cin >> n;
    if (n <= 0)
    {
        cout << "Количество элементов должно быть положительным." << endl;
        return 1;
    }

    Queue q;
    cout << "Введите " << n << " целых чисел: ";
    createQueue(q, n);
    cout << "Исходная очередь: ";
    printQueue(q);

    int pos, newVal;
    cout << "Введите номер позиции (1..) и значение для добавления: ";
    cin >> pos >> newVal;
    insertAt(q, pos, newVal);
    cout << "После добавления: ";
    printQueue(q);

    int k;
    cout << "Введите количество удаляемых элементов с конца очереди (K): ";
    cin >> k;
    removeLastK(q, k);
    cout << "После удаления " << k << " элементов с конца: ";
    printQueue(q);

    if (saveToFile(q, filename))
        cout << "Очередь записана в файл " << filename << "." << endl;

    clearQueue(q);
    cout << "После уничтожения: ";
    printQueue(q);

    loadFromFile(q, filename);
    cout << "После восстановления из файла: ";
    printQueue(q);

    clearQueue(q);
    return 0;
}
