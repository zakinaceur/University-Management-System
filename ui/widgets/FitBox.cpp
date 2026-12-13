#include "widgets/FitBox.h"

#include <QResizeEvent>
#include <QVBoxLayout>

#include "widgets/Controls.h"

FitBox::FitBox(int rowHeight, int spacing, int chrome, int columns,
               std::function<QWidget *(int)> build, QWidget *parent)
    : QWidget(parent)
    , m_rowHeight(rowHeight)
    , m_spacing(spacing)
    , m_chrome(chrome)
    , m_columns(columns)
    , m_build(std::move(build))
    , m_layout(new QVBoxLayout(this))
{
    m_layout->setContentsMargins(0, 0, 0, 0);
    // The content never decides how tall the box is, the page does.
    m_layout->setSizeConstraint(QLayout::SetNoConstraint);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Ignored);
    setMinimumHeight(chrome + rowHeight);
}

int FitBox::fitting() const
{
    const int rows = (height() - m_chrome + m_spacing) / (m_rowHeight + m_spacing);
    return qMax(1, rows) * m_columns;
}

void FitBox::rebuild()
{
    if (m_perPage == 0) {
        return;
    }
    ui::clear(m_layout);
    m_layout->addWidget(m_build(m_perPage));
    m_layout->addStretch();
}

void FitBox::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    if (fitting() != m_perPage) {
        m_perPage = fitting();
        rebuild();
    }
}
