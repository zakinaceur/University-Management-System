#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>

class DataService;
class QCheckBox;
class QFrame;
class QLabel;
class QLineEdit;

// Frames A1 and A2. Accepted after a successful sign-in.
class LoginWindow : public QDialog
{
    Q_OBJECT

public:
    explicit LoginWindow(DataService &data, QWidget *parent = nullptr);

    // Shows a message above the form, e.g. an unreadable data file.
    void showProblem(const QString &message);
    void signIn();

private:
    DataService &m_data;
    QFrame *m_banner;
    QLabel *m_bannerText;
    QLineEdit *m_email;
    QLineEdit *m_password;
    QLabel *m_passwordError;
    QCheckBox *m_remember;
};

#endif // LOGINWINDOW_H
