#include "services/DataService.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QStandardPaths>

#include <algorithm>

#include "DataManager.h"
#include "services/SeedData.h"

namespace
{
std::string str(const QString &text) { return text.toStdString(); }
QString qs(const std::string &text) { return QString::fromStdString(text); }

// The activity log keeps the English sentence and its values apart, so it can
// be shown in any language later.
const QChar Separator(0x1F);
QString note(const char *sentence, const QStringList &values)
{
    return (QStringList{QString::fromUtf8(sentence)} + values).join(Separator);
}

// Messages the Qt-free backend can return, listed so they can be translated.
[[maybe_unused]] const char *const BackendMessages[] = {
    QT_TRANSLATE_NOOP("Backend", "Full name is required."),
    QT_TRANSLATE_NOOP("Backend", "Full name is too short."),
    QT_TRANSLATE_NOOP("Backend", "Full name is too long (80 characters maximum)."),
    QT_TRANSLATE_NOOP("Backend", "Full name can only contain letters, spaces, ' - and ."),
    QT_TRANSLATE_NOOP("Backend", "Full name must contain at least two letters."),
    QT_TRANSLATE_NOOP("Backend", "Email is required."),
    QT_TRANSLATE_NOOP("Backend", "Email is too long (254 characters maximum)."),
    QT_TRANSLATE_NOOP("Backend", "Email must contain '@'."),
    QT_TRANSLATE_NOOP("Backend", "Email must contain a single '@'."),
    QT_TRANSLATE_NOOP("Backend", "Email must have a name and a domain, like name@ensia.edu.dz"),
    QT_TRANSLATE_NOOP("Backend", "The part before '@' is too long (64 characters maximum)."),
    QT_TRANSLATE_NOOP("Backend", "Email cannot start or end with a dot, or contain two dots in a row."),
    QT_TRANSLATE_NOOP("Backend", "Email contains an invalid character."),
    QT_TRANSLATE_NOOP("Backend", "Email domain cannot start or end with a dot, or contain two dots in a row."),
    QT_TRANSLATE_NOOP("Backend", "Email domain must contain a dot, like ensia.edu.dz"),
    QT_TRANSLATE_NOOP("Backend", "The end of the email domain is invalid."),
    QT_TRANSLATE_NOOP("Backend", "The end of the email domain must be letters only."),
    QT_TRANSLATE_NOOP("Backend", "Email domain contains an invalid character."),
    QT_TRANSLATE_NOOP("Backend", "Each part of the email domain must be a valid word."),
    QT_TRANSLATE_NOOP("Backend", "An account with this email already exists."),
    QT_TRANSLATE_NOOP("Backend", "Password is required."),
    QT_TRANSLATE_NOOP("Backend", "Use at least 8 characters."),
    QT_TRANSLATE_NOOP("Backend", "Use at most 128 characters."),
    QT_TRANSLATE_NOOP("Backend", "Add at least one uppercase letter."),
    QT_TRANSLATE_NOOP("Backend", "Add at least one lowercase letter."),
    QT_TRANSLATE_NOOP("Backend", "Add at least one digit."),
};
}

DataService::DataService(const QString &filePath, QObject *parent)
    : QObject(parent)
    , m_path(filePath)
    , m_university("ENSIA")
{
}

QString DataService::defaultFilePath()
{
    const QString folder = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir(folder).filePath(QStringLiteral("unidorms_data.json"));
}

DataService::LoadResult DataService::load()
{
    QFile file(m_path);
    if (!file.exists()) {
        m_accounts.ensureDefaultAdmin();
        seed::fill(m_university, QDate::currentDate());
        save();
        return LoadResult::Created;
    }
    if (file.open(QIODevice::ReadOnly)
        && DataManager::deserialize(file.readAll().toStdString(), m_university, m_accounts)) {
        return LoadResult::Loaded;
    }
    // Keep the unreadable file exactly as it is, and never write over it.
    m_readOnly = true;
    m_university = University("ENSIA");
    m_accounts = AccountManager();
    m_accounts.ensureDefaultAdmin();
    return LoadResult::Corrupt;
}

