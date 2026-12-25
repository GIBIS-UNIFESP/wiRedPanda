// Copyright 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/Element/WirelessNode.h"

#include "App/Element/Element.h"

WirelessMode WirelessNode::mode(const Element &element)
{
    if (!element.hasParam(ParamId::Wireless)) {
        return WirelessMode::None;
    }
    return static_cast<WirelessMode>(element.param<int>(ParamId::Wireless));
}

void WirelessNode::setMode(Element &node, const WirelessMode mode)
{
    node.setParam(ParamId::Wireless, static_cast<int>(mode));
}
