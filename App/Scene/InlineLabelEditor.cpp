// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Scene/InlineLabelEditor.h"

#include <algorithm>

#include <QGraphicsProxyWidget>
#include <QGraphicsView>
#include <QKeyEvent>
#include <QLineEdit>

#include "App/Element/GraphicElement.h"
#include "App/Element/GraphicElements/Text.h"
#include "App/IO/Serialization.h"
#include "App/IO/SerializationContext.h"
#include "App/Scene/Commands.h"
#include "App/Scene/GraphicsView.h"
#include "App/Scene/Scene.h"
#include "App/Scene/TextToolBar.h"

namespace {

/// Adds Escape-to-cancel on top of QLineEdit's existing returnPressed()/editingFinished()
/// (Enter and focus-out already commit through those signals -- see start()).
class InlineLabelLineEdit : public QLineEdit
{
public:
    explicit InlineLabelLineEdit(InlineLabelEditor *owner)
        : m_owner(owner)
    {
    }

protected:
    bool event(QEvent *event) override
    {
        // The window has a shortcut on Esc, which would otherwise run instead
        if (event->type() == QEvent::ShortcutOverride && static_cast<QKeyEvent *>(event)->key() == Qt::Key_Escape) {
            event->accept();
            return true;
        }
        return QLineEdit::event(event);
    }

    void keyPressEvent(QKeyEvent *event) override
    {
        if (event->key() == Qt::Key_Escape) {
            m_owner->cancel();
            return;
        }

        QLineEdit::keyPressEvent(event);
    }

private:
    InlineLabelEditor *m_owner;
};

} // namespace

InlineLabelEditor::InlineLabelEditor(Scene *scene)
    : m_scene(scene)
{
}

InlineLabelEditor::~InlineLabelEditor()
{
    QObject::disconnect(m_finishedConnection);
    delete m_toolBar;
}

bool InlineLabelEditor::contains(const QPointF &scenePos) const
{
    if (m_text) {
        return m_text->sceneBoundingRect().contains(scenePos);
    }
    return m_proxy && m_proxy->sceneBoundingRect().contains(scenePos);
}

void InlineLabelEditor::start(GraphicElement *element)
{
    if (!element) {
        return;
    }

    // Only one inline edit at a time; committing here also handles the common case of
    // double-clicking a different element while this one is still focused (which itself
    // already lost focus and committed via editingFinished by the time the double-click's
    // second press lands, but this stays correct even if that assumption ever changes).
    if (m_active) {
        if (m_text == element) {
            return; // already being edited
        }
        commit();
    }

    m_target = element;
    m_active = true;

    if (auto *text = qobject_cast<Text *>(element)) {
        m_text = text;
        // Queued, because it can be sent while the text is being removed from the scene
        m_finishedConnection = QObject::connect(text, &Text::editingFinished, m_scene, [this] { commit(); }, Qt::QueuedConnection);
        auto *view = m_scene->view();
        if (view) {
            view->setFocus();
        }
        text->startEditing();
        if (view) {
            m_toolBar = new TextToolBar(text, view);
        }
        return;
    }

    auto *lineEdit = new InlineLabelLineEdit(this);
    lineEdit->setText(element->label());

    QObject::connect(lineEdit, &QLineEdit::returnPressed, lineEdit, [this] { commit(); });
    QObject::connect(lineEdit, &QLineEdit::editingFinished, lineEdit, [this] { commit(); });

    m_proxy = m_scene->addWidget(lineEdit);
    m_proxy->setZValue(1000); // above every element/wire on the canvas

    QRectF targetRect = element->labelSceneBoundingRect();
    if (targetRect.isEmpty()) {
        targetRect = element->sceneBoundingRect();
    }
    const qreal width = std::max(targetRect.width(), 80.0);
    lineEdit->resize(static_cast<int>(width), lineEdit->sizeHint().height());
    m_proxy->setPos(targetRect.topLeft());

    lineEdit->setFocus();
    lineEdit->selectAll();
}

void InlineLabelEditor::commit()
{
    if (!m_active) {
        return;
    }
    if (!m_target) {
        close(); // the element was deleted meanwhile
        return;
    }

    const auto change = [this](const auto &apply) {
        QByteArray oldData;
        QDataStream stream(&oldData, QIODevice::WriteOnly);
        Serialization::writePandaHeader(stream);
        m_target->save(stream, {.purpose = SerializationPurpose::InMemorySnapshot});

        apply();
        m_scene->receiveCommand(new UpdateCommand({m_target}, oldData, m_scene));
    };

    if (Text *const text = m_text) {
        if (const auto typed = text->stopEditing(); typed != text->content()) {
            change([&] { text->setContent(typed); });
        }
    } else if (const auto *lineEdit = qobject_cast<QLineEdit *>(m_proxy->widget()); lineEdit && lineEdit->text() != m_target->label()) {
        change([&] { m_target->setLabel(lineEdit->text()); });
    }

    close();
}

void InlineLabelEditor::cancel()
{
    close();
}

void InlineLabelEditor::close()
{
    m_active = false;
    m_target = nullptr;
    if (m_text) {
        m_text->stopEditing();
        m_text = nullptr;
    }
    QObject::disconnect(m_finishedConnection);
    if (m_toolBar) {
        // Later, because one of its buttons may be what ended the edit
        m_toolBar->hide();
        m_toolBar->deleteLater();
        m_toolBar = nullptr;
    }
    if (m_proxy) {
        m_proxy->deleteLater();
        m_proxy = nullptr;
    }
}
