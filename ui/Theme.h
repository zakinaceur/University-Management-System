#ifndef THEME_H
#define THEME_H

#include <QColor>

// Design tokens for widgets that paint in code. Everything that QSS can style
// uses the same values from resources/theme.qss.
namespace theme
{
inline const QColor Primary700{0x0F, 0x76, 0x6E};
inline const QColor Ink900{0x0F, 0x17, 0x2A};
inline const QColor Ink600{0x47, 0x55, 0x69};
inline const QColor Ink400{0x94, 0xA3, 0xB8};
inline const QColor Primary100{0xCC, 0xFB, 0xF1};
inline const QColor Surface{0xFF, 0xFF, 0xFF};

inline constexpr int SidebarWidth = 248;
inline constexpr int TopBarHeight = 64;
inline constexpr int PagePadding = 32;
inline constexpr int ContentMaxWidth = 1100;
inline constexpr int CardGap = 24;
inline constexpr int ControlHeight = 40;
inline constexpr int IconSize = 20;
}

#endif // THEME_H
