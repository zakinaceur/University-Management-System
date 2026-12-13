#include "LoginWindow.h"

#include <QAction>
#include <QCheckBox>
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

        painter.setPen(Qt::NoPen);
        painter.setBrush(theme::Surface);
        painter.drawRoundedRect(QRectF(64, 64, 44, 44), 8, 8);
        painter.drawPixmap(76, 76, icons::pixmap("building", theme::Primary700, 20));

        QFont text = font();
        text.setWeight(QFont::DemiBold);
        text.setPixelSize(24);
        painter.setFont(text);
        painter.setPen(theme::Surface);
        painter.drawText(QRect(120, 64, width() - 120, 44), Qt::AlignVCenter, "UNIDORMS");
        text.setPixelSize(32);
        painter.setFont(text);
        painter.drawText(QRect(64, 220, width() - 80, 100), Qt::AlignLeft,
                         "Housing and meals,\nin one place.");

        QSvgRenderer campus(QStringLiteral(":/campus.svg"));
        const double top = qMax(360.0, height() * 480.0 / 1024);
        campus.render(&painter, QRectF((width() - 420) / 2.0, top, 420, 300));

        text.setWeight(QFont::Normal);
        text.setPixelSize(12);
        painter.setFont(text);
        painter.setPen(theme::Primary100);
        painter.drawText(QPoint(64, height() - 52), "ENSIA · 2025–2026");
    }
};
}

LoginWindow::LoginWindow(DataService &data, QWidget *parent)
    : QDialog(parent, Qt::Window)
    , m_data(data)
    , m_banner(new QFrame)
    , m_bannerText(ui::label(QString(), "error"))
    , m_email(new QLineEdit)
    , m_password(new QLineEdit)
    , m_passwordError(ui::label(tr("The password does not match this account."), "error"))
    , m_remember(new QCheckBox(tr("Remember me")))
{
    setObjectName(QStringLiteral("login"));
    setWindowTitle(QStringLiteral("UNIDORMS"));

    m_banner->setObjectName(QStringLiteral("banner"));
    m_banner->setProperty("tone", "danger");
    auto *bannerLayout = new QVBoxLayout(m_banner);
    m_bannerText->setWordWrap(true);
    bannerLayout->addWidget(m_bannerText);
    m_banner->hide();
    m_passwordError->hide();

    m_email->setObjectName(QStringLiteral("email"));
    m_email->setPlaceholderText(QStringLiteral("name@ensia.edu.dz"));
    m_password->setObjectName(QStringLiteral("password"));
    m_password->setPlaceholderText(QStringLiteral("••••••••"));
    m_password->setEchoMode(QLineEdit::Password);
    QAction *eye = m_password->addAction(QIcon(icons::pixmap("eye", theme::Ink600, 18)),
                                         QLineEdit::TrailingPosition);
    eye->setToolTip(tr("Show password"));
    connect(eye, &QAction::triggered, this, [this, eye] {
        const bool show = m_password->echoMode() == QLineEdit::Password;
        m_password->setEchoMode(show ? QLineEdit::Normal : QLineEdit::Password);
        eye->setIcon(QIcon(icons::pixmap(show ? "eye-off" : "eye", theme::Ink600, 18)));
        eye->setToolTip(show ? tr("Hide password") : tr("Show password"));
    });

    QPushButton *forgot = ui::link(tr("Forgot password?"));
    connect(forgot, &QPushButton::clicked, this, [this] {
        showProblem(tr("Ask the dormitory administrator to reset your password."));
    });
    auto *options = new QHBoxLayout;
    options->addWidget(m_remember);
    options->addStretch();
    options->addWidget(forgot);

    QPushButton *enter = ui::button(tr("Sign in"), "primary");
    enter->setObjectName(QStringLiteral("signIn"));
    enter->setDefault(true);
    connect(enter, &QPushButton::clicked, this, [this] { signIn(); });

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
    form->addWidget(enter);
    form->addSpacing(8);
    form->addWidget(ui::label(tr("Staff access only."), "small"));
    form->addSpacing(8);
    form->addWidget(demo);

    auto *formSide = new QVBoxLayout;
    formSide->addStretch();
    formSide->addWidget(card, 0, Qt::AlignHCenter);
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
    (saved.isEmpty() ? m_email : m_password)->setFocus();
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
