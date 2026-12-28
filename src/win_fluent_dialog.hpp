#pragma once

#include <QApplication>
#include <QDialog>
#include <QEvent>
#include <QGuiApplication>
#include <QMessageBox>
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
            "QDialog QLineEdit, QDialog QPlainTextEdit, QDialog QSpinBox {"
            "  background-color: #121722;"
            "  color: #F1F5F9;"
            "  border: 1px solid #334155;"
            "  border-radius: 6px;"
            "  padding: 5px 8px;"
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
        "QDialog QLineEdit, QDialog QPlainTextEdit, QDialog QSpinBox {"
        "  background-color: #FFFFFF;"
        "  color: #0F172A;"
        "  border: 1px solid #CBD5E1;"
        "  border-radius: 6px;"
        "  padding: 5px 8px;"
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
            app->setStyleSheet ( fluentPopupStyleSheet ( dark ) );
        }
        for ( QWindow* win : QGuiApplication::topLevelWindows () )
        {
            if ( win && win->winId () )
                applyWin11Titlebar ( win->winId (), dark );
        }
        for ( QWidget* w : QApplication::topLevelWidgets () )
        {
            if ( w && w->isWindow () && ( qobject_cast<QDialog*> ( w ) || w->isVisible () ) )
                applyWin11Titlebar ( w->winId (), dark );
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
                if ( w->isWindow () )
                {
                    if ( qobject_cast<QDialog*> ( w ) )
                        w->setStyleSheet ( fluentPopupStyleSheet ( dark ) );
                    applyWin11Titlebar ( w->winId (), dark );
                }
            }
            else if ( auto* win = qobject_cast<QWindow*> ( watched ) )
            {
                if ( win->isTopLevel () )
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
