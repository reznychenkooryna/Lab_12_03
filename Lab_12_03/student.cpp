#include "student.h"
#include <iostream>
#include <iomanip>
#include <cstring>
#include <vector>
#include <algorithm>

// --- Ввід спеціальності з валідацією ---
Speciality inputSpeciality() {
    int s;
    while (true) {
        std::cout << "Select speciality (0-CS,1-Inf,2-Math/Econ,3-Phys/Inf,4-Labor): ";
        if (std::cin >> s && s >= 0 && s <= 4)
            return static_cast<Speciality>(s);
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Invalid input. Try again.\n";
    }
}

// --- enum -> рядок ---
std::string specialityToString(Speciality s) {
    switch (s) {
    case COMPUTER_SCIENCE: return "CS";
    case INFORMATICS:      return "Informatics";
    case MATH_ECON:        return "Math/Econ";
    case PHYS_INF:         return "Phys/Inf";
    case LABOR_TRAINING:   return "Labor";
    default:               return "Unknown";
    }
}

// --- Валідація оцінки та курсу ---
bool validGrade(int g) { return g >= 1 && g <= 5; }
bool validCourse(int c) { return c > 0; }

// --- Додати 1 запис у файл (append) ---
void inputStudentToFile(const char* fname) {
    std::ofstream fout(fname, std::ios::binary | std::ios::app);
    if (!fout) { std::cout << "Cannot open file for append.\n"; return; }

    Student st{};
    std::cout << "Surname: ";
    std::cin >> st.surname;

    do {
        std::cout << "Course: ";
        std::cin >> st.course;
        if (!validCourse(st.course)) std::cout << "Course must be positive integer.\n";
    } while (!validCourse(st.course));

    st.speciality = inputSpeciality();

    do { std::cout << "Physics grade (1..5): "; std::cin >> st.physics; } while (!validGrade(st.physics));
    do { std::cout << "Math grade (1..5): ";     std::cin >> st.math; } while (!validGrade(st.math));

    if (st.speciality == COMPUTER_SCIENCE) {
        do { std::cout << "Programming grade (1..5): "; std::cin >> st.third.programming; } while (!validGrade(st.third.programming));
    }
    else if (st.speciality == INFORMATICS) {
        do { std::cout << "Numerical Methods grade (1..5): "; std::cin >> st.third.numericalMethods; } while (!validGrade(st.third.numericalMethods));
    }
    else {
        do { std::cout << "Pedagogy grade (1..5): "; std::cin >> st.third.pedagogy; } while (!validGrade(st.third.pedagogy));
    }

    fout.write(reinterpret_cast<const char*>(&st), sizeof(Student));
    fout.close();
}

// --- Кількість записів у відкритому потоці ---
int getRecordCount(std::ifstream& fin) {
    fin.clear();
    fin.seekg(0, std::ios::end);
    std::streamoff bytes = fin.tellg();
    if (bytes <= 0) return 0;
    return static_cast<int>(bytes / static_cast<std::streamoff>(sizeof(Student)));
}

// --- Зчитати запис №index з відкритого потоку ---
bool readRecord(std::ifstream& fin, int index, Student& st) {
    fin.clear();
    fin.seekg(static_cast<std::streamoff>(index) * static_cast<std::streamoff>(sizeof(Student)), std::ios::beg);
    fin.read(reinterpret_cast<char*>(&st), sizeof(Student));
    return fin.good();
}

// --- Записати запис №index у відкритий потік ---
bool writeRecord(std::ofstream& fout, int index, const Student& st) {
    fout.clear();
    fout.seekp(static_cast<std::streamoff>(index) * static_cast<std::streamoff>(sizeof(Student)), std::ios::beg);
    fout.write(reinterpret_cast<const char*>(&st), sizeof(Student));
    return fout.good();
}

// --- Компаратор: спец → прізвище (зворотно) → курс ---
int compareBySpecSurnameDescCourse(const Student& a, const Student& b) {
    if (a.speciality != b.speciality)
        return (a.speciality < b.speciality) ? -1 : 1;

    int cmp = std::strcmp(a.surname, b.surname);
    if (cmp != 0)
        return (cmp > 0) ? -1 : 1;  // зворотний до алфавітного

    if (a.course != b.course)
        return (a.course < b.course) ? -1 : 1;

    return 0;
}

