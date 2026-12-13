#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPointer>
#include <QVector>

#include "PageId.h"

class DashboardPage;
class DataService;
class DormitoriesPage;
class DrawerPanel;
class Overlay;
class Page;
class QStackedWidget;
class RestaurantPage;
class RoomsPage;
class Sidebar;
class StudentsPage;
class ToastStack;
class TopBar;

// The app shell: sidebar on the left, top bar over the stacked pages, plus the
// drawer and the toasts that float above them.
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(DataService &data, QWidget *parent = nullptr);

    void showPage(PageId id);
    void openStudent(long long id);
    void openRoom(int dormitoryId, const QString &block, const QString &room);

signals:
    void logoutRequested();
    void languageChosen(const QString &code);

private:
    void addPage(Page *page);
    void openPanel(DrawerPanel *panel);
    void refreshCurrent();
    void updateTitle();
    void search(const QString &text);

    DataService &m_data;
    Sidebar *m_sidebar;
    TopBar *m_topBar;
    QStackedWidget *m_stack;
    DashboardPage *m_dashboard;
    StudentsPage *m_students;
    DormitoriesPage *m_dormitories;
    RoomsPage *m_rooms;
    RestaurantPage *m_restaurant;
    ToastStack *m_toasts = nullptr;
    QPointer<Overlay> m_overlay;
    QPointer<DrawerPanel> m_panel;
    QVector<Page *> m_pages;
};

#endif // MAINWINDOW_H
