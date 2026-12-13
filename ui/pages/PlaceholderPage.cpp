#include "pages/PlaceholderPage.h"

#include <QDate>
#include <QFrame>
#include <QLabel>
#include <QLocale>
#include <QVBoxLayout>

PlaceholderPage::PlaceholderPage(const QString &title, int milestone, QWidget *parent)
    : Page(title, parent)
{
    setSubtitle(QLocale::c().toString(QDate::currentDate(), QStringLiteral("dddd, dd/MM/yyyy")));

    auto *card = new QFrame;
    card->setObjectName(QStringLiteral("card"));
    card->setMinimumHeight(240);

    auto *note = new QLabel(tr("This screen is built in milestone %1.").arg(milestone));
    note->setProperty("role", "muted");
    auto *layout = new QVBoxLayout(card);
    layout->addWidget(note, 0, Qt::AlignCenter);

    contentLayout()->addWidget(card);
    contentLayout()->addStretch();
}
