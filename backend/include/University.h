#ifndef UNIVERSITY_H
#define UNIVERSITY_H

#include <string>
#include <vector>
#include "Dormitory.h"
#include "Employee.h"
#include "Student.h"
#include "json.hpp"

class University
{
public:
    University();
    explicit University(std::string name);

    std::string getName() const;
    void setName(const std::string &name);

    // Creates a student with a generated ID. Returns the new ID, or -1 on
    // invalid data.
    long long addStudent(const std::string &firstName, const std::string &familyName,
                         const BirthDate &birthDate, const std::string &gender,
                         const std::string &nationality, int academicYear,
                         const std::string &email = "");
    bool addStudent(const Student &student);
    bool removeStudent(long long studentId);
    Student *findStudent(long long studentId);
    const Student *findStudent(long long studentId) const;
    const std::vector<Student> &getStudents() const;

    bool addEmployee(const Employee &employee);
    bool removeEmployee(long long employeeId);
    Employee *findEmployee(long long employeeId);
    const std::vector<Employee> &getEmployees() const;

    bool addDormitory(const Dormitory &dormitory);
    bool removeDormitory(int dormitoryId);
    Dormitory *findDormitory(int dormitoryId);
    const Dormitory *findDormitory(int dormitoryId) const;
    const std::vector<Dormitory> &getDormitories() const;

    bool assignStudentToRoom(long long studentId, int dormitoryId,
                             const std::string &blockName, const std::string &roomNumber);
    bool removeStudentFromRoom(long long studentId);

    int getStudentCount() const;
    int getEmployeeCount() const;
    int getDormitoryCount() const;
    int getTotalCapacity() const;
    int getOccupiedBeds() const;
    int getAvailableBeds() const;
    double getOccupancyRate() const;
    std::vector<Student *> getUnassignedStudents();

    nlohmann::json toJson() const;
    void fromJson(const nlohmann::json &data);

private:
    long long generateStudentId() const;
    void rebuildAssignments();

    std::string m_name;
    std::vector<Student> m_students;
    std::vector<Employee> m_employees;
    std::vector<Dormitory> m_dormitories;
};

#endif // UNIVERSITY_H
