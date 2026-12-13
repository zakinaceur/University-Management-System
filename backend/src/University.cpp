#include "University.h"
#include "timeutil.h"
#include <algorithm>

University::University()
    : m_name("University")
{
}

University::University(std::string name)
    : m_name(std::move(name))
{
}

std::string University::getName() const { return m_name; }
void University::setName(const std::string &name) { m_name = name; }

long long University::generateStudentId() const
{
    const long long year = Time::now().getYear();
    const auto stored = m_lastSequence.find(year);
    int maxSequence = stored == m_lastSequence.end() ? 0 : stored->second;

    for (const auto &student : m_students) {
        const long long id = student.getStudentId();
        if (id / 100000 == year) {
            maxSequence = std::max(maxSequence, static_cast<int>(id % 100000));
        }
    }

    return year * 100000 + (maxSequence + 1);
}

long long University::addStudent(const std::string &firstName, const std::string &familyName,
                                 const BirthDate &birthDate, const std::string &gender,
                                 const std::string &nationality, int academicYear,
                                 const std::string &email)
{
    if (firstName.empty() || familyName.empty()) {
        return -1;
    }
    if (!birthDate.isValid()) {
        return -1;
    }
    if (!Student::isValidAcademicYear(academicYear)) {
        return -1;
    }
    if (!email.empty() && !Student::isValidEmail(email)) {
        return -1;
    }

    const long long id = generateStudentId();
    m_students.emplace_back(id, firstName, familyName, birthDate, gender,
                            nationality, m_name, academicYear, email);
    rememberId(id);
    return id;
}

bool University::addStudent(const Student &student)
{
    if (student.getStudentId() <= 0 || findStudent(student.getStudentId())) {
        return false;
    }
    if (student.getFirstName().empty() || student.getFamilyName().empty()) {
        return false;
    }
    if (!student.getBirthDate().isValid() || !Student::isValidAcademicYear(student.getAcademicYear())) {
        return false;
    }
    if (!student.getEmail().empty() && !Student::isValidEmail(student.getEmail())) {
        return false;
    }
    m_students.push_back(student);
    rememberId(student.getStudentId());
    return true;
}

void University::rememberId(long long studentId)
{
    int &last = m_lastSequence[studentId / 100000];
    last = std::max(last, static_cast<int>(studentId % 100000));
}

int University::lowestFreeBed(const Room &room, long long studentId) const
{
    for (int bed = 1; bed <= room.getCapacity(); ++bed) {
        bool taken = false;
        for (const long long occupantId : room.getOccupantIds()) {
            const Student *occupant = findStudent(occupantId);
            if (occupantId != studentId && occupant && occupant->getBed() == bed) {
                taken = true;
                break;
            }
        }
        if (!taken) {
            return bed;
        }
    }
    return 0;
}

bool University::renameBlock(int dormitoryId, const std::string &oldName,
                             const std::string &newName)
{
    Dormitory *dormitory = findDormitory(dormitoryId);
    if (!dormitory || newName.empty() || dormitory->findBlock(newName)) {
        return false;
    }
    Block *block = dormitory->findBlock(oldName);
    if (!block) {
        return false;
    }
    block->setName(newName);
    for (auto &student : m_students) {
        if (student.getDormitoryId() == dormitoryId && student.getBlockName() == oldName) {
            student.setAssignment(dormitoryId, newName, student.getRoomNumber());
        }
    }
    return true;
}

void University::addActivity(const std::string &text, long long time)
{
    m_activities.insert(m_activities.begin(), Activity{time, text});
    if (m_activities.size() > 50) {
        m_activities.resize(50);
    }
}

const std::vector<Activity> &University::getActivities() const { return m_activities; }

void University::setMealsServed(const std::string &date, const std::array<int, 3> &served)
{
    m_mealHistory[date] = served;
}

const University::MealHistory &University::getMealHistory() const { return m_mealHistory; }

bool University::removeStudent(long long studentId)
{
    removeStudentFromRoom(studentId);

    const auto it = std::find_if(m_students.begin(), m_students.end(),
                                 [studentId](const Student &student) {
                                     return student.getStudentId() == studentId;
                                 });
    if (it == m_students.end()) {
        return false;
    }
    m_students.erase(it);
    return true;
}

Student *University::findStudent(long long studentId)
{
    for (auto &student : m_students) {
        if (student.getStudentId() == studentId) {
            return &student;
        }
    }
    return nullptr;
}

const Student *University::findStudent(long long studentId) const
{
    for (const auto &student : m_students) {
        if (student.getStudentId() == studentId) {
            return &student;
        }
    }
    return nullptr;
}

const std::vector<Student> &University::getStudents() const { return m_students; }

bool University::addEmployee(const Employee &employee)
{
    if (employee.getEmployeeId() <= 0 || findEmployee(employee.getEmployeeId())) {
        return false;
    }
    m_employees.push_back(employee);
    return true;
}

bool University::removeEmployee(long long employeeId)
{
    const auto it = std::find_if(m_employees.begin(), m_employees.end(),
                                 [employeeId](const Employee &employee) {
                                     return employee.getEmployeeId() == employeeId;
                                 });
    if (it == m_employees.end()) {
        return false;
    }
    m_employees.erase(it);
    return true;
}

