#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>

class DataService;
class QCheckBox;
class QFrame;
class QLabel;
class QLineEdit;
class QPushButton;

// Frames A1 and A2, plus a sign-up form. Accepted once someone is signed in.
class LoginWindow : public QDialog
{
    Q_OBJECT

public:
    explicit LoginWindow(DataService &data, QWidget *parent = nullptr);

    // Shows a message above the form, e.g. an unreadable data file.
    void showProblem(const QString &message);
    void signIn();
    void signUp();

    // exec() returns this when another language was picked.
    static constexpr int ChangeLanguage = 2;
    QString chosenLanguage() const { return m_language; }

private:
    QWidget *signInForm();
    QWidget *signUpForm();
    void showSignUp(bool on);

    DataService &m_data;
    QString m_language;
    QWidget *m_signInForm = nullptr;
    QWidget *m_signUpForm = nullptr;
    QPushButton *m_signInButton = nullptr;
    QPushButton *m_signUpButton = nullptr;
    QLineEdit *m_fullName = nullptr;
    QLineEdit *m_newEmail = nullptr;
    QLineEdit *m_newPassword = nullptr;
    QLineEdit *m_confirm = nullptr;
    QFrame *m_signUpBanner = nullptr;
    QLabel *m_signUpError = nullptr;
    QFrame *m_banner;
    QLabel *m_bannerText;
    QLineEdit *m_email;
    QLineEdit *m_password;
    QLabel *m_passwordError;
    QCheckBox *m_remember;
};

#endif // LOGINWINDOW_H
