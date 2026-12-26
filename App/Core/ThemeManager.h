// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Theme management types and singleton ThemeManager.
 */

#pragma once

#include <QColor>
#include <QObject>
#include <QStringList>
#include <QPalette>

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

    /// Applies \a theme colors to all color attributes in this object.
    void setTheme(const Theme theme);

    // --- Members: Scene Colors ---

    QColor m_sceneBgBrush;
    QColor m_sceneBgDots;

    // --- Members: Selection Colors ---

    QColor m_selectionBrush;
    QColor m_selectionPen;

    // --- Members: Label Colors ---

    QColor m_graphicElementLabelColor;

    // --- Members: Annotation Colors (text, notes) ---

    QColor m_annotationGray;
    QColor m_annotationBlue;
    QColor m_annotationGreen;
    QColor m_annotationOrange;
    QColor m_annotationPurple;
    QColor m_annotationNoteFill; ///< Background of a note in the default color.
    QColor m_annotationNoteInk;  ///< Text over m_annotationNoteFill.

    /// The names annotationColor() understands, in the order they are offered to the user.
    static QStringList annotationColorNames();

    /// The shade this theme uses for the annotation color \a name. Files store the name, not the
    /// shade, so a text stays readable in both themes. Unknown names give the label color.
    QColor annotationColor(const QString &name) const;

    /// Background for a note in the annotation color \a name: a light tint over the canvas.
    QColor annotationFill(const QString &name) const;

    /// The shade of the annotation color \a name for words over a note in the color \a note: as
    /// close to annotationColor() as it can be and still be easy to read.
    QColor annotationInk(const QString &name, const QString &note) const;

    // --- Members: Connection Colors ---

    QColor m_connectionUnknown;
    QColor m_connectionInactive;
    QColor m_connectionActive;
    QColor m_connectionError = QColor(Qt::red);
    QColor m_connectionSelected;

    // --- Members: Port Brush Colors ---

    QColor m_portUnknownBrush;
    QColor m_portInactiveBrush;
    QColor m_portActiveBrush;
    QColor m_portErrorBrush;

    // --- Members: Port Pen Colors ---

    QColor m_portUnknownPen;
    QColor m_portInactivePen;
    QColor m_portActivePen;
    QColor m_portErrorPen;

    // --- Members: Port Hover ---

    QColor m_portHoverPort;

    // --- Members: Highlight ---

    QColor m_highlight; ///< Around the wires and wireless nodes the selection is connected to.

    // --- Members: Port Hover Label ---

    QColor m_portHoverLabelBg;
    QColor m_portHoverLabelText;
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

    /// Returns the resource path prefix for the current theme (e.g. "dark" or "light").
    static QString themePath();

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
    /// Qt 6.5+: reads QStyleHints::colorScheme(). Qt < 6.5: palette lightness heuristic.
    static Theme resolveSystemTheme();

    /// Called when the OS color scheme changes (connected to QStyleHints::colorSchemeChanged on Qt 6.5+).
    void onSystemColorSchemeChanged();

    // --- Members ---

    Theme m_theme = Theme::System;
    ThemeAttributes m_attributes;
};
