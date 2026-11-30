// SPDX-License-Identifier: GPL-2.0-or-later

#include "bottomedgepressure.h"

#include <core/output.h>
#include <effect/effect.h>
#include <effect/effecthandler.h>
#include <input.h>
#include <input_event.h>
#include <input_event_spy.h>
#include <options.h>
#include <pointer_input.h>

#include <QAction>
#include <QRect>

namespace KWin
{

class BottomEdgeResistance : public Effect, public InputEventSpy
{
    Q_OBJECT

public:
    BottomEdgeResistance()
    {
        input()->installInputEventSpy(this);
    }

    static bool supported()
    {
        return effects && effects->waylandDisplay();
    }

    void pointerMotion(PointerMotionEvent *event) override
    {
        const int barrier = options->edgeBarrier();
        if (barrier <= 0 || event->warp || event->delta.isNull() || event->buttons
            || input()->pointer()->isConstrained() || effects->isScreenLocked()
            || effects->activeFullScreenEffect()) {
            resetContact();
            return;
        }

        const QPoint point = event->position.toPoint();
        const auto *output = effects->screenAt(point);
        if (!output) {
            resetContact();
            return;
        }
        const auto geometry = output->geometry();
        const QRect screen(geometry.x(), geometry.y(), geometry.width(), geometry.height());
        const int corner = std::min(40, (screen.width() - 1) / 2);
        if (point.y() != screen.bottom() || point.x() < screen.left() + corner
            || point.x() > screen.right() - corner || hasScreenBelow(point)) {
            resetContact();
            return;
        }

        if (screen != m_contactScreen) {
            resetContact();
            m_contactScreen = screen;
        }
        if (!m_pressure.push(event->delta.y(), event->timestamp, barrier)) {
            return;
        }

        // Reuse the same action KWin exposes as Present Windows (All Desktops).
        // Queue it so the current event reaches KWin without changing its dispatch.
        if (auto *windowView = effects->findEffect(QStringLiteral("windowview"))) {
            if (auto *action = windowView->findChild<QAction *>(QStringLiteral("ExposeAll"), Qt::FindDirectChildrenOnly)) {
                QMetaObject::invokeMethod(action, &QAction::trigger, Qt::QueuedConnection);
            }
        }
        resetContact();
    }

private:
    static bool hasScreenBelow(const QPoint &point)
    {
        const QPoint below = point + QPoint(0, 1);
        for (const auto *output : effects->screens()) {
            if (output->geometry().contains(below)) {
                return true;
            }
        }
        return false;
    }

    void resetContact()
    {
        m_pressure.reset();
        m_contactScreen = {};
    }

    BottomEdgePressure m_pressure;
    QRect m_contactScreen;
};

KWIN_EFFECT_FACTORY_SUPPORTED(BottomEdgeResistance, "metadata.json", return BottomEdgeResistance::supported();)

}

#include "bottomedgeresistance.moc"
