# Лабораторная работа №8 — Структуры и файлы

Вариант 10. Описать структуру `Information` с полями: носитель (`media`), объем (`size`), название (`title`) и автор (`author`). Сформировать двоичный файл из не менее чем 5 записей, вывести его, удалить первый элемент с заданным объемом и добавить новый элемент перед записью с указанным номером.

## Файлы

- [Отчет_Лаб8_ИВТ-26-2б_Кривичев_Ярослав.docx](./Отчет_Лаб8_ИВТ-26-2б_Кривичев_Ярослав.docx)
- [Lab8.cpp](./Lab8.cpp)
- [flowchart.png](./flowchart.png)

## Пример работы

```text
Исходное содержимое файла:
1) SSD | 512000 MB | Algorithms | Cormen
2) HDD | 1000000 MB | OS_Internals | Tanenbaum
3) Flash | 32000 MB | CppNotes | Stroustrup
4) SSD | 256000 MB | CleanCode | Martin
5) DVD | 4700 MB | Networks | Kurose

Введите объем для удаления первого совпадения: 32000
После удаления:
1) SSD | 512000 MB | Algorithms | Cormen
2) HDD | 1000000 MB | OS_Internals | Tanenbaum
3) SSD | 256000 MB | CleanCode | Martin
4) DVD | 4700 MB | Networks | Kurose

Перед каким номером (1..N) добавить элемент: 2
После добавления:
1) SSD | 512000 MB | Algorithms | Cormen
2) NVMe | 256000 MB | Compilers | Aho
3) HDD | 1000000 MB | OS_Internals | Tanenbaum
4) SSD | 256000 MB | CleanCode | Martin
5) DVD | 4700 MB | Networks | Kurose
```

## Блок-схема

![Блок-схема программы Lab8](./flowchart.png)

---
[← Лабораторные](../README.md)
