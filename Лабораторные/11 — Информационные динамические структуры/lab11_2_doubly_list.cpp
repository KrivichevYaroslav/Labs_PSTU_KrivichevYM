#include <iostream>
#include <clocale>

using namespace std;

struct DNode
{
    int key;
    DNode* prev;
    DNode* next;
};

void dPrint(const DNode* head)
{
    if (head == nullptr)
    {
        cout << "Список пустой" << endl;
        return;
    }

    const DNode* p = head;
    while (p != nullptr)
    {
        cout << p->key << (p->next != nullptr ? " " : "");
        p = p->next;
    }
    cout << endl;
}

int dLen(const DNode* head)
{
    int len = 0;
    const DNode* p = head;
    while (p != nullptr)
    {
        len++;
        p = p->next;
    }
    return len;
}

DNode* dPushFront(DNode* head, int val)
{
    DNode* p = new DNode;
    p->key = val;
    p->prev = nullptr;
    p->next = head;
    if (head != nullptr)
    {
        head->prev = p;
    }
    return p;
}

DNode* dPushBack(DNode* head, int val)
{
    DNode* p = new DNode;
    p->key = val;
    p->next = nullptr;
    p->prev = nullptr;

    if (head == nullptr)
    {
        return p;
    }

    DNode* curr = head;
    while (curr->next != nullptr)
    {
        curr = curr->next;
    }
    curr->next = p;
    p->prev = curr;
    return head;
}

DNode* dInsertAtIndex(DNode* head, int index, int val)
{
    int len = dLen(head);
    if (index <= 0 || head == nullptr)
    {
        return dPushFront(head, val);
    }
    if (index >= len)
    {
        return dPushBack(head, val);
    }

    DNode* curr = head;
    for (int i = 0; i < index && curr != nullptr; i++)
    {
        curr = curr->next;
    }

    DNode* p = new DNode;
    p->key = val;
    p->prev = curr->prev;
    p->next = curr;
    if (curr->prev != nullptr)
    {
        curr->prev->next = p;
    }
    curr->prev = p;
    return head;
}

DNode* dInsertBeforeValue(DNode* head, int targetVal, int newVal)
{
    if (head == nullptr)
    {
        return nullptr;
    }
    if (head->key == targetVal)
    {
        return dPushFront(head, newVal);
    }

    DNode* curr = head->next;
    while (curr != nullptr && curr->key != targetVal)
    {
        curr = curr->next;
    }

    if (curr != nullptr)
    {
        DNode* p = new DNode;
        p->key = newVal;
        p->prev = curr->prev;
        p->next = curr;
        curr->prev->next = p;
        curr->prev = p;
    }
    return head;
}

DNode* dInsertAfterValue(DNode* head, int targetVal, int newVal)
{
    DNode* curr = head;
    while (curr != nullptr && curr->key != targetVal)
    {
        curr = curr->next;
    }

    if (curr != nullptr)
    {
        DNode* p = new DNode;
        p->key = newVal;
        p->prev = curr;
        p->next = curr->next;
        if (curr->next != nullptr)
        {
            curr->next->prev = p;
        }
        curr->next = p;
    }
    return head;
}

DNode* dDeleteKFromIndex(DNode* head, int startIdx, int k)
{
    int len = dLen(head);
    if (head == nullptr || k <= 0 || startIdx < 0 || startIdx >= len)
    {
        return head;
    }

    DNode* curr = head;
    for (int i = 0; i < startIdx && curr != nullptr; i++)
    {
        curr = curr->next;
    }

    int deleted = 0;
    while (curr != nullptr && deleted < k)
    {
        DNode* victim = curr;
        DNode* nxt = curr->next;
        DNode* prv = curr->prev;

        if (prv != nullptr)
        {
            prv->next = nxt;
        }
        else
        {
            head = nxt;
        }

        if (nxt != nullptr)
        {
            nxt->prev = prv;
        }

        delete victim;
        curr = nxt;
        deleted++;
    }
    return head;
}

DNode* dAddKFromIndex(DNode* head, int startIdx, int k)
{
    if (k <= 0)
    {
        return head;
    }

    int pos = (startIdx < 0) ? 0 : startIdx;
    for (int i = 0; i < k; i++)
    {
        int x;
        cout << "Введите новый элемент (" << i + 1 << " из " << k << "): ";
        cin >> x;
        head = dInsertAtIndex(head, pos + i, x);
    }
    return head;
}

void dSortInsertionAsc(DNode* head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return;
    }

    DNode* iNode = head->next;
    while (iNode != nullptr)
    {
        int keyVal = iNode->key;
        DNode* jNode = iNode->prev;

        while (jNode != nullptr && jNode->key > keyVal)
        {
            jNode->next->key = jNode->key;
            jNode = jNode->prev;
        }

        if (jNode == nullptr)
        {
            head->key = keyVal;
        }
        else
        {
            jNode->next->key = keyVal;
        }

        iNode = iNode->next;
    }
}

DNode* dDestroy(DNode* head)
{
    while (head != nullptr)
    {
        DNode* del = head;
        head = head->next;
        delete del;
    }
    return nullptr;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    int n, val, idx, targetVal, k;
    cout << "=== ДВУНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
    cout << "Введите количество элементов: ";
    cin >> n;

    DNode* head = nullptr;
    cout << "Введите " << n << " целых чисел: ";
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        head = dPushBack(head, x);
    }
    cout << "1. Исходный список: ";
    dPrint(head);

    cout << "Введите базовое значение для вставок, индекс (с 0) и искомый элемент: ";
    cin >> val >> idx >> targetVal;

    head = dPushFront(head, val);
    cout << "2а. Вставка " << val << " в начало: ";
    dPrint(head);

    head = dPushBack(head, val + 1);
    cout << "2б. Вставка " << val + 1 << " в конец: ";
    dPrint(head);

    head = dInsertAtIndex(head, idx, val + 2);
    cout << "2в. Вставка " << val + 2 << " по индексу " << idx << ": ";
    dPrint(head);

    head = dInsertBeforeValue(head, targetVal, val + 3);
    cout << "3а. Вставка " << val + 3 << " перед " << targetVal << ": ";
    dPrint(head);

    head = dInsertAfterValue(head, targetVal, val + 4);
    cout << "3б. Вставка " << val + 4 << " после " << targetVal << ": ";
    dPrint(head);

    cout << "Введите индекс (с 0) и количество K для удаления и добавления: ";
    cin >> idx >> k;

    head = dDeleteKFromIndex(head, idx, k);
    cout << "4а. Удаление " << k << " эл. с индекса " << idx << ": ";
    dPrint(head);

    head = dAddKFromIndex(head, idx, k);
    cout << "4б. Добавление " << k << " эл. с индекса " << idx << ": ";
    dPrint(head);

    dSortInsertionAsc(head);
    cout << "6. Сортировка вставками (по возрастанию): ";
    dPrint(head);

    head = dDestroy(head);
    cout << "7. После удаления списка: ";
    dPrint(head);

    return 0;
}
