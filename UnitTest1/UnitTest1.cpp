#include "pch.h"
#include "CppUnitTest.h"
#include "../PR10.1B/StudentLabUnion.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace StudentProcessor;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		// ТЕСТ 1: Перевірка розрахунку середнього балу (чи правильно читає union)
		TEST_METHOD(TestMethod1)
		{
			std::vector<Student> students;

			// Студент 1 (CS): 3, 3, 3 (Програмування) -> Середнє 3.0
			students.push_back(createStudent("Ivanov", KomputerScience, 1, 3, 3, 3));

			// Студент 2 (MATH): 5, 5, 5 (Педагогіка) -> Середнє 5.0
			students.push_back(createStudent("Petrov", MATH, 1, 5, 5, 5));

			double result = calculateLowestAverageScore(students);

			Assert::AreEqual(3.0, result, 0.001, L"Помилка: найменший бал має бути 3.0");
		}

		// ТЕСТ 2: Перевірка підрахунку "4" по різних предметах (чи правильно розкидає по union)
		TEST_METHOD(TestMethod2)
		{
			std::vector<Student> students;

			// 1. CS -> має зарахувати в "Програмування" (індекс 2)
			students.push_back(createStudent("S1", KomputerScience, 1, 5, 5, 4));

			// 2. IT -> має зарахувати в "Чисельні методи" (індекс 3)
			students.push_back(createStudent("S2", IT, 1, 5, 5, 4));

			// 3. PHYSICS -> має зарахувати в "Педагогіку" (індекс 4)
			students.push_back(createStudent("S3", PHYSICS, 1, 5, 5, 4));

			std::array<int, 5> result = countGoodGradesPerSubject(students);

			// Перевіряємо масив: [0]-Фіз, [1]-Мат, [2]-Прог, [3]-Чис.Мет, [4]-Пед
			Assert::AreEqual(1, result[2], L"Помилка в кількості Програмування");
			Assert::AreEqual(1, result[3], L"Помилка в кількості Чис. методів");
			Assert::AreEqual(1, result[4], L"Помилка в кількості Педагогіки");
		}
	};
}