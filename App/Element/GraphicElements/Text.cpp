// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/GraphicElements/Text.h"

#include <algorithm>
#include <cmath>
#include <functional>

#include <QAbstractTextDocumentLayout>
#include <QClipboard>
#include <QFont>
#include <QGraphicsScene>
#include <QGraphicsSceneDragDropEvent>
#include <QGraphicsTextItem>
#include <QGuiApplication>
#include <QKeyEvent>
#include <QMenu>
#include <QMetaEnum>
#include <QMimeData>
#include <QPainter>
#include <QScopeGuard>
#include <QStyleOptionGraphicsItem>
#include <QTextBlock>
#include <QTextDocument>
#include <QTextLayout>
#include <QTextTable>

#include "App/Core/Constants.h"
#include "App/Core/MimeTypes.h"
#include "App/Core/ThemeManager.h"
#include "App/Element/AnnotationHandle.h"
#include "App/Element/ElementFactory.h"
#include "App/Element/ElementInfo.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"

template<>
struct ElementInfo<Text> {
    static constexpr ElementConstraints constraints{
        .type = ElementType::Text,
        .group = ElementGroup::Other,
        .hasColors = true,
        .hasLabel = true,
        .rotatesGraphic = false,
    };
    static_assert(validate(constraints));

    static ElementMetadata metadata()
    {
        auto meta = metadataFromConstraints(constraints);
        meta.pixmapPath = []{ return QStringLiteral(":/Components/Misc/text.png"); };
        meta.titleText = QT_TRANSLATE_NOOP("Text", "TEXT");
        meta.translatedName = QT_TRANSLATE_NOOP("Text", "Text");
        meta.trContext = "Text";
        // The element draws itself and never shows these images. The list is part of the file
        // format, and older versions expect the transparent image first.
        meta.defaultAppearances = QStringList({
            ":/Components/Misc/no_text.png",
            ":/Components/Misc/text.png",
        });
        // Text is decorative and excluded from simulation.
        return meta;
    } // LCOV_EXCL_LINE — recurring pattern 1: compiler-generated cleanup for the returned ElementMetadata's QString/QStringList members, never reached after the return above.

    static inline const bool registered = []() {
        ElementMetadataRegistry::registerMetadata(metadata());
        ElementFactory::registerCreator(constraints.type, [] { return new Text(); });
        return true;
    }();
};

namespace {

constexpr QPointF kTextOrigin(0, 64); ///< Where the words start; see the class documentation.
constexpr qreal kMarginX = 10.0;
constexpr qreal kMarginY = 6.0;
constexpr qreal kMinWidth = 48.0;
constexpr qreal kMaxWidth = 4000.0;
constexpr qreal kMaxAutoWidth = 420.0; ///< About 60 characters in the normal size.
constexpr qreal kListIndent = 24.0;
constexpr qsizetype kMaxPastedHtml = 2'000'000; ///< Beyond this, only the words are pasted.

/// The font of the normal style. The document applies the other styles (see RichText::Look).
QFont normalFont()
{
    QFont font;
    font.setPixelSize(RichText::pixelSize(Text::Style::Normal));
    return font;
}

/// Draws the words, and turns into a text editor while the user types.
class TextBody : public QGraphicsTextItem
{
public:
    TextBody(QGraphicsItem *parent, std::function<void()> onFinished, std::function<void()> onChanged)
        : QGraphicsTextItem(parent)
        , m_onFinished(std::move(onFinished))
        , m_onChanged(std::move(onChanged))
    {
        // Until the user edits the text, clicks belong to the element
        setAcceptedMouseButtons(Qt::NoButton);
        setFont(normalFont());
        document()->setDocumentMargin(0);
        document()->setIndentWidth(kListIndent);
        setPos(kTextOrigin);
    }

    /// Returns the area of the text cursor, in the coordinates of this item.
    QRectF cursorRect() const
    {
        const QTextCursor cursor = textCursor();
        const QRectF block = document()->documentLayout()->blockBoundingRect(cursor.block());
        const QTextLine line = cursor.block().layout()->lineForTextPosition(cursor.positionInBlock());
        if (!line.isValid()) {
            return block;
        }
        return QRectF(block.x() + line.cursorToX(cursor.positionInBlock()), block.y() + line.y(), 1, line.height());
    }

