#include "dialogs/StudentDialog.h"

#include <QComboBox>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

#include "widgets/Controls.h"
#include "widgets/DateField.h"
#include "widgets/Overlay.h"

namespace
{
QString qs(const std::string &text) { return QString::fromStdString(text); }
}

StudentDialog::StudentDialog(DataService &data, long long id, QWidget *parent)
    : ModalCard(id > 0 ? tr("Edit student") : tr("Add student"), 560, parent)
    , m_data(data)
    , m_id(id)
    , m_summary(ui::label(QString(), "error"))
    , m_first(new QLineEdit)
    , m_family(new QLineEdit)
    , m_birth(new DateField)
    , m_nationality(new QLineEdit(ui::nationalityName(QStringLiteral("Algerian"))))
    , m_email(new QLineEdit)
    , m_gender(new QComboBox)
    , m_year(new QComboBox)
    , m_university(new QComboBox)
    , m_dormitory(new QComboBox)
    , m_block(new QComboBox)
    , m_room(new QComboBox)
{
    m_family->setObjectName(QStringLiteral("familyName"));
    // Family names are written in capitals.
    connect(m_family, &QLineEdit::textEdited, this, [this](const QString &text) {
        const int cursor = m_family->cursorPosition();
        m_family->setText(text.toUpper());
        m_family->setCursorPosition(cursor);
    });
    m_email->setPlaceholderText(QStringLiteral("name@ensia.edu.dz"));
    for (const char *gender : {"Female", "Male"}) {
        m_gender->addItem(ui::genderName(gender), QString(gender));
    }
    for (int year = 1; year <= 5; ++year) {
        m_year->addItem(tr("%1 year").arg(ui::ordinal(year)), year);
    }
    m_university->addItems({"ENSIA", "NHSM", "NHAST", "NHSNN", "NHSCS"});
    m_dormitory->addItem(tr("No room"), -1);
    for (const Dormitory &dormitory : data.university().getDormitories()) {
        m_dormitory->addItem(qs(dormitory.getName()), dormitory.getId());
    }

    auto *banner = new QFrame;
    banner->setObjectName(QStringLiteral("banner"));
    banner->setProperty("tone", "danger");
    auto *bannerLayout = new QVBoxLayout(banner);
    m_summary->setWordWrap(true);
    bannerLayout->addWidget(m_summary);
    banner->hide();
    body()->addWidget(banner);

    auto *grid = new QGridLayout;
    grid->setHorizontalSpacing(16);
    grid->setVerticalSpacing(10);
    grid->addWidget(field("firstName", tr("First name"), m_first), 0, 0);
    grid->addWidget(field("familyName", tr("Family name"), m_family), 0, 1);
    grid->addWidget(field("birthDate", tr("Date of birth"), m_birth), 1, 0);
    grid->addWidget(field("gender", tr("Gender"), m_gender), 1, 1);
    grid->addWidget(field("nationality", tr("Nationality"), m_nationality), 2, 0);
    grid->addWidget(field("year", tr("Academic year"), m_year), 2, 1);
    grid->addWidget(field("email", tr("Email"), m_email), 3, 0);
    grid->addWidget(field("university", tr("University"), m_university), 3, 1);
    body()->addLayout(grid);

    body()->addWidget(ui::label(tr("Room assignment (optional)"), "h3"));
    auto *place = new QHBoxLayout;
    place->setSpacing(16);
    place->addWidget(field("dormitory", tr("Dormitory"), m_dormitory), 1, Qt::AlignTop);
    place->addWidget(field("block", tr("Block"), m_block), 1, Qt::AlignTop);
    place->addWidget(field("room", tr("Room"), m_room), 1, Qt::AlignTop);
    body()->addLayout(place);

    auto *number = new QLineEdit(id > 0 ? QString::number(id) : QString());
    number->setPlaceholderText(tr("Assigned on save"));
    number->setEnabled(false);
    body()->addWidget(field("id", tr("Student ID"), number));

    connect(m_dormitory, &QComboBox::currentIndexChanged, this, [this] { fillBlocks(); });
    connect(m_block, &QComboBox::currentIndexChanged, this, [this] { fillRooms(); });
    fillBlocks();

    if (const Student *student = data.student(id)) {
        m_first->setText(qs(student->getFirstName()));
        m_family->setText(qs(student->getFamilyName()).toUpper());
        const BirthDate birth = student->getBirthDate();
        m_birth->setDate(QDate(birth.year, birth.month, birth.day));
        m_gender->setCurrentIndex(m_gender->findData(qs(student->getGender())));
        m_nationality->setText(ui::nationalityName(qs(student->getNationality())));
        m_year->setCurrentIndex(student->getAcademicYear() - 1);
        m_university->setCurrentText(qs(student->getUniversityName()));
        m_email->setText(qs(student->getEmail()));
        if (student->isAssigned()) {
            m_dormitory->setCurrentIndex(m_dormitory->findData(student->getDormitoryId()));
            m_block->setCurrentText(qs(student->getBlockName()));
            m_room->setCurrentIndex(m_room->findData(qs(student->getRoomNumber())));
        }
    }

    QPushButton *cancel = ui::button(tr("Cancel"), "secondary");
    QPushButton *ok = ui::button(tr("Save student"), "primary");
    ok->setDefault(true);
    buttons()->addWidget(cancel);
    buttons()->addWidget(ok);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(ok, &QPushButton::clicked, this, [this] { save(); });
    m_first->setFocus();
}

