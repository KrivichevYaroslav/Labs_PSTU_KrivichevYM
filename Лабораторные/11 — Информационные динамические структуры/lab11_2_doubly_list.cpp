#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstdio>
#include <clocale>
using namespace std;

struct Node
{
    int key;
    Node* prev;
    Node* next;
};

void appendNode(Node*& head, Node*& tail, int value)
{
    Node* node = new Node{value, tail, nullptr};
    if (tail != nullptr)
        tail->next = node;
    else
        head = node;
    tail = node;
}

Node* createList(int n)
{
    Node* head = nullptr;
    Node* tail = nullptr;
    for (int i = 0; i < n; i++)
    {
        int val;
        cin >> val;
        appendNode(head, tail, val);
    }
    return head;
}

void printList(const Node* head)
{
    if (head == nullptr)
    {
        cout << "Список пустой" << endl;
        return;
    }
    const Node* p = head;
    while (p != nullptr)
    {
        cout << p->key << " ";
        p = p->next;
    }
    cout << endl;
}

void insertAt(Node*& head, int pos, int value)
{
    Node* node = new Node{value, nullptr, nullptr};
    if (head == nullptr || pos <= 1)
    {
        node->next = head;
        if (head != nullptr)
            head->prev = node;
        head = node;
        return;
    }

    Node* cur = head;
    int idx = 1;
    while (cur->next != nullptr && idx < pos - 1)
    {
        cur = cur->next;
        idx++;
    }

    node->next = cur->next;
    node->prev = cur;
    if (cur->next != nullptr)
        cur->next->prev = node;
    cur->next = node;
}

void removeLastK(Node*& head, int k)
{
    if (head == nullptr || k <= 0)
        return;

    Node* tail = head;
    while (tail->next != nullptr)
        tail = tail->next;

    for (int i = 0; i < k && tail != nullptr; i++)
    {
        Node* victim = tail;
        tail = tail->prev;
        delete victim;
    }

    if (tail != nullptr)
        tail->next = nullptr;
    else
        head = nullptr;
}

bool saveToFile(const Node* head, const char* filename)
{
    FILE* f = fopen(filename, "w");
    if (!f)
    {
        perror("Ошибка открытия файла для записи");
        return false;
    }
    const Node* p = head;
    while (p != nullptr)
    {
        fprintf(f, "%d\n", p->key);
        p = p->next;
    }
    fclose(f);
    return true;
}

void destroyList(Node*& head)
{
    while (head != nullptr)
    {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

Node* loadFromFile(const char* filename)
{
    FILE* f = fopen(filename, "r");
    if (!f)
    {
        perror("Ошибка открытия файла для чтения");
        return nullptr;
    }
    Node* head = nullptr;
    Node* tail = nullptr;
    int val;
    while (fscanf(f, "%d", &val) == 1)
        appendNode(head, tail, val);
    fclose(f);
    return head;
}

int main()
{
    setlocale(LC_ALL, ".UTF8");
    const char* filename = "doubly_list.txt";

    int n;
    cout << "Введите количество элементов двунаправленного списка: ";
    cin >> n;
    if (n <= 0)
    {
        cout << "Количество элементов должно быть положительным." << endl;
        return 1;
    }

    cout << "Введите " << n << " целых чисел: ";
    Node* head = createList(n);
    cout << "Исходный список: ";
    printList(head);

    int pos, newVal;
    cout << "Введите номер позиции (1..) и значение для добавления: ";
    cin >> pos >> newVal;
    insertAt(head, pos, newVal);
    cout << "После добавления: ";
    printList(head);

    int k;
    cout << "Введите количество удаляемых элементов с конца (K): ";
    cin >> k;
    removeLastK(head, k);
    cout << "После удаления " << k << " элементов с конца: ";
    printList(head);

    if (saveToFile(head, filename))
        cout << "Список записан в файл " << filename << "." << endl;

    destroyList(head);
    cout << "После уничтожения: ";
    printList(head);

    head = loadFromFile(filename);
    cout << "После восстановления из файла: ";
    printList(head);

    destroyList(head);
    return 0;
}
