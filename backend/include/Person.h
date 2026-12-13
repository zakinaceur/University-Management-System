#ifndef PERSON_H
#define PERSON_H

#include <string>
#include "json.hpp"

struct BirthDate {
    int day = 1;
    int month = 1;
    int year = 2000;

    // Real calendar date, not in the future, and within a sane range.
    bool isValid() const;
    std::string toString() const;
    int age() const;
};

class Person
{
public:
    Person();
    Person(std::string firstName, std::string familyName, const BirthDate &birthDate,
           std::string gender, std::string nationality);
    virtual ~Person();

    std::string getFirstName() const;
    std::string getFamilyName() const;
    std::string getFullName() const;
    BirthDate getBirthDate() const;
    std::string getBirthDateString() const;
    int getAge() const;
    std::string getGender() const;
    std::string getNationality() const;

    void setFirstName(const std::string &firstName);
    void setFamilyName(const std::string &familyName);
    void setBirthDate(const BirthDate &birthDate);
    void setBirthDate(int day, int month, int year);
    void setGender(const std::string &gender);
    void setNationality(const std::string &nationality);

    // Every person is either a student or an employee.
    virtual std::string getRole() const = 0;
    virtual void displayInfo() const = 0;

    virtual nlohmann::json toJson() const;
    virtual void fromJson(const nlohmann::json &data);

protected:
    std::string m_firstName;
    std::string m_familyName;
    BirthDate m_birthDate;
    std::string m_gender;
    std::string m_nationality;
};

#endif // PERSON_H
