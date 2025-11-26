#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_12_03/Lab_12_03.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
        TEST_METHOD(TestMethod1)
        {
            // --- 1. Створюємо тестові файли ---
            const char* dataFile = "test_students.bin";
            const char* indexFile = "test_index.bin";

            // Видаляємо можливі старі файли
            std::remove(dataFile);
            std::remove(indexFile);

            // --- 2. Створюємо кілька тестових записів ---
            {
                std::ofstream fout(dataFile, std::ios::binary);

                Student a{};
                strcpy_s(a.surname, "Ivanov");
                a.course = 2;
                a.speciality = COMPUTER_SCIENCE;
                a.physics = 5;
                a.math = 4;
                a.third.programming = 3;
                fout.write(reinterpret_cast<char*>(&a), sizeof(Student));

                Student b{};
                strcpy_s(b.surname, "Petrenko");
                b.course = 1;
                b.speciality = INFORMATICS;
                b.physics = 3;
                b.math = 3;
                b.third.numericalMethods = 4;
                fout.write(reinterpret_cast<char*>(&b), sizeof(Student));

                Student c{};
                strcpy_s(c.surname, "Shevchenko");
                c.course = 3;
                c.speciality = LABOR_TRAINING;
                c.physics = 4;
                c.math = 5;
                c.third.pedagogy = 5;
                fout.write(reinterpret_cast<char*>(&c), sizeof(Student));

                fout.close();
            }

            // --- 3. Створюємо індексний файл ---
            buildIndexFile(dataFile, indexFile);

            // --- 4. Тестуємо пошук (має знайти) ---
            bool found1 = binarySearchStudent(
                dataFile, indexFile, "Ivanov", 2, COMPUTER_SCIENCE
            );
            Assert::IsTrue(found1, L"Student Ivanov should be found");

            bool found2 = binarySearchStudent(
                dataFile, indexFile, "Petrenko", 1, INFORMATICS
            );
            Assert::IsTrue(found2, L"Student Petrenko should be found");

            bool found3 = binarySearchStudent(
                dataFile, indexFile, "Shevchenko", 3, LABOR_TRAINING
            );
            Assert::IsTrue(found3, L"Student Shevchenko should be found");

            // --- 5. Тест: студент якого немає ---
            bool foundNone = binarySearchStudent(
                dataFile, indexFile, "Noname", 1, COMPUTER_SCIENCE
            );
            Assert::IsFalse(foundNone, L"Non-existing student should NOT be found");

            // --- 6. Очистка ---
            std::remove(dataFile);
            std::remove(indexFile);
        }
	};
}