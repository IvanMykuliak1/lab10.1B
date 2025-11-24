#include <iostream>
#include <vector>
#include <Windows.h>
#include "StudentLabUnion.h" 

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::vector<Student> students;
    int n;

    std::cout << "Введіть кількість студентів: ";
    std::cin >> n;

    for (int i = 0; i < n; i++) {
        std::string name;
        int spec_idx, course, g1, g2, g3;

        std::cout << "\n--- Студент " << i + 1 << " ---\n";
        std::cout << "Прізвище: "; std::cin >> name;

        std::cout << "Спеціальність (0-CS, 1-IT, 2-MATH, 3-PHYSICS): ";
        std::cin >> spec_idx;
        Speciality spec = (Speciality)spec_idx;

        std::cout << "Курс: "; std::cin >> course;

        std::cout << "Оцінка з Фізики: "; std::cin >> g1;
        std::cout << "Оцінка з Математики: "; std::cin >> g2;

        // Питаємо про третій предмет залежно від спеціальності
        switch (spec) {
        case KomputerScience:
            std::cout << "Оцінка з Програмування: ";
            break;
        case IT:
            std::cout << "Оцінка з Чисельних методів: ";
            break;
        default: // MATH, PHYSICS
            std::cout << "Оцінка з Педагогіки: ";
            break;
        }
        std::cin >> g3;

        students.push_back(StudentProcessor::createStudent(
            name, spec, course, g1, g2, g3));
    }

    StudentProcessor::printStudents(students);

    std::cout << "\nНайменший середній бал якогось студента: "
        << StudentProcessor::calculateLowestAverageScore(students) << std::endl;

    auto good_grades = StudentProcessor::countGoodGradesPerSubject(students);
    StudentProcessor::printGoodGradesTable(good_grades);

    return 0;
}