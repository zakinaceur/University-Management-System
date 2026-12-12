#include "Student.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
Student::Student(std::string first, std::string family, int dorm, std::string university, int year, std::string nation)
    : Person(first, family, {1, 1, 2000}, "Uknown", nation), studentUniversity(university), studentDorm(dorm), status("no room"), yearOfStudy(year), yearOfJoiningCampus(0), studentEmail(""), studentPassword("") {

    static bool seeded = false;
    if (!seeded) { std::srand((unsigned int)std::time(nullptr)); seeded = true; }

    Time now;
    yearOfJoiningCampus = now.getYear();

    long long prefix;
    if (nation == "Algerian") {
        prefix = yearOfJoiningCampus;
    } else {
        prefix = 9999;
    }

    long long randomPart = 0;
    for (int i = 0; i < 8; i++)
        randomPart = randomPart * 10 + (std::rand() % 10);

    long long multiplier = 100000000LL;
    studentID = prefix * multiplier + randomPart;
}

Student::~Student() {}

long long   Student::getstudentID()         const { return studentID;         }
std::string Student::getstudentUniversity() const { return studentUniversity; }
int         Student::getstudentDorm()       const { return studentDorm;       }
std::string Student::getDormsStatus()       const { return status;            }
int         Student::getYearOfStudy()       const { return yearOfStudy;       }
std::string Student::getStudentEmail()      const { return studentEmail;      }

void Student::setStudentDorm(int maalma)
{

}

bool Student::isStudentInDorms(const Student& flenn) {
    return flenn.getDormsStatus() == "has a room";
}

void Student::setDormsStatus() {
    status = (studentDorm != 0) ? "has a room" : "no room";
}

void Student::setYearOfStudy() {
    yearOfStudy++;
}

void Student::setYearOfJoiningCampus() {
    Time now;
    yearOfJoiningCampus = now.getYear();
}

bool Student::setStudentEmail(std::string email) {
    bool validENSIA = email.size() > 13 && email.substr(email.size() - 13) == "@ensia.edu.dz";
    bool validNHSM  = email.size() > 12 && email.substr(email.size() - 12) == "@nhsm.edu.dz";

    if (!validENSIA && !validNHSM) {
        std::cout << "Invalid email. Must end with @ensia.edu.dz or @nhsm.edu.dz\n";
        return false;
    }

    studentEmail = email;
    return true;
}

bool Student::setStudentPassword(std::string password) {
    if (password.size() < 8) {
        std::cout << "Password must be at least 8 characters.\n";
        return false;
    }

    bool hasUpper  = false;
    bool hasDigit  = false;

    for (char c : password) {
        if (std::isupper(c)) hasUpper = true;
        if (std::isdigit(c)) hasDigit = true;
    }

    if (!hasUpper) {
        std::cout << "Password must contain at least one capital letter.\n";
        return false;
    }
    if (!hasDigit) {
        std::cout << "Password must contain at least one number.\n";
        return false;
    }

    studentPassword = password;
    std::cout << " Password changed successfully! Thank you.\n";
    return true;
}

void Student::displayInfo() const {
    std::cout << "Name        : " << getfirstName() << " " << getfamilyName() << "\n"
              << "ID          : " << studentID << "\n"
              << "University  : " << studentUniversity << "\n"
              << "Dorm        : " << studentDorm << "\n"
              << "Status      : " << status << "\n"
              << "Year        : " << yearOfStudy << "\n"
              << "Age         : " << getAge() << "\n"
              << "Email       : " << (studentEmail.empty() ? "not set" : studentEmail) << "\n";
    Time* currentTime = new Time();
    std::cout << "Displayed on :" << currentTime->toFullString();
    delete currentTime;
}
