// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Scene/TextToolBar.h"

#include <algorithm>
#include <utility>

#include <QActionGroup>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QMenu>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QScrollBar>
#include <QToolButton>
#include <QWidgetAction>

#include "App/Core/ThemeManager.h"
#include "App/Element/GraphicElements/Text.h"
#include "App/Scene/GraphicsView.h"

namespace {

constexpr int kButtonSize = 32;
constexpr int kIconSize = 18;
constexpr int kGap = 10;    ///< Between the toolbar and the text.
constexpr int kMargin = 6;  ///< Between the toolbar and the edges of the view.
constexpr int kSpacing = 2; ///< Between two buttons.

QColor mixed(const QColor &over, const QColor &under, const float amount)
{
    const auto mix = [amount](const float a, const float b) { return (a * amount) + (b * (1.0f - amount)); };
    return QColor::fromRgbF(mix(over.redF(), under.redF()), mix(over.greenF(), under.greenF()), mix(over.blueF(), under.blueF()));
}

/// Draws in a square of kIconSize, with the pen and brush already set.
using Drawing = std::function<void(QPainter &)>;

void drawLines(QPainter &painter, const std::initializer_list<QLineF> &lines)
{
    for (const auto &line : lines) {
        painter.drawLine(line);
    }
}

void drawAlignment(QPainter &painter, const RichText::Alignment alignment)
{
    const auto line = [&](const qreal y, const qreal width) {
        const qreal space = 14 - width;
        const qreal left = (alignment == RichText::Alignment::Left)     ? 0
                           : (alignment == RichText::Alignment::Center) ? space / 2
                                                                        : space;
        painter.drawLine(QLineF(2 + left, y, 2 + left + width, y));
    };
    line(4, 14);
    line(7.5, 9);
    line(11, 14);
    line(14.5, 9);
}

void drawBullets(QPainter &painter)
{
    drawLines(painter, {{7, 4.5, 16, 4.5}, {7, 9, 16, 9}, {7, 13.5, 16, 13.5}});
    painter.setBrush(painter.pen().color());
    painter.setPen(Qt::NoPen);
    for (const qreal y : {4.5, 9.0, 13.5}) {
        painter.drawEllipse(QPointF(3, y), 1.3, 1.3);
    }
}

void drawNumbers(QPainter &painter)
{
    drawLines(painter, {{8, 4.5, 16, 4.5}, {8, 9, 16, 9}, {8, 13.5, 16, 13.5}});
    QFont font = painter.font();
    font.setPixelSize(7);
    font.setBold(true);
    painter.setFont(font);
    for (int number = 1; number <= 3; ++number) {
        painter.drawText(QRectF(0, (4.5 * number) - 4.5, 6, 9), Qt::AlignCenter, QString::number(number));
    }
}

void drawTable(QPainter &painter)
{
    painter.drawRoundedRect(QRectF(2, 3, 14, 12), 1.5, 1.5);
    drawLines(painter, {{2, 7, 16, 7}, {2, 11, 16, 11}, {6.7, 3, 6.7, 15}, {11.3, 3, 11.3, 15}});
}

/// Draws a letter that shows what its button does.
Drawing letter(const QString &text, const std::function<void(QFont &)> &change)
{
    return [text, change](QPainter &painter) {
        QFont font = painter.font();
        font.setPixelSize(16);
        change(font);
        painter.setFont(font);
        painter.drawText(QRectF(-3, -3, kIconSize + 6, kIconSize + 6), Qt::AlignCenter, text);
    };
}

/// Draws an x with a small 2 below or above it.
Drawing script(const bool above)
{
    return [above](QPainter &painter) {
        QFont font = painter.font();
        font.setPixelSize(15);
        painter.setFont(font);
        painter.drawText(QRectF(0, -2, 11, kIconSize + 2), Qt::AlignCenter, QStringLiteral("x"));
        font.setPixelSize(10);
        painter.setFont(font);
        painter.drawText(QRectF(10, above ? -2 : 7, 8, 12), Qt::AlignCenter, QStringLiteral("2"));
    };
}

QIcon icon(const Drawing &drawing, const QColor &color)
{
    // Drawn at three times the size, for screens with a high density
    QPixmap pixmap(kIconSize * 3, kIconSize * 3);
    pixmap.fill(Qt::transparent);
    pixmap.setDevicePixelRatio(3);
    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setPen(QPen(color, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    drawing(painter);
    return QIcon(pixmap);
}

/// The dots to choose a color from.
class ColorPicker : public QWidget
{
public:
    ColorPicker(const QStringList &names, const std::function<void(const QString &)> &onPicked)
    {
        auto *layout = new QHBoxLayout(this);
        layout->setContentsMargins(10, 8, 10, 8);
        layout->setSpacing(6);
        const auto colors = ThemeAttributes::annotationColorNames();
        for (qsizetype i = 0; i < colors.size(); ++i) {
            auto *dot = new Dot(colors.at(i), this);
            dot->setObjectName(colors.at(i));
            dot->setToolTip(names.at(i));
            dot->setAccessibleName(names.at(i));
            connect(dot, &QToolButton::clicked, this, [onPicked, color = colors.at(i)] { onPicked(color); });
            layout->addWidget(dot);
        }
    }

    void setCurrent(const std::optional<QString> &color)
    {
        const auto dots = findChildren<QToolButton *>();
        for (auto *dot : dots) {
            const bool isDefault = dot->objectName() == QLatin1String("Default");
            dot->setChecked(color && (color->isEmpty() ? isDefault : dot->objectName() == *color));
        }
    }

private:
    class Dot : public QToolButton
    {
    public:
        Dot(const QString &color, QWidget *parent)
            : QToolButton(parent)
            , m_color(color)
        {
            setCheckable(true);
            setFixedSize(kButtonSize, kButtonSize);
        }

    protected:
        void paintEvent(QPaintEvent *) override
        {
            QPainter painter(this);
            painter.setRenderHint(QPainter::Antialiasing);
            const QPointF center = QRectF(rect()).center();
            const QColor ink = palette().color(QPalette::WindowText);
            painter.setPen(QPen(mixed(ink, palette().color(QPalette::Window), 0.3f), 1));
            painter.setBrush(ThemeManager::attributes().annotationColor(m_color));
            painter.drawEllipse(center, 11, 11);
            if (isChecked() || underMouse()) {
                painter.setPen(QPen(isChecked() ? palette().color(QPalette::Highlight) : painter.pen().color(), 2));
                painter.setBrush(Qt::NoBrush);
                painter.drawEllipse(center, 14, 14);
            }
        }

    private:
        QString m_color;
    };
};

/// An item of the menu of styles, shown as the style looks. The items of QMenu can't have
/// different sizes: the larger ones would start farther from the edge.
class StyleItem : public QWidget
{
public:
    StyleItem(QMenu *menu, QAction *action)
        : m_menu(menu)
        , m_action(action)
    {
        setMinimumSize(QFontMetrics(action->font()).horizontalAdvance(action->text()) + (2 * kBorder) + 50,
                       QFontMetrics(action->font()).height() + 8);
        connect(menu, &QMenu::hovered, this, qOverload<>(&QWidget::update));
    }

protected:
    void enterEvent(QEnterEvent *) override { m_menu->setActiveAction(m_action); }

    void mouseReleaseEvent(QMouseEvent *) override
    {
        m_menu->close();
        m_action->trigger();
    }

    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        if (m_menu->activeAction() == m_action) {
            painter.fillRect(rect(), mixed(palette().color(QPalette::Highlight), palette().color(QPalette::Window), 0.25f));
        }
        painter.setPen(palette().color(QPalette::WindowText));
        painter.setFont(m_action->font());
        painter.drawText(rect().adjusted(kBorder, 0, 0, 0), Qt::AlignLeft | Qt::AlignVCenter, m_action->text());
        if (m_action->isChecked()) {
            const QPointF middle(width() - kBorder - 6, height() / 2.0);
            painter.setPen(QPen(painter.pen().color(), 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            painter.drawPolyline(QPolygonF({middle + QPointF(-5, 0), middle + QPointF(-1.5, 3.5), middle + QPointF(5, -4)}));
        }
    }

private:
    static constexpr int kBorder = 14;

    QMenu *m_menu;
    QAction *m_action;
};

/// Squares to choose the size of a new table from, by pointing at its last cell.
class TableSizePicker : public QWidget
{
public:
    explicit TableSizePicker(std::function<void(int rows, int columns)> onPicked)
        : m_onPicked(std::move(onPicked))
    {
        setMouseTracking(true);
        setFixedSize((2 * kBorder) + (kColumns * kStep), (2 * kBorder) + (kRows * kStep) + fontMetrics().height() + 4);
    }

protected:
    void mouseMoveEvent(QMouseEvent *event) override
    {
        const QPointF position = event->position();
        m_columns = std::clamp(static_cast<int>((position.x() - kBorder) / kStep) + 1, 1, kColumns);
        m_rows = std::clamp(static_cast<int>((position.y() - kBorder) / kStep) + 1, 1, kRows);
        update();
    }

    void mouseReleaseEvent(QMouseEvent *event) override
    {
        mouseMoveEvent(event);
        m_onPicked(m_rows, m_columns);
    }

    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const QColor window = palette().color(QPalette::Window);
        const QColor highlight = palette().color(QPalette::Highlight);
        const QColor line = mixed(palette().color(QPalette::WindowText), window, 0.3f);
        for (int row = 0; row < kRows; ++row) {
            for (int column = 0; column < kColumns; ++column) {
                const bool inside = (row < m_rows) && (column < m_columns);
                painter.setPen(inside ? highlight : line);
                painter.setBrush(inside ? QBrush(mixed(highlight, window, 0.3f)) : QBrush(Qt::NoBrush));
                painter.drawRoundedRect(QRectF(kBorder + (column * kStep) + 1.5, kBorder + (row * kStep) + 1.5, kStep - 3, kStep - 3), 3, 3);
            }
        }
        painter.setPen(palette().color(QPalette::WindowText));
        painter.drawText(rect().adjusted(kBorder, 0, -kBorder, -kBorder), Qt::AlignLeft | Qt::AlignBottom,
                         TextToolBar::tr("Columns: %1, rows: %2").arg(m_columns).arg(m_rows));
    }

private:
    static constexpr int kColumns = 8;
    static constexpr int kRows = 8;
    static constexpr int kStep = 24;
    static constexpr int kBorder = 10;

    std::function<void(int, int)> m_onPicked;
    int m_rows = 1;
    int m_columns = 1;
};

} // namespace

/// A button of the toolbar. Draws its own symbol, in the colors of the theme.
class TextToolButton : public QToolButton
{
public:
    explicit TextToolButton(QWidget *parent)
        : QToolButton(parent)
    {
        setFocusPolicy(Qt::NoFocus); // the text must keep the keyboard
        setFixedSize(kButtonSize, kButtonSize);
    }

    void setDrawing(const Drawing &drawing)
    {
        m_drawing = drawing;
        update();
    }

    /// Opens \a menu when clicked, and shows an arrow.
    void openMenu(QMenu *menu)
    {
        setMenu(menu);
        setPopupMode(QToolButton::InstantPopup);
        setFixedWidth(width() + kArrowSize + 4);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        const QColor window = palette().color(QPalette::Window);
        QColor ink = palette().color(QPalette::WindowText);

        if (isChecked() || isDown() || (isEnabled() && underMouse())) {
            const bool strong = isChecked() || isDown();
            painter.setPen(Qt::NoPen);
            painter.setBrush(mixed(palette().color(QPalette::Active, QPalette::Highlight), window, strong ? 0.35f : 0.12f));
            painter.drawRoundedRect(rect(), 6, 6);
        }
        if (!isEnabled()) {
            ink = mixed(ink, window, 0.55f);
        }

        const QPen pen(ink, 1.5, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        const int space = menu() ? kArrowSize + 4 : 0;
        painter.setPen(pen);
        if (m_drawing) {
            painter.save();
            painter.translate((width() - space - kIconSize) / 2.0, (height() - kIconSize) / 2.0);
            m_drawing(painter);
            painter.restore();
        } else {
            painter.drawText(rect().adjusted(10, 0, -space, 0), Qt::AlignLeft | Qt::AlignVCenter, text());
        }

        if (menu()) {
            painter.setBrush(Qt::NoBrush);
            const QPointF middle(width() - space, height() / 2.0);
            painter.drawPolyline(QPolygonF({middle + QPointF(0, -1.5), middle + QPointF(3.5, 2), middle + QPointF(7, -1.5)}));
        }
    }

private:
    static constexpr int kArrowSize = 8;

    Drawing m_drawing;
};

TextToolBar::TextToolBar(Text *text, GraphicsView *view)
    // Not a child of the view, where the minimap would cover it
    : QWidget(view->parentWidget() ? view->parentWidget() : view)
    , m_text(text)
    , m_view(view)
{
    setObjectName("textToolBar");
    setCursor(Qt::ArrowCursor);

    m_parts = new QBoxLayout(QBoxLayout::LeftToRight, this);
    m_parts->setContentsMargins(kMargin, kMargin, kMargin, kMargin);
    m_parts->setSpacing(kSpacing);
    addPart();

    const auto shortcut = [](const QString &name, const QKeySequence::StandardKey key) {
        return QStringLiteral("%1 (%2)").arg(name, QKeySequence(key).toString(QKeySequence::NativeText));
    };

    m_style = addButton("textStyle", tr("Style of the paragraph"));
    m_style->openMenu(createStyleMenu());
    addSeparator();

    m_bold = addButton("textBold", shortcut(tr("Bold"), QKeySequence::Bold));
    m_bold->setDrawing(letter(QStringLiteral("B"), [](QFont &font) { font.setBold(true); }));
    connect(m_bold, &QToolButton::clicked, this, [this] { apply([this](QTextCursor &cursor) { RichText::setBold(cursor, !m_state.bold); }); });

    m_italic = addButton("textItalic", shortcut(tr("Italic"), QKeySequence::Italic));
    m_italic->setDrawing(letter(QStringLiteral("I"), [](QFont &font) {
        font.setFamilies({QStringLiteral("Georgia"), QStringLiteral("Times New Roman"), QStringLiteral("serif")});
        font.setItalic(true);
    }));
    connect(m_italic, &QToolButton::clicked, this, [this] { apply([this](QTextCursor &cursor) { RichText::setItalic(cursor, !m_state.italic); }); });

    m_underline = addButton("textUnderline", shortcut(tr("Underline"), QKeySequence::Underline));
    m_underline->setDrawing(letter(QStringLiteral("U"), [](QFont &font) { font.setUnderline(true); }));
    connect(m_underline, &QToolButton::clicked, this, [this] {
        apply([this](QTextCursor &cursor) { RichText::setUnderline(cursor, !m_state.underline); });
    });

    const auto toggleScript = [this](const RichText::Script script) {
        apply([&](QTextCursor &cursor) { RichText::setScript(cursor, m_state.script == script ? RichText::Script::None : script); });
    };
    m_subscript = addButton("textSubscript", tr("Subscript"));
    m_subscript->setDrawing(script(false));
    connect(m_subscript, &QToolButton::clicked, this, [toggleScript] { toggleScript(RichText::Script::Sub); });
    m_superscript = addButton("textSuperscript", tr("Superscript"));
    m_superscript->setDrawing(script(true));
    connect(m_superscript, &QToolButton::clicked, this, [toggleScript] { toggleScript(RichText::Script::Super); });

    addPart();
    m_color = addButton("textColor", tr("Color of the words"));
    m_color->openMenu(createColorMenu());
    addSeparator();

    const auto toggleList = [this](const RichText::ListKind kind) {
        apply([&](QTextCursor &cursor) { RichText::setList(cursor, m_state.list == kind ? RichText::ListKind::None : kind); });
    };
    m_bullets = addButton("textBullets", tr("List with bullets"));
    m_bullets->setDrawing(drawBullets);
    connect(m_bullets, &QToolButton::clicked, this, [toggleList] { toggleList(RichText::ListKind::Bullets); });
    m_numbers = addButton("textNumbers", tr("List with numbers"));
    m_numbers->setDrawing(drawNumbers);
    connect(m_numbers, &QToolButton::clicked, this, [toggleList] { toggleList(RichText::ListKind::Numbers); });

    m_alignment = addButton("textAlignment", tr("Alignment of the paragraph"));
    m_alignment->openMenu(createAlignmentMenu());
    addSeparator();

    m_table = addButton("textTable", tr("Table"));
    m_table->setDrawing(drawTable);
    auto *tableMenu = new QMenu(this);
    connect(tableMenu, &QMenu::aboutToShow, this, [this, tableMenu] { fillTableMenu(tableMenu); });
    m_table->openMenu(tableMenu);

    // Shown by the drawing of the button, and not only to those who see it
    for (auto *button : {m_bold, m_italic, m_underline, m_subscript, m_superscript, m_bullets, m_numbers}) {
        button->setCheckable(true);
    }

    connect(text, &Text::editingChanged, this, &TextToolBar::refresh);
    connect(view, &GraphicsView::zoomChanged, this, &TextToolBar::place);
    connect(view->horizontalScrollBar(), &QScrollBar::valueChanged, this, &TextToolBar::place);
    connect(view->verticalScrollBar(), &QScrollBar::valueChanged, this, &TextToolBar::place);
    view->viewport()->installEventFilter(this);

    refresh();
    show();
    raise();
}

TextToolBar::~TextToolBar()
{
    // An open menu closes with the toolbar and gives the keyboard back to the text, which reports it
    if (m_text) {
        m_text->disconnect(this);
    }
}

bool TextToolBar::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::Resize) {
        place();
    }
    return QWidget::eventFilter(watched, event);
}

void TextToolBar::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event)

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const QColor window = palette().color(QPalette::Window);
    painter.setPen(QPen(mixed(palette().color(QPalette::WindowText), window, 0.3f), 1));
    painter.setBrush(window);
    painter.drawRoundedRect(QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5), 9, 9);
}

