// файл реалізації -- назви спеціальностей, запис прізвища та третьої оцінки

#include "Student.h"

const std::string specStr[SPEC_COUNT] =
{
    "Комп'ютерні науки",
    "Інформатика",
    "Математика та економіка",
    "Фізика та інформатика",
    "Трудове навчання"
};

void SetSurname(Student& s, const std::string& name)
{
    for (int i = 0; i < SURNAME_SIZE; i++)            // спочатку заповнюємо нулями
        s.prizv[i] = '\0';
    for (size_t i = 0; i < name.size() && i < SURNAME_SIZE - 1; i++)
        s.prizv[i] = name[i];
}

void SetThirdGrade(Student& s, const int grade)
{
    switch (s.spec)
    {
    case KOMP_NAUKY:
        s.third.programuvannya = grade;               // оцінка з програмування
        break;
    case INFORMATYKA:
        s.third.chyselniMetody = grade;               // оцінка з чисельних методів
        break;
    default:
        s.third.pedagogika = grade;                   // оцінка з педагогіки
        break;
    }
}

std::string ThirdSubject(const Specialnist spec)
{
    switch (spec)
    {
    case KOMP_NAUKY:  return "програмування";
    case INFORMATYKA: return "чисельних методів";
    default:          return "педагогіки";
    }
}

int GradesSum(const Student& s)
{
    int third;                                        // третя оцінка -- з того поля об'єднання,
    switch (s.spec)                                   // яке відповідає спеціальності
    {
    case KOMP_NAUKY:  third = s.third.programuvannya; break;
    case INFORMATYKA: third = s.third.chyselniMetody; break;
    default:          third = s.third.pedagogika;     break;
    }
    return s.fizyka + s.matematyka + third;
}