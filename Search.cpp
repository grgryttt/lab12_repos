// файл реалізації -- бінарний пошук в індексно впорядкованому файлі структур

#include <fstream>
#include "Search.h"
#include "Order.h"
#include "Records.h"

using namespace std;

int CompareToKey(const Student& s, const int avgKey, const int kurs, const char* prizv)
{
    int c = CompareInts(AvgKey(GradesSum(s)), avgKey);
    if (c != 0) return c;
    c = CompareInts(s.kurs, kurs);
    if (c != 0) return c;
    return CompareSurnames(s.prizv, prizv);
}

bool BinarySearch(const char* fname, const char* findex, const char* prizv, const int kurs,
    const int avgKey, bool& found, int& pos)
{
    ifstream f(fname, ios::binary);
    ifstream g(findex, ios::binary);
    if (!f.is_open() || !g.is_open())
        return false;

    found = false;
    pos = -1;
    int left = 0;                                     // межі пошуку в індексному файлі
    int right = CountRecs<int>(g) - 1;
    while (left <= right && !found)
    {
        int mid = (left + right) / 2;
        int idx;
        Student s;
        ReadRec(g, mid, idx);                         // номер запису з середини індексного файлу
        ReadRec(f, idx, s);                           // сам запис
        int c = CompareToKey(s, avgKey, kurs, prizv);
        if (c == 0)
        {
            found = true;
            pos = idx;
        }
        else if (c < 0)
            left = mid + 1;                           // шуканий запис -- у правій половині
        else
            right = mid - 1;                          // шуканий запис -- у лівій половині
    }
    return true;
}
