// файл реалізації -- вивід файлу структур з об'єднаннями у вигляді таблиці

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include "Print.h"
#include "Student.h"
#include "Records.h"

using namespace std;

// друкує заголовок і шапку таблиці
static void PrintHeader()
{
    const string line(113, '=');
    const string sep(113, '-');

    cout << line << endl;
    cout << "|" << setw(63) << right << "СПИСОК СТУДЕНТІВ" << setw(49) << "|" << endl;
    cout << line << endl;
    cout << "| " << setw(3) << right << "№"
        << " | " << setw(15) << left << "Прізвище"
        << " | " << setw(4) << right << "Курс"
        << " | " << setw(23) << left << "Спеціальність"
        << " | " << setw(6) << right << "Фізика"
        << " | " << setw(10) << "Математика"
        << " | " << setw(8) << "Програм."
        << " | " << setw(8) << "Чис.мет."
        << " | " << setw(8) << "Педагог." << " |" << endl;
    cout << sep << endl;
}

// друкує один рядок таблиці з порядковим номером n
static void PrintRow(const int n, const Student& s)
{
    cout << "| " << setw(3) << right << n
        << " | " << setw(15) << left << s.prizv
        << " | " << setw(4) << right << s.kurs
        << " | " << setw(23) << left << specStr[s.spec]
        << " | " << setw(6) << right << s.fizyka
        << " | " << setw(10) << s.matematyka;

    // заповнена лише одна з трьох клітинок -- залежно від спеціальності
    cout << " | " << setw(8);
    if (s.spec == KOMP_NAUKY) cout << s.third.programuvannya; else cout << "";
    cout << " | " << setw(8);
    if (s.spec == INFORMATYKA) cout << s.third.chyselniMetody; else cout << "";
    cout << " | " << setw(8);
    if (s.spec != KOMP_NAUKY && s.spec != INFORMATYKA) cout << s.third.pedagogika; else cout << "";
    cout << " |" << endl;
}

// друкує нижню межу таблиці
static void PrintFooter()
{
    cout << string(113, '=') << endl << endl;
}

bool PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary);         // відкрили файл для читання в бінарному режимі
    if (!fin.is_open())
        return false;

    PrintHeader();
    Student s;
    int i = 0;
    while (fin.read((char*)&s, sizeof(Student)))          // послідовне читання структур файлу
        PrintRow(++i, s);
    PrintFooter();
    return true;
}

bool PrintIndexed(const char* fname, const char* findex)
{
    ifstream f(fname, ios::binary);           // файл структур
    ifstream g(findex, ios::binary);          // індексний файл
    if (!f.is_open() || !g.is_open())
        return false;

    PrintHeader();
    int idx;
    int i = 0;
    while (g.read((char*)&idx, sizeof(int)))              // послідовно читаємо номери записів з індексного файлу
    {
        Student s;
        ReadRec(f, idx, s);                               // і за номером зчитуємо запис з файлу структур
        PrintRow(++i, s);
    }
    PrintFooter();
    return true;
}
