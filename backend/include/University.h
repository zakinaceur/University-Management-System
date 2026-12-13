#ifndef UNIVERSITY_H
#define UNIVERSITY_H

#include <array>
#include <map>
#include <string>
#include <vector>
#include "Dormitory.h"
#include "Employee.h"
#include "Student.h"
#include "json.hpp"

// One line of the recent-activity feed.
struct Activity {
    long long time = 0; // seconds since the epoch
    std::string text;
};

class University
{
public:
    // Meals served per day ("yyyy-MM-dd"): breakfast, lunch, dinner.
    using MealHistory = std::map<std::string, std::array<int, 3>>;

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
    // Renames a block and keeps the students who live in it attached.
    bool renameBlock(int dormitoryId, const std::string &oldName, const std::string &newName);

    void addActivity(const std::string &text, long long time);
    const std::vector<Activity> &getActivities() const; // newest first

    void setMealsServed(const std::string &date, const std::array<int, 3> &served);
    const MealHistory &getMealHistory() const;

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
    int lowestFreeBed(const Room &room, long long studentId) const;
    void rememberId(long long studentId);

    std::map<long long, int> m_lastSequence; // highest ID sequence used per year
    std::vector<Activity> m_activities;
    MealHistory m_mealHistory;

    std::string m_name;
    std::vector<Student> m_students;
    std::vector<Employee> m_employees;
    std::vector<Dormitory> m_dormitories;
};

#endif // UNIVERSITY_H
