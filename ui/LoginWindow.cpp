#include "LoginWindow.h"

#include <QAction>
#include <QCheckBox>
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPainter>
#include <QPushButton>
#include <QScreen>
#include <QSettings>
#include <QSvgRenderer>
#include <QVBoxLayout>

#include "Icons.h"
#include "Language.h"
#include "Theme.h"
#include "services/DataService.h"
#include "widgets/Controls.h"

namespace
{
// The teal half of the login screen.
class BrandPanel : public QWidget
{
public:
    using QWidget::QWidget;

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillRect(rect(), theme::Primary700);

        QColor ring = theme::Primary600;
        ring.setAlpha(120);
        painter.setPen(QPen(ring, 36));
        painter.drawEllipse(QRectF(-142, -142, 384, 384));
        painter.drawEllipse(QRectF(width() - 227, height() - 286, 444, 444));
        painter.drawEllipse(QRectF(width() - 147, 58, 184, 184));

        // Painted by hand, so mirrored by hand for Arabic.
        const bool mirrored = isRightToLeft();
        const Qt::Alignment start = (mirrored ? Qt::AlignRight : Qt::AlignLeft)
                                    | Qt::AlignAbsolute;
        const int logo = mirrored ? width() - 108 : 64;
        painter.setLayoutDirection(layoutDirection());
        painter.setPen(Qt::NoPen);
        painter.setBrush(theme::Surface);
        painter.drawRoundedRect(QRectF(logo, 64, 44, 44), 8, 8);
        painter.drawPixmap(logo + 12, 76, icons::pixmap("building", theme::Primary700, 20));

        QFont text = font();
        text.setWeight(QFont::DemiBold);
        text.setPixelSize(24);
        painter.setFont(text);
        painter.setPen(theme::Surface);
        painter.drawText(QRect(mirrored ? logo - 212 : 120, 64, 200, 44),
                         Qt::AlignVCenter | start, "UNIDORMS");
        text.setPixelSize(32);
        painter.setFont(text);
        painter.drawText(QRect(64, 220, width() - 128, 200), start | Qt::TextWordWrap,
                         QObject::tr("Housing and meals,\nin one place."));

        QSvgRenderer campus(QStringLiteral(":/campus.svg"));
        const double top = qMax(360.0, height() * 480.0 / 1024);
        campus.render(&painter, QRectF((width() - 420) / 2.0, top, 420, 300));

        text.setWeight(QFont::Normal);
        text.setPixelSize(12);
        painter.setFont(text);
        painter.setPen(theme::Primary100);
        painter.drawText(QRect(64, height() - 68, width() - 128, 20), start,
                         "ENSIA · 2025–2026");
    }
};

// A password field with the eye that shows what was typed.
QLineEdit *passwordField(const QString &name)
{
    auto *field = new QLineEdit;
    field->setObjectName(name);
    field->setPlaceholderText(QStringLiteral("••••••••"));
    field->setEchoMode(QLineEdit::Password);
    QAction *eye = field->addAction(QIcon(icons::pixmap("eye", theme::Ink600, 18)),
                                    QLineEdit::TrailingPosition);
    eye->setToolTip(QObject::tr("Show password"));
    QObject::connect(eye, &QAction::triggered, field, [field, eye] {
        const bool show = field->echoMode() == QLineEdit::Password;
        field->setEchoMode(show ? QLineEdit::Normal : QLineEdit::Password);
        eye->setIcon(QIcon(icons::pixmap(show ? "eye-off" : "eye", theme::Ink600, 18)));
        eye->setToolTip(show ? QObject::tr("Hide password") : QObject::tr("Show password"));
    });
    return field;
}

QFrame *errorBanner(QLabel *text)
{
    auto *banner = new QFrame;
    banner->setObjectName(QStringLiteral("banner"));
    banner->setProperty("tone", "danger");
    auto *layout = new QVBoxLayout(banner);
    text->setWordWrap(true);
    layout->addWidget(text);
    banner->hide();
    return banner;
}
}