    /// Runs \a edit on the text cursor, as Qt does for the keys it handles itself.
    void change(const std::function<void(QTextCursor &)> &edit)
    {
        QTextCursor cursor = textCursor();
        edit(cursor);
        setTextCursor(cursor);
        ensureVisible(cursorRect());
        m_onChanged();
    }

    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override
    {
        // The element shows that it is being edited, so the dashed frame of Qt is too much
        QStyleOptionGraphicsItem plain(*option);
        plain.state &= ~(QStyle::State_HasFocus | QStyle::State_Selected);
        QGraphicsTextItem::paint(painter, &plain, widget);

        if (hasFocus()) {
            // It must be clear that the next words go outside the table
            painter->fillRect(RichText::barBesideTable(textCursor()), defaultTextColor());
        }
    }

protected:
    bool sceneEvent(QEvent *event) override
    {
        switch (event->type()) {
        case QEvent::ShortcutOverride: {
            // The window may have shortcuts on these keys, which would otherwise run instead
            const auto *key = static_cast<QKeyEvent *>(event);
            if (isFinishKey(key) || key->matches(QKeySequence::Bold) || key->matches(QKeySequence::Italic)
                || key->matches(QKeySequence::Underline)) {
                event->accept();
                return true;
            }
            break;
        }

        case QEvent::KeyPress: {
            // Handled here because Qt doesn't pass these keys to keyPressEvent()
            const auto key = static_cast<QKeyEvent *>(event)->key();
            if ((key == Qt::Key_Tab || key == Qt::Key_Backtab) && textCursor().currentTable()) {
                change(key == Qt::Key_Tab ? RichText::goToNextCell : RichText::goToPreviousCell);
                event->accept();
                return true;
            }
            break;
        }

        default:
            break;
        }

        const bool result = QGraphicsTextItem::sceneEvent(event);
        m_onChanged();
        return result;
    }

    void keyPressEvent(QKeyEvent *event) override
    {
        const RichText::State state = RichText::stateAt(textCursor());
        if (isFinishKey(event)) {
            m_onFinished();
        } else if (event->matches(QKeySequence::Bold)) {
            if (!state.alwaysBold) {
                change([&](QTextCursor &cursor) { RichText::setBold(cursor, !state.bold); });
            }
        } else if (event->matches(QKeySequence::Italic)) {
            change([&](QTextCursor &cursor) { RichText::setItalic(cursor, !state.italic); });
        } else if (event->matches(QKeySequence::Underline)) {
            change([&](QTextCursor &cursor) { RichText::setUnderline(cursor, !state.underline); });
        } else if (event->matches(QKeySequence::Copy)) {
            copy();
        } else if (event->matches(QKeySequence::Cut)) {
            cut();
        } else if (event->matches(QKeySequence::Paste)) {
            paste();
        } else if (event->matches(QKeySequence::InsertParagraphSeparator)) {
            change(RichText::insertParagraph);
        } else if (event->key() == Qt::Key_Backspace && isAtListStart()) {
            change([](QTextCursor &cursor) { RichText::leaveListAtStart(cursor); });
        } else if (joinsParagraphs(*event)) {
            change([&](QTextCursor &cursor) {
                cursor.beginEditBlock(); // which the space above the headings joins, to be undone together
                event->key() == Qt::Key_Backspace ? cursor.deletePreviousChar() : cursor.deleteChar();
                cursor.endEditBlock();
                RichText::settle(*document());
            });
        } else {
            QGraphicsTextItem::keyPressEvent(event);
            if (!event->matches(QKeySequence::Undo) && !event->matches(QKeySequence::Redo)) {
                RichText::settle(*document());
            }
            return;
        }
        event->accept();
    }

