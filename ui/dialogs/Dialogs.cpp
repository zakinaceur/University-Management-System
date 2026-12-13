#include "dialogs/Dialogs.h"

#include <QComboBox>
#include <QCompleter>
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QToolButton>
#include <QVBoxLayout>

#include "Theme.h"
#include "services/DataService.h"
#include "widgets/Controls.h"
#include "widgets/Overlay.h"

ModalCard::ModalCard(const QString &title, int width, QWidget *parent)
    : QDialog(parent, Qt::Dialog | Qt::FramelessWindowHint)
    , m_body(new QVBoxLayout)
    , m_buttons(new QHBoxLayout)
{
    setObjectName(QStringLiteral("modal"));
    setAttribute(Qt::WA_TranslucentBackground);
    setWindowTitle(title);
    setModal(true);

    QFrame *card = ui::card();
    card->setFixedWidth(width);
    auto *shadow = new QGraphicsDropShadowEffect(card);
    shadow->setBlurRadius(24);
    shadow->setOffset(0, 8);
    shadow->setColor(QColor(15, 23, 42, 36));
    card->setGraphicsEffect(shadow);

    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(20, 20, 20, 28);
    outer->setSizeConstraint(QLayout::SetFixedSize);
    outer->addWidget(card);

    QToolButton *close = ui::iconButton("x", theme::Ink600, tr("Close"), 18);
    connect(close, &QToolButton::clicked, this, &QDialog::reject);
    auto *head = new QHBoxLayout;
    head->addWidget(ui::label(title, "h2"));
    head->addStretch();
    head->addWidget(close);

    m_body->setSpacing(12);
    m_buttons->setSpacing(12);
    m_buttons->addStretch();

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(24, 24, 24, 24);
    layout->setSpacing(16);
    layout->addLayout(head);
    layout->addLayout(m_body);
    layout->addLayout(m_buttons);
}

ConfirmDialog::ConfirmDialog(const QString &title, const QString &message,
                             const QString &confirmText, bool destructive, QWidget *parent)
    : ModalCard(title, 440, parent)
{
    QLabel *text = ui::label(message, "muted");
    text->setWordWrap(true);
    body()->addWidget(text);

    QPushButton *cancel = ui::button(tr("Cancel"), "secondary");
    QPushButton *confirm = ui::button(confirmText, destructive ? "destructive" : "primary");
    buttons()->addWidget(cancel);
    buttons()->addWidget(confirm);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(confirm, &QPushButton::clicked, this, &QDialog::accept);
}

bool ConfirmDialog::ask(QWidget *window, const QString &title, const QString &message,
                        const QString &confirmText, bool destructive)
{
    ConfirmDialog dialog(title, message, confirmText, destructive, window);
    return Overlay::exec(window, dialog) == QDialog::Accepted;
}

FormDialog::FormDialog(const QString &title, const QString &okText, QWidget *parent)
    : ModalCard(title, 440, parent)
    , m_fields(new QVBoxLayout)
    , m_error(ui::label(QString(), "error"))
{
    m_fields->setSpacing(4);
    m_error->setWordWrap(true);
    m_error->hide();
    body()->addLayout(m_fields);
    body()->addWidget(m_error);

    QPushButton *cancel = ui::button(tr("Cancel"), "secondary");
    QPushButton *ok = ui::button(okText, "primary");
    ok->setDefault(true);
    buttons()->addWidget(cancel);
    buttons()->addWidget(ok);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(ok, &QPushButton::clicked, this, [this] {
        const QString problem = m_submit ? m_submit() : QString();
        if (problem.isEmpty()) {
            accept();
            return;
        }
        m_error->setText(problem);
        m_error->show();
    });
}

void FormDialog::addField(const QString &name, QWidget *field)
{
    m_fields->addWidget(ui::label(name, "small"));
    m_fields->addWidget(field);
    m_fields->addSpacing(8);
}

void FormDialog::addExtraButton(QPushButton *button)
{
    buttons()->insertWidget(0, button);
}

