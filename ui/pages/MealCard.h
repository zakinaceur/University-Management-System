#ifndef MEALCARD_H
#define MEALCARD_H

#include <QFrame>

#include "RestaurantMenu.h"

class QLineEdit;
class QListWidget;
class QPushButton;

// Editor of one meal: hours, a draggable list of dishes and a note.
class MealCard : public QFrame
{
    Q_OBJECT

public:
    MealCard(MealType type, const Meal &meal, QWidget *parent = nullptr);

    Meal meal() const;

signals:
    void edited();

private:
    void fitList();
    void scheduleSave();

    Meal m_original;
    QLineEdit *m_start;
    QLineEdit *m_end;
    QListWidget *m_items;
    QPushButton *m_add = nullptr;
    QLineEdit *m_note;
    bool m_savePending = false;
};

#endif // MEALCARD_H
