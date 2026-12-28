#pragma once

#include <QApplication>
#include <QEvent>
#include <QGuiApplication>
#include <QObject>
#include <QPalette>
#include <QStyleHints>
#include <QWidget>
#include <QWindow>

#ifdef _WIN32
// clang-format off
#include <windows.h>
#include <dwmapi.h>
// clang-format on
#ifdef _MSC_VER
#pragma comment( lib, "dwmapi.lib" )
#endif
#endif

namespace cxs::fluent
{

inline bool effectiveDarkMode ( int selectedTheme = 0 )
{
    if ( selectedTheme == 1 )
        return false;
    if ( selectedTheme == 2 )
        return true;
    if ( const auto* hints = QGuiApplication::styleHints () )
    {
        if ( hints->colorScheme () == Qt::ColorScheme::Dark )
            return true;
        if ( hints->colorScheme () == Qt::ColorScheme::Light )
            return false;
    }
    return QGuiApplication::palette ().color ( QPalette::Window ).lightness () < 128;
}

inline void applyWin11Titlebar ( WId wid, bool dark )
{
#ifdef _WIN32
    if ( !wid )
        return;
    HWND hwnd  = reinterpret_cast<HWND> ( wid );
    BOOL value = dark ? TRUE : FALSE;
    if ( FAILED ( DwmSetWindowAttribute ( hwnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &value, sizeof ( value ) ) ) )
    {
        DwmSetWindowAttribute ( hwnd, 19, &value, sizeof ( value ) );
    }
    const DWORD corner = 2 /* DWMWCP_ROUND */;
    DwmSetWindowAttribute ( hwnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &corner, sizeof ( corner ) );
    // COLORREF uses 0x00BBGGRR byte order.
    const COLORREF borderColor  = dark ? 0x004B372EU : 0x00E1D5CBU; // #2E374B / #CBD5E1
    const COLORREF captionColor = dark ? 0x002E211CU : 0x00FCFAF8U; // #1C212E / #F8FAFC
    const COLORREF textColor    = dark ? 0x00F9F5F1U : 0x002A170FU; // #F1F5F9 / #0F172A
    DwmSetWindowAttribute ( hwnd, 34 /* DWMWA_BORDER_COLOR */, &borderColor, sizeof ( borderColor ) );
    DwmSetWindowAttribute ( hwnd, 35 /* DWMWA_CAPTION_COLOR */, &captionColor, sizeof ( captionColor ) );
    DwmSetWindowAttribute ( hwnd, 36 /* DWMWA_TEXT_COLOR */, &textColor, sizeof ( textColor ) );
#else
    Q_UNUSED ( wid );
    Q_UNUSED ( dark );
#endif
}

inline QString fluentPopupStyleSheet ( bool dark )
{
    if ( dark )
    {
        return QStringLiteral (
            "QDialog, QMessageBox {"
            "  background-color: #1C212E;"
            "  color: #F1F5F9;"
            "}"
            "QDialog QLabel, QMessageBox QLabel {"
            "  color: #E2E8F0;"
            "  background: transparent;"
            "}"
            "QDialog QPushButton, QMessageBox QPushButton {"
            "  background-color: #273042;"
            "  color: #F8FAFC;"
            "  border: 1px solid #3B475E;"
            "  border-radius: 6px;"
            "  padding: 6px 16px;"
            "  min-width: 76px;"
            "  min-height: 28px;"
            "}"
            "QDialog QPushButton:hover, QMessageBox QPushButton:hover {"
            "  background-color: #323E55;"
            "  border-color: #4F6080;"
            "}"
            "QDialog QPushButton:pressed, QMessageBox QPushButton:pressed {"
            "  background-color: #1E2636;"
            "}"
            "QDialog QPushButton:default, QMessageBox QPushButton:default {"
            "  background-color: #2563EB;"
            "  color: #FFFFFF;"
            "  border-color: #3B82F6;"
            "}"
            "QDialog QPushButton:default:hover, QMessageBox QPushButton:default:hover {"
            "  background-color: #3B82F6;"
            "}"
            "QDialog QPushButton:disabled, QMessageBox QPushButton:disabled {"
            "  background-color: #1F2633;"
            "  color: #64748B;"
            "  border-color: #2B3445;"
            "}"
            "QDialog QLineEdit, QDialog QTextEdit, QDialog QPlainTextEdit, QDialog QSpinBox, QDialog QComboBox {"
            "  background-color: #121722;"
            "  color: #F1F5F9;"
            "  border: 1px solid #334155;"
            "  border-radius: 6px;"
            "  padding: 5px 8px;"
            "}"
            "QDialog QComboBox QAbstractItemView {"
            "  background-color: #1C212E;"
            "  color: #F1F5F9;"
            "  selection-background-color: #2563EB;"
            "  border: 1px solid #3B475E;"
            "}"
            "QDialog QCheckBox, QMessageBox QCheckBox {"
            "  color: #E2E8F0;"
            "  spacing: 6px;"
            "}"
        );
    }
    return QStringLiteral (
        "QDialog, QMessageBox {"
        "  background-color: #F8FAFC;"
        "  color: #0F172A;"
        "}"
        "QDialog QLabel, QMessageBox QLabel {"
        "  color: #1E293B;"
        "  background: transparent;"
        "}"
        "QDialog QPushButton, QMessageBox QPushButton {"
        "  background-color: #FFFFFF;"
        "  color: #0F172A;"
        "  border: 1px solid #CBD5E1;"
        "  border-radius: 6px;"
        "  padding: 6px 16px;"
        "  min-width: 76px;"
        "  min-height: 28px;"
        "}"
        "QDialog QPushButton:hover, QMessageBox QPushButton:hover {"
        "  background-color: #F1F5F9;"
        "  border-color: #94A3B8;"
        "}"
        "QDialog QPushButton:pressed, QMessageBox QPushButton:pressed {"
        "  background-color: #E2E8F0;"
        "}"
        "QDialog QPushButton:default, QMessageBox QPushButton:default {"
        "  background-color: #2563EB;"
        "  color: #FFFFFF;"
        "  border-color: #1D4ED8;"
        "}"
        "QDialog QPushButton:default:hover, QMessageBox QPushButton:default:hover {"
        "  background-color: #1D4ED8;"
        "}"
        "QDialog QPushButton:disabled, QMessageBox QPushButton:disabled {"
        "  background-color: #F1F5F9;"
        "  color: #94A3B8;"
        "  border-color: #E2E8F0;"
        "}"
        "QDialog QLineEdit, QDialog QTextEdit, QDialog QPlainTextEdit, QDialog QSpinBox, QDialog QComboBox {"
        "  background-color: #FFFFFF;"
        "  color: #0F172A;"
        "  border: 1px solid #CBD5E1;"
        "  border-radius: 6px;"
        "  padding: 5px 8px;"
        "}"
        "QDialog QComboBox QAbstractItemView {"
        "  background-color: #FFFFFF;"
        "  color: #0F172A;"
        "  selection-background-color: #2563EB;"
        "  selection-color: #FFFFFF;"
        "  border: 1px solid #CBD5E1;"
        "}"
        "QDialog QCheckBox, QMessageBox QCheckBox {"
        "  color: #1E293B;"
        "  spacing: 6px;"
        "}"
    );
}

class PopupThemeController final : public QObject
{
    int themeModeValue = 0;

public:
    explicit PopupThemeController ( QApplication* app )
        : QObject ( app )
    {
        if ( app )
        {
            app->installEventFilter ( this );
            if ( auto* hints = QGuiApplication::styleHints () )
            {
                QObject::connect (
                    hints,
                    &QStyleHints::colorSchemeChanged,
                    this,
                    [ this ] ( Qt::ColorScheme )
                    {
                        refreshAll ();
                    }
                );
            }
            refreshAll ();
        }
    }

