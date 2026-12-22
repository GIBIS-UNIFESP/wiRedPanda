#!/usr/bin/env python3
"""
MCP Protocol Helper Functions

This module contains helper functions for MCP (Model Context Protocol).
These functions handle command parsing, response creation, and protocol utilities.
"""

from typing import Any, cast

from beartype import beartype

from .commands import (
    ChangeInputSizeCommand,
    ChangeOutputSizeCommand,
    CloseCircuitCommand,
    ConnectElementsCommand,
    CreateElementCommand,
    CreateIcCommand,
    CreateWaveformCommand,
    DeleteElementCommand,
    DescribeCommandCommand,
    DisconnectElementsCommand,
    EmbedIcCommand,
    ExportArduinoCommand,
    ExportImageCommand,
    ExportSystemverilogCommand,
    ExportWaveformCommand,
    ExtractIcCommand,
    FlipElementCommand,
    GetEffectiveThemeCommand,
    GetOutputValueCommand,
    GetServerInfoCommand,
    GetTabCountCommand,
    GetThemeCommand,
    GetUndoStackCommand,
    InstantiateIcCommand,
    ListCommandsCommand,
    ListConnectionsCommand,
    ListElementsCommand,
    ListIcsCommand,
    LoadCircuitCommand,
    MorphElementCommand,
    MoveElementCommand,
    NewCircuitCommand,
    RedoCommand,
    RotateElementCommand,
    SaveCircuitCommand,
    SetElementPropertiesCommand,
    SetInputValueCommand,
    SetThemeCommand,
    SimulationControlCommand,
    SplitConnectionCommand,
    ToggleTruthTableOutputCommand,
    UndoCommand,
    UpdateElementCommand,
)
from .core import MCPCommand, MCPResponse

# Union type for command parsing
MCPCommandTypes = (
    NewCircuitCommand
    | CloseCircuitCommand
    | GetTabCountCommand
    | CreateElementCommand
    | DeleteElementCommand
    | ConnectElementsCommand
    | DisconnectElementsCommand
    | SimulationControlCommand
    | SetInputValueCommand
    | GetOutputValueCommand
    | ListConnectionsCommand
    | ListElementsCommand
    | SaveCircuitCommand
    | LoadCircuitCommand
    | ExportImageCommand
    | CreateWaveformCommand
    | ExportWaveformCommand
    | CreateIcCommand
    | InstantiateIcCommand
    | EmbedIcCommand
    | ExtractIcCommand
    | ListIcsCommand
    | MoveElementCommand
    | SetElementPropertiesCommand
    | RotateElementCommand
    | FlipElementCommand
    | UpdateElementCommand
    | ChangeInputSizeCommand
    | ChangeOutputSizeCommand
    | ToggleTruthTableOutputCommand
    | MorphElementCommand
    | SplitConnectionCommand
    | UndoCommand
    | RedoCommand
    | GetUndoStackCommand
    | GetServerInfoCommand
    | ExportArduinoCommand
    | ExportSystemverilogCommand
    | GetThemeCommand
    | SetThemeCommand
    | GetEffectiveThemeCommand
    | ListCommandsCommand
    | DescribeCommandCommand
)

# The model of each command, by its method name
COMMAND_MODELS: dict[str, type[MCPCommand]] = {
    "new_circuit": NewCircuitCommand,
    "close_circuit": CloseCircuitCommand,
    "get_tab_count": GetTabCountCommand,
    "create_element": CreateElementCommand,
    "delete_element": DeleteElementCommand,
    "connect_elements": ConnectElementsCommand,
    "disconnect_elements": DisconnectElementsCommand,
    "simulation_control": SimulationControlCommand,
    "set_input_value": SetInputValueCommand,
    "get_output_value": GetOutputValueCommand,
    "list_connections": ListConnectionsCommand,
    "list_elements": ListElementsCommand,
    "save_circuit": SaveCircuitCommand,
    "load_circuit": LoadCircuitCommand,
    "export_image": ExportImageCommand,
    "create_waveform": CreateWaveformCommand,
    "export_waveform": ExportWaveformCommand,
    "create_ic": CreateIcCommand,
    "instantiate_ic": InstantiateIcCommand,
    "embed_ic": EmbedIcCommand,
    "extract_ic": ExtractIcCommand,
    "list_ics": ListIcsCommand,
    "move_element": MoveElementCommand,
    "set_element_properties": SetElementPropertiesCommand,
    "rotate_element": RotateElementCommand,
    "flip_element": FlipElementCommand,
    "update_element": UpdateElementCommand,
    "change_input_size": ChangeInputSizeCommand,
    "change_output_size": ChangeOutputSizeCommand,
    "toggle_truth_table_output": ToggleTruthTableOutputCommand,
    "morph_element": MorphElementCommand,
    "split_connection": SplitConnectionCommand,
    "undo": UndoCommand,
    "redo": RedoCommand,
    "get_undo_stack": GetUndoStackCommand,
    "get_server_info": GetServerInfoCommand,
    "export_arduino": ExportArduinoCommand,
    "export_systemverilog": ExportSystemverilogCommand,
    "get_theme": GetThemeCommand,
    "set_theme": SetThemeCommand,
    "get_effective_theme": GetEffectiveThemeCommand,
    "list_commands": ListCommandsCommand,
    "describe_command": DescribeCommandCommand,
}


@beartype
def parse_mcp_command(data: dict[str, Any]) -> MCPCommandTypes:
    """Parse raw command data into the appropriate pydantic model"""
    command_type = data.get("method", "").lower()

    model_class = COMMAND_MODELS.get(command_type)
    if not model_class:
        raise ValueError(f"Unknown command type: {command_type}")

    return cast(MCPCommandTypes, model_class(**data))


@beartype
def create_error_response(error: str, request_id: int | None = None) -> MCPResponse:
    """Create an error MCP response (JSON-RPC 2.0 format)"""
    error_obj = {"code": -32603, "message": error}  # Internal error code
    return MCPResponse(error=error_obj, id=request_id)
