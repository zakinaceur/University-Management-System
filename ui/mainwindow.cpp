#include "mainwindow.h"

#include <QHBoxLayout>
#include <QScreen>
#include <QScrollArea>
#include <QStackedWidget>
#include <QVBoxLayout>

#include "Theme.h"
#include "pages/PlaceholderPage.h"
#include "widgets/Sidebar.h"
#include "widgets/TopBar.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_sidebar(new Sidebar)
    , m_topBar(new TopBar)
    , m_stack(new QStackedWidget)
{
    setWindowTitle(QStringLiteral("UNIDORMS"));

    auto *main = new QVBoxLayout;
    main->setSpacing(0);
    main->addWidget(m_topBar);
    main->addWidget(m_stack, 1);

    auto *central = new QWidget;
    auto *layout = new QHBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(m_sidebar);
    layout->addLayout(main, 1);
    setCentralWidget(central);

    // Same order as PageId.
    addPage(new PlaceholderPage(tr("Dashboard"), 8));
    addPage(new PlaceholderPage(tr("Students"), 5));
    addPage(new PlaceholderPage(tr("Dormitories"), 6));
    addPage(new PlaceholderPage(tr("Rooms"), 6));
    addPage(new PlaceholderPage(tr("Restaurant"), 7));

    connect(m_sidebar, &Sidebar::pageRequested, this, &MainWindow::showPage);
    showPage(PageId::Dashboard);

    setMinimumSize(1280, 800);
    QSize preferred(1440, 1024);
    if (const QScreen *current = screen()) {
        preferred = preferred.boundedTo(current->availableSize());
    }
    resize(preferred);
}

void MainWindow::showPage(PageId id)
{
    const int index = static_cast<int>(id);
    if (index < 0 || index >= m_pages.size()) {
        return;
    }
    Page *page = m_pages.at(index);
    page->refresh();
    m_stack->setCurrentIndex(index);
    m_sidebar->setCurrentPage(id);
    m_topBar->setTitle(page->title());
}

void MainWindow::addPage(Page *page)
{
    page->setMaximumWidth(theme::ContentMaxWidth);

    auto *host = new QWidget;
    host->setObjectName(QStringLiteral("page"));
    auto *centred = new QHBoxLayout(host);
    centred->setContentsMargins(theme::PagePadding, theme::PagePadding,
                                theme::PagePadding, theme::PagePadding);
    centred->addStretch(1);
    centred->addWidget(page, 1000);
    centred->addStretch(1);

    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setWidget(host);

    m_pages.append(page);
    m_stack->addWidget(scroll);
}
