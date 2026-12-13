#ifndef DATASERVICE_H
#define DATASERVICE_H

#include <QDate>
#include <QHash>
#include <QObject>
#include <QStringList>

#include "AccountManager.h"
#include "University.h"

// What the add/edit student form collects, before validation.
struct StudentInput {
    QString firstName;
    QString familyName;
    QString birthDate; // dd/MM/yyyy as typed
    QString gender;
    QString nationality;
    QString university;
    int academicYear = 1;
    QString email;
    // Optional room assignment; dormitoryId < 0 means none.
    int dormitoryId = -1;
    QString block;
    QString room;
};

enum class StudentStatus { Active, Pending, Unassigned };
enum class RoomState { Available, AlmostFull, Full, Maintenance };

// The only way the interface changes data. Every change is validated, logged,
// saved to disk and announced with dataChanged().
class DataService : public QObject
{
    Q_OBJECT

public:
    enum class LoadResult { Loaded, Created, Corrupt };

    explicit DataService(const QString &filePath, QObject *parent = nullptr);

    static QString defaultFilePath();
    LoadResult load();

    const University &university() const { return m_university; }
    University &mutableUniversityForSeeding() { return m_university; }

    // Empty string on success, otherwise the message to show.
    QString login(const QString &email, const QString &password);
    QString userInitials() const;
    // Creates a staff account and signs it in. Empty string on success.
    QString signUp(const QString &fullName, const QString &email, const QString &password,
                   const QString &confirmation);

    // "Yasmine BENALI": the family name in capitals reads faster in lists.
    static QString displayName(const Student &student);
    // A recorded activity, in the current language.
    static QString activityText(const std::string &stored);

    static StudentStatus status(const Student &student);
    static RoomState roomState(const Room &room);
    static QString roomStateName(RoomState state);

    const Student *student(long long id) const;
    const Dormitory *dormitory(int id) const;
    const Room *room(int dormitoryId, const QString &block, const QString &number) const;
    QString dormitoryName(int id) const;
    const Student *occupantOfBed(const Room &room, int bed) const;

    // Field name -> message. Empty when the form can be saved. existingId is the
    // student being edited, or 0 when adding.
    QHash<QString, QString> validate(const StudentInput &input, long long existingId = 0) const;
    long long addStudent(const StudentInput &input); // -1 on invalid input
    bool updateStudent(long long id, const StudentInput &input);
    bool deleteStudent(long long id);

    // Empty string on success.
    QString assign(long long studentId, int dormitoryId, const QString &block,
                   const QString &room);
    bool unassign(long long studentId);

    QString addDormitory(const QString &name, const QString &address);
    QString editDormitory(int id, const QString &name, const QString &address);
    QString deleteDormitory(int id);
    QString addBlock(int dormitoryId, const QString &name, int floors, int roomsPerFloor,
                     int beds);
    QString renameBlock(int dormitoryId, const QString &oldName, const QString &newName);
    QString deleteBlock(int dormitoryId, const QString &name);
    QString setMaintenance(int dormitoryId, const QString &block, const QString &room, bool on);

    void setMeal(int dormitoryId, int day, MealType type, const Meal &meal);
    void setPublished(int dormitoryId, bool published);
    void copyLastWeek(int dormitoryId);

    bool save();

signals:
    void dataChanged();
    void notify(const QString &message, bool isError);

private:
    void commit(const QString &activity);
    static BirthDate toBirthDate(const QString &text);

    QString m_path;
    University m_university;
    AccountManager m_accounts;
    long long m_userId = 0;
    bool m_readOnly = false; // set when the file on disk could not be read
};

#endif // DATASERVICE_H
