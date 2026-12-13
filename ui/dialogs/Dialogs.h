#ifndef DIALOGS_H
#define DIALOGS_H

#include <QDialog>

#include <functional>

class DataService;
class QComboBox;
class QHBoxLayout;
class QLabel;
class QPushButton;
class QVBoxLayout;

// Rounded white card without a system title bar.
class ModalCard : public QDialog
{
    Q_OBJECT

public:
    ModalCard(const QString &title, int width, QWidget *parent = nullptr);

protected:
    QVBoxLayout *body() const { return m_body; }
    QHBoxLayout *buttons() const { return m_buttons; }

private:
    QVBoxLayout *m_body;
    QHBoxLayout *m_buttons;
};

class ConfirmDialog : public ModalCard
{
    Q_OBJECT

public:
    ConfirmDialog(const QString &title, const QString &message, const QString &confirmText,
                  bool destructive, QWidget *parent = nullptr);

    static bool ask(QWidget *window, const QString &title, const QString &message,
                    const QString &confirmText, bool destructive = true);
};

// A short form. submit() returns an error message, or an empty string to close.
class FormDialog : public ModalCard
{
    Q_OBJECT

public:
    FormDialog(const QString &title, const QString &okText, QWidget *parent = nullptr);

    void addField(const QString &name, QWidget *field);
    void addExtraButton(QPushButton *button);
    void setSubmit(const std::function<QString()> &submit) { m_submit = submit; }

private:
    QVBoxLayout *m_fields;
    QLabel *m_error;
    std::function<QString()> m_submit;
};

// Puts a student in a room; refuses full and closed rooms (frame X6).
class AssignDialog : public ModalCard
{
    Q_OBJECT

public:
    AssignDialog(DataService &data, int dormitoryId, const QString &block, const QString &room,
                 long long studentId, QWidget *parent = nullptr);

private:
    void fillBlocks();
    void fillRooms();
    void check();

    DataService &m_data;
    QComboBox *m_student;
    QComboBox *m_dormitory;
    QComboBox *m_block;
    QComboBox *m_room;
    QLabel *m_warning;
    QPushButton *m_assign;
};

#endif // DIALOGS_H
