#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include "../PR.12.2.B/Student.cpp"
#include "../PR.12.2.B/Search.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest12_2_B
{
    TEST_CLASS(UnitTest12_2_B)
    {
    public:

        // допоміжна функція -- створює студента зі спеціальністю spec;
        // третя оцінка записується в те поле об'єднання, яке відповідає спеціальності
        static Student Make(const char* prizv, Specialnist spec, int fiz, int mat, int third)
        {
            Student st = Student();
            SetSurname(st, prizv);
            st.kurs = 1;
            st.spec = spec;
            st.fizyka = fiz;
            st.matematyka = mat;
            SetThirdGrade(st, third);
            return st;
        }

        // допоміжна функція -- записує масив із n студентів у бінарний файл
        static void WriteBIN(const char* fname, const Student* s, int n)
        {
            std::ofstream fout(fname, std::ios::binary);
            for (int i = 0; i < n; i++)
                fout.write((const char*)&s[i], sizeof(Student));
        }

        // ---------- SetThirdGrade ----------
        TEST_METHOD(TestSetThirdGrade)
        {
            Student a = Make("Коваль", KOMP_NAUKY, 5, 5, 4);
            Student b = Make("Мельник", INFORMATYKA, 5, 5, 3);
            Student c = Make("Шевчук", TRUDOVE, 5, 5, 5);
            Assert::AreEqual(4, a.third.programuvannya);
            Assert::AreEqual(3, b.third.chyselniMetody);
            Assert::AreEqual(5, c.third.pedagogika);
        }

        // ---------- CountGoodGrades (12.2.1) ----------
        TEST_METHOD(TestCountGood_EachSubject)
        {
            Student s[5] = {
                Make("Коваль", KOMP_NAUKY, 4, 5, 4),        // фізика 4, програмування 4
                Make("Мельник", INFORMATYKA, 4, 4, 4),      // фізика 4, математика 4, чисельні методи 4
                Make("Шевчук", MAT_EKONOMIKA, 5, 4, 4),     // математика 4, педагогіка 4
                Make("Бойко", FIZ_INFORMATYKA, 3, 4, 5),    // математика 4
                Make("Ткачук", TRUDOVE, 3, 3, 4) };         // педагогіка 4
            WriteBIN("t122b_1.bin", s, 5);
            GradeCounts c;
            Assert::IsTrue(CountGoodGrades("t122b_1.bin", c));
            Assert::AreEqual(2, c.fizyka);
            Assert::AreEqual(3, c.matematyka);
            Assert::AreEqual(1, c.programuvannya);
            Assert::AreEqual(1, c.chyselniMetody);
            Assert::AreEqual(2, c.pedagogika);
        }

        TEST_METHOD(TestCountGood_None)
        {
            Student s[2] = { Make("Коваль", KOMP_NAUKY, 5, 5, 5), Make("Бойко", TRUDOVE, 3, 3, 3) };
            WriteBIN("t122b_2.bin", s, 2);
            GradeCounts c;
            c.fizyka = c.matematyka = c.programuvannya = c.chyselniMetody = c.pedagogika = 9;
            Assert::IsTrue(CountGoodGrades("t122b_2.bin", c));
            Assert::AreEqual(0, c.fizyka);
            Assert::AreEqual(0, c.matematyka);
            Assert::AreEqual(0, c.programuvannya);
            Assert::AreEqual(0, c.chyselniMetody);
            Assert::AreEqual(0, c.pedagogika);
        }

        TEST_METHOD(TestCountGood_NoFile)
        {
            GradeCounts c;
            Assert::IsFalse(CountGoodGrades("no_such_file_12_2_b.bin", c));
        }

        // ---------- PercentFiveFizMat (12.2.2) ----------
        TEST_METHOD(TestPercent_Half)
        {
            Student s[4] = {
                Make("Коваль", KOMP_NAUKY, 5, 5, 3),        // «5» і з фізики, і з математики
                Make("Мельник", INFORMATYKA, 5, 4, 5),      // лише з фізики
                Make("Шевчук", TRUDOVE, 5, 5, 4),           // «5» і з фізики, і з математики
                Make("Бойко", FIZ_INFORMATYKA, 4, 5, 5) };  // лише з математики
            WriteBIN("t122b_3.bin", s, 4);
            double p = -1;
            Assert::IsTrue(PercentFiveFizMat("t122b_3.bin", p));
            Assert::AreEqual(50.0, p, 1e-9);
        }

        TEST_METHOD(TestPercent_None)
        {
            Student s[2] = { Make("Коваль", KOMP_NAUKY, 4, 5, 5), Make("Бойко", TRUDOVE, 5, 4, 5) };
            WriteBIN("t122b_4.bin", s, 2);
            double p = -1;
            Assert::IsTrue(PercentFiveFizMat("t122b_4.bin", p));
            Assert::AreEqual(0.0, p, 1e-9);
        }

        TEST_METHOD(TestPercent_EmptyFile)
        {
            WriteBIN("t122b_5.bin", nullptr, 0);
            double p = -1;
            Assert::IsTrue(PercentFiveFizMat("t122b_5.bin", p));
            Assert::AreEqual(0.0, p, 1e-9);
        }

        TEST_METHOD(TestPercent_NoFile)
        {
            double p;
            Assert::IsFalse(PercentFiveFizMat("no_such_file_12_2_b.bin", p));
        }
    };
}
