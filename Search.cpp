// файл реалізації -- послідовний пошук у бінарному файлі структур з об'єднаннями

#include <fstream>
#include "Search.h"
#include "Student.h"

using namespace std;

bool CountGoodGrades(const char* fname, GradeCounts& counts)
{
    ifstream fin(fname, ios::binary);         // відкрили файл для читання
    if (!fin.is_open())
        return false;

    counts.fizyka = counts.matematyka = 0;
    counts.programuvannya = counts.chyselniMetody = counts.pedagogika = 0;

    Student s;
    while (fin.read((char*)&s, sizeof(Student)))          // послідовний перегляд файлу
    {
        if (s.fizyka == 4) counts.fizyka++;
        if (s.matematyka == 4) counts.matematyka++;

        // третя оцінка -- з того предмету, який відповідає спеціальності студента
        switch (s.spec)
        {
        case KOMP_NAUKY:
            if (s.third.programuvannya == 4) counts.programuvannya++;
            break;
        case INFORMATYKA:
            if (s.third.chyselniMetody == 4) counts.chyselniMetody++;
            break;
        default:
            if (s.third.pedagogika == 4) counts.pedagogika++;
            break;
        }
    }
    return true;
}

bool PercentFiveFizMat(const char* fname, double& percent)
{
    ifstream fin(fname, ios::binary);         // відкрили файл для читання
    if (!fin.is_open())
        return false;

    int k = 0;                                // кількість студентів з «5» і з фізики, і з математики
    int n = 0;                                // загальна кількість студентів
    Student s;
    while (fin.read((char*)&s, sizeof(Student)))          // послідовний перегляд файлу
    {
        n++;
        if (s.fizyka == 5 && s.matematyka == 5)
            k++;
    }
    percent = (n == 0) ? 0.0 : 100.0 * k / n;             // порожній файл -- ділити на нуль не можна
    return true;
}
