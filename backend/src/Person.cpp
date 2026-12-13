#include "Person.h"
#include "timeutil.h"

namespace
{
bool isLeapYear(int year)
{
    return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
}

int daysInMonth(int month, int year)
{
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) {
        return 29;
    }
    return days[month - 1];
}
}

bool BirthDate::isValid() const
{
    if (year < 1900 || month < 1 || month > 12 || day < 1) {
        return false;
    }
    if (day > daysInMonth(month, year)) {
        return false;
    }

    const Time now = Time::now();
    if (year > now.getYear()) {
        return false;
    }
    if (year == now.getYear()
        && (month > now.getMonth() || (month == now.getMonth() && day > now.getDay()))) {
        return false;
    }
    return true;
}

std::string BirthDate::toString() const
{
    auto pad = [](int value) {
        return std::string(value < 10 ? "0" : "") + std::to_string(value);
    };
    return pad(day) + "/" + pad(month) + "/" + std::to_string(year);
}

int BirthDate::age() const
{
    Time now;
    int result = now.getYear() - year;
    if (now.getMonth() < month ||
        (now.getMonth() == month && now.getDay() < day)) {
        --result;
    }
    return result < 0 ? 0 : result;
}

Person::Person()
    : m_firstName("Unknown"),
      m_familyName("Unknown"),
      m_birthDate{1, 1, 2000},
      m_gender("Unknown"),
      m_nationality("Unknown")
{
}

Person::Person(std::string firstName, std::string familyName,
               const BirthDate &birthDate, std::string gender,
               std::string nationality)
    : m_firstName(std::move(firstName)),
      m_familyName(std::move(familyName)),
      m_birthDate(birthDate),
      m_gender(std::move(gender)),
      m_nationality(std::move(nationality))
{
}

Person::~Person() = default;

std::string Person::getFirstName() const { return m_firstName; }
std::string Person::getFamilyName() const { return m_familyName; }

std::string Person::getFullName() const
{
    if (m_firstName.empty()) {
        return m_familyName;
    }
    if (m_familyName.empty()) {
        return m_firstName;
    }
    return m_firstName + " " + m_familyName;
}

BirthDate Person::getBirthDate() const { return m_birthDate; }
std::string Person::getBirthDateString() const { return m_birthDate.toString(); }
int Person::getAge() const { return m_birthDate.age(); }
std::string Person::getGender() const { return m_gender; }
std::string Person::getNationality() const { return m_nationality; }

void Person::setFirstName(const std::string &firstName) { m_firstName = firstName; }
void Person::setFamilyName(const std::string &familyName) { m_familyName = familyName; }
void Person::setBirthDate(const BirthDate &birthDate) { m_birthDate = birthDate; }

void Person::setBirthDate(int day, int month, int year)
{
    m_birthDate.day = day;
    m_birthDate.month = month;
    m_birthDate.year = year;
}

void Person::setGender(const std::string &gender) { m_gender = gender; }
void Person::setNationality(const std::string &nationality) { m_nationality = nationality; }

nlohmann::json Person::toJson() const
{
    nlohmann::json data;
    data["firstName"] = m_firstName;
    data["familyName"] = m_familyName;
    data["birthDate"] = {
        {"day", m_birthDate.day},
        {"month", m_birthDate.month},
        {"year", m_birthDate.year}
    };
    data["gender"] = m_gender;
    data["nationality"] = m_nationality;
    return data;
}

void Person::fromJson(const nlohmann::json &data)
{
    m_firstName = data.value("firstName", "Unknown");
    m_familyName = data.value("familyName", "Unknown");

    if (data.contains("birthDate") && data["birthDate"].is_object()) {
        const auto &birth = data["birthDate"];
        m_birthDate.day = birth.value("day", 1);
        m_birthDate.month = birth.value("month", 1);
        m_birthDate.year = birth.value("year", 2000);
    }

    m_gender = data.value("gender", "Unknown");
    m_nationality = data.value("nationality", "Unknown");
}
