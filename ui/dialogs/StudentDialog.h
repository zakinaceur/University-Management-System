#ifndef STUDENTDIALOG_H
#define STUDENTDIALOG_H

#include <QHash>

#include "dialogs/Dialogs.h"
#include "services/DataService.h"

class DateField;
class QLineEdit;

// Add (id 0) or edit a student (frames D4 and X7).
class StudentDialog : public ModalCard
{
    Q_OBJECT

public:
    StudentDialog(DataService &data, long long id, QWidget *parent = nullptr);

    static void open(QWidget *window, DataService &data, long long id = 0);
    // Asks first; returns true when the student was deleted (frame X1).
    static bool confirmDelete(QWidget *window, DataService &data, long long id);

private:
    QWidget *field(const QString &key, const QString &name, QWidget *input);
    StudentInput input() const;
    void save();
    void fillBlocks();
    void fillRooms();

    DataService &m_data;
    long long m_id;
    QLabel *m_summary;
    QLineEdit *m_first;
    QLineEdit *m_family;
    DateField *m_birth;
    QLineEdit *m_nationality;
    QLineEdit *m_email;
    QComboBox *m_gender;
    QComboBox *m_year;
    QComboBox *m_university;
    QComboBox *m_dormitory;
    QComboBox *m_block;
    QComboBox *m_room;
    QHash<QString, QWidget *> m_inputs;
    QHash<QString, QLabel *> m_errors;
};

#endif // STUDENTDIALOG_H