    void contextMenuEvent(QGraphicsSceneContextMenuEvent *event) override
    {
        // The menu that Qt offers here pastes formatting that the text can't have
        auto *menu = new QMenu(event->widget());
        menu->setAttribute(Qt::WA_DeleteOnClose);
        const auto add = [this, menu](const QString &name, const bool enabled, const std::function<void()> &run) {
            auto *action = menu->addAction(name);
            action->setEnabled(enabled);
            connect(action, &QAction::triggered, this, run);
        };

        const bool selection = textCursor().hasSelection();
        const auto *data = QGuiApplication::clipboard()->mimeData();
        add(Text::tr("Undo"), document()->isUndoAvailable(), [this] { change([this](QTextCursor &cursor) { document()->undo(&cursor); }); });
        add(Text::tr("Redo"), document()->isRedoAvailable(), [this] { change([this](QTextCursor &cursor) { document()->redo(&cursor); }); });
        menu->addSeparator();
        add(Text::tr("Cut"), selection, [this] { cut(); });
        add(Text::tr("Copy"), selection, [this] { copy(); });
        add(Text::tr("Paste"), data && (data->hasText() || data->hasHtml()), [this] { paste(); });
        menu->addSeparator();
        add(Text::tr("Select all"), !document()->isEmpty(), [this] {
            change([](QTextCursor &cursor) { cursor.select(QTextCursor::Document); });
        });
        menu->popup(event->screenPos());
        event->accept();
    }

    void dropEvent(QGraphicsSceneDragDropEvent *event) override
    {
        // Qt would insert the words with any formatting, as in contextMenuEvent()
        const bool isEditable = textInteractionFlags().testFlag(Qt::TextEditable);
        const bool isMove = (event->dropAction() == Qt::MoveAction) && (event->source() == event->widget());
        QTextCursor selection = textCursor();
        const auto content = isMove ? std::optional(RichText::fromSelection(selection)) : contentOf(*event->mimeData());
        if (!isEditable || !content) {
            event->ignore();
            return;
        }

        QTextCursor place(document());
        place.setPosition(document()->documentLayout()->hitTest(event->pos(), Qt::FuzzyHit));
        const bool isInside = isMove && place.position() >= selection.selectionStart() && place.position() <= selection.selectionEnd();
        if (!isInside) {
            change([&](QTextCursor &cursor) {
                place.beginEditBlock();
                if (isMove) {
                    selection.removeSelectedText();
                }
                cursor = place; // follows what is removed before it
                RichText::insert(cursor, *content);
                place.endEditBlock();
                RichText::settle(*document());
            });
        }
        event->accept();

        // Qt also shows where the words will go, until the drag ends
        QGraphicsSceneDragDropEvent leave(QEvent::GraphicsSceneDragLeave);
        QGraphicsTextItem::dragLeaveEvent(&leave);
    }

    void focusOutEvent(QFocusEvent *event) override
    {
        QGraphicsTextItem::focusOutEvent(event);
        // A menu or another window only borrows the keyboard
        if (event->reason() != Qt::PopupFocusReason && event->reason() != Qt::ActiveWindowFocusReason) {
            m_onFinished();
        }
    }

private:
    bool isAtListStart() const
    {
        const QTextCursor cursor = textCursor();
        return cursor.currentList() && cursor.atBlockStart() && !cursor.hasSelection();
    }

    bool joinsParagraphs(const QKeyEvent &event) const
    {
        const QTextCursor cursor = textCursor();
        return !cursor.hasSelection() && !(event.modifiers() & ~Qt::ShiftModifier)
               && ((event.key() == Qt::Key_Backspace && cursor.atBlockStart())
                   || (event.key() == Qt::Key_Delete && !event.modifiers() && cursor.atBlockEnd()));
    }

    void copy()
    {
        if (!textCursor().hasSelection()) {
            return;
        }
        const auto content = RichText::fromSelection(textCursor());
        const QString html = RichText::toHtml(content);
        auto *data = new QMimeData;
        data->setData(MimeType::RichText, html.toUtf8());
        data->setHtml(QStringLiteral("<html><body>%1</body></html>").arg(html));
        data->setText(RichText::toPlainText(content));
        QGuiApplication::clipboard()->setMimeData(data);
    }

    void cut()
    {
        copy();
        change([](QTextCursor &cursor) {
            cursor.removeSelectedText();
            RichText::settle(*cursor.document());
        });
    }

