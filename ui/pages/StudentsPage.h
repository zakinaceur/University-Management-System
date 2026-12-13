#ifndef STUDENTSPAGE_H
#define STUDENTSPAGE_H

#include <QList>

#include "pages/Page.h"

class QComboBox;
class QLineEdit;

// Frames D2, X2 and X3.
class StudentsPage : public Page
{
    Q_OBJECT

public:
    explicit StudentsPage(DataService &data, QWidget *parent = nullptr);

    void refresh() override;
    void search(const QString &text);
    int matchCount() const { return int(m_matches.size()); }

private:
    void clearFilters();
    void rebuildTable();
    bool isFiltering() const;
    QWidget *pager(int pages);

    QLineEdit *m_search;
    QComboBox *m_dormitory;
    QComboBox *m_year;
    QComboBox *m_status;
    QWidget *m_filters;
    class QVBoxLayout *m_table;
    QList<long long> m_matches;
    int m_page = 0;
};

#endif // STUDENTSPAGE_H
