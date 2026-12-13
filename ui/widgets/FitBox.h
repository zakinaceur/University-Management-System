#ifndef FITBOX_H
#define FITBOX_H

#include <QWidget>

#include <functional>

class QVBoxLayout;

// Takes the height left on a page and builds only as many rows as fit in it, so
// that long lists are paged instead of scrolled.
class FitBox : public QWidget
{
    Q_OBJECT

public:
    // chrome: height used by everything that is not a row (header, pager).
    // build: returns the content for at most "perPage" items.
    FitBox(int rowHeight, int spacing, int chrome, int columns,
           std::function<QWidget *(int perPage)> build, QWidget *parent = nullptr);

    void rebuild(); // call after the items or the page number change

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    int fitting() const;

    int m_rowHeight;
    int m_spacing;
    int m_chrome;
    int m_columns;
    int m_perPage = 0; // 0 until the box has a size
    std::function<QWidget *(int)> m_build;
    QVBoxLayout *m_layout;
};

#endif // FITBOX_H
