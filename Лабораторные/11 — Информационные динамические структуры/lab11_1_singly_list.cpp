#include <iostream>
#include <clocale>

using namespace std;

struct SNode
{
    int key;
    SNode* next;
};

void sPrint(const SNode* head)
{
    if (head == nullptr)
    {
        cout << "Список пустой" << endl;
        return;
    }

    const SNode* p = head;
    while (p != nullptr)
    {
        cout << p->key << (p->next != nullptr ? " " : "");
        p = p->next;
    }
    cout << endl;
}

int sLen(const SNode* head)
{
    int len = 0;
    const SNode* p = head;
    while (p != nullptr)
    {
        len++;
        p = p->next;
    }
    return len;
}

SNode* sPushFront(SNode* head, int val)
{
    SNode* p = new SNode;
    p->key = val;
    p->next = head;
    return p;
}

SNode* sPushBack(SNode* head, int val)
{
    SNode* p = new SNode;
    p->key = val;
    p->next = nullptr;

    if (head == nullptr)
    {
        return p;
    }

    SNode* curr = head;
    while (curr->next != nullptr)
    {
        curr = curr->next;
    }
    curr->next = p;
    return head;
}

SNode* sInsertAtIndex(SNode* head, int index, int val)
{
    int len = sLen(head);
    if (index <= 0 || head == nullptr)
    {
        return sPushFront(head, val);
    }
    if (index >= len)
    {
        return sPushBack(head, val);
    }

    SNode* prev = head;
    for (int i = 0; i < index - 1 && prev->next != nullptr; i++)
    {
        prev = prev->next;
    }

    SNode* p = new SNode;
    p->key = val;
    p->next = prev->next;
    prev->next = p;
    return head;
}

SNode* sInsertBeforeValue(SNode* head, int targetVal, int newVal)
{
    if (head == nullptr)
    {
        return nullptr;
    }
    if (head->key == targetVal)
    {
        return sPushFront(head, newVal);
    }

    SNode* prev = head;
    while (prev->next != nullptr && prev->next->key != targetVal)
    {
        prev = prev->next;
    }

    if (prev->next != nullptr)
    {
        SNode* p = new SNode;
        p->key = newVal;
        p->next = prev->next;
        prev->next = p;
    }
    return head;
}

SNode* sInsertAfterValue(SNode* head, int targetVal, int newVal)
{
    SNode* curr = head;
    while (curr != nullptr && curr->key != targetVal)
    {
        curr = curr->next;
    }

    if (curr != nullptr)
    {
        SNode* p = new SNode;
        p->key = newVal;
        p->next = curr->next;
        curr->next = p;
    }
    return head;
}

SNode* sDeleteKFromIndex(SNode* head, int startIdx, int k)
{
    int len = sLen(head);
    if (head == nullptr || k <= 0 || startIdx < 0 || startIdx >= len)
    {
        return head;
    }

    SNode* prev = nullptr;
    SNode* curr = head;
    for (int i = 0; i < startIdx && curr != nullptr; i++)
    {
        prev = curr;
        curr = curr->next;
    }

    int deleted = 0;
    while (curr != nullptr && deleted < k)
    {
        SNode* victim = curr;
        curr = curr->next;
        if (prev == nullptr)
        {
            head = curr;
        }
        else
        {
            prev->next = curr;
        }
        delete victim;
        deleted++;
    }
    return head;
}

SNode* sAddKFromIndex(SNode* head, int startIdx, int k)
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
        head = sInsertAtIndex(head, pos + i, x);
    }
    return head;
}

SNode* sSortInsertionAsc(SNode* head)
{
    SNode* sorted = nullptr;
    while (head != nullptr)
    {
        SNode* node = head;
        head = head->next;

        if (sorted == nullptr || node->key <= sorted->key)
        {
            node->next = sorted;
            sorted = node;
        }
        else
        {
            SNode* curr = sorted;
            while (curr->next != nullptr && curr->next->key < node->key)
            {
                curr = curr->next;
            }
            node->next = curr->next;
            curr->next = node;
        }
    }
    return sorted;
}

SNode* sDestroy(SNode* head)
{
    while (head != nullptr)
    {
        SNode* del = head;
        head = head->next;
        delete del;
    }
    return nullptr;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    int n, val, idx, targetVal, k;
    cout << "=== ОДНОНАПРАВЛЕННЫЙ СПИСОК ===" << endl;
    cout << "Введите количество элементов: ";
    cin >> n;

    SNode* head = nullptr;
    cout << "Введите " << n << " целых чисел: ";
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        head = sPushBack(head, x);
    }
    cout << "1. Исходный список: ";
    sPrint(head);

    cout << "Введите базовое значение для вставок, индекс (с 0) и искомый элемент: ";
    cin >> val >> idx >> targetVal;

    head = sPushFront(head, val);
    cout << "2а. Вставка " << val << " в начало: ";
    sPrint(head);

    head = sPushBack(head, val + 1);
    cout << "2б. Вставка " << val + 1 << " в конец: ";
    sPrint(head);

    head = sInsertAtIndex(head, idx, val + 2);
    cout << "2в. Вставка " << val + 2 << " по индексу " << idx << ": ";
    sPrint(head);

    head = sInsertBeforeValue(head, targetVal, val + 3);
    cout << "3а. Вставка " << val + 3 << " перед " << targetVal << ": ";
    sPrint(head);

    head = sInsertAfterValue(head, targetVal, val + 4);
    cout << "3б. Вставка " << val + 4 << " после " << targetVal << ": ";
    sPrint(head);

    cout << "Введите индекс (с 0) и количество K для удаления и добавления: ";
    cin >> idx >> k;

    head = sDeleteKFromIndex(head, idx, k);
    cout << "4а. Удаление " << k << " эл. с индекса " << idx << ": ";
    sPrint(head);

    head = sAddKFromIndex(head, idx, k);
    cout << "4б. Добавление " << k << " эл. с индекса " << idx << ": ";
    sPrint(head);

    head = sSortInsertionAsc(head);
    cout << "6. Сортировка вставками (по возрастанию): ";
    sPrint(head);

    head = sDestroy(head);
    cout << "7. После удаления списка: ";
    sPrint(head);

    return 0;
}
