#ifndef STUDENT_H
#define STUDENT_H

#include <string>

class Student
{
public:

    int id;

    std::string firstName;

    std::string lastName;

    std::string faculty;

    double rating;

    int age;

    int course;

    Student()
    {
    }

    Student(
        int id,
        const std::string& firstName,
        const std::string& lastName,
        const std::string& faculty,
        double rating,
        int age,
        int course
    )
    {
        this->id = id;

        this->firstName = firstName;

        this->lastName = lastName;

        this->faculty = faculty;

        this->rating = rating;

        this->age = age;

        this->course = course;
    }

    bool operator<=(const Student& other) const
    {
        return rating <= other.rating;
    }
};

#endif