QWidget *StudentDialog::field(const QString &key, const QString &name, QWidget *input)
{
    auto *box = new QWidget;
    auto *layout = new QVBoxLayout(box);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);
    QLabel *error = ui::label(QString(), "error");
    error->setWordWrap(true);
    error->hide();
    layout->addWidget(ui::label(name, "small"));
    layout->addWidget(input);
    layout->addWidget(error);
    m_inputs.insert(key, input);
    m_errors.insert(key, error);
    return box;
}

void StudentDialog::fillBlocks()
{
    m_block->blockSignals(true);
    m_block->clear();
    const Dormitory *dormitory = m_data.dormitory(m_dormitory->currentData().toInt());
    if (dormitory) {
        for (const Block &block : dormitory->getBlocks()) {
            m_block->addItem(qs(block.getName()));
        }
    }
    m_block->setEnabled(dormitory);
    m_room->setEnabled(dormitory);
    m_block->blockSignals(false);
    fillRooms();
}

void StudentDialog::fillRooms()
{
    m_room->clear();
    const Dormitory *dormitory = m_data.dormitory(m_dormitory->currentData().toInt());
    const Block *block = dormitory ? dormitory->findBlock(m_block->currentText().toStdString())
                                   : nullptr;
    if (!block) {
        return;
    }
    m_room->addItem(tr("Select room"), QString());
    for (const Room &room : block->getRooms()) {
        if (!room.isUnderMaintenance()) {
            m_room->addItem(tr("%1 (%2/%3)").arg(qs(room.getNumber()))
                                .arg(room.getOccupiedBeds()).arg(room.getCapacity()),
                            qs(room.getNumber()));
        }
    }
}

StudentInput StudentDialog::input() const
{
    StudentInput result;
    result.firstName = m_first->text();
    result.familyName = m_family->text();
    result.birthDate = m_birth->text();
    result.gender = m_gender->currentData().toString();
    const bool local = m_nationality->text() == ui::nationalityName("Algerian");
    result.nationality = local ? QStringLiteral("Algerian") : m_nationality->text();
    result.university = m_university->currentText();
    result.academicYear = m_year->currentData().toInt();
    result.email = m_email->text().trimmed();
    result.dormitoryId = m_dormitory->currentData().toInt();
    result.block = m_block->currentText();
    result.room = m_room->currentData().toString();
    return result;
}

void StudentDialog::save()
{
    const StudentInput values = input();
    const QHash<QString, QString> problems = m_data.validate(values, m_id);
    for (auto it = m_errors.cbegin(); it != m_errors.cend(); ++it) {
        const QString message = problems.value(it.key());
        it.value()->setText(message);
        it.value()->setVisible(!message.isEmpty());
        ui::setFlag(m_inputs.value(it.key()), "invalid", !message.isEmpty());
    }
    m_summary->parentWidget()->setVisible(!problems.isEmpty());
    if (!problems.isEmpty()) {
        m_summary->setText(problems.size() == 1
            ? tr("1 field needs attention before this student can be saved.")
            : tr("%1 fields need attention before this student can be saved.")
                  .arg(problems.size()));
        return;
    }
    const bool saved = m_id > 0 ? m_data.updateStudent(m_id, values)
                                : m_data.addStudent(values) > 0;
    if (saved) {
        emit m_data.notify(m_id > 0 ? tr("Student updated.") : tr("Student added."), false);
        accept();
    }
}

void StudentDialog::open(QWidget *window, DataService &data, long long id)
{
    StudentDialog dialog(data, id, window);
    Overlay::exec(window, dialog);
}

bool StudentDialog::confirmDelete(QWidget *window, DataService &data, long long id)
{
    const Student *student = data.student(id);
    if (!student) {
        return false;
    }
    QString message = tr("%1 (%2) will be permanently removed")
                          .arg(DataService::displayName(*student)).arg(id);
    if (student->isAssigned()) {
        message += tr(" and bed %1 in Room %2 will be freed")
                       .arg(student->getBed()).arg(qs(student->getRoomNumber()));
    }
    message += tr(". This cannot be undone.");
    if (!ConfirmDialog::ask(window, tr("Delete student?"), message, tr("Delete"))) {
        return false;
    }
    data.deleteStudent(id);
    emit data.notify(tr("Student deleted."), false);
    return true;
}
