#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include "Person.h"

class Employee final : public Person
{
public:
    Employee();
    Employee(long long employeeId,
             std::string firstName,
             std::string familyName,
             const BirthDate &birthDate,
             std::string gender,
             std::string nationality,
             int dormitoryId,
             std::string employeeRole);

    long long getEmployeeId() const;
    int getDormitoryId() const;
    std::string getEmployeeRole() const;

    void setDormitoryId(int dormitoryId);
    void setEmployeeRole(const std::string &employeeRole);

    std::string getRole() const override;
    void displayInfo() const override;

    nlohmann::json toJson() const override;
    void fromJson(const nlohmann::json &data) override;

private:
    long long m_employeeId;
    int m_dormitoryId;
    std::string m_employeeRole;
};

#endif // EMPLOYEE_H
