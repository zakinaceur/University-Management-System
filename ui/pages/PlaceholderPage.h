#ifndef PLACEHOLDERPAGE_H
#define PLACEHOLDERPAGE_H

#include "pages/Page.h"

// Stands in for a screen until its milestone is built.
class PlaceholderPage : public Page
{
    Q_OBJECT

public:
    PlaceholderPage(const QString &title, int milestone, QWidget *parent = nullptr);
};

#endif // PLACEHOLDERPAGE_H
