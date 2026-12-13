#ifndef THEME_H
#define THEME_H

#include <QColor>

// Design tokens for widgets that paint in code. Everything that QSS can style
// uses the same values from resources/theme.qss.
namespace theme
{
inline const QColor Primary700{0x0F, 0x76, 0x6E};
inline const QColor Primary600{0x0D, 0x94, 0x88};
inline const QColor Ink900{0x0F, 0x17, 0x2A};
inline const QColor Ink600{0x47, 0x55, 0x69};
inline const QColor Ink400{0x94, 0xA3, 0xB8};
inline const QColor Primary100{0xCC, 0xFB, 0xF1};
inline const QColor Surface{0xFF, 0xFF, 0xFF};
inline const QColor Border{0xE2, 0xE8, 0xF0};
inline const QColor Neutral100{0xF1, 0xF5, 0xF9};
inline const QColor Accent500{0xF5, 0x9E, 0x0B};
inline const QColor Success{0x16, 0xA3, 0x4A};
inline const QColor Warning{0xD9, 0x77, 0x06};
inline const QColor Danger{0xDC, 0x26, 0x26};
inline const QColor Info{0x25, 0x63, 0xEB};

// The smallest window in which every screen fits without scrolling.
inline constexpr int WindowWidth = 1280;
inline constexpr int WindowHeight = 880;

inline constexpr int PanelWidth = 480;

inline constexpr int SidebarWidth = 248;
inline constexpr int TopBarHeight = 64;
inline constexpr int PagePadding = 24;
inline constexpr int ContentMaxWidth = 1100;
inline constexpr int CardGap = 16;
inline constexpr int ControlHeight = 40;
inline constexpr int IconSize = 20;
}

#endif // THEME_H
