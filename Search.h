// заголовний файл -- бінарний пошук в індексно впорядкованому файлі структур (варіант 30)

#pragma once

#include "Student.h"

// порівнює запис s із шуканим ключем (середній бал, курс, прізвище) в порядку індексного впорядкування:
// від'ємне число -- запис розташований ПЕРЕД шуканим, 0 -- збігається, додатне -- ПІСЛЯ шуканого
int CompareToKey(const Student& s, const int avgKey, const int kurs, const char* prizv);

// бінарний пошук студента з прізвищем prizv, на курсі kurs і з середнім балом, ключ якого дорівнює avgKey,
// у файлі fname за допомогою індексного файлу findex (його слід побудувати за допомогою CreateIndex);
// знайдено -- через параметр found, номер запису у файлі fname (з 0) -- через параметр pos (якщо не знайдено -- -1);
// повертає false, якщо файли відкрити не вдалося
bool BinarySearch(const char* fname, const char* findex, const char* prizv, const int kurs,
    const int avgKey, bool& found, int& pos);
