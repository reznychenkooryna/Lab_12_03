#include <iostream>
#include "student.h"

int main() {
    // Англійський вивід; українські коментарі
    char fname[256];
    std::cout << "Enter data file name: ";
    std::cin >> fname;

    int choice;
    do {
        std::cout << "\n--- Menu ---\n";
        std::cout << "1. Add student\n";
        std::cout << "2. Print Level A table\n";
        std::cout << "3. Print Level B table\n";
        std::cout << "4. Find minimum average\n";
        std::cout << "5. Count 'good' (grade = 4) marks\n";
        std::cout << "6. Sort file physically (in-place)\n";
        std::cout << "7. Build index file\n";
        std::cout << "8. Binary search student via index\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";
        if (!(std::cin >> choice)) { std::cin.clear(); std::cin.ignore(10000, '\n'); continue; }

        switch (choice) {
        case 1:
            inputStudentToFile(fname);
            break;
        case 2:
            printFileStudentsA(fname);
            break;
        case 3:
            printFileStudentsB(fname);
            break;
        case 4: {
            double minAvg = findMinAverageInFile(fname);
            std::cout << "Minimum average: " << minAvg << '\n';
            break;
        }
        case 5: {
            int phys, math, prog, num, ped;
            countGoodMarksInFile(fname, phys, math, prog, num, ped);
            std::cout << "Number of 'good' (grade=4):\n";
            std::cout << "Physics: " << phys << '\n';
            std::cout << "Math: " << math << '\n';
            std::cout << "Programming: " << prog << '\n';
            std::cout << "Numerical Methods: " << num << '\n';
            std::cout << "Pedagogy: " << ped << '\n';
            break;
        }
        case 6:
            sortFilePhysicallyInPlace(fname);
            break;
        case 7: {
            char indexName[256];
            std::cout << "Enter index file name: ";
            std::cin >> indexName;
            buildIndexFile(fname, indexName);
            break;
        }
        case 8: {
            char sname[50];
            int c, sp;
            char indexName[256];

            std::cout << "Enter index file name: ";
            std::cin >> indexName;
            std::cout << "Enter surname: ";
            std::cin >> sname;
            do {
                std::cout << "Enter course: ";
                std::cin >> c;
            } while (!validCourse(c));
            do {
                std::cout << "Enter speciality (0-CS,...,4-Labor): ";
                std::cin >> sp;
            } while (sp < 0 || sp > 4);

            bool found = binarySearchStudent(
                fname, indexName, sname, c, static_cast<Speciality>(sp)
            );
            std::cout << (found ? "Student found!\n" : "Student not found.\n");
            break;
        }
        case 0:
            std::cout << "Exit.\n";
            break;
        default:
            std::cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