void TextToolBar::mousePressEvent(QMouseEvent *event)
{
    event->accept();
}

void TextToolBar::wheelEvent(QWheelEvent *event)
{
    event->accept();
}

void TextToolBar::apply(const Edit &edit)
{
    Text *const text = m_text;
    if (!text || !text->isEditing()) {
        return;
    }
    QTextCursor cursor = text->textCursor();
    edit(cursor);
    text->setTextCursor(cursor);
    refresh();
}

void TextToolBar::refresh()
{
    const Text *const text = m_text;
    if (!text || !text->isEditing()) {
        return;
    }

    m_state = RichText::stateAt(text->textCursor());
    m_style->setText(m_state.style ? m_style->menu()->actions().at(static_cast<int>(*m_state.style))->text() : QString());
    m_bold->setEnabled(!m_state.alwaysBold);
    m_bold->setChecked(m_state.bold);
    m_italic->setChecked(m_state.italic);
    m_underline->setChecked(m_state.underline);
    m_subscript->setChecked(m_state.script == RichText::Script::Sub);
    m_superscript->setChecked(m_state.script == RichText::Script::Super);
    m_bullets->setChecked(m_state.list == RichText::ListKind::Bullets);
    m_numbers->setChecked(m_state.list == RichText::ListKind::Numbers);

    m_color->setDrawing([color = m_state.color](QPainter &painter) {
        const QPen pen = painter.pen();
        letter(QStringLiteral("A"), [](QFont &font) { font.setBold(true); })(painter);
        painter.setPen(Qt::NoPen);
        // The words can have several colors, and then the bar says nothing
        painter.setBrush(color ? QBrush(ThemeManager::attributes().annotationColor(*color)) : QBrush(Qt::NoBrush));
        painter.drawRect(QRectF(1, 17, 16, 3));
        painter.setPen(pen);
    });
    m_alignment->setDrawing([alignment = m_state.alignment.value_or(RichText::Alignment::Left)](QPainter &painter) {
        drawAlignment(painter, alignment);
    });
    place();
}

