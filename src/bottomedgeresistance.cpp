// SPDX-License-Identifier: GPL-2.0-or-later

#include "edgepressure.h"
#include "settings.h"

#include <effect/effect.h>
#include <effect/effecthandler.h>
#include <input.h>
#include <input_event.h>
#include <options.h>
#include <screenedge.h>
#include <workspace.h>

#include <KConfigGroup>
#include <QPointer>

#include <cmath>
#include <vector>

namespace KWin
{

class EdgeInputFilter : public InputEventFilter
{
public:
    EdgeInputFilter()
        : InputEventFilter(static_cast<InputFilterOrder::Order>(InputFilterOrder::ScreenEdge - 1))
    {
        readConfig();
        input()->installInputEventFilter(this);
    }

    void readConfig()
    {
        const KConfigGroup config(effects->config(), EdgeResistance::configGroup);
        for (size_t i = 0; i < m_enabled.size(); ++i) {
            const auto &setting = EdgeResistance::settings[i];
            m_enabled[i] = config.readEntry(setting.key, setting.enabledByDefault);
        }
        m_pressureDistance = std::clamp(config.readEntry(EdgeResistance::pressureDistanceKey, 0),
                                        0, EdgeResistance::maxPressureDistance);
        m_contacts.clear();
    }

    bool pointerMotion(PointerMotionEvent *event) override
    {
        const int barrier = m_pressureDistance > 0 ? m_pressureDistance : options->edgeBarrier();
        if (barrier <= 0 || effects->isScreenLocked()) {
            m_contacts.clear();
            return false;
        }

        auto *screenEdges = workspace()->screenEdges();
        const auto point = event->position.toPoint();
        const auto time = event->timestamp;
        const auto cooldown = screenEdges->reActivationThreshold();
        std::erase_if(m_contacts, [=](const Contact &contact) {
            return !contact.edge
                || (!contact.edge->triggersFor(point)
                    && (!contact.lastActivation || time - *contact.lastActivation >= cooldown));
        });
        for (auto &contact : m_contacts) {
            if (!contact.edge->triggersFor(point)) {
                contact.pressure.reset();
            }
        }

        // An action can alter edge reservations, so use guarded pointers while dispatching.
        std::vector<QPointer<Edge>> candidates;
        for (const auto &edge : screenEdges->edges()) {
            if (edge->isReserved() && enabledFor(*edge) && edge->triggersFor(point)
                && (!edge->client() || !effects->activeFullScreenEffect())) {
                candidates.emplace_back(edge.get());
            }
        }

        bool panelRevealed = false;
        for (const auto &edge : candidates) {
            if (!edge || !edge->isReserved()) {
                continue;
            }
            auto &contact = contactFor(edge);
            const bool panel = edge->client();
            const bool coolingDown = contact.lastActivation && time - *contact.lastActivation < cooldown;
            if (event->warp || event->delta.isNull() || coolingDown || (panel && panelRevealed)) {
                contact.pressure.reset();
            } else if (contact.pressure.push(outwardMotion(*edge, event->delta), time, barrier)) {
                contact.pressure.reset();
                contact.lastActivation = time;
                // Release the temporary cooldown and let KWin dispatch its existing action.
                edge->markAsTriggered(point, time - cooldown);
                const bool activated = edge->check(point, time, true);
                panelRevealed |= panel && activated;
                continue;
            }

            // KWin's stock filter still receives the event for approach feedback and other edges.
            edge->markAsTriggered(point, time);
        }
        return false;
    }

private:
    struct Contact {
        QPointer<Edge> edge;
        EdgePressure pressure;
        std::optional<std::chrono::microseconds> lastActivation;
    };

    bool enabledFor(const Edge &edge) const
    {
        const auto border = edge.border();
        if (border >= ELECTRIC_COUNT) {
            return false;
        }
        if (!edge.client()) {
            return m_enabled[border];
        }
        switch (border) {
        case ElectricTop: return m_enabled[8];
        case ElectricRight: return m_enabled[9];
        case ElectricBottom: return m_enabled[10];
        case ElectricLeft: return m_enabled[11];
        default: return false;
        }
    }

    static double outwardMotion(const Edge &edge, const QPointF &delta)
    {
        const double x = edge.isLeft() ? -delta.x() : edge.isRight() ? delta.x() : 0;
        const double y = edge.isTop() ? -delta.y() : edge.isBottom() ? delta.y() : 0;
        if (x < 0 || y < 0) {
            return -1;
        }
        return std::hypot(x, y);
    }

    Contact &contactFor(const QPointer<Edge> &edge)
    {
        auto contact = std::ranges::find_if(m_contacts, [&edge](const Contact &candidate) {
            return candidate.edge == edge;
        });
        if (contact != m_contacts.end()) {
            return *contact;
        }
        return m_contacts.emplace_back(Contact{edge, {}, {}});
    }

    int m_pressureDistance = 0;
    std::array<bool, EdgeResistance::settings.size()> m_enabled{};
    std::vector<Contact> m_contacts;
};

class ScreenEdgeResistance : public Effect
{
    Q_OBJECT

public:
    static bool supported()
    {
        return effects && effects->waylandDisplay();
    }

    void reconfigure(ReconfigureFlags) override
    {
        m_filter.readConfig();
    }

private:
    EdgeInputFilter m_filter;
};

KWIN_EFFECT_FACTORY_SUPPORTED(ScreenEdgeResistance, "metadata.json", return ScreenEdgeResistance::supported();)

}

#include "bottomedgeresistance.moc"
