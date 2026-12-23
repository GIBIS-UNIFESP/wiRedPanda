// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Graphic element for the LED output indicator.
 */

#pragma once

#include "App/Element/Element.h"

/**
 * \class Led
 * \brief LED output element that lights up when its input is logic-1.
 *
 * \details Supports multiple colors (white, red, green, blue, purple).
 * The displayed pixmap switches between on/off variants when the logic state changes.
 */
class Led : public Element
{
    Q_OBJECT

    friend class TestLED;

public:
    /// Default color name. Single source of truth: used by the member
    /// initializer and serialization's default-elision check.
    static constexpr const char *kDefaultColor = "White";

    // --- Lifecycle ---

    /// Constructs the element with optional \a parent.
    explicit Led(QGraphicsItem *parent = nullptr);

    // --- Color State ---

    /// Returns the current LED color name.
    QString color() const override;

    /// Returns a string describing the current color for the element editor.
    QString genericProperties() override;
    /// Sets the LED color to \a color.
    void setColor(const QString &color) override;

    // --- Visual ---

    /// Refreshes the visual appearance based on current state.
    void refresh() override;
    /// \reimp
    void setAppearance(const bool useDefaultAppearance, const QString &fileName) override;
    /// \reimp
    QList<std::pair<int, QString>> appearanceStates() const override;

    /// Propagates input values to matching outputs.
    void updateLogic() override;

    /// Offers the colour only to a single-input LED, then lays the ports out.
    void updatePortsProperties() override;

    /// The inputs, numbered from 1.
    std::optional<PortAttributes> inputAttributes(int index) const override;

    // --- Serialization ---

    /// \reimp
    void readTrailer(QDataStream &stream, const SerializationContext &context, ElementRecord &record) const override;
    void applyTrailer(const ElementRecord &record, SerializationContext &context) override;
    /// \reimp
    void save(QDataStream &stream, SerializationOptions options) const override;

private:
    // --- Internal methods ---

    int colorIndex();

    // --- Members ---

    QString m_color = kDefaultColor;
    int m_colorIndex = 0; /* white = 0, red = 2, green = 4, blue = 6, purple = 8 */
};
