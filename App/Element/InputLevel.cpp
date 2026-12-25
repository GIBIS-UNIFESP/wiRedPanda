// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/InputLevel.h"

#include "App/Element/Element.h"

ParamSpec InputLevel::lockSpec()
{
    return {.id = ParamId::Locked, .defaultValue = false, .key = "locked"};
}

ParamSpec InputLevel::levelSpec(const char *key)
{
    ParamSpec spec{.id = ParamId::On, .defaultValue = false, .key = key};
    spec.drivesOutputs = true;
    spec.showsPicture = true;
    return spec;
}

void InputLevel::drive(ElementTypeDescriptor &descriptor)
{
    // The port is always the one output they have
    descriptor.sourceLevel = [](const Element &element, int) { return element.param<bool>(ParamId::On); };
    descriptor.setLevel = [](Element &element, const bool level, int) { element.setParam(ParamId::On, level); };
    descriptor.shownSlot = [](const Element &element) { return element.param<bool>(ParamId::On) ? 1 : 0; };
}
