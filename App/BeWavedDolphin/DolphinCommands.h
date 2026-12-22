// Copyright 2015 - 2026, GIBIS-UNIFESP and the wiRedPanda contributors
// SPDX-License-Identifier: GPL-3.0-or-later

/** \file
 * \brief DolphinCommands: undo/redo commands for the beWavedDolphin waveform editor.
 */

#pragma once

#include <functional>

#include <QList>
#include <QPair>
#include <QUndoCommand>

class SignalModel;

/**
 * \class SetCellsCommand
 * \brief Generic undo command for a DolphinEdits mutation that keeps the simulation's length (Set 0/1, Invert, Clear,
 * clock fill); SetGridCommand is for one that sets it.
 *
 * \details Mirrors the main Scene's UpdateCommand: the caller applies the edit *before*
 * constructing this command, so the constructor captures the post-edit ("new") values
 * directly from the model, while the pre-edit ("old") values must be snapshotted by the
 * caller beforehand and passed in. \a cells and both value lists must be the same size and
 * in the same (row, col) order. \a onApplied is invoked after both redo() and undo() so the
 * caller can re-run the simulation and refresh its edited-flag -- this command only owns
 * cell values, not BewavedDolphin's wider state.
 */
class SetCellsCommand : public QUndoCommand
{
public:
    SetCellsCommand(SignalModel *model, const QList<QPair<int, int>> &cells,
                     const QList<int> &oldValues, std::function<void()> onApplied,
                     QUndoCommand *parent = nullptr);

    void redo() override;
    void undo() override;

private:
    void applyValues(const QList<int> &values);

    SignalModel *m_model;
    QList<QPair<int, int>> m_cells;
    QList<int> m_oldValues;
    QList<int> m_newValues;
    std::function<void()> m_onApplied;
};

/**
 * \class SetGridCommand
 * \brief Undo command for an edit that sets the simulation's length, alone (Set Length, Auto Crop) or with its input
 * values (the combinational fill).
 *
 * \details The caller captures the grid, applies the edit, and then constructs this command, which captures the grid
 * the edit left. Undo and redo each set one of the two lengths and then its values, so the columns an edit adds go with
 * its undo, and those it drops come back with their values. \a setLength changes the length without running the
 * simulation; \a onApplied is invoked after both redo() and undo(), as SetCellsCommand's is.
 */
class SetGridCommand : public QUndoCommand
{
public:
    /// The grid's length and its input rows' values, row by row.
    struct Grid {
        int columns = 0;
        QList<int> inputValues;
    };

    /// Returns \a model's length and the values of its first \a inputRows rows.
    static Grid capture(const SignalModel &model, int inputRows);

    SetGridCommand(SignalModel *model, int inputRows, const Grid &before, std::function<void(int)> setLength,
                   std::function<void()> onApplied, QUndoCommand *parent = nullptr);

    void redo() override;
    void undo() override;

private:
    void apply(const Grid &grid);

    SignalModel *m_model;
    int m_inputRows;
    Grid m_before;
    Grid m_after;
    std::function<void(int)> m_setLength;
    std::function<void()> m_onApplied;
};
