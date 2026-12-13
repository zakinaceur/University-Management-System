#include "pages/StudentsPage.h"

#include <QCheckBox>
#include <QComboBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QPushButton>
#include <QToolButton>
#include <QVBoxLayout>

#include "Icons.h"
#include "Theme.h"
#include "dialogs/StudentDialog.h"
#include "services/DataService.h"
#include "widgets/Avatar.h"
#include "widgets/CardTable.h"
#include "widgets/Controls.h"

namespace
{
constexpr int PageSize = 10;
QString qs(const std::string &text) { return QString::fromStdString(text); }
}

StudentsPage::StudentsPage(DataService &data, QWidget *parent)
    : Page(data, tr("Students"), parent)
    , m_search(new QLineEdit)
    , m_dormitory(new QComboBox)
    , m_year(new QComboBox)
    , m_status(new QComboBox)
    , m_filters(new QWidget)
    , m_table(new QVBoxLayout)
{
    m_search->setPlaceholderText(tr("Search by name or ID"));
    m_search->setClearButtonEnabled(true);
    m_search->setMinimumWidth(240);
    m_search->setMaximumWidth(360);
    m_search->addAction(QIcon(icons::pixmap("search", theme::Ink400, 16)),
                        QLineEdit::LeadingPosition);

    m_year->addItem(tr("Year: All"), 0);
    for (int year = 1; year <= 5; ++year) {
        m_year->addItem(tr("Year: %1").arg(ui::ordinal(year)), year);
    }
    m_status->addItem(tr("Status: All"), -1);
    m_status->addItem(tr("Status: Active"), int(StudentStatus::Active));
    m_status->addItem(tr("Status: Pending"), int(StudentStatus::Pending));
    m_status->addItem(tr("Status: Unassigned"), int(StudentStatus::Unassigned));

    QPushButton *reset = ui::link(tr("Clear filters"));
    auto *filters = new QHBoxLayout(m_filters);
    filters->setContentsMargins(0, 0, 0, 0);
    filters->setSpacing(12);
    filters->addWidget(m_search, 1);
    filters->addWidget(m_dormitory);
    filters->addWidget(m_year);
    filters->addWidget(m_status);
    filters->addWidget(reset);
    filters->addStretch();

    // The filters stay alive between refreshes; only the table is rebuilt.
    auto *layout = static_cast<QVBoxLayout *>(this->layout());
    layout->insertWidget(1, m_filters);
    layout->insertLayout(2, m_table);

    auto changed = [this] {
        m_page = 0;
        rebuildTable();
    };
    connect(m_search, &QLineEdit::textChanged, this, changed);
    connect(m_dormitory, &QComboBox::currentIndexChanged, this, changed);
    connect(m_year, &QComboBox::currentIndexChanged, this, changed);
    connect(m_status, &QComboBox::currentIndexChanged, this, changed);
    connect(reset, &QPushButton::clicked, this, [this] { clearFilters(); });
}

void StudentsPage::search(const QString &text)
{
    m_search->setText(text);
}

void StudentsPage::clearFilters()
{
    m_search->clear();
    m_dormitory->setCurrentIndex(0);
    m_year->setCurrentIndex(0);
    m_status->setCurrentIndex(0);
}

bool StudentsPage::isFiltering() const
{
    return !m_search->text().trimmed().isEmpty() || m_dormitory->currentIndex() > 0
        || m_year->currentIndex() > 0 || m_status->currentIndex() > 0;
}

void StudentsPage::refresh()
{
    clearPage();
    const int count = m_data.university().getStudentCount();
    setHeading(tr("Students"), count == 1 ? tr("1 student") : tr("%1 students").arg(count));

    QPushButton *add = ui::button(tr("Add student"), "primary", "plus");
    connect(add, &QPushButton::clicked, this,
            [this] { StudentDialog::open(window(), m_data); });
    actions()->addWidget(add);

    const int chosen = m_dormitory->currentData().toInt();
    m_dormitory->blockSignals(true);
    m_dormitory->clear();
    m_dormitory->addItem(tr("Dormitory: All"), 0);
    for (const Dormitory &dormitory : m_data.university().getDormitories()) {
        m_dormitory->addItem(qs(dormitory.getName()), dormitory.getId());
    }
    m_dormitory->setCurrentIndex(qMax(0, m_dormitory->findData(chosen)));
    m_dormitory->blockSignals(false);

    rebuildTable();
}