    void paste()
    {
        const auto *data = QGuiApplication::clipboard()->mimeData();
        if (const auto content = data ? contentOf(*data) : std::nullopt) {
            change([&](QTextCursor &cursor) { RichText::insert(cursor, *content); });
        }
    }

    /// Returns the words in \a data, with the formatting that a text can have.
    std::optional<RichText::Content> contentOf(const QMimeData &data) const
    {
        if (data.hasFormat(MimeType::RichText)) {
            if (auto content = RichText::fromHtml(QString::fromUtf8(data.data(MimeType::RichText)))) {
                return content;
            }
        }
        if (const QString html = data.html(); !html.isEmpty() && html.size() <= kMaxPastedHtml) {
            return RichText::fromPastedHtml(html);
        }
        if (!data.hasText()) {
            return std::nullopt;
        }
        // The words take the look of the ones before them
        return RichText::fromPlainText(data.text(), RichText::stateAt(textCursor()).style.value_or(RichText::Style::Normal));
    }

    static bool isFinishKey(const QKeyEvent *event)
    {
        const bool enter = (event->key() == Qt::Key_Return) || (event->key() == Qt::Key_Enter);
        return (event->key() == Qt::Key_Escape) || (enter && event->modifiers().testFlag(Qt::ControlModifier));
    }

    std::function<void()> m_onFinished;
    std::function<void()> m_onChanged;
};

/// Returns the width of the widest table in \a document, as it is laid out now.
qreal widestTable(const QTextDocument &document)
{
    qreal width = 0;
    const auto frames = document.rootFrame()->childFrames();
    for (auto *frame : frames) {
        width = (std::max)(width, document.documentLayout()->frameBoundingRect(frame).width());
    }
    return width;
}

/// Returns \c true if a paragraph has to know the width of the text to take its place.
bool hasAlignedParagraph(const RichText::Content &content)
{
    return std::any_of(content.cbegin(), content.cend(), [](const RichText::Block &block) {
        const auto *paragraph = std::get_if<RichText::Paragraph>(&block);
        return paragraph && paragraph->alignment != RichText::Alignment::Left;
    });
}

} // namespace

Text::Text(QGraphicsItem *parent)
    : GraphicElement(ElementType::Text, parent)
{
    // The words are drawn by m_body, which can wrap them
    m_label->setVisible(false);
    // Drawn from vectors in a few calls, and its size changes with every key typed
    setCacheMode(QGraphicsItem::NoCache);

    m_body = new TextBody(
        this,
        [this] {
            if (m_editing) {
                emit editingFinished();
            }
        },
        [this] {
            if (m_editing) {
                emit editingChanged();
            }
        });
    m_look = new RichText::Look(m_body->document(), [this](const QString &color) {
        const auto &theme = ThemeManager::attributes();
        return m_background ? theme.annotationInk(color, m_color) : theme.annotationColor(color);
    });
    connect(m_body->document(), &QTextDocument::contentsChanged, this, &Text::updateLayout);

    m_emptyHint = new QGraphicsSimpleTextItem(this);
    m_emptyHint->setPos(kTextOrigin);

    createHandle();
    updateTheme();
    updateLayout();
}

void Text::createHandle()
{
    m_widthHandle = new AnnotationHandle(this);
    m_widthHandle->setCursor(Qt::SizeHorCursor);
    m_widthHandle->setToolTip(tr("Drag to set the width. Double-click to fit the text."));

    m_widthHandle->onPress = [this] {
        m_widthBeforeDrag = m_textWidth;
        m_stateBeforeDrag.clear();
        QDataStream stream(&m_stateBeforeDrag, QIODevice::WriteOnly);
        Serialization::writePandaHeader(stream);
        save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});
    };
    m_widthHandle->onDrag = [this](const QPointF &scenePos) {
        constexpr int step = Constants::gridSize / 2;
        const qreal width = mapFromScene(scenePos).x() - kMarginX - kTextOrigin.x();
        setTextWidth((std::max)(kMinWidth, std::round(width / step) * step));
    };
    m_widthHandle->onRelease = [this] {
        if (m_textWidth != m_widthBeforeDrag) {
            emit editedOnCanvas(this, m_stateBeforeDrag);
        }
    };
    m_widthHandle->onDoubleClick = [this] {
        m_widthHandle->onPress();
        setTextWidth(kAutoWidth);
        m_widthHandle->onRelease();
    };
}