LoginWindow::LoginWindow(DataService &data, QWidget *parent)
    : QDialog(parent, Qt::Window)
    , m_data(data)
    , m_banner(nullptr)
    , m_bannerText(ui::label(QString(), "error"))
    , m_email(new QLineEdit)
    , m_password(passwordField(QStringLiteral("password")))
    , m_passwordError(ui::label(tr("The password does not match this account."), "error"))
    , m_remember(new QCheckBox(tr("Remember me")))
{
    setObjectName(QStringLiteral("login"));
    setWindowTitle(QStringLiteral("UNIDORMS"));

    m_signInForm = signInForm();
    m_signUpForm = signUpForm();

    auto *language = new QComboBox;
    language->setObjectName(QStringLiteral("language"));
    language->setAccessibleName(tr("Language"));
    lang::fill(language);
    connect(language, &QComboBox::currentIndexChanged, this, [this, language] {
        m_language = language->currentData().toString();
        done(ChangeLanguage);
    });

    auto *formSide = new QVBoxLayout;
    formSide->setContentsMargins(16, 16, 16, 16);
    formSide->addWidget(language, 0, Qt::AlignRight);
    formSide->addStretch();
    formSide->addWidget(m_signInForm, 0, Qt::AlignHCenter);
    formSide->addWidget(m_signUpForm, 0, Qt::AlignHCenter);
    formSide->addStretch();

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(new BrandPanel, 42);
    layout->addLayout(formSide, 58);

    setMinimumSize(1100, 720);
    QSize preferred(1440, 1024);
    if (const QScreen *current = screen()) {
        preferred = preferred.boundedTo(current->availableSize());
    }
    resize(preferred);

    const QString saved = QSettings().value(QStringLiteral("login/email")).toString();
    m_email->setText(saved);
    m_remember->setChecked(!saved.isEmpty());
    showSignUp(false);
    (saved.isEmpty() ? m_email : m_password)->setFocus();
}

QWidget *LoginWindow::signInForm()
{
    m_banner = errorBanner(m_bannerText);
    m_passwordError->hide();
    m_email->setObjectName(QStringLiteral("email"));
    m_email->setPlaceholderText(QStringLiteral("name@ensia.edu.dz"));

    QPushButton *forgot = ui::link(tr("Forgot password?"));
    connect(forgot, &QPushButton::clicked, this, [this] {
        showProblem(tr("Ask the dormitory administrator to reset your password."));
    });
    auto *options = new QHBoxLayout;
    options->addWidget(m_remember);
    options->addStretch();
    options->addWidget(forgot);

    m_signInButton = ui::button(tr("Sign in"), "primary");
    m_signInButton->setObjectName(QStringLiteral("signIn"));
    connect(m_signInButton, &QPushButton::clicked, this, [this] { signIn(); });

    QPushButton *create = ui::link(tr("Create an account"));
    connect(create, &QPushButton::clicked, this, [this] { showSignUp(true); });
    auto *join = new QHBoxLayout;
    join->addWidget(ui::label(tr("New here?"), "muted"));
    join->addWidget(create);
    join->addStretch();

    auto *demo = new QFrame;
    demo->setObjectName(QStringLiteral("demoBox"));
    auto *demoLayout = new QVBoxLayout(demo);
    demoLayout->setSpacing(4);
    demoLayout->addWidget(ui::label(tr("Demo account"), "small"));
    demoLayout->addWidget(ui::label(QStringLiteral("%1  ·  %2")
                                        .arg(QString::fromStdString(
                                                 AccountManager::defaultAdminEmail()),
                                             QString::fromStdString(
                                                 AccountManager::defaultAdminPassword())),
                                    "small"));

    auto *card = new QWidget;
    card->setFixedWidth(400);
    auto *form = new QVBoxLayout(card);
    form->setSpacing(8);
    form->addWidget(ui::label(tr("Welcome back"), "h1"));
    form->addSpacing(8);
    form->addWidget(ui::label(tr("Sign in to manage housing and meals."), "muted"));
    form->addSpacing(8);
    form->addWidget(m_banner);
    form->addSpacing(8);
    form->addWidget(ui::label(tr("Email"), "small"));
    form->addWidget(m_email);
    form->addSpacing(8);
    form->addWidget(ui::label(tr("Password"), "small"));
    form->addWidget(m_password);
    form->addWidget(m_passwordError);
    form->addSpacing(8);
    form->addLayout(options);
    form->addSpacing(8);
    form->addWidget(m_signInButton);
    form->addLayout(join);
    form->addSpacing(8);
    form->addWidget(ui::label(tr("Staff access only."), "small"));
    form->addSpacing(8);
    form->addWidget(demo);
    return card;
}