void StudentsPage::rebuildTable()
{
    ui::clear(m_table);

    const QString needle = m_search->text().trimmed();
    const int dormitory = m_dormitory->currentData().toInt();
    const int year = m_year->currentData().toInt();
    const int status = m_status->currentData().toInt();
    m_matches.clear();
    for (const Student &student : m_data.university().getStudents()) {
        if ((dormitory > 0 && student.getDormitoryId() != dormitory)
            || (year > 0 && student.getAcademicYear() != year)
            || (status >= 0 && int(DataService::status(student)) != status)
            || (!needle.isEmpty()
                && !qs(student.getFullName()).contains(needle, Qt::CaseInsensitive)
                && !QString::number(student.getStudentId()).contains(needle))) {
            continue;
        }
        m_matches.append(student.getStudentId());
    }

    const int pages = qMax(1, int((m_matches.size() + PageSize - 1) / PageSize));
    m_page = qBound(0, m_page, pages - 1);
    const int first = m_page * PageSize;
    const int last = qMin(first + PageSize, int(m_matches.size()));

    auto *all = new QCheckBox;
    auto *head = new QWidget;
    auto *headLayout = new QHBoxLayout(head);
    headLayout->setContentsMargins(0, 0, 0, 0);
    headLayout->setSpacing(12);
    headLayout->addWidget(all);
    headLayout->addWidget(ui::label(tr("Student"), "small"));

    auto *table = new CardTable({390, 140, 76, 152, 76, 168, 40},
                                QList<QWidget *>{head, ui::label(tr("Student ID"), "small"),
                                                 ui::label(tr("Year"), "small"),
                                                 ui::label(tr("Dormitory"), "small"),
                                                 ui::label(tr("Room"), "small"),
                                                 ui::label(tr("Status"), "small"), nullptr});

    for (int i = first; i < last; ++i) {
        const Student &student = *m_data.student(m_matches.at(i));
        const long long id = student.getStudentId();

        auto *who = new QWidget;
        auto *whoLayout = new QHBoxLayout(who);
        whoLayout->setContentsMargins(0, 0, 0, 0);
        whoLayout->setSpacing(12);
        auto *check = new QCheckBox;
        auto *names = new QVBoxLayout;
        names->setSpacing(0);
        names->addStretch();
        names->addWidget(ui::label(DataService::displayName(student), "medium"));
        names->addWidget(ui::label(qs(student.getEmail()), "small"));
        names->addStretch();
        whoLayout->addWidget(check);
        whoLayout->addWidget(new Avatar(student, 36));
        whoLayout->addLayout(names);

        const StudentStatus state = DataService::status(student);
        QLabel *tag = state == StudentStatus::Active ? ui::badge(tr("Active"), "success")
                      : state == StudentStatus::Pending ? ui::badge(tr("Pending"), "warning")
                                                        : ui::badge(tr("Unassigned"), "neutral");
        QToolButton *more = ui::iconButton("more", theme::Ink600, tr("Actions"), 18);

        ClickableFrame *row = table->addRow(
            {who, ui::label(QString::number(id), "mono"),
             ui::label(ui::ordinal(student.getAcademicYear())),
             ui::label(student.isAssigned() ? m_data.dormitoryName(student.getDormitoryId())
                                            : QStringLiteral("—")),
             ui::label(student.isAssigned() ? qs(student.getRoomNumber()) : QStringLiteral("—"),
                       "mono"),
             tag, more});
        row->setProperty("hoverable", true);

        connect(check, &QCheckBox::toggled, row,
                [row](bool on) { ui::setFlag(row, "selected", on); });
        connect(all, &QCheckBox::toggled, check, &QCheckBox::setChecked);
        connect(row, &ClickableFrame::clicked, this, [this, id] { emit studentRequested(id); });
        connect(more, &QToolButton::clicked, this, [this, id, more] {
            QMenu menu(this);
            QAction *view = menu.addAction(tr("View"));
            QAction *edit = menu.addAction(tr("Edit"));
            QAction *remove = menu.addAction(tr("Delete"));
            QAction *picked = menu.exec(more->mapToGlobal(QPoint(0, more->height())));
            if (picked == view) {
                emit studentRequested(id);
            } else if (picked == edit) {
                StudentDialog::open(window(), m_data, id);
            } else if (picked == remove) {
                StudentDialog::confirmDelete(window(), m_data, id);
            }
        });
    }

    if (m_matches.isEmpty()) {
        table->addBody(isFiltering()
            ? ui::emptyState("search", tr("No students match"),
                             tr("Try another name or ID, or clear the filters."),
                             tr("Clear filters"), [this] { clearFilters(); })
            : ui::emptyState("users", tr("No students yet"),
                             tr("Add a student to start assigning rooms."),
                             tr("Add your first student"),
                             [this] { StudentDialog::open(window(), m_data); }));
    } else {
        auto *footer = new QWidget;
        auto *footerLayout = new QHBoxLayout(footer);
        footerLayout->setContentsMargins(0, 0, 0, 0);
        footerLayout->addWidget(ui::label(tr("Showing %1–%2 of %3").arg(first + 1).arg(last)
                                              .arg(m_matches.size()), "small"));
        footerLayout->addStretch();
        footerLayout->addWidget(pager(pages));
        table->addFooter(footer);
    }
    m_table->addWidget(table);
}

QWidget *StudentsPage::pager(int pages)
{
    auto *box = new QWidget;
    auto *layout = new QHBoxLayout(box);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);

    auto add = [&](const QString &text, int target, bool current) {
        QPushButton *button = ui::button(text, current ? "primary" : "secondary", QString(), true);
        button->setEnabled(target >= 0 && target < pages);
        connect(button, &QPushButton::clicked, this, [this, target] {
            m_page = target;
            rebuildTable();
        });
        layout->addWidget(button);
    };

    add(QStringLiteral("‹"), m_page - 1, false);
    int previous = -1;
    for (int i = 0; i < pages; ++i) {
        // First, last and the neighbours of the current page.
        if (i != 0 && i != pages - 1 && qAbs(i - m_page) > 1) {
            continue;
        }
        if (i - previous > 1) {
            layout->addWidget(ui::label(QStringLiteral("…"), "small"));
        }
        add(QString::number(i + 1), i, i == m_page);
        previous = i;
    }
    add(QStringLiteral("›"), m_page + 1, false);
    return box;
}
