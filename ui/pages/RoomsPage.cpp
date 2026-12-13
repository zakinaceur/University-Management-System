#include "pages/RoomsPage.h"

#include <QVBoxLayout>

#include "services/DataService.h"

RoomsPage::RoomsPage(DataService &data, QWidget *parent)
    : Page(data, tr("Rooms"), parent)
{
    fillHeight();
}

void RoomsPage::showBlock(int dormitoryId, const QString &block)
{
    m_filter = RoomFilter();
    m_filter.dormitoryId = dormitoryId;
    m_filter.block = block;
}

void RoomsPage::refresh()
{
    clearPage();
    auto *view = new RoomsView(m_data, m_filter, false);
    connect(view, &RoomsView::roomRequested, this, &Page::roomRequested);
    connect(view, &RoomsView::filterChanged, this, [this] { updateHeading(); });
    body()->addWidget(view, 1);
    updateHeading();
}

void RoomsPage::updateHeading()
{
    const QString dormitory = m_data.dormitoryName(m_filter.dormitoryId);
    setHeading(tr("Rooms"), m_filter.block.isEmpty()
                                ? dormitory
                                : tr("%1 · Block %2").arg(dormitory, m_filter.block));
}
