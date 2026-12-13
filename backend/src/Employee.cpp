#include "Employee.h"
#include <iostream>

Employee::Employee()
    : Person(),
      m_employeeId(0),
      m_dormitoryId(-1),
      m_employeeRole("Staff")
{
}

Employee::Employee(long long employeeId,
                   std::string firstName,
                   std::string familyName,
                   const BirthDate &birthDate,
                   std::string gender,
                   std::string nationality,
                   int dormitoryId,
                   std::string employeeRole)
    : Person(std::move(firstName), std::move(familyName), birthDate,
             std::move(gender), std::move(nationality)),
      m_employeeId(employeeId),
      m_dormitoryId(dormitoryId),
      m_employeeRole(std::move(employeeRole))
{
}

long long Employee::getEmployeeId() const { return m_employeeId; }
int Employee::getDormitoryId() const { return m_dormitoryId; }
std::string Employee::getEmployeeRole() const { return m_employeeRole; }

void Employee::setDormitoryId(int dormitoryId) { m_dormitoryId = dormitoryId; }
void Employee::setEmployeeRole(const std::string &employeeRole) { m_employeeRole = employeeRole; }

std::string Employee::getRole() const { return "Employee"; }

void Employee::displayInfo() const
{
    std::cout << "Employee\n"
              << "  Name        : " << getFullName() << "\n"
              << "  Employee ID : " << m_employeeId << "\n"
              << "  Job         : " << m_employeeRole << "\n"
              << "  Dormitory   : " << m_dormitoryId << "\n";
}

nlohmann::json Employee::toJson() const
{
    nlohmann::json data = Person::toJson();
    data["employeeId"] = m_employeeId;
    data["dormitoryId"] = m_dormitoryId;
    data["employeeRole"] = m_employeeRole;
    return data;
}

void Employee::fromJson(const nlohmann::json &data)
{
    Person::fromJson(data);
    m_employeeId = data.value("employeeId", 0LL);
    m_dormitoryId = data.value("dormitoryId", -1);
    m_employeeRole = data.value("employeeRole", "Staff");
}
