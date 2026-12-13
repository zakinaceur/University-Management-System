#ifndef OVERLAY_H
#define OVERLAY_H

#include <QWidget>

class QDialog;
class QFrame;

// Dims a window. With a panel it becomes the details drawer on the right; Esc
// or a click on the dimmed part closes it.
class Overlay : public QWidget
{
    Q_OBJECT

public:
    explicit Overlay(QWidget *window);

    void setPanel(QWidget *content);
    void closeOverlay();

    // Shows a modal dialog centred over the dimmed window.
    static int exec(QWidget *window, QDialog &dialog);

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void placePanel();

    QFrame *m_panel = nullptr;
    bool m_dismissable = false;
};

#endif // OVERLAY_H