void Text::setContent(const RichText::Content &content)
{
    m_content = content;
    if (!m_editing) {
        RichText::toDocument(m_content, *m_body->document());
    }
    setLabel(RichText::toPlainText(m_content));
}

void Text::setStyle(const Style style)
{
    auto content = m_content;
    RichText::changeStyles(content, [style](const Style) { return style; });
    setContent(content);
}

void Text::enlarge(const int steps)
{
    auto content = m_content;
    RichText::changeStyles(content, [steps](const Style style) {
        return static_cast<Style>(std::clamp(static_cast<int>(style) - steps, static_cast<int>(Style::Title), static_cast<int>(Style::Small)));
    });
    setContent(content);
}

void Text::setBackground(const bool background)
{
    m_background = background;
    updateTheme();
}

void Text::setTextWidth(const qreal width)
{
    if (width == kAutoWidth || width == kSingleLine) {
        m_textWidth = width;
    } else {
        m_textWidth = std::isfinite(width) ? std::clamp(width, kMinWidth, kMaxWidth) : kAutoWidth;
    }
    updateLayout();
}

QStringList Text::availableColors() const
{
    return ThemeAttributes::annotationColorNames();
}

void Text::setColor(const QString &color)
{
    m_color = availableColors().contains(color) ? color : QStringLiteral("Default");
    updateTheme();
}

void Text::startEditing()
{
    if (m_editing) {
        return;
    }

    m_editing = true;
    m_body->setAcceptedMouseButtons(Qt::LeftButton | Qt::RightButton);
    m_body->setTextInteractionFlags(Qt::TextEditorInteraction);
    m_body->setCursor(Qt::IBeamCursor);
    m_body->setFocus(Qt::OtherFocusReason);

    QTextCursor cursor = m_body->textCursor();
    cursor.movePosition(QTextCursor::End);
    m_body->setTextCursor(cursor);
    updateLayout();
}

RichText::Content Text::stopEditing()
{
    if (!m_editing) {
        return m_content;
    }

    const auto typed = RichText::fromDocument(*m_body->document());
    m_editing = false;
    QTextCursor cursor = m_body->textCursor();
    cursor.clearSelection();
    m_body->setTextCursor(cursor);
    m_body->setTextInteractionFlags(Qt::NoTextInteraction);
    m_body->setAcceptedMouseButtons(Qt::NoButton);
    m_body->unsetCursor();
    m_body->clearFocus();
    RichText::toDocument(m_content, *m_body->document()); // the caller decides whether to keep what was typed
    updateLayout();
    return typed;
}

QTextCursor Text::textCursor() const
{
    return m_body->textCursor();
}

void Text::setTextCursor(const QTextCursor &cursor)
{
    static_cast<TextBody *>(m_body)->change([&cursor](QTextCursor &current) { current = cursor; });
}

QRectF Text::cursorSceneRect() const
{
    return m_body->mapRectToScene(static_cast<TextBody *>(m_body)->cursorRect());
}

void Text::labelContentChanged()
{
    // Even hidden, the base class label would count in the area the circuit takes
    m_label->setText({});

    if (label() != RichText::toPlainText(m_content)) {
        m_content = RichText::fromPlainText(label(), style());
        if (!m_editing) {
            RichText::toDocument(m_content, *m_body->document()); // updates the layout through contentsChanged()
        }
    }
}

