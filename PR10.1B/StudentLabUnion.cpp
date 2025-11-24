#include "StudentLabUnion.h" 
#include <iostream>
#include <iomanip>

const std::vector<std::string> specialityNames = {
    "Computer Science",
    "IT",
    "Mathematics",
    "Physics"
};

namespace StudentProcessor {
    int serial_number_counter = 1;

    Student createStudent(std::string last_name, Speciality speciality,
        unsigned int course, int physics_grade, int math_grade, int third_grade_val) {

        Student s;
        s.serial_number = serial_number_counter++;
        s.last_name = last_name;
        s.speciality = speciality;
        s.course = course;
        s.physics_grade = physics_grade;
        s.math_grade = math_grade;

        //Записуємо в union залежно від спеціальності
        switch (speciality) {
        case KomputerScience:
            s.union_grade.programming = third_grade_val;
            break;
        case IT:
            s.union_grade.num_methods = third_grade_val;
            break;
        default: // MATH, PHYSICS
            s.union_grade.pedagogy = third_grade_val;
            break;
        }
        return s;
    }

    void printStudents(const std::vector<Student>& students) {
        //табл 9 колонок
        std::cout << "\n========================================================================================================================\n";
        std::cout << "| " << std::setw(3) << "№"
            << " | " << std::setw(12) << "Прізвище"
            << " | " << std::setw(20) << "Спеціальність"
            << " | " << std::setw(4) << "Курс"
            << " | " << std::setw(4) << "Фіз."
            << " | " << std::setw(4) << "Мат."
            << " | " << std::setw(8) << "Програм."
            << " | " << std::setw(8) << "Чис.Мет."
            << " | " << std::setw(8) << "Педагог."
            << " |\n";
        std::cout << "========================================================================================================================\n";

        for (const auto& s : students) {
            std::cout << "| " << std::setw(3) << s.serial_number
                << " | " << std::setw(12) << s.last_name
                << " | " << std::setw(20) << specialityNames[(int)s.speciality]
                << " | " << std::setw(4) << s.course
                << " | " << std::setw(4) << s.physics_grade
                << " | " << std::setw(4) << s.math_grade;


            //Програмування тільки для KomputerScience
            if (s.speciality == KomputerScience)
                std::cout << " | " << std::setw(8) << s.union_grade.programming;
            else
                std::cout << " | " << std::setw(8) << "-";

            //Чисельні методи тільки для IT
            if (s.speciality == IT)
                std::cout << " | " << std::setw(8) << s.union_grade.num_methods;
            else
                std::cout << " | " << std::setw(8) << "-";

            //педагогіка для MATH та PHYSICS
            if (s.speciality == MATH || s.speciality == PHYSICS)
                std::cout << " | " << std::setw(8) << s.union_grade.pedagogy;
            else
                std::cout << " | " << std::setw(8) << "-";

            std::cout << " |\n";
        }
        std::cout << "========================================================================================================================\n";
    }

    double calculateLowestAverageScore(const std::vector<Student>& students) {
        if (students.empty()) return 0.0;
        double min_avg = 100.0;

        for (const auto& s : students) {
            // Отримуємо третю оцінку залежно від спеціальності
            int grade3;
            switch (s.speciality) {
            case KomputerScience: grade3 = s.union_grade.programming; break;
            case IT:              grade3 = s.union_grade.num_methods; break;
            default:              grade3 = s.union_grade.pedagogy;    break;
            }

            double current_avg = (s.physics_grade + s.math_grade + grade3) / 3.0;
            if (current_avg < min_avg) min_avg = current_avg;
        }
        return min_avg;
    }

    std::array<int, 5> countGoodGradesPerSubject(const std::vector<Student>& students) {
        std::array<int, 5> counts = { 0, 0, 0, 0, 0 };

        for (const auto& s : students) {
            if (s.physics_grade == 4) counts[0]++;
            if (s.math_grade == 4)    counts[1]++;

            switch (s.speciality) {
            case KomputerScience:
                if (s.union_grade.programming == 4) counts[2]++;
                break;
            case IT:
                if (s.union_grade.num_methods == 4) counts[3]++;
                break;
            default: // MATH, PHYSICS
                if (s.union_grade.pedagogy == 4) counts[4]++;
                break;
            }
        }
        return counts;
    }

    void printGoodGradesTable(const std::array<int, 5>& counts) {
        std::cout << "\nСтатистика оцінок 'Добре' (4) по предметах:\n";
        std::cout << "-------------------------------------------\n";
        std::cout << "| " << std::setw(20) << "Предмет" << " | " << std::setw(15) << "Кількість '4'" << " |\n";
        std::cout << "-------------------------------------------\n";
        std::cout << "| " << std::setw(20) << "Фізика" << " | " << std::setw(15) << counts[0] << " |\n";
        std::cout << "| " << std::setw(20) << "Математика" << " | " << std::setw(15) << counts[1] << " |\n";
        std::cout << "| " << std::setw(20) << "Програмування" << " | " << std::setw(15) << counts[2] << " |\n";
        std::cout << "| " << std::setw(20) << "Чисельні методи" << " | " << std::setw(15) << counts[3] << " |\n";
        std::cout << "| " << std::setw(20) << "Педагогіка" << " | " << std::setw(15) << counts[4] << " |\n";
        std::cout << "-------------------------------------------\n";
    }
}