// заголовний файл -- послідовний пошук у бінарному файлі структур з об'єднаннями (варіант 30)

#pragma once

// кількість оцінок з кожного предмету
struct GradeCounts
{
    int fizyka;
    int matematyka;
    int programuvannya;
    int chyselniMetody;
    int pedagogika;
};

// 12.2.1: підраховує кількість оцінок «добре» (4) з кожного предмету;
// результати повертає через параметр-посилання counts;
// повертає false, якщо файл відкрити не вдалося
bool CountGoodGrades(const char* fname, GradeCounts& counts);

// 12.2.2: обчислює процент студентів, які отримали і з фізики, і з математики оцінку «5»;
// результат повертає через параметр percent (для порожнього файлу -- 0);
// повертає false, якщо файл відкрити не вдалося
bool PercentFiveFizMat(const char* fname, double& percent);

