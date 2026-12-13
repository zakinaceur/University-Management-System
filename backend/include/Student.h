#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"

class Student final : public Person
{
public:
    Student();
    Student(long long studentId,
            std::string firstName,
            std::string familyName,
            const BirthDate &birthDate,
            std::string gender,
            std::string nationality,
            std::string universityName,
            int academicYear,
            std::string email = "");

    static bool isValidAcademicYear(int year);
    static bool isValidEmail(const std::string &email);

    long long getStudentId() const;
    std::string getUniversityName() const;
    int getAcademicYear() const;
    int getYearJoined() const;
    std::string getEmail() const;
    int getDormitoryId() const;
    std::string getBlockName() const;
    std::string getRoomNumber() const;
    bool isAssigned() const;
    std::string getStatus() const;

    void setUniversityName(const std::string &universityName);
    bool setAcademicYear(int year);
    bool setEmail(const std::string &email);
    void setYearJoined(int year);
    void setAssignment(int dormitoryId, const std::string &blockName,
                       const std::string &roomNumber);
    void clearAssignment();
    // Bed number inside the room (from 1), 0 when unassigned.
    int getBed() const;
    void setBed(int bed);
    // Written as DD/MM/YYYY, empty when unassigned.
    std::string getCheckInDate() const;
    void setCheckInDate(const std::string &date);

    std::string getRole() const override;
    void displayInfo() const override;

    nlohmann::json toJson() const override;
    void fromJson(const nlohmann::json &data) override;

private:
    long long m_studentId;
    std::string m_universityName;
    int m_academicYear;
    int m_yearJoined;
    std::string m_email;
    int m_dormitoryId;
    std::string m_blockName;
    std::string m_roomNumber;
    int m_bed = 0;
    std::string m_checkInDate;
};

#endif // STUDENT_H
