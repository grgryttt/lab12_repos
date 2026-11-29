// файл реалізації -- розподіл компонент бінарного файлу на парні та непарні

#include <fstream>
#include "Split.h"

using namespace std;

bool IsEven(const int x)
{
    return x % 2 == 0;            // працює і для від'ємних чисел (-4 % 2 == 0, -3 % 2 == -1)
}

bool SplitEvenOdd(const char* fin, const char* fEven, const char* fOdd)
{
    ifstream f(fin, ios::binary);             // вхідний файл -- для читання
    ofstream g(fEven, ios::binary);           // файл парних компонент -- для запису
    ofstream h(fOdd, ios::binary);            // файл непарних компонент -- для запису
    if (!f.is_open() || !g.is_open() || !h.is_open())
        return false;

    int x;
    while (f.read((char*)&x, sizeof(x)))      // послідовний перегляд компонент файлу
    {
        if (IsEven(x))
            g.write((char*)&x, sizeof(x));    // парна -- у перший файл
        else
            h.write((char*)&x, sizeof(x));    // непарна -- у другий файл
    }
    return true;
}