bool DataService::save()
{
    if (!m_readOnly) {
        QDir().mkpath(QFileInfo(m_path).absolutePath());
        QSaveFile file(m_path);
        if (file.open(QIODevice::WriteOnly)) {
            file.write(QByteArray::fromStdString(
                DataManager::serialize(m_university, m_accounts)));
            if (file.commit()) {
                return true;
            }
        }
    }
    emit notify(tr("Could not save the data file."), true);
    return false;
}

void DataService::commit(const QString &activity)
{
    if (!activity.isEmpty()) {
        m_university.addActivity(str(activity), QDateTime::currentSecsSinceEpoch());
    }
    save();
    emit dataChanged();
}

QString DataService::login(const QString &email, const QString &password)
{
    const Account *account = m_accounts.authenticate(str(email), str(password));
    if (!account) {
        return tr("Incorrect email or password. Please try again.");
    }
    m_userId = account->getId();
    if (!m_readOnly) {
        save();
    }
    return {};
}

QString DataService::signUp(const QString &fullName, const QString &email,
                            const QString &password, const QString &confirmation)
{
    if (m_readOnly) {
        return tr("The data file could not be read, so no account can be saved.");
    }
    if (password != confirmation) {
        return tr("The two passwords do not match.");
    }
    if (m_accounts.addAccount(str(fullName.trimmed()), str(email.trimmed()), str(password)) < 0) {
        return QCoreApplication::translate("Backend",
                                           AccountManager::lastError().c_str());
    }
    return login(email.trimmed(), password);
}

QString DataService::userInitials() const
{
    const Account *account = m_accounts.findAccount(m_userId);
    if (!account || account->getEmail() == AccountManager::defaultAdminEmail()) {
        return QStringLiteral("AD");
    }
    return qs(account->getInitials());
}

QString DataService::displayName(const Student &student)
{
    return qs(student.getFirstName()) + ' ' + qs(student.getFamilyName()).toUpper();
}

QString DataService::activityText(const std::string &stored)
{
    const QStringList parts = qs(stored).split(Separator);
    QString text = QCoreApplication::translate("Activity", parts.first().toUtf8().constData());
    for (qsizetype i = 1; i < parts.size(); ++i) {
        text = text.arg(parts.at(i));
    }
    return text;
}

StudentStatus DataService::status(const Student &student)
{
    if (!student.isAssigned()) {
        return StudentStatus::Unassigned;
    }
    const QDate checkIn = QDate::fromString(qs(student.getCheckInDate()), "dd/MM/yyyy");
    return checkIn > QDate::currentDate() ? StudentStatus::Pending : StudentStatus::Active;
}

RoomState DataService::roomState(const Room &room)
{
    if (room.isUnderMaintenance()) {
        return RoomState::Maintenance;
    }
    if (room.isFull()) {
        return RoomState::Full;
    }
    return room.getAvailableBeds() == 1 ? RoomState::AlmostFull : RoomState::Available;
}

QString DataService::roomStateName(RoomState state)
{
    switch (state) {
    case RoomState::Available:   return tr("Available");
    case RoomState::AlmostFull:  return tr("Almost full");
    case RoomState::Full:        return tr("Full");
    case RoomState::Maintenance: return tr("Maintenance");
    }
    return {};
}

const Student *DataService::student(long long id) const
{
    return m_university.findStudent(id);
}

const Dormitory *DataService::dormitory(int id) const
{
    return m_university.findDormitory(id);
}

const Room *DataService::room(int dormitoryId, const QString &block, const QString &number) const
{
    const Dormitory *found = dormitory(dormitoryId);
    return found ? found->findRoom(str(block), str(number)) : nullptr;
}