Employee *University::findEmployee(long long employeeId)
{
    for (auto &employee : m_employees) {
        if (employee.getEmployeeId() == employeeId) {
            return &employee;
        }
    }
    return nullptr;
}

const std::vector<Employee> &University::getEmployees() const { return m_employees; }

bool University::addDormitory(const Dormitory &dormitory)
{
    if (dormitory.getId() <= 0 || dormitory.getName().empty()
        || findDormitory(dormitory.getId())) {
        return false;
    }
    for (const auto &existing : m_dormitories) {
        if (existing.getName() == dormitory.getName()) {
            return false;
        }
    }
    m_dormitories.push_back(dormitory);
    return true;
}

bool University::removeDormitory(int dormitoryId)
{
    const auto it = std::find_if(m_dormitories.begin(), m_dormitories.end(),
                                 [dormitoryId](const Dormitory &dormitory) {
                                     return dormitory.getId() == dormitoryId;
                                 });
    if (it == m_dormitories.end()) {
        return false;
    }

    // Students living in the dormitory lose their assignment, and employees
    // working there are no longer attached to a dormitory.
    for (auto &student : m_students) {
        if (student.getDormitoryId() == dormitoryId) {
            student.clearAssignment();
        }
    }
    for (auto &employee : m_employees) {
        if (employee.getDormitoryId() == dormitoryId) {
            employee.setDormitoryId(-1);
        }
    }

    m_dormitories.erase(it);
    return true;
}

Dormitory *University::findDormitory(int dormitoryId)
{
    for (auto &dormitory : m_dormitories) {
        if (dormitory.getId() == dormitoryId) {
            return &dormitory;
        }
    }
    return nullptr;
}

const Dormitory *University::findDormitory(int dormitoryId) const
{
    for (const auto &dormitory : m_dormitories) {
        if (dormitory.getId() == dormitoryId) {
            return &dormitory;
        }
    }
    return nullptr;
}

const std::vector<Dormitory> &University::getDormitories() const { return m_dormitories; }

bool University::assignStudentToRoom(long long studentId, int dormitoryId,
                                     const std::string &blockName, const std::string &roomNumber)
{
    Student *student = findStudent(studentId);
    Dormitory *dormitory = findDormitory(dormitoryId);
    if (!student || !dormitory) {
        return false;
    }

    const Room *target = dormitory->findRoom(blockName, roomNumber);
    if (!target) {
        return false;
    }

    // Check capacity before touching the old room, so a failure leaves the
    // student exactly where they were.
    const bool alreadyThere = student->getDormitoryId() == dormitoryId
        && student->getBlockName() == blockName && target->hasOccupant(studentId);
    if (!alreadyThere && (target->isFull() || target->isUnderMaintenance())) {
        return false;
    }

    if (!dormitory->assignStudentToRoom(studentId, blockName, roomNumber)) {
        return false;
    }

    // Remove from the previous room when moving across dormitories.
    if (student->getDormitoryId() >= 0 && student->getDormitoryId() != dormitoryId) {
        if (Dormitory *oldDormitory = findDormitory(student->getDormitoryId())) {
            oldDormitory->removeStudentFromRoom(studentId);
        }
    }

    student->setAssignment(dormitoryId, blockName, roomNumber);
    if (!alreadyThere) {
        const Room *room = dormitory->findRoom(blockName, roomNumber);
        student->setBed(lowestFreeBed(*room, studentId));
        student->setCheckInDate(Time::now().toDateString());
    }
    return true;
}

bool University::removeStudentFromRoom(long long studentId)
{
    Student *student = findStudent(studentId);
    if (!student || !student->isAssigned()) {
        return false;
    }

    Dormitory *dormitory = findDormitory(student->getDormitoryId());
    if (!dormitory) {
        student->clearAssignment();
        return false;
    }

    const bool removed = dormitory->removeStudentFromRoom(studentId);
    student->clearAssignment();
    return removed;
}

int University::getStudentCount() const { return static_cast<int>(m_students.size()); }
int University::getEmployeeCount() const { return static_cast<int>(m_employees.size()); }
int University::getDormitoryCount() const { return static_cast<int>(m_dormitories.size()); }

int University::getTotalCapacity() const
{
    int total = 0;
    for (const auto &dormitory : m_dormitories) {
        total += dormitory.getTotalCapacity();
    }
    return total;
}

int University::getOccupiedBeds() const
{
    int total = 0;
    for (const auto &dormitory : m_dormitories) {
        total += dormitory.getOccupiedBeds();
    }
    return total;
}

int University::getAvailableBeds() const
{
    int total = 0;
    for (const auto &dormitory : m_dormitories) {
        total += dormitory.getAvailableBeds();
    }
    return total;
}

double University::getOccupancyRate() const
{
    const int capacity = getTotalCapacity();
    if (capacity <= 0) {
        return 0.0;
    }
    return static_cast<double>(getOccupiedBeds()) / static_cast<double>(capacity);
}

