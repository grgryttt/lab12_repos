// Лабораторна робота № 12.1. Бінарні файли (варіант 30)

#include <iostream>
#include <string>
#ifdef _WIN32
#include <Windows.h>                          // забезпечення відображення кирилиці
#endif
#include "Input.h"
#include "BinFile.h"
#include "Split.h"

using namespace std;

int main()
{
#ifdef _WIN32
    SetConsoleCP(1251);                       // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251);                 // встановлення сторінки win-cp1251 в потік виводу
#endif

    string fname, fEven, fOdd;                // імена файлів: початковий, парні, непарні
    do {
        fname = ReadFileName("Введіть ім'я початкового файлу (наприклад, f.bin): ");
        fEven = ReadFileName("Введіть ім'я файлу для парних компонент (наприклад, even.bin): ");
        fOdd = ReadFileName("Введіть ім'я файлу для непарних компонент (наприклад, odd.bin): ");
        if (fname == fEven || fname == fOdd || fEven == fOdd)
            cout << "  Помилка! Імена файлів мають бути різними." << endl;
    } while (fname == fEven || fname == fOdd || fEven == fOdd);

    int menuItem;
    do {
        cout << endl << endl << endl;
        cout << "Виберіть дію:" << endl << endl;
        cout << " [1] - формування початкового файлу (введення з клавіатури)" << endl;
        cout << " [2] - розподіл компонент на парні та непарні (по файлах)" << endl;
        cout << " [3] - вивід початкового файлу на екран" << endl;
        cout << " [4] - вивід файлу парних компонент на екран" << endl;
        cout << " [5] - вивід файлу непарних компонент на екран" << endl << endl;
        cout << " [0] - вихід та завершення роботи програми" << endl << endl;
        menuItem = ReadInt("Введіть значення: ", 0, 5);
        cout << endl << endl << endl;

        bool ok = true;
        switch (menuItem)
        {
        case 1:
        {
            int count = ReadInt("Введіть кількість компонент (1-1000): ", 1, 1000);
            ok = CreateBIN(fname.c_str(), count);
            break;
        }
        case 2:
            ok = SplitEvenOdd(fname.c_str(), fEven.c_str(), fOdd.c_str());
            if (ok)
                cout << "Готово: парні компоненти записано у файл \"" << fEven
                << "\", непарні -- у файл \"" << fOdd << "\"." << endl;
            break;
        case 3:
            ok = PrintBIN(fname.c_str());
            break;
        case 4:
            ok = PrintBIN(fEven.c_str());
            break;
        case 5:
            ok = PrintBIN(fOdd.c_str());
            break;
        case 0:
            break;
        }
        if (!ok)
            cout << "Помилка роботи з файлом! Перевірте, чи існує файл і чи виконано попередні дії." << endl;
    } while (menuItem != 0);

    return 0;
}