QString DataService::dormitoryName(int id) const
{
    const Dormitory *found = dormitory(id);
    return found ? qs(found->getName()) : QString();
}

const Student *DataService::occupantOfBed(const Room &room, int bed) const
{
    for (const long long id : room.getOccupantIds()) {
        const Student *occupant = student(id);
        if (occupant && occupant->getBed() == bed) {
            return occupant;
        }
    }
    return nullptr;
}

BirthDate DataService::toBirthDate(const QString &text)
{
    const QDate date = QDate::fromString(text, "dd/MM/yyyy");
    return BirthDate{date.day(), date.month(), date.year()};
}

QHash<QString, QString> DataService::validate(const StudentInput &input, long long existingId) const
{
    QHash<QString, QString> errors;
    if (input.firstName.trimmed().isEmpty()) {
        errors.insert("firstName", tr("Enter the first name."));
    }
    if (input.familyName.trimmed().isEmpty()) {
        errors.insert("familyName", tr("Enter the family name."));
    }
    if (input.birthDate.isEmpty()) {
        errors.insert("birthDate", tr("Enter the date of birth."));
    } else if (!QDate::fromString(input.birthDate, "dd/MM/yyyy").isValid()) {
        errors.insert("birthDate", tr("This date does not exist."));
    } else if (!toBirthDate(input.birthDate).isValid()) {
        errors.insert("birthDate", tr("Enter a date of birth in the past."));
    }
    if (!Account::isValidEmail(str(input.email))) {
        errors.insert("email", tr("Enter a complete email address."));
    }
    if (input.dormitoryId >= 0) {
        const Room *target = room(input.dormitoryId, input.block, input.room);
        if (!target) {
            errors.insert("room", tr("Select a room."));
        } else if (!target->hasOccupant(existingId)) {
            if (target->isUnderMaintenance()) {
                errors.insert("room", tr("Room %1 is under maintenance.").arg(input.room));
            } else if (target->isFull()) {
                errors.insert("room", tr("Room %1 is full (%2 of %2 beds).")
                                          .arg(input.room).arg(target->getCapacity()));
            }
        }
    }
    return errors;
}

long long DataService::addStudent(const StudentInput &input)
{
    if (!validate(input).isEmpty()) {
        return -1;
    }
    const long long id = m_university.addStudent(
        str(input.firstName.trimmed()), str(input.familyName.trimmed().toUpper()),
        toBirthDate(input.birthDate), str(input.gender), str(input.nationality.trimmed()),
        input.academicYear, str(input.email.trimmed()));
    if (id < 0) {
        return -1;
    }
    m_university.findStudent(id)->setUniversityName(str(input.university));
    if (input.dormitoryId >= 0) {
        m_university.assignStudentToRoom(id, input.dormitoryId, str(input.block), str(input.room));
    }
    commit(note(QT_TRANSLATE_NOOP("Activity", "%1 was added as a student"),
                {displayName(*m_university.findStudent(id))}));
    return id;
}

bool DataService::updateStudent(long long id, const StudentInput &input)
{
    Student *target = m_university.findStudent(id);
    if (!target || !validate(input, id).isEmpty()) {
        return false;
    }
    target->setFirstName(str(input.firstName.trimmed()));
    target->setFamilyName(str(input.familyName.trimmed().toUpper()));
    target->setBirthDate(toBirthDate(input.birthDate));
    target->setGender(str(input.gender));
    target->setNationality(str(input.nationality.trimmed()));
    target->setUniversityName(str(input.university));
    target->setAcademicYear(input.academicYear);
    target->setEmail(str(input.email.trimmed()));
    if (input.dormitoryId >= 0) {
        m_university.assignStudentToRoom(id, input.dormitoryId, str(input.block), str(input.room));
    } else {
        m_university.removeStudentFromRoom(id);
    }
    commit(note(QT_TRANSLATE_NOOP("Activity", "%1 was updated"), {displayName(*target)}));
    return true;
}