// --- Фізичне сортування файлу "на місці" ---
void sortFilePhysicallyInPlace(const char* fname) {
    std::ifstream rf(fname, std::ios::binary);
    if (!rf) { std::cout << "Cannot open file for sorting.\n"; return; }
    int n = getRecordCount(rf);
    rf.close();
    if (n <= 1) { std::cout << "Nothing to sort.\n"; return; }

    std::ifstream fin(fname, std::ios::binary);
    std::ofstream fout(fname, std::ios::binary | std::ios::in);
    if (!fin || !fout) { std::cout << "Cannot open streams for in-place sort.\n"; return; }

    bool swapped;
    do {
        swapped = false;
        for (int i = 0; i + 1 < n; ++i) {
            Student si{}, sj{};
            if (!readRecord(fin, i, si) || !readRecord(fin, i + 1, sj)) {
                fin.clear();
                continue;
            }
            if (compareBySpecSurnameDescCourse(si, sj) > 0) {
                if (!writeRecord(fout, i, sj) || !writeRecord(fout, i + 1, si)) {
                    fout.clear();
                }
                swapped = true;
            }
        }
        fin.clear();
        fout.clear();
    } while (swapped);

    fin.close();
    fout.close();
    std::cout << "File sorted physically.\n";
}

// --- Вивід таблиці рівня А (7 колонок) ---
void printFileStudentsA(const char* fname) {
    std::ifstream fin(fname, std::ios::binary);
    if (!fin) { std::cout << "Cannot open file.\n"; return; }

    std::cout << "\n=== Level A Table ===\n";
    std::cout << std::left
        << std::setw(5) << "No"
        << std::setw(15) << "Surname"
        << std::setw(8) << "Course"
        << std::setw(15) << "Speciality"
        << std::setw(10) << "Physics"
        << std::setw(10) << "Math"
        << std::setw(12) << "Informatics"  // узагальнено: третя оцінка
        << '\n';
    std::cout << std::string(75, '-') << '\n';

    Student st{};
    int i = 1;
    while (fin.read(reinterpret_cast<char*>(&st), sizeof(Student))) {
        int third = (st.speciality == COMPUTER_SCIENCE) ? st.third.programming
            : (st.speciality == INFORMATICS) ? st.third.numericalMethods
            : st.third.pedagogy;
        std::cout << std::left
            << std::setw(5) << i++
            << std::setw(15) << st.surname
            << std::setw(8) << st.course
            << std::setw(15) << specialityToString(st.speciality)
            << std::setw(10) << st.physics
            << std::setw(10) << st.math
            << std::setw(12) << third
            << '\n';
    }
    fin.close();
}

// --- Вивід таблиці рівня В (9 колонок) ---
void printFileStudentsB(const char* fname) {
    std::ifstream fin(fname, std::ios::binary);
    if (!fin) { std::cout << "Cannot open file.\n"; return; }

    std::cout << "\n=== Level B Table ===\n";
    std::cout << std::left
        << std::setw(5) << "No"
        << std::setw(15) << "Surname"
        << std::setw(8) << "Course"
        << std::setw(15) << "Speciality"
        << std::setw(10) << "Physics"
        << std::setw(10) << "Math"
        << std::setw(12) << "Prog"
        << std::setw(12) << "NumMeth"
        << std::setw(12) << "Pedagogy"
        << '\n';
    std::cout << std::string(95, '-') << '\n';

    Student st{};
    int i = 1;
    while (fin.read(reinterpret_cast<char*>(&st), sizeof(Student))) {
        std::cout << std::left
            << std::setw(5) << i++
            << std::setw(15) << st.surname
            << std::setw(8) << st.course
            << std::setw(15) << specialityToString(st.speciality)
            << std::setw(10) << st.physics
            << std::setw(10) << st.math;

        if (st.speciality == COMPUTER_SCIENCE) {
            std::cout << std::setw(12) << st.third.programming
                << std::setw(12) << "-"
                << std::setw(12) << "-";
        }
        else if (st.speciality == INFORMATICS) {
            std::cout << std::setw(12) << "-"
                << std::setw(12) << st.third.numericalMethods
                << std::setw(12) << "-";
        }
        else {
            std::cout << std::setw(12) << "-"
                << std::setw(12) << "-"
                << std::setw(12) << st.third.pedagogy;
        }
        std::cout << '\n';
    }
    fin.close();
}

// --- Середній бал ---
double computeAverage(const Student& st) {
    int third = (st.speciality == COMPUTER_SCIENCE) ? st.third.programming
        : (st.speciality == INFORMATICS) ? st.third.numericalMethods
        : st.third.pedagogy;
    return (st.physics + st.math + third) / 3.0;
}

// --- Мінімальний середній у файлі ---
double findMinAverageInFile(const char* fname) {
    std::ifstream fin(fname, std::ios::binary);
    if (!fin) return 0.0;

    Student st{};
    if (!fin.read(reinterpret_cast<char*>(&st), sizeof(Student))) {
        fin.close();
        return 0.0;
    }
    double minAvg = computeAverage(st);

    while (fin.read(reinterpret_cast<char*>(&st), sizeof(Student))) {
        double avg = computeAverage(st);
        if (avg < minAvg) minAvg = avg;
    }
    fin.close();
    return minAvg;
}

