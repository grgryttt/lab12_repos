// Лабораторна робота № 12.2. Послідовний пошук у бінарному файлі (рівень В, варіант 30)

#include <iostream>
#include <iomanip>
#include <string>
#ifdef _WIN32
#include <Windows.h>                          // забезпечення відображення кирилиці
#endif
#include "Student.h"
#include "Input.h"
#include "Create.h"
#include "Print.h"
#include "Search.h"

using namespace std;

int main()
{
#ifdef _WIN32
    SetConsoleCP(1251);                       // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251);                 // встановлення сторінки win-cp1251 в потік виводу
#endif

    string fname = ReadFileName("Введіть ім'я файлу (наприклад, students.bin): ");
    int menuItem;

    do {
        cout << endl << endl << endl;
        cout << "Виберіть дію:" << endl << endl;
        cout << " [1] - формування файлу (введення з клавіатури)" << endl;
        cout << " [2] - вивід файлу на екран" << endl;
        cout << " [3] - кількість оцінок \"добре\" з кожного предмету" << endl;
        cout << " [4] - процент студентів, які отримали і з фізики," << endl;
        cout << "       і з математики оцінку \"5\"" << endl << endl;
        cout << " [0] - вихід та завершення роботи програми" << endl << endl;
        menuItem = ReadInt("Введіть значення: ", 0, 4);
        cout << endl << endl << endl;

        bool ok = true;
        GradeCounts gc;
        double proc;
        switch (menuItem)
        {
        case 1:
        {
            int count = ReadInt("Введіть кількість студентів (1-1000): ", 1, 1000);
            ok = CreateBIN(fname.c_str(), count);
            break;
        }
        case 2:
            ok = PrintBIN(fname.c_str());
            break;
        case 3:
            ok = CountGoodGrades(fname.c_str(), gc);
            if (ok)
            {
                cout << "Кількість оцінок \"добре\":" << endl;
                cout << "  з фізики:            " << gc.fizyka << endl;
                cout << "  з математики:        " << gc.matematyka << endl;
                cout << "  з програмування:     " << gc.programuvannya << endl;
                cout << "  з чисельних методів: " << gc.chyselniMetody << endl;
                cout << "  з педагогіки:        " << gc.pedagogika << endl;
            }
            break;
        case 4:
            ok = PercentFiveFizMat(fname.c_str(), proc);
            if (ok)
            {
                cout << "Процент студентів, які отримали і з фізики, і з математики оцінку \"5\":" << endl;
                cout << fixed << setprecision(2) << proc << "%" << endl;
            }
            break;
        case 0:
            break;
        }
        if (!ok)
            cout << "Помилка роботи з файлом! Перевірте, чи існує файл (спочатку виконайте пункт [1])." << endl;
    } while (menuItem != 0);

    return 0;
}