bool DataService::deleteStudent(long long id)
{
    const Student *target = student(id);
    if (!target) {
        return false;
    }
    const QString name = displayName(*target);
    m_university.removeStudent(id);
    commit(note(QT_TRANSLATE_NOOP("Activity", "%1 was deleted"), {name}));
    return true;
}

QString DataService::assign(long long studentId, int dormitoryId, const QString &block,
                            const QString &number)
{
    const Student *who = student(studentId);
    const Room *target = room(dormitoryId, block, number);
    if (!who || !target) {
        return tr("Select a student and a room.");
    }
    if (target->isUnderMaintenance()) {
        return tr("Room %1 is under maintenance.").arg(number);
    }
    if (!m_university.assignStudentToRoom(studentId, dormitoryId, str(block), str(number))) {
        return tr("Room %1 is full (%2 of %2 beds).").arg(number).arg(target->getCapacity());
    }
    commit(note(QT_TRANSLATE_NOOP("Activity", "%1 was assigned to Room %2"),
                {displayName(*who), number}));
    return {};
}

bool DataService::unassign(long long studentId)
{
    const Student *who = student(studentId);
    if (!who || !who->isAssigned()) {
        return false;
    }
    const QString name = displayName(*who);
    const QString number = qs(who->getRoomNumber());
    m_university.removeStudentFromRoom(studentId);
    commit(note(QT_TRANSLATE_NOOP("Activity", "%1 was removed from Room %2"), {name, number}));
    return true;
}

QString DataService::addDormitory(const QString &name, const QString &address)
{
    if (name.trimmed().isEmpty()) {
        return tr("Enter the dormitory name.");
    }
    int id = 1;
    for (const auto &existing : m_university.getDormitories()) {
        id = std::max(id, existing.getId() + 1);
    }
    Dormitory created(id, str(name.trimmed()), str(address.trimmed()));
    if (!m_university.addDormitory(created)) {
        return tr("A dormitory with this name already exists.");
    }
    commit(note(QT_TRANSLATE_NOOP("Activity", "%1 was added"), {name.trimmed()}));
    return {};
}

QString DataService::editDormitory(int id, const QString &name, const QString &address)
{
    Dormitory *target = m_university.findDormitory(id);
    if (!target || name.trimmed().isEmpty()) {
        return tr("Enter the dormitory name.");
    }
    for (const auto &other : m_university.getDormitories()) {
        if (other.getId() != id && qs(other.getName()) == name.trimmed()) {
            return tr("A dormitory with this name already exists.");
        }
    }
    target->setName(str(name.trimmed()));
    target->setAddress(str(address.trimmed()));
    commit(note(QT_TRANSLATE_NOOP("Activity", "%1 was updated"), {name.trimmed()}));
    return {};
}

QString DataService::deleteDormitory(int id)
{
    const Dormitory *target = dormitory(id);
    if (!target) {
        return tr("Dormitory not found.");
    }
    if (target->getOccupiedBeds() > 0) {
        return tr("Move the students out before deleting this dormitory.");
    }
    const QString name = qs(target->getName());
    m_university.removeDormitory(id);
    commit(note(QT_TRANSLATE_NOOP("Activity", "%1 was deleted"), {name}));
    return {};
}

QString DataService::addBlock(int dormitoryId, const QString &name, int floors,
                              int roomsPerFloor, int beds)
{
    Dormitory *target = m_university.findDormitory(dormitoryId);
    if (!target || name.trimmed().isEmpty()) {
        return tr("Enter the block name.");
    }
    if (floors < 1 || roomsPerFloor < 1 || beds < 1) {
        return tr("Floors, rooms and beds must be at least 1.");
    }
    Block block(str(name.trimmed()));
    for (int floor = 1; floor <= floors; ++floor) {
        for (int index = 1; index <= roomsPerFloor; ++index) {
            block.addRoom(Room(std::to_string(floor * 100 + index), floor, beds));
        }
    }
    if (!target->addBlock(block)) {
        return tr("This dormitory already has a block with that name.");
    }
    commit(note(QT_TRANSLATE_NOOP("Activity", "Block %1 was added to %2"),
                {name.trimmed(), qs(target->getName())}));
    return {};
}

