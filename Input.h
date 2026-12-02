// заголовний файл -- функції введення даних з контролем помилок користувача

#pragma once

#include <string>

// вводить ціле число з діапазону [min; max], повторює запит при помилці
int ReadInt(const std::string& prompt, const int min, const int max);

// вводить дійсне число з діапазону [min; max] (дробова частина відокремлюється крапкою або комою),
// повторює запит при помилці
double ReadDouble(const std::string& prompt, const double min, const double max);

// вводить непорожнє ім'я файлу (без пробілів по краях)
std::string ReadFileName(const std::string& prompt);

// вводить непорожнє прізвище (без цифр, не довше maxLen символів)
std::string ReadSurname(const std::string& prompt, const size_t maxLen);
