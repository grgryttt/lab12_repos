// файл реалізації -- формування файлу структур з об'єднаннями

#include <iostream>
#include <fstream>
#include "Create.h"
#include "Student.h"
#include "Input.h"

using namespace std;

bool CreateBIN(const char* fname, const int count)
{
    ofstream fout(fname, ios::binary);        // відкрили файл для запису в бінарному режимі
    if (!fout.is_open())
        return false;

    for (int i = 0; i < count; i++)
    {
        Student s = Student();                // обнулена структура (без "сміття" у файлі)
        cout << "Студент № " << i + 1 << ":" << endl;
        SetSurname(s, ReadSurname("  прізвище: ", SURNAME_SIZE - 1));
        s.kurs = ReadInt("  курс (1-6): ", 1, 6);
        s.spec = (Specialnist)ReadInt(
            "  спеціальність (0 - Комп'ютерні науки, 1 - Інформатика,\n"
            "                 2 - Математика та економіка, 3 - Фізика та інформатика,\n"
            "                 4 - Трудове навчання): ", 0, SPEC_COUNT - 1);
        s.fizyka = ReadInt("  оцінка з фізики (1-5): ", 1, 5);
        s.matematyka = ReadInt("  оцінка з математики (1-5): ", 1, 5);
        // третя оцінка залежить від спеціальності і записується в об'єднання
        SetThirdGrade(s, ReadInt("  оцінка з " + ThirdSubject(s.spec) + " (1-5): ", 1, 5));
        cout << endl;
        fout.write((char*)&s, sizeof(Student));   // записали структуру у файл
    }
    return true;
}
