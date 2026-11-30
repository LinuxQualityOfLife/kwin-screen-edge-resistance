// SPDX-License-Identifier: GPL-2.0-or-later
#include "bottomedgepressure.h"

#include <cassert>

using namespace std::chrono_literals;

int main()
{
    KWin::BottomEdgePressure pressure;
    // The initial arrival and exact threshold cannot activate the action.
    assert(!pressure.push(200, 0ms, 100));
    assert(!pressure.push(100, 0ms, 100));
    assert(pressure.push(2, 1ms, 100));
    assert(!pressure.push(1, 2ms, 100));

    // Pressure decays while waiting, including during horizontal movement.
    pressure.reset();
    assert(!pressure.push(1, 0ms, 100));
    assert(!pressure.push(90, 1ms, 100));
    assert(!pressure.push(0, 10001ms, 100));
    assert(!pressure.push(20, 10002ms, 100));

    // Leaving the edge or releasing downward motion resets the push.
    pressure.reset();
    assert(!pressure.push(75, 10003ms, 100));
    assert(!pressure.push(75, 10004ms, 100));
    assert(!pressure.push(-1, 10005ms, 100));
    assert(!pressure.push(75, 10006ms, 100));
    assert(!pressure.push(75, 10007ms, 100));

    // A changed setting or a backwards timestamp starts a new contact.
    assert(!pressure.push(75, 10008ms, 50));
    assert(!pressure.push(75, 0ms, 50));
    assert(pressure.push(75, 1ms, 50));
}
