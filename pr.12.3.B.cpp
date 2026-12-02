// Лабораторна робота № 12.3. Впорядкування та бінарний пошук у бінарному файлі (рівень В, варіант 30)

#include <iostream>
#include <string>
#ifdef _WIN32
#include <Windows.h>                          // забезпечення відображення кирилиці
#endif
#include "Student.h"
#include "Input.h"
#include "Create.h"
#include "Print.h"
#include "Sort.h"
#include "Search.h"
#include "Order.h"

using namespace std;

int main()
{
#ifdef _WIN32
    SetConsoleCP(1251);                       // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251);                 // встановлення сторінки win-cp1251 в потік виводу
#endif

    string fname = ReadFileName("Введіть ім'я файлу (наприклад, students.bin): ");
    const string findex = fname + ".idx";     // ім'я індексного файлу
    int menuItem;

    do {
        cout << endl << endl << endl;
        cout << "Виберіть дію (індексний файл \"" << findex << "\"):" << endl << endl;
        cout << " [1] - формування файлу (введення з клавіатури)" << endl;
        cout << " [2] - вивід файлу на екран" << endl;
        cout << " [3] - фізичне впорядкування файлу" << endl;
        cout << "       (середній бал, курс, прізвище за спаданням)" << endl;
        cout << " [4] - побудова індексного файлу" << endl;
        cout << "       (середній бал, курс, прізвище)" << endl;
        cout << " [5] - вивід файлу на екран за індексним файлом" << endl;
        cout << " [6] - бінарний пошук студента (прізвище, курс, середній бал)" << endl << endl;
        cout << " [0] - вихід та завершення роботи програми" << endl << endl;
        menuItem = ReadInt("Введіть значення: ", 0, 6);
        cout << endl << endl << endl;

        bool ok = true;
        switch (menuItem)
        {
        case 1:
        {
            int count = ReadInt("Введіть кількість студентів (1-1000): ", 1, 1000);
            ok = CreateBIN(fname.c_str(), count);
            if (ok)
                cout << "Увага: індексний файл слід побудувати знову (пункт [4])." << endl;
            break;
        }
        case 2:
            ok = PrintBIN(fname.c_str());
            break;
        case 3:
            ok = SortBIN(fname.c_str());
            if (ok)
                cout << "Файл впорядковано. Індексний файл слід побудувати знову (пункт [4])." << endl;
            break;
        case 4:
            ok = CreateIndex(fname.c_str(), findex.c_str());
            if (ok)
                cout << "Індексний файл побудовано." << endl;
            break;
        case 5:
            ok = PrintIndexed(fname.c_str(), findex.c_str());
            break;
        case 6:
        {
            string prizv = ReadSurname("Прізвище студента: ", SURNAME_SIZE - 1);
            int kurs = ReadInt("Курс (1-6): ", 1, 6);
            double avg = ReadDouble("Середній бал (1-5): ", 1, 5);
            bool found;
            int pos;
            ok = BinarySearch(fname.c_str(), findex.c_str(), prizv.c_str(), kurs, AvgKeyOf(avg), found, pos);
            if (ok)
            {
                if (found)
                    cout << "Студент навчається (запис № " << pos + 1 << " у файлі)." << endl;
                else
                    cout << "Такого студента немає." << endl;
            }
            break;
        }
        case 0:
            break;
        }
        if (!ok)
            cout << "Помилка роботи з файлом! Перевірте, чи існують файл та індексний файл." << endl;
    } while (menuItem != 0);

    return 0;
}