void TextToolBar::place()
{
    if (!m_text || !m_view) {
        return;
    }

    const auto *viewport = m_view->viewport();
    const auto toParent = [&](const QRectF &sceneRect) {
        const QRect inViewport = m_view->mapFromScene(sceneRect).boundingRect();
        return QRect(viewport->mapTo(parentWidget(), inViewport.topLeft()), inViewport.size());
    };
    const QRect text = toParent(m_text->sceneBoundingRect());
    const QRect area(viewport->mapTo(parentWidget(), QPoint(kMargin, kMargin)), viewport->size() - QSize(2 * kMargin, 2 * kMargin));

    if (area.width() != m_room) {
        m_room = area.width();
        m_parts->setDirection(QBoxLayout::LeftToRight);
        if (sizeHint().width() > m_room) {
            m_parts->setDirection(QBoxLayout::TopToBottom);
        }
        resize(sizeHint());
    }

    int y = text.top() - kGap - height();
    if (y < area.top()) {
        y = text.bottom() + kGap;
        if (y + height() > area.bottom()) {
            // The text takes the whole height, so stay at the edge away from the text cursor
            const bool above = toParent(m_text->cursorSceneRect()).center().y() > area.center().y();
            y = above ? area.top() : area.bottom() - height();
        }
    }
    // The text may be out of sight, but its toolbar isn't
    y = std::clamp(y, area.top(), (std::max)(area.top(), area.bottom() - height()));
    const int x = std::clamp(text.left(), area.left(), (std::max)(area.left(), area.right() - width()));
    move(x, y);
}

