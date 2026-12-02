// файл реалізації -- ключі та порівняння для впорядкування і бінарного пошуку

#include <cstring>
#include <cctype>
#include "Order.h"

int CompareInts(const int a, const int b)
{
    return (a > b) - (a < b);
}

// "вага" символу для алфавітного порівняння: літери українського алфавіту -- за місцем в алфавіті
// (великі й малі однаково), інші символи -- за кодом (латинські літери -- без урахування регістру)
static int Weight(const char c)
{
    static const char* low = "абвгґдеєжзиіїйклмнопрстуфхцчшщьюя";
    static const char* up = "АБВГҐДЕЄЖЗИІЇЙКЛМНОПРСТУФХЦЧШЩЬЮЯ";
    if (c != '\0')
    {
        const char* p = std::strchr(low, c);
        if (p != nullptr) return 1000 + (int)(p - low);
        p = std::strchr(up, c);
        if (p != nullptr) return 1000 + (int)(p - up);
    }
    return std::tolower((unsigned char)c);
}

int CompareSurnames(const char* a, const char* b)
{
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0' && Weight(a[i]) == Weight(b[i]))
        i++;
    return Weight(a[i]) - Weight(b[i]);
}

int AvgKey(const int sum)
{
    return (int)(sum * 100.0 / 3 + 0.5);
}

int AvgKeyOf(const double avg)
{
    return (int)(avg * 100 + 0.5);
}
