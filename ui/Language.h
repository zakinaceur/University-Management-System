#ifndef LANGUAGE_H
#define LANGUAGE_H

#include <QString>

class QApplication;
class QComboBox;

// English, French or Arabic. Widgets read their text when they are built, so
// windows are recreated after the language changes.
namespace lang
{
QString current(); // "en", "fr" or "ar", as last chosen
void save(const QString &code);
// Installs the translation, date and number formats and text direction.
void apply(QApplication &app, const QString &code);
// Lists the languages in their own names and selects the current one.
void fill(QComboBox *box);
}

#endif // LANGUAGE_H