    void setThemeMode ( int mode )
    {
        themeModeValue = mode;
        refreshAll ();
    }

    void refreshAll () const
    {
        const bool dark = effectiveDarkMode ( themeModeValue );
        if ( auto* app = qobject_cast<QApplication*> ( QCoreApplication::instance () ) )
        {
            // Keep the rules on the application so open dialogs inherit theme changes.
            app->setStyleSheet ( fluentPopupStyleSheet ( dark ) );
        }
        for ( QWindow* win : QGuiApplication::topLevelWindows () )
        {
            if ( win && win->handle () )
                applyWin11Titlebar ( win->winId (), dark );
        }
    }

protected:
    bool eventFilter ( QObject* watched, QEvent* event ) override
    {
        const auto t = event->type ();
        if ( t == QEvent::Show || t == QEvent::WinIdChange || t == QEvent::ThemeChange
             || t == QEvent::ApplicationPaletteChange )
        {
            const bool dark = effectiveDarkMode ( themeModeValue );
            if ( auto* w = qobject_cast<QWidget*> ( watched ) )
            {
                // WinIdChange also fires during teardown. winId() would recreate the window.
                if ( w->isWindow () )
                    applyWin11Titlebar ( w->internalWinId (), dark );
            }
            else if ( auto* win = qobject_cast<QWindow*> ( watched ) )
            {
                if ( win->isTopLevel () && win->handle () )
                    applyWin11Titlebar ( win->winId (), dark );
            }
        }
        return QObject::eventFilter ( watched, event );
    }
};

inline PopupThemeController* install ( QApplication& app )
{
    static PopupThemeController* controller = nullptr;
    if ( !controller )
        controller = new PopupThemeController ( &app );
    return controller;
}

} // namespace cxs::fluent
