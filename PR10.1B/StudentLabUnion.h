#pragma once
#include <vector>
#include <string>
#include <array>

//спеціальності 
enum Speciality {
    KomputerScience,
    IT,
    MATH,
    PHYSICS
};

// ОБ'ЄДНАННЯ Union
union ThirdGrade {
    int programming;        // для KomputerScience
    int num_methods;        // для IT
    int pedagogy;           // для MATH та PHYSICS
};

struct Student {
    int serial_number;
    std::string last_name;
    Speciality speciality;
    unsigned int course;

    int physics_grade;
    int math_grade;

    //третя оцінка через union
    ThirdGrade union_grade;
};

namespace StudentProcessor {
    Student createStudent(std::string last_name, Speciality speciality,
        unsigned int course, int physics_grade, int math_grade, int third_grade_val);

    void printStudents(const std::vector<Student>& students);

    double calculateLowestAverageScore(const std::vector<Student>& students);

    // Масив на 5 елементів: [0]-Фіз, [1]-Мат, [2]-Прог, [3]-Чис.Мет, [4]-Педагогіка
    std::array<int, 5> countGoodGradesPerSubject(const std::vector<Student>& students);

    void printGoodGradesTable(const std::array<int, 5>& counts);
}