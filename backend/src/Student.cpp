#include "Student.h"
#include "timeutil.h"
#include <iostream>

Student::Student()
    : Person(),
      m_studentId(0),
      m_academicYear(1),
      m_yearJoined(0),
      m_dormitoryId(-1)
{
}

Student::Student(long long studentId,
                 std::string firstName,
                 std::string familyName,
                 const BirthDate &birthDate,
                 std::string gender,
                 std::string nationality,
                 std::string universityName,
                 int academicYear,
                 std::string email)
    : Person(std::move(firstName), std::move(familyName), birthDate,
             std::move(gender), std::move(nationality)),
      m_studentId(studentId),
      m_universityName(std::move(universityName)),
      m_academicYear(isValidAcademicYear(academicYear) ? academicYear : 1),
      m_yearJoined(Time::now().getYear()),
      m_email(std::move(email)),
      m_dormitoryId(-1)
{
}

bool Student::isValidAcademicYear(int year)
{
    return year >= 1 && year <= 5;
}

bool Student::isValidEmail(const std::string &email)
{
    if (email.empty()) {
        return false;
    }

    const std::size_t at = email.find('@');
    if (at == std::string::npos || at == 0 || at + 1 >= email.size()) {
        return false;
    }

    const std::size_t dot = email.find('.', at);
    return dot != std::string::npos && dot + 1 < email.size();
}

long long Student::getStudentId() const { return m_studentId; }
std::string Student::getUniversityName() const { return m_universityName; }
int Student::getAcademicYear() const { return m_academicYear; }
int Student::getYearJoined() const { return m_yearJoined; }
std::string Student::getEmail() const { return m_email; }
int Student::getDormitoryId() const { return m_dormitoryId; }
std::string Student::getBlockName() const { return m_blockName; }
std::string Student::getRoomNumber() const { return m_roomNumber; }

bool Student::isAssigned() const
{
    return m_dormitoryId >= 0 && !m_roomNumber.empty();
}

std::string Student::getStatus() const
{
    if (!isAssigned()) {
        return "Not assigned";
    }
    return "Assigned to room " + m_roomNumber;
}

void Student::setUniversityName(const std::string &universityName)
{
    m_universityName = universityName;
}

bool Student::setAcademicYear(int year)
{
    if (!isValidAcademicYear(year)) {
        return false;
    }
    m_academicYear = year;
    return true;
}

bool Student::setEmail(const std::string &email)
{
    if (!email.empty() && !isValidEmail(email)) {
        return false;
    }
    m_email = email;
    return true;
}

void Student::setYearJoined(int year) { m_yearJoined = year; }

void Student::setAssignment(int dormitoryId, const std::string &blockName,
                            const std::string &roomNumber)
{
    m_dormitoryId = dormitoryId;
    m_blockName = blockName;
    m_roomNumber = roomNumber;
}

void Student::clearAssignment()
{
    m_dormitoryId = -1;
    m_blockName.clear();
    m_roomNumber.clear();
    m_bed = 0;
    m_checkInDate.clear();
}

int Student::getBed() const { return m_bed; }
void Student::setBed(int bed) { m_bed = bed; }
std::string Student::getCheckInDate() const { return m_checkInDate; }
void Student::setCheckInDate(const std::string &date) { m_checkInDate = date; }

std::string Student::getRole() const { return "Student"; }

void Student::displayInfo() const
{
    std::cout << "Student\n"
              << "  Name       : " << getFullName() << "\n"
              << "  Student ID : " << m_studentId << "\n"
              << "  University : " << (m_universityName.empty() ? "-" : m_universityName) << "\n"
              << "  Year       : " << m_academicYear << "\n"
              << "  Age        : " << getAge() << "\n"
              << "  Email      : " << (m_email.empty() ? "-" : m_email) << "\n"
              << "  Status     : " << getStatus() << "\n";
}

nlohmann::json Student::toJson() const
{
    nlohmann::json data = Person::toJson();
    data["studentId"] = m_studentId;
    data["universityName"] = m_universityName;
    data["academicYear"] = m_academicYear;
    data["yearJoined"] = m_yearJoined;
    data["email"] = m_email;
    data["dormitoryId"] = m_dormitoryId;
    data["blockName"] = m_blockName;
    data["roomNumber"] = m_roomNumber;
    data["bed"] = m_bed;
    data["checkInDate"] = m_checkInDate;
    return data;
}

void Student::fromJson(const nlohmann::json &data)
{
    Person::fromJson(data);
    m_studentId = data.value("studentId", 0LL);
    m_universityName = data.value("universityName", "");
    m_academicYear = data.value("academicYear", 1);
    m_yearJoined = data.value("yearJoined", 0);
    m_email = data.value("email", "");
    m_dormitoryId = data.value("dormitoryId", -1);
    m_blockName = data.value("blockName", "");
    m_roomNumber = data.value("roomNumber", "");
    m_bed = data.value("bed", 0);
    m_checkInDate = data.value("checkInDate", "");
}
