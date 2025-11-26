#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <fstream>

// Перелік спеціальностей (enum)
enum Speciality {
    COMPUTER_SCIENCE,   // Комп’ютерні науки
    INFORMATICS,        // Інформатика
    MATH_ECON,          // Математика та економіка
    PHYS_INF,           // Фізика та інформатика
    LABOR_TRAINING      // Трудове навчання
};

// Об’єднання для третьої оцінки (за спец.)
union ThirdGrade {
    int programming;        // для CS
    int numericalMethods;   // для Informatics
    int pedagogy;           // для решти спеціальностей
};

// Запис студента (фіксований розмір)
struct Student {
    char surname[50];       // Прізвище
    int course;             // Курс (>0)
    Speciality speciality;  // Спеціальність
    int physics;            // 1..5
    int math;               // 1..5
    ThirdGrade third;       // третя оцінка (union)
};

// Інтерфейс (одна роль — одна функція)
Speciality inputSpeciality();
std::string specialityToString(Speciality s);
bool validGrade(int g);
bool validCourse(int c);

void inputStudentToFile(const char* fname);
void printFileStudentsA(const char* fname);
void printFileStudentsB(const char* fname);

double computeAverage(const Student& st);
double findMinAverageInFile(const char* fname);

void countGoodMarksInFile(
    const char* fname, int& physGood, int& mathGood,
    int& progGood, int& numGood, int& pedGood
);

// Робота напряму з файлом (без масивів всього файлу)
int  getRecordCount(std::ifstream& fin);
bool readRecord(std::ifstream& fin, int index, Student& st);
bool writeRecord(std::ofstream& fout, int index, const Student& st);

int  compareBySpecSurnameDescCourse(const Student& a, const Student& b);
void sortFilePhysicallyInPlace(const char* fname);

// Індексний файл (позиції записів основного файлу у впорядкованому порядку)
void buildIndexFile(const char* dataFile, const char* indexFile);
bool binarySearchStudent(
    const char* dataFile, const char* indexFile,
    const char* surname, int course, Speciality spec
);

#endif // STUDENT_H