void TextToolBar::addPart()
{
    m_part = new QHBoxLayout;
    m_part->setSpacing(kSpacing);
    m_parts->addLayout(m_part);
    m_parts->setAlignment(m_part, Qt::AlignLeft);
}

TextToolButton *TextToolBar::addButton(const QString &name, const QString &toolTip)
{
    auto *button = new TextToolButton(this);
    button->setObjectName(name);
    button->setToolTip(toolTip);
    button->setAccessibleName(toolTip);
    m_part->addWidget(button);
    return button;
}

void TextToolBar::addSeparator()
{
    /// A thin line, in the color of the border.
    class Separator : public QWidget
    {
    public:
        using QWidget::QWidget;

    protected:
        void paintEvent(QPaintEvent *) override
        {
            const QColor line = mixed(palette().color(QPalette::WindowText), palette().color(QPalette::Window), 0.3f);
            QPainter(this).fillRect(QRect(width() / 2, 4, 1, height() - 8), line);
        }
    };

    auto *separator = new Separator(this);
    separator->setFixedSize(11, kButtonSize);
    m_part->addWidget(separator);
}

QMenu *TextToolBar::createStyleMenu()
{
    auto *menu = new QMenu(this);
    auto *group = new QActionGroup(menu);
    int widest = 0;
    using Style = RichText::Style;
    const std::initializer_list<std::pair<Style, QString>> styles{
        {Style::Title, tr("Title")}, {Style::Heading, tr("Heading")}, {Style::Normal, tr("Normal")}, {Style::Small, tr("Small")}};
    for (const auto &[style, name] : styles) {
        auto *action = new QWidgetAction(menu);
        action->setText(name);
        // Shown as it looks, but a title doesn't need all of its size for that
        QFont font = menu->font();
        font.setPixelSize((std::min)(RichText::pixelSize(style), 26));
        font.setBold(RichText::isBold(style));
        action->setFont(font);
        action->setDefaultWidget(new StyleItem(menu, action));
        menu->addAction(action);
        action->setCheckable(true);
        group->addAction(action);
        connect(action, &QAction::triggered, this, [this, style] { apply([style](QTextCursor &cursor) { RichText::setStyle(cursor, style); }); });
        widest = (std::max)(widest, m_style->fontMetrics().horizontalAdvance(name));
    }
    connect(menu, &QMenu::aboutToShow, this, [this, menu, group] {
        group->setExclusive(m_state.style.has_value()); // several styles in the selection: none is checked
        for (int i = 0; i < menu->actions().size(); ++i) {
            menu->actions().at(i)->setChecked(m_state.style && static_cast<int>(*m_state.style) == i);
        }
    });
    m_style->setFixedWidth(widest + 24);
    return menu;
}

