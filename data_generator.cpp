#include <iostream>
#include <fstream>
#include <vector>
#include <random>

#include "student.h"

using namespace std;

vector<string> firstNames =
{
    "Ivan",
    "Anna",
    "Dmytro",
    "Olena",
    "Maksym",
    "Sophia",
    "Andrii",
    "Maria"
};

vector<string> lastNames =
{
    "Shevchenko",
    "Koval",
    "Tkachenko",
    "Bondarenko",
    "Kravchenko",
    "Melnyk"
};

vector<string> faculties =
{
    "FIOT",
    "FPM",
    "FEL",
    "IASA",
    "FBMI"
};

Student generateStudent(int id)
{
    random_device rd;

    mt19937 gen(rd());

    uniform_int_distribution<int> firstNameDist(
        0,
        firstNames.size() - 1
    );

    uniform_int_distribution<int> lastNameDist(
        0,
        lastNames.size() - 1
    );

    uniform_int_distribution<int> facultyDist(
        0,
        faculties.size() - 1
    );

    uniform_real_distribution<double> ratingDist(
        60.0,
        100.0
    );

    uniform_int_distribution<int> ageDist(
        17,
        25
    );

    uniform_int_distribution<int> courseDist(
        1,
        6
    );

    return Student(
        id,
        firstNames[firstNameDist(gen)],
        lastNames[lastNameDist(gen)],
        faculties[facultyDist(gen)],
        ratingDist(gen),
        ageDist(gen),
        courseDist(gen)
    );
}

int main()
{
    int count = 1000000;

    ofstream file("students.csv");

    if (!file.is_open())
    {
        cout << "File open error\n";

        return 1;
    }

    for (int i = 0; i < count; i++)
    {
        Student s = generateStudent(i);

        file
            << s.id << ","
            << s.firstName << ","
            << s.lastName << ","
            << s.faculty << ","
            << s.rating << ","
            << s.age << ","
            << s.course
            << "\n";
    }

    file.close();

    cout << "\nGeneration completed\n";

    return 0;
}