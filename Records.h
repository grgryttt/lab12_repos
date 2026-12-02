// заголовний файл -- доступ до компонент (записів) бінарного файлу за номером

#pragma once

#include <fstream>

// кількість записів типу T у файлі f
template <class T>
int CountRecs(std::istream& f)
{
    f.clear();
    f.seekg(0, std::ios::end);
    return (int)((std::streamoff)f.tellg() / (std::streamoff)sizeof(T));
}

// зчитує запис з номером i (нумерація з 0) із файлу f у змінну rec; повертає false при помилці
template <class T>
bool ReadRec(std::istream& f, const int i, T& rec)
{
    f.clear();
    f.seekg((std::streamoff)i * (std::streamoff)sizeof(T));
    return (bool)f.read((char*)&rec, sizeof(T));
}

// записує rec на місце запису з номером i (нумерація з 0) у файлі f
template <class T>
void WriteRec(std::ostream& f, const int i, const T& rec)
{
    f.clear();
    f.seekp((std::streamoff)i * (std::streamoff)sizeof(T));
    f.write((const char*)&rec, sizeof(T));
}
