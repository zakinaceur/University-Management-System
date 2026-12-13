#ifndef PANELS_H
#define PANELS_H

#include <QWidget>

class DataService;
class QVBoxLayout;

// Contents of the drawer on the right. Rebuilds itself when data changes.
class DrawerPanel : public QWidget
{
    Q_OBJECT

public:
    explicit DrawerPanel(DataService &data, QWidget *parent = nullptr);

    void rebuild();

signals:
    void closeRequested();

protected:
    virtual void fill(QVBoxLayout *layout) = 0;
    DataService &m_data;

private:
    QVBoxLayout *m_layout;
};

// Frames D3.
class StudentPanel : public DrawerPanel
{
    Q_OBJECT

public:
    StudentPanel(DataService &data, long long id, QWidget *parent = nullptr);

protected:
    void fill(QVBoxLayout *layout) override;

private:
    long long m_id;
    int m_tab = 0;
};

// Frames D8.
class RoomPanel : public DrawerPanel
{
    Q_OBJECT

public:
    RoomPanel(DataService &data, int dormitoryId, const QString &block, const QString &room,
              QWidget *parent = nullptr);

protected:
    void fill(QVBoxLayout *layout) override;

private:
    int m_dormitoryId;
    QString m_block;
    QString m_room;
};

#endif // PANELS_H