QMenu *TextToolBar::createColorMenu()
{
    auto *menu = new QMenu(this);
    const QStringList names{tr("Default"), tr("Gray"), tr("Blue"), tr("Green"), tr("Orange"), tr("Purple")};
    auto *picker = new ColorPicker(names, [this, menu](const QString &color) {
        menu->close();
        apply([&color](QTextCursor &cursor) { RichText::setColor(cursor, color); });
    });
    auto *action = new QWidgetAction(menu);
    action->setDefaultWidget(picker);
    menu->addAction(action);
    connect(menu, &QMenu::aboutToShow, picker, [this, picker] { picker->setCurrent(m_state.color); });
    return menu;
}

QMenu *TextToolBar::createAlignmentMenu()
{
    auto *menu = new QMenu(this);
    using Alignment = RichText::Alignment;
    const std::initializer_list<std::pair<Alignment, QString>> alignments{
        {Alignment::Left, tr("Left")}, {Alignment::Center, tr("Center")}, {Alignment::Right, tr("Right")}};
    for (const auto &[alignment, name] : alignments) {
        auto *action = menu->addAction(name);
        connect(action, &QAction::triggered, this, [this, alignment] {
            apply([alignment](QTextCursor &cursor) { RichText::setAlignment(cursor, alignment); });
        });
    }
    connect(menu, &QMenu::aboutToShow, this, [menu] {
        // Drawn now, in the colors of the current theme
        for (int i = 0; i < menu->actions().size(); ++i) {
            menu->actions().at(i)->setIcon(icon([i](QPainter &painter) { drawAlignment(painter, static_cast<Alignment>(i)); },
                                                menu->palette().color(QPalette::WindowText)));
        }
    });
    return menu;
}

