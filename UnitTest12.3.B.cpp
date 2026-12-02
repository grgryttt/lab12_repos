#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <vector>
#include "../PR.12.3.B/Student.cpp"
#include "../PR.12.3.B/Order.cpp"
#include "../PR.12.3.B/Sort.cpp"
#include "../PR.12.3.B/Search.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest12_3_B
{
    TEST_CLASS(UnitTest12_3_B)
    {
    public:

        // допоміжна функція -- створює студента; третя оцінка записується
        // в те поле об'єднання, яке відповідає спеціальності
        static Student Make(const char* prizv, int kurs, Specialnist spec, int fiz, int mat, int third)
        {
            Student st = Student();
            SetSurname(st, prizv);
            st.kurs = kurs;
            st.spec = spec;
            st.fizyka = fiz;
            st.matematyka = mat;
            SetThirdGrade(st, third);
            return st;
        }

        static void WriteBIN(const char* fname, const std::vector<Student>& v)
        {
            std::ofstream fout(fname, std::ios::binary);
            for (size_t i = 0; i < v.size(); i++)
                fout.write((const char*)&v[i], sizeof(Student));
        }

        static std::vector<Student> ReadBIN(const char* fname)
        {
            std::vector<Student> v;
            std::ifstream fin(fname, std::ios::binary);
            Student s;
            while (fin.read((char*)&s, sizeof(Student)))
                v.push_back(s);
            return v;
        }

        static std::vector<int> ReadIndex(const char* fname)
        {
            std::vector<int> v;
            std::ifstream fin(fname, std::ios::binary);
            int x;
            while (fin.read((char*)&x, sizeof(int)))
                v.push_back(x);
            return v;
        }

        // ---------- Order ----------
        TEST_METHOD(TestAvgKey)
        {
            Assert::AreEqual(433, AvgKey(13));        // 13 / 3 = 4,33
            Assert::AreEqual(500, AvgKey(15));
            Assert::AreEqual(433, AvgKeyOf(4.33));
            Assert::AreEqual(433, AvgKeyOf(4.3333));
        }

        TEST_METHOD(TestCompareSurnames)
        {
            Assert::AreEqual(1, (int)strlen("Ґ"));
            Assert::AreEqual(0xA5, (int)(unsigned char)"Ґ"[0]);   // у 1251 літера Ґ має код A5
            Assert::IsTrue(CompareSurnames("Андрієнко", "Бойко") < 0);
            Assert::IsTrue(CompareSurnames("Бойко", "Андрієнко") > 0);
            Assert::AreEqual(0, CompareSurnames("Коваль", "Коваль"));
            Assert::IsTrue(CompareSurnames("Ковал", "Коваль") < 0);     // коротше -- раніше
            Assert::IsTrue(CompareSurnames("Ґудзь", "Дяк") < 0);        // Ґ стоїть перед Д
            Assert::IsTrue(CompareSurnames("Іваненко", "Ящук") < 0);    // І стоїть перед Я
        }

        // ---------- GradesSum ----------
        TEST_METHOD(TestGradesSum)
        {
            Assert::AreEqual(13, GradesSum(Make("Коваль", 1, KOMP_NAUKY, 5, 4, 4)));
            Assert::AreEqual(12, GradesSum(Make("Мельник", 1, INFORMATYKA, 5, 4, 3)));
            Assert::AreEqual(14, GradesSum(Make("Шевчук", 1, TRUDOVE, 5, 5, 4)));
        }

        // ---------- SortBIN (фізичне впорядкування) ----------
        TEST_METHOD(TestSortBIN)
        {
            std::vector<Student> v = {
                Make("Бойко", 2, KOMP_NAUKY, 5, 5, 5),        // сума 15
                Make("Коваль", 1, INFORMATYKA, 4, 4, 4),      // сума 12, курс 1
                Make("Андрієнко", 2, TRUDOVE, 4, 4, 4),       // сума 12, курс 2, прізвище на А
                Make("Мельник", 2, MAT_EKONOMIKA, 4, 4, 4),   // сума 12, курс 2, прізвище на М
                Make("Шевчук", 1, FIZ_INFORMATYKA, 3, 3, 3) };// сума 9
            WriteBIN("t123b.bin", v);
            Assert::IsTrue(SortBIN("t123b.bin"));
            std::vector<Student> r = ReadBIN("t123b.bin");
            Assert::AreEqual((size_t)5, r.size());
            Assert::AreEqual(0, strcmp(r[0].prizv, "Шевчук"));       // найменший середній бал
            Assert::AreEqual(0, strcmp(r[1].prizv, "Коваль"));       // 12, курс 1
            Assert::AreEqual(0, strcmp(r[2].prizv, "Мельник"));      // 12, курс 2, прізвища за спаданням: М перед А
            Assert::AreEqual(0, strcmp(r[3].prizv, "Андрієнко"));
            Assert::AreEqual(0, strcmp(r[4].prizv, "Бойко"));        // найбільший середній бал
        }

        TEST_METHOD(TestSortBIN_EmptyAndNoFile)
        {
            WriteBIN("t123b_empty.bin", {});
            Assert::IsTrue(SortBIN("t123b_empty.bin"));
            Assert::IsFalse(SortBIN("no_such_file_12_3_b.bin"));
        }

        // ---------- CreateIndex ----------
        TEST_METHOD(TestCreateIndex)
        {
            std::vector<Student> v = {
                Make("Бойко", 2, KOMP_NAUKY, 5, 5, 5),        // запис 0: сума 15
                Make("Коваль", 1, INFORMATYKA, 4, 4, 4),      // запис 1: сума 12, курс 1
                Make("Андрієнко", 2, TRUDOVE, 4, 4, 4),       // запис 2: сума 12, курс 2, прізвище А
                Make("Мельник", 2, MAT_EKONOMIKA, 4, 4, 4),   // запис 3: сума 12, курс 2, прізвище М
                Make("Шевчук", 1, FIZ_INFORMATYKA, 3, 3, 3) };// запис 4: сума 9
            WriteBIN("t123b_i.bin", v);
            Assert::IsTrue(CreateIndex("t123b_i.bin", "t123b_i.idx"));
            std::vector<int> idx = ReadIndex("t123b_i.idx");
            Assert::AreEqual((size_t)5, idx.size());
            Assert::AreEqual(4, idx[0]);         // Шевчук
            Assert::AreEqual(1, idx[1]);         // Коваль
            Assert::AreEqual(2, idx[2]);         // Андрієнко (прізвища за зростанням)
            Assert::AreEqual(3, idx[3]);         // Мельник
            Assert::AreEqual(0, idx[4]);         // Бойко

            // сам файл структур не змінився
            std::vector<Student> r = ReadBIN("t123b_i.bin");
            Assert::AreEqual(0, strcmp(r[0].prizv, "Бойко"));
        }

        TEST_METHOD(TestCreateIndex_NoFile)
        {
            Assert::IsFalse(CreateIndex("no_such_file_12_3_b.bin", "t123b_x.idx"));
        }

        // ---------- BinarySearch ----------
        TEST_METHOD(TestBinarySearch)
        {
            std::vector<Student> v = {
                Make("Бойко", 2, KOMP_NAUKY, 5, 5, 5),
                Make("Коваль", 1, INFORMATYKA, 4, 4, 4),
                Make("Андрієнко", 2, TRUDOVE, 4, 4, 4),
                Make("Мельник", 2, MAT_EKONOMIKA, 4, 4, 4),
                Make("Шевчук", 1, FIZ_INFORMATYKA, 3, 3, 3) };
            WriteBIN("t123b_s.bin", v);
            Assert::IsTrue(CreateIndex("t123b_s.bin", "t123b_s.idx"));

            bool found;
            int pos;
            // кожного студента знаходимо; номер запису -- номер у початковому (не впорядкованому) файлі
            Assert::IsTrue(BinarySearch("t123b_s.bin", "t123b_s.idx", "Мельник", 2, AvgKeyOf(4.0), found, pos));
            Assert::IsTrue(found);
            Assert::AreEqual(3, pos);
            Assert::IsTrue(BinarySearch("t123b_s.bin", "t123b_s.idx", "Бойко", 2, AvgKeyOf(5.0), found, pos));
            Assert::IsTrue(found);
            Assert::AreEqual(0, pos);
            Assert::IsTrue(BinarySearch("t123b_s.bin", "t123b_s.idx", "Шевчук", 1, AvgKeyOf(3.0), found, pos));
            Assert::IsTrue(found);
            Assert::AreEqual(4, pos);

            // студента з іншим курсом, середнім балом або прізвищем -- не знаходимо
            Assert::IsTrue(BinarySearch("t123b_s.bin", "t123b_s.idx", "Мельник", 1, AvgKeyOf(4.0), found, pos));
            Assert::IsFalse(found);
            Assert::AreEqual(-1, pos);
            Assert::IsTrue(BinarySearch("t123b_s.bin", "t123b_s.idx", "Мельник", 2, AvgKeyOf(4.5), found, pos));
            Assert::IsFalse(found);
            Assert::IsTrue(BinarySearch("t123b_s.bin", "t123b_s.idx", "Петренко", 2, AvgKeyOf(4.0), found, pos));
            Assert::IsFalse(found);
        }

        TEST_METHOD(TestBinarySearch_Average)
        {
            std::vector<Student> v = {
                Make("Коваль", 1, KOMP_NAUKY, 5, 4, 5),       // 14 -> 4,67
                Make("Мельник", 2, INFORMATYKA, 3, 3, 4),     // 10 -> 3,33
                Make("Шевчук", 1, TRUDOVE, 4, 4, 4) };        // 12 -> 4,00
            WriteBIN("t123b_a.bin", v);
            Assert::IsTrue(CreateIndex("t123b_a.bin", "t123b_a.idx"));
            bool found;
            int pos;
            Assert::IsTrue(BinarySearch("t123b_a.bin", "t123b_a.idx", "Мельник", 2, AvgKeyOf(3.33), found, pos));
            Assert::IsTrue(found);
            Assert::AreEqual(1, pos);
            Assert::IsTrue(BinarySearch("t123b_a.bin", "t123b_a.idx", "Коваль", 1, AvgKeyOf(4.67), found, pos));
            Assert::IsTrue(found);
            Assert::AreEqual(0, pos);
        }

        TEST_METHOD(TestBinarySearch_EmptyAndNoFile)
        {
            WriteBIN("t123b_e.bin", {});
            Assert::IsTrue(CreateIndex("t123b_e.bin", "t123b_e.idx"));
            bool found = true;
            int pos = 5;
            Assert::IsTrue(BinarySearch("t123b_e.bin", "t123b_e.idx", "Коваль", 1, 400, found, pos));
            Assert::IsFalse(found);
            Assert::IsFalse(BinarySearch("no_such_file_12_3_b.bin", "no_such.idx", "Коваль", 1, 400, found, pos));
        }
    };
}