// --- Підрахунок оцінок "4" ---
void countGoodMarksInFile(
    const char* fname, int& physGood, int& mathGood,
    int& progGood, int& numGood, int& pedGood
) {
    physGood = mathGood = progGood = numGood = pedGood = 0;
    std::ifstream fin(fname, std::ios::binary);
    if (!fin) return;

    Student st{};
    while (fin.read(reinterpret_cast<char*>(&st), sizeof(Student))) {
        if (st.physics == 4) physGood++;
        if (st.math == 4)    mathGood++;
        if (st.speciality == COMPUTER_SCIENCE && st.third.programming == 4)         progGood++;
        else if (st.speciality == INFORMATICS && st.third.numericalMethods == 4) numGood++;
        else if (st.speciality != COMPUTER_SCIENCE && st.speciality != INFORMATICS
            && st.third.pedagogy == 4)                                         pedGood++;
    }
    fin.close();
}

// --- Побудова індексного файлу (позиції записів у впорядкованому вигляді) ---
void buildIndexFile(const char* dataFile, const char* indexFile) {
    std::ifstream fin(dataFile, std::ios::binary);
    if (!fin) { std::cout << "Cannot open data file.\n"; return; }
    int n = getRecordCount(fin);
    fin.close();
    if (n <= 0) { std::cout << "No records to index.\n"; return; }

    std::vector<int> idx(n);
    for (int i = 0; i < n; ++i) idx[i] = i;

    std::ifstream rf(dataFile, std::ios::binary);
    auto lessIndex = [&](int ia, int ib) {
        Student a{}, b{};
        // читаємо напряму з файлу для порівняння (без масивів всього файлу)
        rf.clear();
        readRecord(rf, ia, a);
        rf.clear();
        readRecord(rf, ib, b);
        // Індексне впорядкування: спец → прізвище (звичайний алфавітний) → курс
        if (a.speciality != b.speciality) return a.speciality < b.speciality;
        int cmp = std::strcmp(a.surname, b.surname);
        if (cmp != 0) return cmp < 0;
        return a.course < b.course;
        };

    std::sort(idx.begin(), idx.end(), lessIndex);
    rf.close();

    std::ofstream fout(indexFile, std::ios::binary | std::ios::trunc);
    if (!fout) { std::cout << "Cannot open index file for write.\n"; return; }
    fout.write(reinterpret_cast<const char*>(idx.data()), static_cast<std::streamsize>(sizeof(int) * idx.size()));
    fout.close();
    std::cout << "Index file created.\n";
}

// --- Порівняння ключа для бінпошуку ---
static int compareStudentKey(const Student& st, const char* surname, int course, Speciality spec) {
    if (st.speciality < spec) return -1;
    if (st.speciality > spec) return 1;
    int cmp = std::strcmp(st.surname, surname);
    if (cmp < 0) return -1;
    if (cmp > 0) return 1;
    if (st.course < course) return -1;
    if (st.course > course) return 1;
    return 0;
}

// --- Бінарний пошук по індексному файлу ---
bool binarySearchStudent(
    const char* dataFile, const char* indexFile,
    const char* surname, int course, Speciality spec
) {
    std::ifstream idx(indexFile, std::ios::binary);
    if (!idx) { std::cout << "Cannot open index file.\n"; return false; }

    idx.seekg(0, std::ios::end);
    std::streamoff bytes = idx.tellg();
    if (bytes <= 0) { idx.close(); return false; }
    int n = static_cast<int>(bytes / static_cast<std::streamoff>(sizeof(int)));
    idx.seekg(0, std::ios::beg);

    std::ifstream data(dataFile, std::ios::binary);
    if (!data) { std::cout << "Cannot open data file.\n"; idx.close(); return false; }

    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = (left + right) / 2;

        int pos = -1;
        idx.clear();
        idx.seekg(static_cast<std::streamoff>(mid) * static_cast<std::streamoff>(sizeof(int)), std::ios::beg);
        idx.read(reinterpret_cast<char*>(&pos), sizeof(int));
        if (!idx.good()) { break; }

        Student st{};
        data.clear();
        if (!readRecord(data, pos, st)) { break; }

        int cmp = compareStudentKey(st, surname, course, spec);
        if (cmp == 0) { data.close(); idx.close(); return true; }
        else if (cmp < 0) left = mid + 1;
        else right = mid - 1;
    }

    data.close();
    idx.close();
    return false;
}
