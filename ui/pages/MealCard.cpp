#include "pages/MealCard.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMouseEvent>
#include <QPainter>
#include <QPushButton>
#include <QStyledItemDelegate>
#include <QTime>
#include <QTimer>
#include <QVBoxLayout>

#include "Icons.h"
#include "Theme.h"
#include "widgets/Controls.h"

namespace
{
constexpr int RowHeight = 40;
constexpr int MaxDishes = 9; // more would not fit on the screen

QRect trashArea(const QStyleOptionViewItem &option)
{
    const QRect &row = option.rect;
    return QStyle::visualRect(option.direction, row,
                              QRect(row.right() - 24, row.center().y() - 12, 24, 24));
}

// Paints "grip  dish  trash" and keeps the text editable in place.
class DishDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override
    {
        const QRect row = option.rect;
        painter->save();
        const QRect grip = QStyle::visualRect(option.direction, row,
                                              QRect(row.left(), row.center().y() - 7, 14, 14));
        painter->drawPixmap(grip.topLeft(), icons::pixmap("grip", theme::Ink400, 14));
        painter->setLayoutDirection(option.direction);
        painter->setPen(theme::Ink900);
        painter->setFont(option.font);
        painter->drawText(QStyle::visualRect(option.direction, row, row.adjusted(24, 0, -28, 0)),
                          Qt::AlignVCenter | Qt::AlignLeading,
                          index.data().toString());
        painter->drawPixmap(trashArea(option).left() + 5, row.center().y() - 7,
                            icons::pixmap("trash", theme::Ink400, 14));
        painter->setPen(theme::Border);
        painter->drawLine(row.bottomLeft(), row.bottomRight());
        painter->restore();
    }

    QSize sizeHint(const QStyleOptionViewItem &, const QModelIndex &) const override
    {
        return {100, RowHeight};
    }

    void updateEditorGeometry(QWidget *editor, const QStyleOptionViewItem &option,
                              const QModelIndex &) const override
    {
        editor->setGeometry(QStyle::visualRect(option.direction, option.rect,
                                              option.rect.adjusted(20, 2, -28, -2)));
    }

    bool editorEvent(QEvent *event, QAbstractItemModel *model,
                     const QStyleOptionViewItem &option, const QModelIndex &index) override
    {
        if (event->type() == QEvent::MouseButtonRelease
            && trashArea(option).contains(
                static_cast<QMouseEvent *>(event)->position().toPoint())) {
            model->removeRow(index.row());
            return true;
        }
        return QStyledItemDelegate::editorEvent(event, model, option, index);
    }
};

QLineEdit *timeField(const std::string &value)
{
    auto *field = new QLineEdit(QString::fromStdString(value));
    field->setInputMask(QStringLiteral("99:99"));
    field->setProperty("compact", true);
    field->setAlignment(Qt::AlignCenter);
    field->setFixedWidth(76);
    return field;
}
}

MealCard::MealCard(MealType type, const Meal &meal, QWidget *parent)
    : QFrame(parent)
    , m_original(meal)
    , m_start(timeField(meal.startTime))
    , m_end(timeField(meal.endTime))
    , m_items(new QListWidget)
    , m_note(new QLineEdit(QString::fromStdString(meal.note)))
{
    setObjectName(QStringLiteral("card"));

    auto *header = new QFrame;
    header->setObjectName(QStringLiteral("mealHeader"));
    header->setFixedHeight(40);
    auto *icon = new QLabel;
    icon->setPixmap(icons::pixmap("utensils", theme::Warning, 16));
    auto *headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(12, 0, 12, 0);
    headerLayout->addWidget(icon);
    headerLayout->addWidget(
        ui::label(ui::mealName(int(type)), "h3"));
    headerLayout->addStretch();

    auto *hours = new QHBoxLayout;
    hours->addWidget(m_start);
    hours->addWidget(ui::label(tr("to"), "small"));
    hours->addWidget(m_end);
    hours->addStretch();

    m_items->setFrameShape(QFrame::NoFrame);
    m_items->setItemDelegate(new DishDelegate(m_items));
    m_items->setDragDropMode(QAbstractItemView::InternalMove);
    m_items->setEditTriggers(QAbstractItemView::DoubleClicked
                             | QAbstractItemView::EditKeyPressed);
    m_items->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_items->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_items->setToolTip(tr("Double-click to rename, drag to reorder"));
    for (const std::string &item : meal.items) {
        auto *entry = new QListWidgetItem(QString::fromStdString(item), m_items);
        entry->setFlags(entry->flags() | Qt::ItemIsEditable);
    }

    m_add = ui::link(tr("+ Add item"));
    QPushButton *add = m_add;
    m_note->setObjectName(QStringLiteral("mealNote"));
    m_note->setPlaceholderText(tr("Note (optional)"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(8);
    layout->addWidget(header);
    layout->addLayout(hours);
    layout->addWidget(m_items);
    layout->addWidget(add, 0, Qt::AlignLeft);
    layout->addWidget(m_note);
    fitList();

    connect(add, &QPushButton::clicked, this, [this] {
        auto *entry = new QListWidgetItem(QString(), m_items);
        entry->setFlags(entry->flags() | Qt::ItemIsEditable);
        fitList();
        m_items->editItem(entry);
    });
    // An item left empty is dropped.
    connect(m_items->itemDelegate(), &QAbstractItemDelegate::closeEditor, this, [this] {
        QTimer::singleShot(0, this, [this] {
            for (int i = m_items->count() - 1; i >= 0; --i) {
                if (m_items->item(i)->text().trimmed().isEmpty()) {
                    delete m_items->takeItem(i);
                }
            }
            fitList();
        });
    });
    connect(m_items, &QListWidget::itemChanged, this, [this] { scheduleSave(); });
    connect(m_items->model(), &QAbstractItemModel::rowsRemoved, this, [this] { scheduleSave(); });
    connect(m_items->model(), &QAbstractItemModel::rowsMoved, this, [this] { scheduleSave(); });
    connect(m_start, &QLineEdit::editingFinished, this, [this] { scheduleSave(); });
    connect(m_end, &QLineEdit::editingFinished, this, [this] { scheduleSave(); });
    connect(m_note, &QLineEdit::editingFinished, this, [this] { scheduleSave(); });
}

Meal MealCard::meal() const
{
    Meal result = m_original;
    auto time = [](const QLineEdit *field, const std::string &fallback) {
        return QTime::fromString(field->text(), "HH:mm").isValid() ? field->text().toStdString()
                                                                   : fallback;
    };
    result.startTime = time(m_start, m_original.startTime);
    result.endTime = time(m_end, m_original.endTime);
    result.note = m_note->text().trimmed().toStdString();
    result.items.clear();
    for (int i = 0; i < m_items->count(); ++i) {
        const QString text = m_items->item(i)->text().trimmed();
        if (!text.isEmpty()) {
            result.items.push_back(text.toStdString());
        }
    }
    return result;
}

void MealCard::fitList()
{
    m_items->setFixedHeight(m_items->count() * RowHeight + 2);
    m_add->setVisible(m_items->count() < MaxDishes);
}

// A drag reports several model changes; save once, when they are all done.
void MealCard::scheduleSave()
{
    if (m_savePending) {
        return;
    }
    m_savePending = true;
    QTimer::singleShot(0, this, [this] {
        m_savePending = false;
        fitList();
        emit edited();
    });
}