AssignDialog::AssignDialog(DataService &data, int dormitoryId, const QString &block,
                           const QString &room, long long studentId, QWidget *parent)
    : ModalCard(tr("Assign student"), 480, parent)
    , m_data(data)
    , m_student(new QComboBox)
    , m_dormitory(new QComboBox)
    , m_block(new QComboBox)
    , m_room(new QComboBox)
    , m_warning(ui::label(QString()))
    , m_assign(ui::button(tr("Assign"), "primary"))
{
    // Students without a room first, they are the usual choice.
    for (const bool assigned : {false, true}) {
        for (const Student &student : data.university().getStudents()) {
            if (student.isAssigned() == assigned) {
                m_student->addItem(QStringLiteral("%1 — %2")
                                       .arg(QString::fromStdString(student.getFullName()))
                                       .arg(student.getStudentId()),
                                   QVariant::fromValue<qlonglong>(student.getStudentId()));
            }
        }
    }
    m_student->setEditable(true);
    m_student->setInsertPolicy(QComboBox::NoInsert);
    m_student->completer()->setCompletionMode(QCompleter::PopupCompletion);
    m_student->completer()->setFilterMode(Qt::MatchContains);
    if (studentId > 0) {
        m_student->setCurrentIndex(m_student->findData(QVariant::fromValue<qlonglong>(studentId)));
    }

    for (const Dormitory &dormitory : data.university().getDormitories()) {
        m_dormitory->addItem(QString::fromStdString(dormitory.getName()), dormitory.getId());
    }
    if (dormitoryId >= 0) {
        m_dormitory->setCurrentIndex(m_dormitory->findData(dormitoryId));
    }

    body()->addWidget(ui::label(tr("Student"), "small"));
    body()->addWidget(m_student);
    auto *place = new QHBoxLayout;
    for (const auto &pair : {qMakePair(tr("Dormitory"), m_dormitory),
                             qMakePair(tr("Block"), m_block)}) {
        auto *column = new QVBoxLayout;
        column->addWidget(ui::label(pair.first, "small"));
        column->addWidget(pair.second);
        place->addLayout(column);
    }
    body()->addLayout(place);
    body()->addWidget(ui::label(tr("Room"), "small"));
    body()->addWidget(m_room);

    auto *banner = new QFrame;
    banner->setObjectName(QStringLiteral("banner"));
    banner->setProperty("tone", "warning");
    auto *bannerLayout = new QVBoxLayout(banner);
    m_warning->setWordWrap(true);
    bannerLayout->addWidget(m_warning);
    body()->addWidget(banner);

    fillBlocks();
    if (!block.isEmpty()) {
        m_block->setCurrentText(block);
        fillRooms();
    }
    if (!room.isEmpty()) {
        m_room->setCurrentIndex(m_room->findData(room));
    }

    QPushButton *cancel = ui::button(tr("Cancel"), "secondary");
    buttons()->addWidget(cancel);
    buttons()->addWidget(m_assign);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_dormitory, &QComboBox::currentIndexChanged, this, [this] { fillBlocks(); });
    connect(m_block, &QComboBox::currentIndexChanged, this, [this] { fillRooms(); });
    connect(m_room, &QComboBox::currentIndexChanged, this, [this] { check(); });
    connect(m_student, &QComboBox::currentIndexChanged, this, [this] { check(); });
    connect(m_assign, &QPushButton::clicked, this, [this] {
        const QString problem = m_data.assign(
            m_student->currentData().toLongLong(), m_dormitory->currentData().toInt(),
            m_block->currentText(), m_room->currentData().toString());
        if (problem.isEmpty()) {
            accept();
        } else {
            m_warning->setText(problem);
            m_warning->parentWidget()->show();
        }
    });
    check();
}

void AssignDialog::fillBlocks()
{
    m_block->blockSignals(true);
    m_block->clear();
    if (const Dormitory *dormitory = m_data.dormitory(m_dormitory->currentData().toInt())) {
        for (const Block &block : dormitory->getBlocks()) {
            m_block->addItem(QString::fromStdString(block.getName()));
        }
    }
    m_block->blockSignals(false);
    fillRooms();
}

void AssignDialog::fillRooms()
{
    m_room->blockSignals(true);
    m_room->clear();
    const Dormitory *dormitory = m_data.dormitory(m_dormitory->currentData().toInt());
    const Block *block = dormitory ? dormitory->findBlock(m_block->currentText().toStdString())
                                   : nullptr;
    if (block) {
        int firstFree = -1;
        for (const Room &room : block->getRooms()) {
            const QString number = QString::fromStdString(room.getNumber());
            const QString detail = room.isUnderMaintenance()
                ? tr("maintenance")
                : tr("%1 / %2 beds").arg(room.getOccupiedBeds()).arg(room.getCapacity());
            m_room->addItem(tr("Room %1 — %2").arg(number, detail), number);
            if (firstFree < 0 && room.getAvailableBeds() > 0) {
                firstFree = m_room->count() - 1;
            }
        }
        m_room->setCurrentIndex(qMax(0, firstFree));
    }
    m_room->blockSignals(false);
    check();
}

void AssignDialog::check()
{
    const QString number = m_room->currentData().toString();
    const Room *room = m_data.room(m_dormitory->currentData().toInt(), m_block->currentText(),
                                   number);
    const long long student = m_student->currentData().toLongLong();
    QString problem;
    if (room && !room->hasOccupant(student)) {
        if (room->isUnderMaintenance()) {
            problem = tr("Room %1 is under maintenance. Choose another room.").arg(number);
        } else if (room->isFull()) {
            problem = tr("Room %1 is full (%2 of %2 beds). Remove a student from this room or "
                         "choose another room.").arg(number).arg(room->getCapacity());
        }
    }
    m_warning->setText(problem);
    m_warning->parentWidget()->setVisible(!problem.isEmpty());
    ui::setFlag(m_room, "invalid", !problem.isEmpty());
    m_assign->setEnabled(room && student > 0 && problem.isEmpty());
}