std::vector<Student *> University::getUnassignedStudents()
{
    std::vector<Student *> result;
    for (auto &student : m_students) {
        if (!student.isAssigned()) {
            result.push_back(&student);
        }
    }
    return result;
}

nlohmann::json University::toJson() const
{
    nlohmann::json students = nlohmann::json::array();
    for (const auto &student : m_students) {
        students.push_back(student.toJson());
    }

    nlohmann::json employees = nlohmann::json::array();
    for (const auto &employee : m_employees) {
        employees.push_back(employee.toJson());
    }

    nlohmann::json dormitories = nlohmann::json::array();
    for (const auto &dormitory : m_dormitories) {
        dormitories.push_back(dormitory.toJson());
    }

    nlohmann::json data;
    data["name"] = m_name;
    data["students"] = students;
    data["employees"] = employees;
    data["dormitories"] = dormitories;

    nlohmann::json sequences = nlohmann::json::object();
    for (const auto &entry : m_lastSequence) {
        sequences[std::to_string(entry.first)] = entry.second;
    }
    data["studentSequences"] = sequences;

    nlohmann::json activities = nlohmann::json::array();
    for (const auto &activity : m_activities) {
        activities.push_back({{"time", activity.time}, {"text", activity.text}});
    }
    data["activities"] = activities;
    data["mealHistory"] = m_mealHistory;
    return data;
}

void University::fromJson(const nlohmann::json &data)
{
    m_name = data.value("name", "University");
    m_students.clear();
    m_employees.clear();
    m_dormitories.clear();
    m_lastSequence.clear();
    m_activities.clear();
    m_mealHistory.clear();

    if (data.contains("studentSequences") && data["studentSequences"].is_object()) {
        for (const auto &entry : data["studentSequences"].items()) {
            m_lastSequence[std::stoll(entry.key())] = entry.value().get<int>();
        }
    }
    if (data.contains("activities") && data["activities"].is_array()) {
        for (const auto &item : data["activities"]) {
            m_activities.push_back({item.value("time", 0LL), item.value("text", "")});
        }
    }
    if (data.contains("mealHistory") && data["mealHistory"].is_object()) {
        m_mealHistory = data["mealHistory"].get<MealHistory>();
    }

    if (data.contains("students") && data["students"].is_array()) {
        for (const auto &studentData : data["students"]) {
            if (!studentData.is_object()) {
                continue;
            }
            Student student;
            student.fromJson(studentData);
            if (student.getStudentId() <= 0 || findStudent(student.getStudentId())) {
                continue;
            }
            m_students.push_back(student);
            rememberId(student.getStudentId());
        }
    }

    if (data.contains("employees") && data["employees"].is_array()) {
        for (const auto &employeeData : data["employees"]) {
            if (!employeeData.is_object()) {
                continue;
            }
            Employee employee;
            employee.fromJson(employeeData);
            if (employee.getEmployeeId() <= 0 || findEmployee(employee.getEmployeeId())) {
                continue;
            }
            m_employees.push_back(employee);
        }
    }

    if (data.contains("dormitories") && data["dormitories"].is_array()) {
        for (const auto &dormitoryData : data["dormitories"]) {
            if (!dormitoryData.is_object()) {
                continue;
            }
            Dormitory dormitory;
            dormitory.fromJson(dormitoryData);
            if (dormitory.getId() <= 0 || dormitory.getName().empty()
                || findDormitory(dormitory.getId())) {
                continue;
            }
            m_dormitories.push_back(dormitory);
        }
    }

    // Students and rooms each store the assignment. After a manual edit they can
    // disagree, so the rooms are rebuilt from the students, respecting capacity.
    rebuildAssignments();
}

void University::rebuildAssignments()
{
    struct Assignment {
        long long studentId;
        int dormitoryId;
        std::string blockName;
        std::string roomNumber;
    };

    std::vector<Assignment> assignments;
    for (const auto &student : m_students) {
        if (!student.isAssigned()) {
            continue;
        }
        assignments.push_back({student.getStudentId(), student.getDormitoryId(),
                               student.getBlockName(), student.getRoomNumber()});
    }

    for (auto &dormitory : m_dormitories) {
        for (auto &block : dormitory.getBlocks()) {
            for (auto &room : block.getRooms()) {
                room.clearOccupants();
            }
        }
    }

    for (const auto &assignment : assignments) {
        Student *student = findStudent(assignment.studentId);
        if (!student) {
            continue;
        }

        Dormitory *dormitory = findDormitory(assignment.dormitoryId);
        Room *room = dormitory ? dormitory->findRoom(assignment.blockName, assignment.roomNumber)
                               : nullptr;

        if (!room || room->isFull()) {
            student->clearAssignment();
            continue;
        }

        const int bed = student->getBed();
        const bool bedUnusable = bed < 1 || bed > room->getCapacity();
        if (!room->addOccupant(assignment.studentId)) {
            student->clearAssignment();
            continue;
        }
        if (bedUnusable) {
            student->setBed(lowestFreeBed(*room, assignment.studentId));
        }
    }
}