void Text::updateLayout()
{
    // Changing the width can make the document report a change, which calls this again
    if (m_updatingLayout) {
        return;
    }
    m_updatingLayout = true;
    const auto done = qScopeGuard([this] { m_updatingLayout = false; });

    prepareGeometryChange();

    const auto *document = m_body->document();
    m_body->setTextWidth(-1);
    if (m_textWidth > 0) {
        m_body->setTextWidth(m_textWidth);
    } else if (m_textWidth == kAutoWidth && document->idealWidth() > kMaxAutoWidth) {
        // A limit for the lines of a paragraph, not for a table, which would only get crowded
        m_body->setTextWidth((std::max)(kMaxAutoWidth, std::ceil(widestTable(*document))));
    } else if (hasAlignedParagraph(m_editing ? RichText::fromDocument(*document) : m_content)) {
        m_body->setTextWidth(std::ceil(document->idealWidth()));
    }

    const bool showHint = document->isEmpty() && !m_editing;
    m_emptyHint->setVisible(showHint);
    m_emptyHint->setText(showHint ? tr("Double-click to add text") : QString());

    // A word longer than the chosen width still has to fit
    QSizeF size = document->size();
    size.setWidth((std::max)({m_textWidth, document->idealWidth(), kMinWidth}));
    if (showHint) {
        size = size.expandedTo(m_emptyHint->boundingRect().size());
    }

    m_frame = QRectF(kTextOrigin, size).adjusted(-kMarginX, -kMarginY, kMarginX, kMarginY);
    m_widthHandle->setPos(m_frame.right(), m_frame.center().y());
    update();
}

QRectF Text::boundingRect() const
{
    return m_frame.adjusted(-1, -1, 1, 1); // room for the selection outline
}

void Text::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)

    const auto &theme = ThemeManager::attributes();
    painter->setRenderHint(QPainter::Antialiasing);

    if (m_background) {
        painter->setPen(Qt::NoPen);
        painter->setBrush(theme.annotationFill(m_color));
        painter->drawRoundedRect(m_frame, 6, 6);
    }

    if (isSelected() || m_editing) {
        // Lighter than the highlight of the other elements, which would hide the words
        QColor fill = theme.m_selectionPen;
        fill.setAlphaF(0.08f);
        painter->setPen(QPen(theme.m_selectionPen, 1.5));
        painter->setBrush(fill);
        painter->drawRoundedRect(m_frame, 6, 6);
    }
}

void Text::updateTheme()
{
    GraphicElement::updateTheme();

    // Over a background the color is in the background, so the words keep the best contrast
    const auto &theme = ThemeManager::attributes();
    QColor ink = theme.annotationColor(m_color);
    if (m_background) {
        ink = (m_color == "Default") ? theme.m_annotationNoteInk : theme.m_graphicElementLabelColor;
    }
    m_body->setDefaultTextColor(ink);
    m_look->rehighlight();

    ink.setAlpha(150);
    m_emptyHint->setBrush(ink);
    QFont hintFont = normalFont();
    hintFont.setItalic(true);
    m_emptyHint->setFont(hintFont);
    updateLayout();
}

QPointF Text::dropAnchor(const QPointF &grabPoint) const
{
    Q_UNUSED(grabPoint)
    return kTextOrigin;
}

QVariant Text::itemChange(const GraphicsItemChange change, const QVariant &value)
{
    if (change == ItemSelectedHasChanged && m_widthHandle) {
        m_widthHandle->setVisible(value.toBool());
    }
    return GraphicElement::itemChange(change, value);
}

void Text::saveProperties(QMap<QString, QVariant> &map) const
{
    // Always written, because a text without them is one from an older version
    map.insert("textStyle", QVariant::fromValue(style()).toString());
    map.insert("textColor", m_color);
    map.insert("textBackground", m_background);
    map.insert("textWidth", m_textWidth);
    if (!RichText::isPlain(m_content)) {
        map.insert("textHtml", RichText::toHtml(m_content));
    }
}

void Text::loadProperties(const QMap<QString, QVariant> &map)
{
    // The defaults here are the closest to how older versions drew a text: small, on one line
    bool known = false;
    const int style = QMetaEnum::fromType<Style>().keyToValue(map.value("textStyle").toString().toLatin1().constData(), &known);
    const auto formatted = map.contains("textHtml") ? RichText::fromHtml(map.value("textHtml").toString()) : std::nullopt;
    setContent(formatted.value_or(RichText::fromPlainText(label(), known ? static_cast<Style>(style) : Style::Small)));
    m_background = map.value("textBackground", false).toBool();
    setColor(map.value("textColor").toString());
    setTextWidth(map.value("textWidth", kSingleLine).toDouble());
}
