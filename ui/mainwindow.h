#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>

#include "PageId.h"

class Page;
class QStackedWidget;
class Sidebar;
class TopBar;

// The app shell: sidebar on the left, top bar over the stacked pages.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    void showPage(PageId id);

private:
    void addPage(Page *page);

    Sidebar *m_sidebar;
    TopBar *m_topBar;
    QStackedWidget *m_stack;
    QVector<Page *> m_pages;
};

#endif // MAINWINDOW_H