void TextToolBar::fillTableMenu(QMenu *menu)
{
    menu->clear();
    if (!m_state.inTable) {
        auto *action = new QWidgetAction(menu);
        action->setDefaultWidget(new TableSizePicker([this, menu](const int rows, const int columns) {
            menu->close();
            apply([=](QTextCursor &cursor) { RichText::insertTable(cursor, rows, columns); });
        }));
        menu->addAction(action);
        return;
    }

    const auto add = [this, menu](const QString &name, const Edit &edit) {
        auto *action = menu->addAction(name);
        connect(action, &QAction::triggered, this, [this, edit] { apply(edit); });
        return action;
    };
    const auto addCheck = [&add](const QString &name, const bool checked, void (*set)(QTextCursor &, bool)) {
        auto *action = add(name, [set, checked](QTextCursor &cursor) { set(cursor, !checked); });
        action->setCheckable(true);
        action->setChecked(checked);
    };

    add(tr("Add row above"), [](QTextCursor &cursor) { RichText::addRow(cursor, false); });
    add(tr("Add row below"), [](QTextCursor &cursor) { RichText::addRow(cursor, true); });
    add(tr("Add column at the left"), [](QTextCursor &cursor) { RichText::addColumn(cursor, false); });
    add(tr("Add column at the right"), [](QTextCursor &cursor) { RichText::addColumn(cursor, true); });
    menu->addSeparator();
    add(tr("Remove row"), RichText::removeRows);
    add(tr("Remove column"), RichText::removeColumns);
    add(tr("Remove table"), RichText::removeTable);
    menu->addSeparator();
    addCheck(tr("First row is a heading"), m_state.tableHeader, RichText::setTableHeader);
    addCheck(tr("Show lines"), m_state.tableLines, RichText::setTableLines);
}
