// файл реалізації -- фізичне та індексне впорядкування бінарного файлу структур

#include <fstream>
#include "Sort.h"
#include "Order.h"
#include "Records.h"

using namespace std;

int ComparePhysical(const Student& a, const Student& b)
{
    int c = CompareInts(GradesSum(a), GradesSum(b));
    if (c != 0) return c;
    c = CompareInts(a.kurs, b.kurs);
    if (c != 0) return c;
    return CompareSurnames(b.prizv, a.prizv);         // a і b поміняно місцями -- спадання
}

int CompareIndexed(const Student& a, const Student& b)
{
    int c = CompareInts(GradesSum(a), GradesSum(b));
    if (c != 0) return c;
    c = CompareInts(a.kurs, b.kurs);
    if (c != 0) return c;
    return CompareSurnames(a.prizv, b.prizv);
}

bool SortBIN(const char* fname)
{
    fstream f(fname, ios::binary | ios::in | ios::out);
    if (!f.is_open())
        return false;

    const int n = CountRecs<Student>(f);
    for (int i0 = 1; i0 < n; i0++)                    // номер проходу
        for (int i1 = 0; i1 < n - i0; i1++)           // порівняння сусідніх записів
        {
            Student a, b;
            ReadRec(f, i1, a);
            ReadRec(f, i1 + 1, b);
            if (ComparePhysical(a, b) > 0)            // порушений порядок -- міняємо записи місцями
            {
                WriteRec(f, i1, b);
                WriteRec(f, i1 + 1, a);
            }
        }
    return true;
}

bool CreateIndex(const char* fname, const char* findex)
{
    ifstream f(fname, ios::binary);
    fstream g(findex, ios::binary | ios::in | ios::out | ios::trunc);
    if (!f.is_open() || !g.is_open())
        return false;

    const int n = CountRecs<Student>(f);
    for (int i = 0; i < n; i++)                       // спочатку індекс -- це номери записів 0, 1, 2, ...
        WriteRec(g, i, i);

    for (int i0 = 1; i0 < n; i0++)                    // упорядковуємо індексний файл
        for (int i1 = 0; i1 < n - i0; i1++)
        {
            int x, y;
            ReadRec(g, i1, x);
            ReadRec(g, i1 + 1, y);
            Student a, b;
            ReadRec(f, x, a);                         // записи, на які вказують сусідні індекси
            ReadRec(f, y, b);
            if (CompareIndexed(a, b) > 0)
            {
                WriteRec(g, i1, y);
                WriteRec(g, i1 + 1, x);
            }
        }
    return true;
}
