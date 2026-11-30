// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <algorithm>
#include <chrono>
#include <optional>

namespace KWin
{

class BottomEdgePressure
{
public:
    void reset()
    {
        m_previousTime.reset();
        m_distance = 0;
    }

    bool push(double downward, std::chrono::microseconds time, int barrier)
    {
        if (downward < 0) {
            reset();
            return false;
        }

        // The motion that first reaches the edge establishes contact.
        if (!m_previousTime || time < *m_previousTime || barrier != m_barrier) {
            m_previousTime = time;
            m_barrier = barrier;
            m_distance = 0;
            return false;
        }

        // Use the same decay as the barrier between outputs.
        const auto elapsed = std::chrono::duration<double>(time - *m_previousTime).count();
        m_previousTime = time;
        m_distance = std::max(0.0, m_distance + downward - barrier * elapsed / 10.0);
        if (m_distance <= barrier) {
            return false;
        }

        m_distance = 0;
        return true;
    }

private:
    std::optional<std::chrono::microseconds> m_previousTime;
    double m_distance = 0;
    int m_barrier = 0;
};

}
