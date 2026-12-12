#include "Person.h"
#include "timeutil.h"
Person::Person()
    : firstName("Uknown"), familyName("Uknown"), birthDate({1, 1, 2000}), gender("Uknown"), nationality("Uknown") {}

Person::Person(std::string first, std::string family, BirthDate birthDate , std::string sex , std::string nation)
    : firstName(first), familyName(family), birthDate(birthDate), gender(sex), nationality(nation) {}

Person::~Person() {}

std::string Person::getfirstName()   const { return firstName;       }
std::string Person::getfamilyName()  const { return familyName;      }
std::string Person::getGender()      const { return gender;          }
std::string Person::getNationality() const { return nationality;     }
int Person::getAge() const { return birthDate.age(); }

void Person::setfirstName(std::string first)     { firstName   = first;  }
void Person::setfamilyName(std::string family)   { familyName  = family; }
void Person::setGender(std::string sex)          { gender      = sex;    }
void Person::setNationality(std::string nation)  { nationality = nation; }
void Person::setDateOfBirth(int day, int month, int year)
{
    birthDate.day   = day;
    birthDate.month = month;
    birthDate.year  = year;
}
