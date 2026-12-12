#ifndef PERSON_H
#define PERSON_H
#include <iostream>
#include <string>
#include "timeutil.h"

struct BirthDate {
    int day;
    int month;
    int year;

    std::string toString() const {
        auto pad = [](int n){
            return (n < 10 ? "0" : "") + std::to_string(n);
        };
        return pad(day) + "/" + pad(month) + "/" + std::to_string(year);
    }

    int age() const {
        Time now;
        int a = now.getYear() - year;
        if (now.getMonth() < month ||
            (now.getMonth() == month && now.getDay() < day))
            a--;
        return a;
    }
};
class Person
{
public :
    Person();
    Person(std::string , std::string , BirthDate , std::string , std::string);
    ~Person();
    virtual void displayInfo() const = 0;
    std::string getfirstName() const;
    std::string getfamilyName() const;
    int getAge() const;
    std::string getGender() const;
    std::string getNationality() const;
    void setfirstName(std::string first);
    void setfamilyName(std::string family);
    void setDateOfBirth(int day , int month , int year);
    void setGender(std::string sex);
    void setNationality(std::string nation);
private :
    std::string firstName;
    std::string familyName;
    BirthDate birthDate;
    std::string gender;
    std::string nationality;
};
#endif // PERSON_H
