#include <iostream>
#include <clocale>

using namespace std;

struct StNode
{
    int key;
    StNode* next;
};

struct Stack
{
    StNode* top;
    int size;
};

void stInit(Stack& st)
{
    st.top = nullptr;
    st.size = 0;
}

void stPush(Stack& st, int val)
{
    StNode* p = new StNode;
    p->key = val;
    p->next = st.top;
    st.top = p;
    st.size++;
}

int stPop(Stack& st)
{
    if (st.top == nullptr)
    {
        return 0;
    }
    StNode* del = st.top;
    int val = del->key;
    st.top = st.top->next;
    delete del;
    st.size--;
    return val;
}

void stPrint(const Stack& st)
{
    if (st.top == nullptr)
    {
        cout << "Стек пустой" << endl;
        return;
    }

    const StNode* p = st.top;
    while (p != nullptr)
    {
        cout << p->key << (p->next != nullptr ? " " : "");
        p = p->next;
    }
    cout << endl;
}

void stPushBack(Stack& st, int val)
{
    Stack tmp;
    stInit(tmp);
    while (st.top != nullptr)
    {
        stPush(tmp, stPop(st));
    }
    stPush(st, val);
    while (tmp.top != nullptr)
    {
        stPush(st, stPop(tmp));
    }
}

void stInsertAtIndex(Stack& st, int index, int val)
{
    if (index <= 0 || st.top == nullptr)
    {
        stPush(st, val);
        return;
    }
    if (index >= st.size)
    {
        stPushBack(st, val);
        return;
    }

    Stack tmp;
    stInit(tmp);
    for (int i = 0; i < index && st.top != nullptr; i++)
    {
        stPush(tmp, stPop(st));
    }
    stPush(st, val);
    while (tmp.top != nullptr)
    {
        stPush(st, stPop(tmp));
    }
}

void stInsertBeforeValue(Stack& st, int targetVal, int newVal)
{
    Stack tmp;
    stInit(tmp);
    while (st.top != nullptr && st.top->key != targetVal)
    {
        stPush(tmp, stPop(st));
    }
    if (st.top != nullptr)
    {
        stPush(st, newVal);
    }
    while (tmp.top != nullptr)
    {
        stPush(st, stPop(tmp));
    }
}

void stInsertAfterValue(Stack& st, int targetVal, int newVal)
{
    Stack tmp;
    stInit(tmp);
    while (st.top != nullptr && st.top->key != targetVal)
    {
        stPush(tmp, stPop(st));
    }
    if (st.top != nullptr)
    {
        stPush(tmp, stPop(st));
        stPush(st, newVal);
    }
    while (tmp.top != nullptr)
    {
        stPush(st, stPop(tmp));
    }
}

void stDeleteKFromIndex(Stack& st, int startIdx, int k)
{
    if (st.top == nullptr || k <= 0 || startIdx < 0 || startIdx >= st.size)
    {
        return;
    }

    Stack tmp;
    stInit(tmp);
    for (int i = 0; i < startIdx && st.top != nullptr; i++)
    {
        stPush(tmp, stPop(st));
    }
    for (int i = 0; i < k && st.top != nullptr; i++)
    {
        stPop(st);
    }
    while (tmp.top != nullptr)
    {
        stPush(st, stPop(tmp));
    }
}

void stAddKFromIndex(Stack& st, int startIdx, int k)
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
        stInsertAtIndex(st, pos + i, x);
    }
}

void stSortInsertionAsc(Stack& st)
{
    Stack sorted;
    stInit(sorted);

    while (st.top != nullptr)
    {
        int keyVal = stPop(st);
        int moved = 0;
        while (sorted.top != nullptr && sorted.top->key > keyVal)
        {
            stPush(st, stPop(sorted));
            moved++;
        }
        stPush(sorted, keyVal);
        for (int i = 0; i < moved; i++)
        {
            stPush(sorted, stPop(st));
        }
    }

    while (sorted.top != nullptr)
    {
        stPush(st, stPop(sorted));
    }
}

void stDestroy(Stack& st)
{
    while (st.top != nullptr)
    {
        stPop(st);
    }
}

int main()
{
    setlocale(LC_ALL, ".UTF8");

    int n, val, idx, targetVal, k;
    cout << "=== СТЕК (LIFO) ===" << endl;
    cout << "Введите количество элементов: ";
    cin >> n;

    Stack st;
    stInit(st);
    cout << "Введите " << n << " целых чисел: ";
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        stPush(st, x);
    }
    cout << "1. Исходный стек (от вершины): ";
    stPrint(st);

    cout << "Введите базовое значение для вставок, индекс (с 0) и искомый элемент: ";
    cin >> val >> idx >> targetVal;

    stPush(st, val);
    cout << "2а. Вставка " << val << " в начало (вершину): ";
    stPrint(st);

    stPushBack(st, val + 1);
    cout << "2б. Вставка " << val + 1 << " в конец (основание): ";
    stPrint(st);

    stInsertAtIndex(st, idx, val + 2);
    cout << "2в. Вставка " << val + 2 << " по индексу " << idx << ": ";
    stPrint(st);

    stInsertBeforeValue(st, targetVal, val + 3);
    cout << "3а. Вставка " << val + 3 << " перед " << targetVal << ": ";
    stPrint(st);

    stInsertAfterValue(st, targetVal, val + 4);
    cout << "3б. Вставка " << val + 4 << " после " << targetVal << ": ";
    stPrint(st);

    cout << "Введите индекс (с 0) и количество K для удаления и добавления: ";
    cin >> idx >> k;

    stDeleteKFromIndex(st, idx, k);
    cout << "4а. Удаление " << k << " эл. с индекса " << idx << ": ";
    stPrint(st);

    stAddKFromIndex(st, idx, k);
    cout << "4б. Добавление " << k << " эл. с индекса " << idx << ": ";
    stPrint(st);

    stSortInsertionAsc(st);
    cout << "6. Сортировка вставками (по возрастанию): ";
    stPrint(st);

    stDestroy(st);
    cout << "7. После удаления стека: ";
    stPrint(st);

    return 0;
}
