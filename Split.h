// заголовний файл -- розподіл компонент бінарного файлу на парні та непарні (варіант 30)

#pragma once

// перевіряє, чи є число x парним
bool IsEven(const int x);

// переписує парні компоненти файлу fin у файл fEven, а непарні -- у файл fOdd;
// повертає false, якщо хоча б один із файлів відкрити не вдалося
bool SplitEvenOdd(const char* fin, const char* fEven, const char* fOdd);
