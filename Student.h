// заголовний файл -- оголошення типів даних: перелік, об'єднання та структура (рівень В)

#pragma once

#include <string>

// перелік -- спеціальності студентів
enum Specialnist { KOMP_NAUKY, INFORMATYKA, MAT_EKONOMIKA, FIZ_INFORMATYKA, TRUDOVE };

const int SPEC_COUNT = 5;                 // кількість спеціальностей
const int SURNAME_SIZE = 16;              // розмір масиву для прізвища (15 символів + '\0')

// назви спеціальностей (індекс = значення переліку)
extern const std::string specStr[SPEC_COUNT];

// об'єднання -- третя оцінка студента; залежно від спеціальності це оцінка
// з програмування, з чисельних методів або з педагогіки (використовується лише одне поле)
union ThirdGrade
{
    int programuvannya;                   // КОМП'ЮТЕРНІ НАУКИ
    int chyselniMetody;                   // ІНФОРМАТИКА
    int pedagogika;                       // МАТЕМАТИКА ТА ЕКОНОМІКА, ФІЗИКА ТА ІНФОРМАТИКА, ТРУДОВЕ НАВЧАННЯ
};

// структура -- дані про студента; записується у бінарний файл як єдиний блок,
// тому прізвище зберігається у масиві символів, а не в string
struct Student
{
    char prizv[SURNAME_SIZE];             // прізвище
    int kurs;                             // курс -- ціле число
    Specialnist spec;                     // спеціальність -- перелік
    int fizyka;                           // оцінка з фізики
    int matematyka;                       // оцінка з математики
    ThirdGrade third;                     // третя оцінка -- об'єднання
};

// записує прізвище name у поле prizv структури s (зайві символи відкидаються,
// решта масиву заповнюється нулями)
void SetSurname(Student& s, const std::string& name);

// записує третю оцінку grade у те поле об'єднання, яке відповідає спеціальності s.spec
void SetThirdGrade(Student& s, const int grade);

// повертає суму трьох оцінок студента (за нею порівнюються середні бали)
int GradesSum(const Student& s);

// повертає назву предмету третьої оцінки для спеціальності spec
std::string ThirdSubject(const Specialnist spec);