QString DataService::renameBlock(int dormitoryId, const QString &oldName, const QString &newName)
{
    if (newName.trimmed() == oldName) {
        return {};
    }
    if (!m_university.renameBlock(dormitoryId, str(oldName), str(newName.trimmed()))) {
        return tr("Choose a name no other block uses.");
    }
    commit(note(QT_TRANSLATE_NOOP("Activity", "Block %1 was renamed to %2"),
                {oldName, newName.trimmed()}));
    return {};
}

QString DataService::deleteBlock(int dormitoryId, const QString &name)
{
    Dormitory *target = m_university.findDormitory(dormitoryId);
    const Block *block = target ? target->findBlock(str(name)) : nullptr;
    if (!block) {
        return tr("Block not found.");
    }
    if (block->getOccupiedBeds() > 0) {
        return tr("Move the students out before deleting this block.");
    }
    target->removeBlock(str(name));
    commit(note(QT_TRANSLATE_NOOP("Activity", "Block %1 was deleted"), {name}));
    return {};
}

QString DataService::setMaintenance(int dormitoryId, const QString &block,
                                    const QString &number, bool on)
{
    Dormitory *target = m_university.findDormitory(dormitoryId);
    Room *found = target ? target->findRoom(str(block), str(number)) : nullptr;
    if (!found) {
        return tr("Room not found.");
    }
    if (!found->setUnderMaintenance(on)) {
        return tr("Move the students out before closing this room.");
    }
    commit(note(on ? QT_TRANSLATE_NOOP("Activity", "Room %1 marked as under maintenance")
                   : QT_TRANSLATE_NOOP("Activity", "Room %1 reopened"),
                {number}));
    return {};
}

void DataService::setMeal(int dormitoryId, int day, MealType type, const Meal &meal)
{
    Dormitory *target = m_university.findDormitory(dormitoryId);
    if (!target) {
        return;
    }
    Restaurant &restaurant = target->getRestaurant();
    const Meal &current = restaurant.getMenu().getMeal(day, type);
    if (current.items == meal.items && current.startTime == meal.startTime
        && current.endTime == meal.endTime && current.note == meal.note) {
        return;
    }
    restaurant.getMenu().setMeal(day, type, meal);
    restaurant.setPublished(false); // an edited menu has to be published again
    commit(note(QT_TRANSLATE_NOOP("Activity", "Menu for %1 updated"), {qs(target->getName())}));
}

void DataService::setPublished(int dormitoryId, bool published)
{
    Dormitory *target = m_university.findDormitory(dormitoryId);
    if (!target || target->getRestaurant().isPublished() == published) {
        return;
    }
    target->getRestaurant().setPublished(published);
    const QString name = qs(target->getName());
    commit(note(published ? QT_TRANSLATE_NOOP("Activity", "Menu published for %1")
                          : QT_TRANSLATE_NOOP("Activity", "Menu unpublished for %1"),
                {name}));
    emit notify(published ? tr("Menu published for %1.").arg(name)
                          : tr("Menu unpublished for %1.").arg(name), false);
}

void DataService::copyLastWeek(int dormitoryId)
{
    Dormitory *target = m_university.findDormitory(dormitoryId);
    if (!target) {
        return;
    }
    Restaurant &restaurant = target->getRestaurant();
    restaurant.getMenu() = restaurant.getPreviousMenu();
    restaurant.setPublished(false);
    commit(note(QT_TRANSLATE_NOOP("Activity", "Menu for %1 copied from last week"),
                {qs(target->getName())}));
}
