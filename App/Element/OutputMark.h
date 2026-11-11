// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief OutputMark: what an output element shows of an input that is not a level.
 */

#pragma once

#include <QVector>

#include "App/Core/Enums.h"
#include "App/Core/StatusOps.h"
#include "App/Element/Parameters.h"

/// An output element shows Unknown and Error each apart from 0 and from 1, whatever the colour of its picture, by a
/// mark its presenter draws over the picture (plan 5, §2.16). An LED and a sound output read their inputs as one value
/// (of()) and keep it as a parameter (spec()); a segment display marks each segment by its own input.
namespace OutputMark {

/// Returns the spec of the mark (ParamId::Mark), a Status as an int: transient, set by each refresh
/// (Element::refresh()) and drawn over the picture, so a new value repaints it. Inactive is no mark.
inline ParamSpec spec()
{
    return {.id = ParamId::Mark, .defaultValue = static_cast<int>(Status::Inactive), .repaints = true};
}

/// Returns the mark of \a inputs read as one value: none (Inactive) while every input is a level; otherwise Unknown,
/// or Error where every input that is not a level is Error (the tag rule, plan 5, §2.0). An invalid input reads Error.
inline Status of(const QVector<Status> &inputs)
{
    bool marked = false;
    bool allTagged = true;
    for (const Status status : inputs) {
        if (status == Status::Unknown) {
            marked = true;
            allTagged = false;
        } else if (status == Status::Error) {
            marked = true;
        }
    }
    return marked ? StatusOps::unknownFold(allTagged) : Status::Inactive;
}

} // namespace OutputMark
