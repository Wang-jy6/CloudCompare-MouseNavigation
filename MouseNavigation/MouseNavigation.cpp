// SPDX-License-Identifier: GPL-2.0-only
#include "MouseNavigation.h"
#include <ccGLWindowInterface.h>
#include <QAction>
#include <QApplication>
#include <QMouseEvent>
#include <QPointer>
#include <QScopedValueRollback>

MouseNavigation::MouseNavigation()
    : ccStdPluginInterface(QStringLiteral(":/MouseNavigation/info.json"))
{
}

QList<QAction*> MouseNavigation::getActions()
{
    if (!placeholder)
    {
        // The 2.14 UI manager calls actions.at(0) even for a passive plugin.
        placeholder = new QAction(getName(), this);
        placeholder->setVisible(false);
        placeholder->setEnabled(false);
    }
    qApp->installEventFilter(this);
    return {placeholder};
}

void MouseNavigation::stop()
{
    if (qApp)
        qApp->removeEventFilter(this);
}

bool MouseNavigation::eventFilter(QObject* receiver, QEvent* event)
{
    // Press and release remain native. CloudCompare uses them for the initial
    // position, selection, pivot picking, and finishing a drag. It chooses
    // the actual navigation operation from buttons() on MouseMove alone.
    if (event == forwarded || event->type() != QEvent::MouseMove)
        return false;
    const auto* mouse = static_cast<QMouseEvent*>(event);
    const bool pan = mouse->buttons() == Qt::LeftButton;
    if ((!pan && mouse->buttons() != Qt::MiddleButton)
        || mouse->modifiers() != Qt::NoModifier
        || (!receiver->inherits("ccGLWindow") && !receiver->inherits("ccGLWindowStereo")))
        return false;

    using GL = ccGLWindowInterface;
    auto* view = GL::FromQObject(receiver);
    if (!view || view->getInteractionMode() != GL::MODE_TRANSFORM_CAMERA)
        return false;
    const auto picking = view->getPickingMode();
    if (picking != GL::ENTITY_PICKING && picking != GL::DEFAULT_PICKING && picking != GL::NO_PICKING)
        return false;

    QMouseEvent mapped(QEvent::MouseMove, mouse->position(), mouse->scenePosition(),
                       mouse->globalPosition(), Qt::NoButton, pan ? Qt::RightButton : Qt::LeftButton,
                       mouse->modifiers(), mouse->source(), mouse->pointingDevice());
    mapped.setTimestamp(mouse->timestamp());
    QScopedValueRollback<const QEvent*> guard(forwarded, &mapped);
    QPointer<QObject> alive(receiver);
    const auto normal = view->getInteractionMode();
    const auto rotateOnly = normal & ~GL::INTERACTION_FLAGS(GL::INTERACT_2D_ITEMS);
    // A middle drag over a label must orbit rather than moving the label.
    if (!pan)
        view->setInteractionMode(rotateOnly);
    QCoreApplication::sendEvent(receiver, &mapped);
    if (!pan && alive && view->getInteractionMode() == rotateOnly)
        view->setInteractionMode(normal);
    event->accept();
    return true;
}
