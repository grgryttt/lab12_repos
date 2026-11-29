#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <vector>
#include "../PR.12.1/Split.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest12_1
{
    TEST_CLASS(UnitTest12_1)
    {
    public:

        // допоміжна функція -- записує числа у бінарний файл
        static void WriteBIN(const char* fname, const std::vector<int>& v)
        {
            std::ofstream fout(fname, std::ios::binary);
            for (size_t i = 0; i < v.size(); i++)
                fout.write((const char*)&v[i], sizeof(int));
        }

        // допоміжна функція -- зчитує всі компоненти бінарного файлу
        static std::vector<int> ReadBIN(const char* fname)
        {
            std::vector<int> v;
            std::ifstream fin(fname, std::ios::binary);
            int x;
            while (fin.read((char*)&x, sizeof(x)))
                v.push_back(x);
            return v;
        }

        // ---------- IsEven ----------
        TEST_METHOD(TestIsEven)
        {
            Assert::IsTrue(IsEven(0));
            Assert::IsTrue(IsEven(8));
            Assert::IsTrue(IsEven(-4));
            Assert::IsFalse(IsEven(7));
            Assert::IsFalse(IsEven(-3));
        }

        // ---------- SplitEvenOdd ----------
        TEST_METHOD(TestSplit_Mixed)
        {
            WriteBIN("t121_in.bin", { 1, 2, 3, 4, 5, 6, -7, -8, 0 });
            Assert::IsTrue(SplitEvenOdd("t121_in.bin", "t121_even.bin", "t121_odd.bin"));

            std::vector<int> even = ReadBIN("t121_even.bin");
            std::vector<int> odd = ReadBIN("t121_odd.bin");

            Assert::AreEqual((size_t)5, even.size());     // 2, 4, 6, -8, 0
            Assert::AreEqual((size_t)4, odd.size());      // 1, 3, 5, -7
            Assert::AreEqual(2, even[0]);
            Assert::AreEqual(-8, even[3]);
            Assert::AreEqual(0, even[4]);
            Assert::AreEqual(1, odd[0]);
            Assert::AreEqual(-7, odd[3]);
        }

        TEST_METHOD(TestSplit_OnlyEven)
        {
            WriteBIN("t121_in2.bin", { 2, 4, 6 });
            Assert::IsTrue(SplitEvenOdd("t121_in2.bin", "t121_even2.bin", "t121_odd2.bin"));
            Assert::AreEqual((size_t)3, ReadBIN("t121_even2.bin").size());
            Assert::AreEqual((size_t)0, ReadBIN("t121_odd2.bin").size());
        }

        TEST_METHOD(TestSplit_OnlyOdd)
        {
            WriteBIN("t121_in3.bin", { 1, 3, 5, 7 });
            Assert::IsTrue(SplitEvenOdd("t121_in3.bin", "t121_even3.bin", "t121_odd3.bin"));
            Assert::AreEqual((size_t)0, ReadBIN("t121_even3.bin").size());
            Assert::AreEqual((size_t)4, ReadBIN("t121_odd3.bin").size());
        }

        TEST_METHOD(TestSplit_EmptyFile)
        {
            WriteBIN("t121_in4.bin", {});
            Assert::IsTrue(SplitEvenOdd("t121_in4.bin", "t121_even4.bin", "t121_odd4.bin"));
            Assert::AreEqual((size_t)0, ReadBIN("t121_even4.bin").size());
            Assert::AreEqual((size_t)0, ReadBIN("t121_odd4.bin").size());
        }

        TEST_METHOD(TestSplit_NoInputFile)
        {
            Assert::IsFalse(SplitEvenOdd("no_such_file_12_1.bin", "t121_e5.bin", "t121_o5.bin"));
        }
    };
}
