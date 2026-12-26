// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for BIT 0 (generated from level2_mux_2to1.panda)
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

// Module for LEFT 1 (generated from level4_bus_mux_4bit.panda)
module level4_bus_mux_4bit (
    input in00,
    input in01,
    input in02,
    input in03,
    input in10,
    input in11,
    input in12,
    input in13,
    input sel,
    output out0,
    output out1,
    output out2,
    output out3
);

// IC instance: BIT 0 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_1_out;
// IC instance: BIT 1 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_2_out;
// IC instance: BIT 2 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_3_out;
// IC instance: BIT 3 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_4_out;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;

// Internal logic
level2_mux_2to1 level2_mux_2to1_inst_1 (
    .data0(in00),
    .data1(aux_node_6),
    .sel0(aux_node_17),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_1_out)
);
level2_mux_2to1 level2_mux_2to1_inst_2 (
    .data0(in01),
    .data1(aux_node_8),
    .sel0(aux_node_16),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_2_out)
);
level2_mux_2to1 level2_mux_2to1_inst_3 (
    .data0(in02),
    .data1(aux_node_10),
    .sel0(aux_node_15),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_3_out)
);
level2_mux_2to1 level2_mux_2to1_inst_4 (
    .data0(in03),
    .data1(aux_node_12),
    .sel0(aux_node_14),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_4_out)
);
assign aux_node_5 = in10;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = in11;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = in12;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = in13;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = sel;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;

assign out0 = w_level2_mux_2to1_inst_1_out;
assign out1 = w_level2_mux_2to1_inst_2_out;
assign out2 = w_level2_mux_2to1_inst_3_out;
assign out3 = w_level2_mux_2to1_inst_4_out;
endmodule

// Module for LEVEL5_BARREL_ROTATOR (generated from level5_barrel_rotator.panda)
module level5_barrel_rotator_ic (
    input data0,
    input data1,
    input data2,
    input data3,
    input rotateamount0,
    input rotateamount1,
    input direction,
    output result0,
    output result1,
    output result2,
    output result3
);

// IC instance: LEFT 1 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_1_out0;
wire w_level4_bus_mux_4bit_inst_1_out1;
wire w_level4_bus_mux_4bit_inst_1_out2;
wire w_level4_bus_mux_4bit_inst_1_out3;
// IC instance: LEFT 2 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_2_out0;
wire w_level4_bus_mux_4bit_inst_2_out1;
wire w_level4_bus_mux_4bit_inst_2_out2;
wire w_level4_bus_mux_4bit_inst_2_out3;
// IC instance: RIGHT 1 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_3_out0;
wire w_level4_bus_mux_4bit_inst_3_out1;
wire w_level4_bus_mux_4bit_inst_3_out2;
wire w_level4_bus_mux_4bit_inst_3_out3;
// IC instance: RIGHT 2 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_4_out0;
wire w_level4_bus_mux_4bit_inst_4_out1;
wire w_level4_bus_mux_4bit_inst_4_out2;
wire w_level4_bus_mux_4bit_inst_4_out3;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
wire aux_node_10;
// IC instance: WHICH WAY (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_11_out0;
wire w_level4_bus_mux_4bit_inst_11_out1;
wire w_level4_bus_mux_4bit_inst_11_out2;
wire w_level4_bus_mux_4bit_inst_11_out3;
wire aux_node_12;
wire aux_node_13;

