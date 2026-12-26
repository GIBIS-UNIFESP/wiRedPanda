// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for 0 OR 1 (generated from level2_mux_2to1.panda)
module level2_mux_2to1 (
    input data0,
    input data1,
    input sel0,
    input enable,
    output out
);

reg aux_mux_1 = 1'b0;
wire aux_and_2;
wire aux_node_3;

// Internal logic
    //Multiplexer
    always @(*)
    begin
        case({sel0})
            1'd0: aux_mux_1 = data0;
            1'd1: aux_mux_1 = data1;
            default: aux_mux_1 = 1'b0;
        endcase
    end
    //End of Multiplexer
assign aux_and_2 = (aux_mux_1 & aux_node_3);
assign aux_node_3 = enable;

assign out = aux_and_2;
endmodule

// Module for LEVEL3_ALU_SELECTOR_5WAY (generated from level3_alu_selector_5way.panda)
module level3_alu_selector_5way_ic (
    input result0,
    input result1,
    input result2,
    input result3,
    input result4,
    input aluop0,
    input aluop1,
    input aluop2,
    output out
);

// IC instance: 0 OR 1 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_1_out;
// IC instance: 2 OR 3 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_2_out;
wire aux_node_3;
wire aux_node_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
// IC instance: 0 TO 3 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_10_out;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_node_14;
// IC instance: 0 TO 4 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_15_out;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;

// Internal logic
level2_mux_2to1 level2_mux_2to1_inst_1 (
    .data0(result0),
    .data1(aux_node_4),
    .sel0(aux_node_9),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_1_out)
);
level2_mux_2to1 level2_mux_2to1_inst_2 (
    .data0(result2),
    .data1(aux_node_6),
    .sel0(aux_node_8),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_2_out)
);
assign aux_node_3 = result1;
assign aux_node_4 = aux_node_3;
assign aux_node_5 = result3;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = aluop0;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = aux_node_8;
level2_mux_2to1 level2_mux_2to1_inst_10 (
    .data0(w_level2_mux_2to1_inst_1_out),
    .data1(aux_node_12),
    .sel0(aux_node_14),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_10_out)
);
assign aux_node_11 = w_level2_mux_2to1_inst_2_out;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aluop1;
assign aux_node_14 = aux_node_13;
level2_mux_2to1 level2_mux_2to1_inst_15 (
    .data0(w_level2_mux_2to1_inst_10_out),
    .data1(aux_node_17),
    .sel0(aux_node_19),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_15_out)
);
assign aux_node_16 = result4;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aluop2;
assign aux_node_19 = aux_node_18;

assign out = w_level2_mux_2to1_inst_15_out;
endmodule

module level3_alu_selector_5way (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,
input input_switch6,
input input_switch7,
input input_switch8,

/* ========= Outputs ========== */
output led1_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL3_ALU_SELECTOR_5WAY (level3_alu_selector_5way_ic)
wire w_level3_alu_selector_5way_ic_inst_1_out;


// Assigning aux variables. //
level3_alu_selector_5way_ic level3_alu_selector_5way_ic_inst_1 (
    .result0(input_switch1),
    .result1(input_switch2),
    .result2(input_switch3),
    .result3(input_switch4),
    .result4(input_switch5),
    .aluop0(input_switch6),
    .aluop1(input_switch7),
    .aluop2(input_switch8),
    .out(w_level3_alu_selector_5way_ic_inst_1_out)
);

// Writing output data. //
assign led1_1 = w_level3_alu_selector_5way_ic_inst_1_out;
endmodule
