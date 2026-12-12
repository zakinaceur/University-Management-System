#ifndef EMPLOYEE_H
#define EMPLOYEE_H
#include "Person.h"
#include <string>
class Employee final : public Person
{
public:
    Employee(std::string ,std::string ,long long ,int ,int , std::string);
    virtual void displayInfo() const override;
private:
    int employeeID;
    int employeeDorms;
    std::string employeeRole;
};
#endif // EMPLOYEE_H
