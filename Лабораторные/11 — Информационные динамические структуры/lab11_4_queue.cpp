#include <iostream>
#include <clocale>

using namespace std;

struct QNode
{
    int key;
    QNode* next;
};

struct Queue
{
    QNode* front;
    QNode* rear;
    int size;
};

void qInit(Queue& q)
{
    q.front = nullptr;
    q.rear = nullptr;
    q.size = 0;
}

void qPush(Queue& q, int val)
{
    QNode* p = new QNode;
    p->key = val;
    p->next = nullptr;

    if (q.rear == nullptr)
    {
        q.front = p;
        q.rear = p;
    }
    else
    {
        q.rear->next = p;
        q.rear = p;
    }
    q.size++;
}

int qPop(Queue& q)
{
    if (q.front == nullptr)
    {
        return 0;
    }

    QNode* del = q.front;
    int val = del->key;
    q.front = q.front->next;
    if (q.front == nullptr)
    {
        q.rear = nullptr;
    }
    delete del;
    q.size--;
    return val;
}

void qPrint(const Queue& q)
{
    if (q.front == nullptr)
    {
        cout << "Очередь пуста" << endl;
        return;
    }

    const QNode* p = q.front;
    while (p != nullptr)
    {
        cout << p->key << (p->next != nullptr ? " " : "");
        p = p->next;
    }
    cout << endl;
}

void qPushFront(Queue& q, int val)
{
    int oldSize = q.size;
    qPush(q, val);
    for (int i = 0; i < oldSize; i++)
    {
        qPush(q, qPop(q));
    }
}

void qInsertAtIndex(Queue& q, int index, int val)
{
    if (index <= 0 || q.front == nullptr)
    {
        qPushFront(q, val);
        return;
    }
    if (index >= q.size)
    {
        qPush(q, val);
        return;
    }

    int oldSize = q.size;
    for (int i = 0; i < oldSize; i++)
    {
        if (i == index)
        {
            qPush(q, val);
        }
        qPush(q, qPop(q));
    }
}

void qInsertBeforeValue(Queue& q, int targetVal, int newVal)
{
    int oldSize = q.size;
    bool inserted = false;
    for (int i = 0; i < oldSize; i++)
    {
        int cur = qPop(q);
        if (!inserted && cur == targetVal)
        {
            qPush(q, newVal);
            inserted = true;
        }
        qPush(q, cur);
    }
}

void qInsertAfterValue(Queue& q, int targetVal, int newVal)
{
    int oldSize = q.size;
    bool inserted = false;
    for (int i = 0; i < oldSize; i++)
    {
        int cur = qPop(q);
        qPush(q, cur);
        if (!inserted && cur == targetVal)
        {
            qPush(q, newVal);
            inserted = true;
        }
    }
}

void qDeleteKFromIndex(Queue& q, int startIdx, int k)
{
    if (q.front == nullptr || k <= 0 || startIdx < 0 || startIdx >= q.size)
    {
        return;
    }

    int oldSize = q.size;
    for (int i = 0; i < oldSize; i++)
    {
        int cur = qPop(q);
        if (i < startIdx || i >= startIdx + k)
        {
            qPush(q, cur);
        }
    }
}

void qAddKFromIndex(Queue& q, int startIdx, int k)
{
    if (k <= 0)
    {
        return;
    }

    int pos = (startIdx < 0) ? 0 : startIdx;
    for (int i = 0; i < k; i++)
    {
        int x;
        cout << "Введите новый элемент (" << i + 1 << " из " << k << "): ";
        cin >> x;
        qInsertAtIndex(q, pos + i, x);
    }
}

void qSortInsertionAsc(Queue& q)
{
    if (q.front == nullptr || q.front->next == nullptr)
    {
        return;
    }

    for (QNode* curr = q.front->next; curr != nullptr; curr = curr->next)
    {
        int keyVal = curr->key;
        QNode* p = q.front;
        while (p != curr && p->key <= keyVal)
        {
            p = p->next;
        }
        while (p != curr)
        {
            int tmp = p->key;
            p->key = keyVal;
            keyVal = tmp;
            p = p->next;
        }
        curr->key = keyVal;
    }
}

void qDestroy(Queue& q)
{
    while (q.front != nullptr)
    {
        qPop(q);
    }
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    int n, val, idx, targetVal, k;
    cout << "=== ОЧЕРЕДЬ (FIFO) ===" << endl;
    cout << "Введите количество элементов: ";
    cin >> n;

    Queue q;
    qInit(q);
    cout << "Введите " << n << " целых чисел: ";
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        qPush(q, x);
    }
    cout << "1. Исходная очередь: ";
    qPrint(q);

    cout << "Введите базовое значение для вставок, индекс (с 0) и искомый элемент: ";
    cin >> val >> idx >> targetVal;

    qPushFront(q, val);
    cout << "2а. Вставка " << val << " в начало: ";
    qPrint(q);

    qPush(q, val + 1);
    cout << "2б. Вставка " << val + 1 << " в конец: ";
    qPrint(q);

    qInsertAtIndex(q, idx, val + 2);
    cout << "2в. Вставка " << val + 2 << " по индексу " << idx << ": ";
    qPrint(q);

    qInsertBeforeValue(q, targetVal, val + 3);
    cout << "3а. Вставка " << val + 3 << " перед " << targetVal << ": ";
    qPrint(q);

    qInsertAfterValue(q, targetVal, val + 4);
    cout << "3б. Вставка " << val + 4 << " после " << targetVal << ": ";
    qPrint(q);

    cout << "Введите индекс (с 0) и количество K для удаления и добавления: ";
    cin >> idx >> k;

    qDeleteKFromIndex(q, idx, k);
    cout << "4а. Удаление " << k << " эл. с индекса " << idx << ": ";
    qPrint(q);

    qAddKFromIndex(q, idx, k);
    cout << "4б. Добавление " << k << " эл. с индекса " << idx << ": ";
    qPrint(q);

    qSortInsertionAsc(q);
    cout << "6. Сортировка вставками (по возрастанию): ";
    qPrint(q);

    qDestroy(q);
    cout << "7. После удаления очереди: ";
    qPrint(q);

    return 0;
}
