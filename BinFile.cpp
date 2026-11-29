// файл реалізації -- формування та вивід бінарного файлу цілих чисел

#include <iostream>
#include <iomanip>
#include <fstream>
#include <climits>
#include "BinFile.h"
#include "Input.h"

using namespace std;

bool CreateBIN(const char* fname, const int count)
{
    ofstream fout(fname, ios::binary);        // відкрили файл для запису в бінарному режимі
    if (!fout.is_open())
        return false;

    for (int i = 0; i < count; i++)
    {
        int x = ReadInt("  компонента № " + to_string(i + 1) + ": ", INT_MIN, INT_MAX);
        fout.write((char*)&x, sizeof(x));     // записали компоненту у файл
    }
    return true;
}

bool PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary);         // відкрили файл для читання в бінарному режимі
    if (!fin.is_open())
        return false;

    int x;
    int k = 0;                                // кількість виведених компонент
    while (fin.read((char*)&x, sizeof(x)))    // послідовне читання компонент файлу
    {
        cout << setw(12) << x;
        if (++k % 10 == 0)
            cout << endl;
    }
    if (k == 0)
        cout << "  (файл порожній)";
    if (k == 0 || k % 10 != 0)
        cout << endl;
    return true;
}
