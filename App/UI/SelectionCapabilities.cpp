// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/UI/SelectionCapabilities.h"

#include <variant>

#include "App/Core/Enums.h"
#include "App/Element/Element.h"

namespace SelectionCapabilitiesDetail {

/// Returns \c true if \a a and \a b agree on parameter \a id: neither has it, or both have it at the same value,
/// numbers compared within rounding.
bool agree(const Element &a, const Element &b, const ParamId id)
{
    if (!a.hasParam(id) || !b.hasParam(id)) {
        return a.hasParam(id) == b.hasParam(id);
    }
    const ParamValue &valueOfA = a.parameters().value(id);
    const ParamValue &valueOfB = b.parameters().value(id);
    if (const auto *number = std::get_if<double>(&valueOfA)) {
        return qFuzzyCompare(*number, std::get<double>(valueOfB));
    }
    return valueOfA == valueOfB;
}

} // namespace SelectionCapabilitiesDetail

SelectionCapabilities computeCapabilities(const QList<Element *> &elements)
{
    SelectionCapabilities c;

    if (elements.isEmpty()) {
        return c;
    }

    auto *firstElement = elements.constFirst();

    // Start all flags true; AND-reduce over the selection below.
    c.hasAudioBox = c.hasColors = c.hasDelay = c.hasElements = true;
    c.hasFrequency = c.hasLabel = c.hasOnlyInputs = c.hasLatchedValue = c.hasWirelessMode = c.hasTrigger = c.hasTruthTable = c.hasVolume = true;
    c.canChangeAppearance = c.canMorph = true;
    c.isFileBacked = c.isEmbedded = (firstElement->elementType() == ElementType::IC);
    c.hasSameColors = c.hasSameDelay = c.hasSameFrequency = c.hasSameVolume = true;
    c.hasSameInputSize = c.hasSameLabel = c.hasSameOutputSize = true;
    c.hasSameOutputValue = c.hasSameTrigger = c.hasSameType = true;
    c.sameCheckState = true;
    // Start at a very high "infinity" so std::min finds the real maximum.
    c.maximumInputs = c.maximumOutputs = c.maxCurrentOutputSize = 100000000;
    c.elementType = firstElement->elementType();

    for (auto *elm : elements) {
        const auto group      = elm->elementGroup();
        const auto firstGroup = firstElement->elementGroup();

        c.hasTruthTable &= elm->hasTruthTable();
        c.hasLabel      &= elm->hasLabel();
        c.canChangeAppearance &= elm->canChangeAppearance();
        c.hasColors     &= elm->offersParam(ParamId::Colour);
        c.hasAudioBox   &= elm->offersParam(ParamId::AudioFile);
        c.hasFrequency  &= elm->offersParam(ParamId::Frequency);
        c.hasDelay      &= elm->offersParam(ParamId::Delay);
        c.minimumInputs  = (std::max)(c.minimumInputs,  elm->minInputSize());
        c.maximumInputs  = (std::min)(c.maximumInputs,  elm->maxInputSize());
        c.minimumOutputs = (std::max)(c.minimumOutputs, elm->minOutputSize());
        c.maximumOutputs = (std::min)(c.maximumOutputs, elm->maxOutputSize());
        c.hasVolume       &= elm->offersParam(ParamId::Volume);
        c.hasWirelessMode &= elm->offersParam(ParamId::Wireless);
        c.hasTrigger      &= elm->hasTrigger();

        c.hasSameLabel      &= (elm->label()    == firstElement->label());
        c.hasSameColors     &= SelectionCapabilitiesDetail::agree(*elm, *firstElement, ParamId::Colour);
        c.hasSameFrequency  &= SelectionCapabilitiesDetail::agree(*elm, *firstElement, ParamId::Frequency);
        c.hasSameDelay      &= SelectionCapabilitiesDetail::agree(*elm, *firstElement, ParamId::Delay);
        c.hasSameInputSize  &= (elm->inputSize()  == firstElement->inputSize());
        c.hasSameOutputSize &= (elm->outputSize() == firstElement->outputSize());
        c.maxCurrentOutputSize = (std::min)(c.maxCurrentOutputSize, elm->outputSize());

        if ((group == ElementGroup::Input) && (firstGroup == ElementGroup::Input)) {
            c.hasSameOutputValue &= (inputValue(*elm) == inputValue(*firstElement));
            c.sameCheckState     &= (elm->isLocked()  == firstElement->isLocked());
        }

        c.hasSameTrigger &= (elm->trigger()      == firstElement->trigger());
        c.hasSameType    &= (elm->elementType()  == firstElement->elementType());
        c.hasSameVolume  &= SelectionCapabilitiesDetail::agree(*elm, *firstElement, ParamId::Volume);

        // Embedded IC flags: AND-reduced so both are true only when ALL selected
        // elements are ICs that are embedded or file-backed respectively.
        if (elm->elementType() != ElementType::IC) {
            c.isFileBacked = false;
            c.isEmbedded = false;
        } else {
            c.isFileBacked &= !elm->isEmbedded();
            c.isEmbedded   &=  elm->isEmbedded();
        }

        // Static inputs (Vcc/Gnd) and regular inputs share morph compatibility
        // because they occupy the same pin role in a circuit.
        bool sameElementGroup  = (group == firstGroup);
        sameElementGroup |= (group == ElementGroup::Input       && firstGroup == ElementGroup::StaticInput);
        sameElementGroup |= (group == ElementGroup::StaticInput && firstGroup == ElementGroup::Input);
        c.hasOnlyInputs    &= (group == ElementGroup::Input);
        c.hasLatchedValue  &= (group == ElementGroup::Input) && (elm->elementType() != ElementType::InputButton);
        c.canMorph         &= sameElementGroup;
    }

    if (!c.hasSameType) {
        c.elementType = ElementType::Unknown;
    }

    // A size combobox is only useful when there is a valid range of options.
    c.canChangeInputSize  = (c.minimumInputs  < c.maximumInputs);
    // TruthTable output count is controlled by its own dialog, not this combobox.
    c.canChangeOutputSize = (c.minimumOutputs < c.maximumOutputs && !c.hasTruthTable);
    // For Demux, input size is derived from output size — hide input combobox.
    if (c.hasSameType && c.elementType == ElementType::Demux) {
        c.canChangeInputSize = false;
    }

    return c;
}

int inputValue(const Element &element)
{
    if (element.hasParam(ParamId::Position)) {
        return element.param<int>(ParamId::Position);
    }
    return element.isOn() ? 1 : 0;
}