// Internal logic
level4_bus_mux_4bit level4_bus_mux_4bit_inst_1 (
    .in00(data0),
    .in01(data1),
    .in02(data2),
    .in03(data3),
    .in10(data3),
    .in11(data0),
    .in12(data1),
    .in13(data2),
    .sel(aux_node_7),
    .out0(w_level4_bus_mux_4bit_inst_1_out0),
    .out1(w_level4_bus_mux_4bit_inst_1_out1),
    .out2(w_level4_bus_mux_4bit_inst_1_out2),
    .out3(w_level4_bus_mux_4bit_inst_1_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_2 (
    .in00(w_level4_bus_mux_4bit_inst_1_out0),
    .in01(w_level4_bus_mux_4bit_inst_1_out1),
    .in02(w_level4_bus_mux_4bit_inst_1_out2),
    .in03(w_level4_bus_mux_4bit_inst_1_out3),
    .in10(w_level4_bus_mux_4bit_inst_1_out2),
    .in11(w_level4_bus_mux_4bit_inst_1_out3),
    .in12(w_level4_bus_mux_4bit_inst_1_out0),
    .in13(w_level4_bus_mux_4bit_inst_1_out1),
    .sel(aux_node_10),
    .out0(w_level4_bus_mux_4bit_inst_2_out0),
    .out1(w_level4_bus_mux_4bit_inst_2_out1),
    .out2(w_level4_bus_mux_4bit_inst_2_out2),
    .out3(w_level4_bus_mux_4bit_inst_2_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_3 (
    .in00(data0),
    .in01(data1),
    .in02(data2),
    .in03(data3),
    .in10(data1),
    .in11(data2),
    .in12(data3),
    .in13(data0),
    .sel(aux_node_6),
    .out0(w_level4_bus_mux_4bit_inst_3_out0),
    .out1(w_level4_bus_mux_4bit_inst_3_out1),
    .out2(w_level4_bus_mux_4bit_inst_3_out2),
    .out3(w_level4_bus_mux_4bit_inst_3_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_4 (
    .in00(w_level4_bus_mux_4bit_inst_3_out0),
    .in01(w_level4_bus_mux_4bit_inst_3_out1),
    .in02(w_level4_bus_mux_4bit_inst_3_out2),
    .in03(w_level4_bus_mux_4bit_inst_3_out3),
    .in10(w_level4_bus_mux_4bit_inst_3_out2),
    .in11(w_level4_bus_mux_4bit_inst_3_out3),
    .in12(w_level4_bus_mux_4bit_inst_3_out0),
    .in13(w_level4_bus_mux_4bit_inst_3_out1),
    .sel(aux_node_9),
    .out0(w_level4_bus_mux_4bit_inst_4_out0),
    .out1(w_level4_bus_mux_4bit_inst_4_out1),
    .out2(w_level4_bus_mux_4bit_inst_4_out2),
    .out3(w_level4_bus_mux_4bit_inst_4_out3)
);
assign aux_node_5 = rotateamount0;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = rotateamount1;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = aux_node_9;
level4_bus_mux_4bit level4_bus_mux_4bit_inst_11 (
    .in00(w_level4_bus_mux_4bit_inst_2_out0),
    .in01(w_level4_bus_mux_4bit_inst_2_out1),
    .in02(w_level4_bus_mux_4bit_inst_2_out2),
    .in03(w_level4_bus_mux_4bit_inst_2_out3),
    .in10(w_level4_bus_mux_4bit_inst_4_out0),
    .in11(w_level4_bus_mux_4bit_inst_4_out1),
    .in12(w_level4_bus_mux_4bit_inst_4_out2),
    .in13(w_level4_bus_mux_4bit_inst_4_out3),
    .sel(aux_node_13),
    .out0(w_level4_bus_mux_4bit_inst_11_out0),
    .out1(w_level4_bus_mux_4bit_inst_11_out1),
    .out2(w_level4_bus_mux_4bit_inst_11_out2),
    .out3(w_level4_bus_mux_4bit_inst_11_out3)
);
assign aux_node_12 = direction;
assign aux_node_13 = aux_node_12;

assign result0 = w_level4_bus_mux_4bit_inst_11_out0;
assign result1 = w_level4_bus_mux_4bit_inst_11_out1;
assign result2 = w_level4_bus_mux_4bit_inst_11_out2;
assign result3 = w_level4_bus_mux_4bit_inst_11_out3;
endmodule

module level5_barrel_rotator (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,
input input_switch6,
input input_switch7,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL5_BARREL_ROTATOR (level5_barrel_rotator_ic)
wire w_level5_barrel_rotator_ic_inst_1_result0;
wire w_level5_barrel_rotator_ic_inst_1_result1;
wire w_level5_barrel_rotator_ic_inst_1_result2;
wire w_level5_barrel_rotator_ic_inst_1_result3;


// Assigning aux variables. //
level5_barrel_rotator_ic level5_barrel_rotator_ic_inst_1 (
    .data0(input_switch1),
    .data1(input_switch2),
    .data2(input_switch3),
    .data3(input_switch4),
    .rotateamount0(input_switch5),
    .rotateamount1(input_switch6),
    .direction(input_switch7),
    .result0(w_level5_barrel_rotator_ic_inst_1_result0),
    .result1(w_level5_barrel_rotator_ic_inst_1_result1),
    .result2(w_level5_barrel_rotator_ic_inst_1_result2),
    .result3(w_level5_barrel_rotator_ic_inst_1_result3)
);

// Writing output data. //
assign led1_1 = w_level5_barrel_rotator_ic_inst_1_result0;
assign led2_1 = w_level5_barrel_rotator_ic_inst_1_result1;
assign led3_1 = w_level5_barrel_rotator_ic_inst_1_result2;
assign led4_1 = w_level5_barrel_rotator_ic_inst_1_result3;
endmodule
