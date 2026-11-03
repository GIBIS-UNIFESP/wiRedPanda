// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief Four-state logic operations for gate evaluation.
 *
 * The algebra is Kleene's strong logic read both ways (plan 5, §2.0 and §2.3): a result is the value every completion
 * of the Unknown inputs agrees on, and Unknown where they disagree. Error is an Unknown carrying a tag (a driver
 * conflict), not a value of its own. The tag survives only when every deciding input carries it (plan 5, P5.36, Unknown
 * first): a dominating level decides alone, so it drops the tag of any Unknown beside it.
 *   - AND: Inactive dominates (FALSE AND X = FALSE, untagged)
 *   - OR:  Active dominates (TRUE OR X = TRUE, untagged)
 *   - NOT: inverts known values; an Unknown stays Unknown, with its tag
 *   - XOR: no dominating value; any Unknown makes the result Unknown, tagged if every Unknown is tagged
 */

#pragma once

#include <QVector>

#include "App/Core/Enums.h"

namespace StatusOps {

/// Returns the result of an Unknown fold: Error if every Unknown input carries the tag, else Unknown.
inline Status unknownFold(const bool allTagged)
{
    return allTagged ? Status::Error : Status::Unknown;
}

/// AND: Inactive dominates all; otherwise Active only when every input is Active, Unknown (tagged as in unknownFold).
inline Status statusAndAll(const QVector<Status> &inputs)
{
    bool hasUnknown = false;
    bool allTagged = true;
    for (const auto s : inputs) {
        if (s == Status::Inactive) {
            return Status::Inactive;
        }
        if (s == Status::Unknown) {
            hasUnknown = true;
            allTagged = false;
        } else if (s == Status::Error) {
            hasUnknown = true;
        }
    }
    return hasUnknown ? unknownFold(allTagged) : Status::Active;
}

/// OR: Active dominates all; otherwise Inactive only when every input is Inactive, Unknown (tagged as in unknownFold).
inline Status statusOrAll(const QVector<Status> &inputs)
{
    bool hasUnknown = false;
    bool allTagged = true;
    for (const auto s : inputs) {
        if (s == Status::Active) {
            return Status::Active;
        }
        if (s == Status::Unknown) {
            hasUnknown = true;
            allTagged = false;
        } else if (s == Status::Error) {
            hasUnknown = true;
        }
    }
    return hasUnknown ? unknownFold(allTagged) : Status::Inactive;
}

/// XOR (odd parity): any Unknown makes the result Unknown, tagged as in unknownFold, since flipping any one changes it.
inline Status statusXorAll(const QVector<Status> &inputs)
{
    int activeCount = 0;
    bool hasUnknown = false;
    bool allTagged = true;
    for (const auto s : inputs) {
        if (s == Status::Active) {
            ++activeCount;
        } else if (s == Status::Unknown) {
            hasUnknown = true;
            allTagged = false;
        } else if (s == Status::Error) {
            hasUnknown = true;
        }
    }
    if (hasUnknown) {
        return unknownFold(allTagged);
    }
    return (activeCount % 2 != 0) ? Status::Active : Status::Inactive;
}

/// AND of two statuses (statusAndAll of the pair).
inline Status statusAnd(const Status a, const Status b)
{
    return statusAndAll(QVector<Status>{a, b});
}

/// OR of two statuses (statusOrAll of the pair).
inline Status statusOr(const Status a, const Status b)
{
    return statusOrAll(QVector<Status>{a, b});
}

/// NOT: inverts known values; Unknown stays Unknown and Error stays Error (the tag is kept).
inline Status statusNot(const Status a)
{
    if (a == Status::Active) {
        return Status::Inactive;
    }
    if (a == Status::Inactive) {
        return Status::Active;
    }
    return a;
}

/// XOR of two statuses (statusXorAll of the pair).
inline Status statusXor(const Status a, const Status b)
{
    return statusXorAll(QVector<Status>{a, b});
}

} // namespace StatusOps
