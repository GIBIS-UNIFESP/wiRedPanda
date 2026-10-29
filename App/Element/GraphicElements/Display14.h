// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Graphic element for the 14-segment LED display.
 */

#pragma once

#include <memory>

#include "App/Element/GraphicElement.h"

class QSvgRenderer;

/**
 * \class Display14
 * \brief 14-segment LED display output element (14 segments + decimal point = 15 inputs).
 *
 * \details Supports alphanumeric characters.  Each input controls one segment.
 * Supports red, green, and blue color variants.
 */
class Display14 : public GraphicElement
{
    Q_OBJECT

public:
    /// Default segment color name. Single source of truth: used by the member
    /// initializer and serialization's default-elision check.
    static constexpr const char *kDefaultColor = "Red";

    // --- Lifecycle ---

    /// Constructs the element with optional \a parent.
    explicit Display14(QGraphicsItem *parent = nullptr);

    // --- Color State ---

    /// Returns the current display color name.
    QString color() const override;

    /**
     * \brief Sets the display color.
     * \param color Color name ("Red", "Green", or "Blue").
     */
    void setColor(const QString &color) override;

    // --- Visual ---

    /// The base bounds plus the 64x64 box the lit segments are drawn in, which a custom picture need not cover.
    QRectF boundingRect() const override;

    /// \reimp
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    /// Refreshes the displayed segments based on current input states.
    void refresh() override;

    /// Updates port positions (fixed at 15 inputs).
    void updatePortsProperties() override;

    // --- Serialization ---

    /// \reimp
    void readTrailer(QDataStream &stream, const SerializationContext &context, GraphicElementRecord &record) const override;
    void applyTrailer(const GraphicElementRecord &record, SerializationContext &context) override;

    /// Serializes the color selection to \a stream.
    void save(QDataStream &stream, SerializationOptions options) const override;

private:
    // --- Members ---

    QString m_color = kDefaultColor;
    QVector<QPixmap> bkg;
    QVector<std::shared_ptr<QSvgRenderer>> a, b, c, d, e, f, g1, g2, h, j, k, l, m, n, dp;
    int m_colorNumber = 1;
};
