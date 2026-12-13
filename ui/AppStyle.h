#ifndef APPSTYLE_H
#define APPSTYLE_H

class QApplication;

namespace appstyle
{
// Registers the bundled fonts, then applies the font, palette and theme.qss.
// Returns false when a font or the stylesheet could not be loaded.
bool apply(QApplication &app);
// Re-reads theme.qss, mirrored when the app runs right to left.
bool applySheet(QApplication &app);
}

#endif // APPSTYLE_H
