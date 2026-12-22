// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

#include "App/BeWavedDolphin/DolphinCommands.h"

#include "App/BeWavedDolphin/SignalModel.h"

SetCellsCommand::SetCellsCommand(SignalModel *model, const QList<QPair<int, int>> &cells,
                                   const QList<int> &oldValues, std::function<void()> onApplied,
                                   QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_model(model)
    , m_cells(cells)
    , m_oldValues(oldValues)
    , m_onApplied(std::move(onApplied))
{
    setText(QObject::tr("Edit waveform"));

    // The caller already applied the edit before constructing this command (same contract as
    // the main Scene's UpdateCommand) -- snapshot the resulting values as "new" here.
    m_newValues.reserve(m_cells.size());
    for (const auto &cell : m_cells) {
        m_newValues.append(m_model->value(cell.first, cell.second));
    }
}

void SetCellsCommand::redo()
{
    applyValues(m_newValues);
}

void SetCellsCommand::undo()
{
    applyValues(m_oldValues);
}

void SetCellsCommand::applyValues(const QList<int> &values)
{
    for (int i = 0; i < m_cells.size(); ++i) {
        m_model->setValue(m_cells.at(i).first, m_cells.at(i).second, values.at(i));
    }

    if (m_onApplied) {
        m_onApplied();
    }
}

SetGridCommand::Grid SetGridCommand::capture(const SignalModel &model, const int inputRows)
{
    Grid grid{.columns = model.columnCount(), .inputValues = {}};
    grid.inputValues.reserve(inputRows * grid.columns);
    for (int row = 0; row < inputRows; ++row) {
        for (int col = 0; col < grid.columns; ++col) {
            grid.inputValues.append(model.value(row, col));
        }
    }
    return grid;
}

SetGridCommand::SetGridCommand(SignalModel *model, const int inputRows, const Grid &before,
                               std::function<void(int)> setLength, std::function<void()> onApplied,
                               QUndoCommand *parent)
    : QUndoCommand(parent)
    , m_model(model)
    , m_inputRows(inputRows)
    , m_before(before)
    , m_after(capture(*model, inputRows))
    , m_setLength(std::move(setLength))
    , m_onApplied(std::move(onApplied))
{
    setText(QObject::tr("Edit waveform"));
}

void SetGridCommand::redo()
{
    apply(m_after);
}

void SetGridCommand::undo()
{
    apply(m_before);
}

void SetGridCommand::apply(const Grid &grid)
{
    m_setLength(grid.columns);
    {
        SignalModel::BulkEditGuard guard(*m_model);
        for (int row = 0; row < m_inputRows; ++row) {
            for (int col = 0; col < grid.columns; ++col) {
                m_model->setValue(row, col, grid.inputValues.at(row * grid.columns + col));
            }
        }
    }
    m_onApplied();
}