QWidget *LoginWindow::signUpForm()
{
    m_signUpError = ui::label(QString(), "error");
    m_signUpBanner = errorBanner(m_signUpError);
    m_fullName = new QLineEdit;
    m_fullName->setObjectName(QStringLiteral("fullName"));
    m_fullName->setPlaceholderText(tr("First and family name"));
    m_newEmail = new QLineEdit;
    m_newEmail->setObjectName(QStringLiteral("newEmail"));
    m_newEmail->setPlaceholderText(QStringLiteral("name@ensia.edu.dz"));
    m_newPassword = passwordField(QStringLiteral("newPassword"));
    m_confirm = passwordField(QStringLiteral("confirmPassword"));

    m_signUpButton = ui::button(tr("Create account"), "primary");
    m_signUpButton->setObjectName(QStringLiteral("createAccount"));
    connect(m_signUpButton, &QPushButton::clicked, this, [this] { signUp(); });

    QPushButton *back = ui::link(tr("Sign in"));
    connect(back, &QPushButton::clicked, this, [this] { showSignUp(false); });
    auto *have = new QHBoxLayout;
    have->addWidget(ui::label(tr("Already have an account?"), "muted"));
    have->addWidget(back);
    have->addStretch();

    auto *card = new QWidget;
    card->setFixedWidth(400);
    auto *form = new QVBoxLayout(card);
    form->setSpacing(8);
    form->addWidget(ui::label(tr("Create your account"), "h1"));
    form->addSpacing(8);
    form->addWidget(ui::label(tr("For dormitory and restaurant staff."), "muted"));
    form->addSpacing(8);
    form->addWidget(m_signUpBanner);
    const std::pair<QString, QLineEdit *> fields[] = {{tr("Full name"), m_fullName},
                                                      {tr("Email"), m_newEmail},
                                                      {tr("Password"), m_newPassword},
                                                      {tr("Confirm password"), m_confirm}};
    for (const auto &field : fields) {
        form->addSpacing(8);
        form->addWidget(ui::label(field.first, "small"));
        form->addWidget(field.second);
    }
    form->addWidget(ui::label(
        tr("At least 8 characters, with a capital, a small letter and a digit."), "small"));
    form->addSpacing(8);
    form->addWidget(m_signUpButton);
    form->addLayout(have);
    return card;
}

void LoginWindow::showSignUp(bool on)
{
    m_signInForm->setVisible(!on);
    m_signUpForm->setVisible(on);
    // Enter presses the default button, so it has to follow the visible form.
    (on ? m_signUpButton : m_signInButton)->setDefault(true);
    (on ? m_fullName : m_email)->setFocus();
}

void LoginWindow::signUp()
{
    const QString problem = m_data.signUp(m_fullName->text(), m_newEmail->text(),
                                          m_newPassword->text(), m_confirm->text());
    if (problem.isEmpty()) {
        accept();
        return;
    }
    m_signUpError->setText(problem);
    m_signUpBanner->show();
}

void LoginWindow::showProblem(const QString &message)
{
    m_bannerText->setText(message);
    m_banner->show();
}

void LoginWindow::signIn()
{
    const QString problem = m_data.login(m_email->text().trimmed(), m_password->text());
    if (problem.isEmpty()) {
        QSettings settings;
        if (m_remember->isChecked()) {
            settings.setValue(QStringLiteral("login/email"), m_email->text().trimmed());
        } else {
            settings.remove(QStringLiteral("login/email"));
        }
        accept();
        return;
    }
    showProblem(problem);
    ui::setFlag(m_password, "invalid", true);
    m_passwordError->show();
    m_password->setFocus();
    m_password->selectAll();
}
