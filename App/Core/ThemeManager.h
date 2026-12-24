// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Theme management types and singleton ThemeManager.
 */

#pragma once

#include <QBrush>
#include <QColor>
#include <QObject>
#include <QPalette>
#include <QPen>

#include "App/Core/Application.h"

/// Enumeration of available application themes.
enum class Theme { Light, Dark, System };

/**
 * \class ThemeAttributes
 * \brief Contains all color attributes for a theme.
 *
 * This class holds all the color-related attributes used throughout the
 * application UI, including colors for the scene background, selection
 * indicators, connections, ports, and other UI elements.
 */
class ThemeAttributes
{
public:
    // --- Theme Setup ---

    /// Applies \a theme colors to all color attributes in this object; System, which ThemeManager resolves first, is
    /// drawn as Light.
    void setTheme(const Theme theme);

    /// Returns the theme these attributes are of, Light or Dark: Light until setTheme() is called.
    Theme theme() const { return m_theme; }

    // --- Members: Scene Colors ---

    QColor m_sceneBgBrush;
    QColor m_sceneBgDots;

    // --- Members: Selection Colors ---

    QColor m_selectionBrush;
    QColor m_selectionPen;

    // --- Members: Label Colors ---

    QColor m_elementLabelColor;

    // --- Members: Connection Colors ---

    QColor m_connectionUnknown;
    QColor m_connectionInactive;
    QColor m_connectionActive;
    QColor m_connectionError = QColor(Qt::red);
    QColor m_connectionSelected;

    // --- Members: Port Brush Colors ---

    QBrush m_portUnknownBrush;
    QBrush m_portInactiveBrush;
    QBrush m_portActiveBrush;
    QBrush m_portErrorBrush;

    // --- Members: Port Pen Colors ---

    QPen m_portUnknownPen;
    QPen m_portInactivePen;
    QPen m_portActivePen;
    QPen m_portErrorPen;

    // --- Members: Port Hover ---

    QColor m_portHoverPort;

    // --- Members: Port Hover Label ---

    QColor m_portHoverLabelBg;
    QColor m_portHoverLabelText;

private:
    Theme m_theme = Theme::Light;
};

/**
 * \class ThemeManager
 * \brief Singleton class for managing application themes.
 *
 * ThemeManager provides a central point for accessing and changing the
 * application theme. It maintains the current theme setting and notifies
 * the application when the theme changes.
 */
class ThemeManager : public QObject
{
    Q_OBJECT

public:
    /// Returns the singleton ThemeManager instance.
    static ThemeManager &instance()
    {
        static ThemeManager instance;
        return instance;
    }

    /// Returns the currently active theme.
    static Theme theme();

    /// Returns the current ThemeAttributes color set.
    static const ThemeAttributes &attributes();

    // --- Theme Management ---

    /// Switches the application to \a theme and emits themeChanged().
    static void setTheme(const Theme theme);

    /// Returns the effective theme (Light or Dark), resolving System to the OS preference.
    static Theme effectiveTheme();

signals:
    // --- Signals ---

    /// Emitted whenever the active theme changes.
    void themeChanged();

private:
    // --- Lifecycle ---

    explicit ThemeManager(QObject *parent = nullptr);

    /// Resolves Theme::System to Light or Dark based on the OS color scheme.
    /// Reads QStyleHints::colorScheme().
    static Theme resolveSystemTheme();

    /// Called when the OS color scheme changes (connected to QStyleHints::colorSchemeChanged).
    void onSystemColorSchemeChanged();

    // --- Members ---

    Theme m_theme = Theme::System;
    ThemeAttributes m_attributes;
};
