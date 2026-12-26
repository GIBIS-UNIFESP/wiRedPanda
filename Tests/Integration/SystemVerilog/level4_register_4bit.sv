// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for Mux0 (generated from level2_mux_2to1.panda)
module level2_mux_2to1 (
    input data0,
    input data1,
    input sel0,
    input enable,
    output out
);

reg aux_mux_1 = 1'b0;
wire aux_and_2;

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
assign aux_and_2 = (aux_mux_1 & enable);

assign out = aux_and_2;
endmodule

// Module for WriteMux (generated from level4_bus_mux_4bit.panda)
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

// IC instance: Mux0 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_1_out;
// IC instance: Mux1 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_2_out;
// IC instance: Mux2 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_3_out;
// IC instance: Mux3 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_4_out;

// Internal logic
level2_mux_2to1 level2_mux_2to1_inst_1 (
    .data0(in00),
    .data1(in10),
    .sel0(sel),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_1_out)
);
level2_mux_2to1 level2_mux_2to1_inst_2 (
    .data0(in01),
    .data1(in11),
    .sel0(sel),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_2_out)
);
level2_mux_2to1 level2_mux_2to1_inst_3 (
    .data0(in02),
    .data1(in12),
    .sel0(sel),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_3_out)
);
level2_mux_2to1 level2_mux_2to1_inst_4 (
    .data0(in03),
    .data1(in13),
    .sel0(sel),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_4_out)
);

assign out0 = w_level2_mux_2to1_inst_1_out;
assign out1 = w_level2_mux_2to1_inst_2_out;
assign out2 = w_level2_mux_2to1_inst_3_out;
assign out3 = w_level2_mux_2to1_inst_4_out;
endmodule

// Module for LEVEL4_REGISTER_4BIT (generated from level4_register_4bit.panda)
module level4_register_4bit_ic (
    input data0,
    input data1,
    input data2,
    input data3,
    input clock,
    input writeenable,
    input reset,
    output q0,
    output q1,
    output q2,
    output q3
);

// IC instance: WriteMux (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_1_out0;
wire w_level4_bus_mux_4bit_inst_1_out1;
wire w_level4_bus_mux_4bit_inst_1_out2;
wire w_level4_bus_mux_4bit_inst_1_out3;
wire aux_not_2;
reg aux_d_flip_flop_3_0_q = 1'b0;
reg aux_d_flip_flop_3_1_q = 1'b1;
reg aux_d_flip_flop_4_0_q = 1'b0;
reg aux_d_flip_flop_4_1_q = 1'b1;
reg aux_d_flip_flop_5_0_q = 1'b0;
reg aux_d_flip_flop_5_1_q = 1'b1;
reg aux_d_flip_flop_6_0_q = 1'b0;
reg aux_d_flip_flop_6_1_q = 1'b1;

// Internal logic
level4_bus_mux_4bit level4_bus_mux_4bit_inst_1 (
    .in00(aux_d_flip_flop_3_0_q),
    .in01(aux_d_flip_flop_4_0_q),
    .in02(aux_d_flip_flop_5_0_q),
    .in03(aux_d_flip_flop_6_0_q),
    .in10(data0),
    .in11(data1),
    .in12(data2),
    .in13(data3),
    .sel(writeenable),
    .out0(w_level4_bus_mux_4bit_inst_1_out0),
    .out1(w_level4_bus_mux_4bit_inst_1_out1),
    .out2(w_level4_bus_mux_4bit_inst_1_out2),
    .out3(w_level4_bus_mux_4bit_inst_1_out3)
);
assign aux_not_2 = ~reset;
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_3_0_q <= 1'b0;
            aux_d_flip_flop_3_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_3_0_q <= w_level4_bus_mux_4bit_inst_1_out0;
            aux_d_flip_flop_3_1_q <= ~w_level4_bus_mux_4bit_inst_1_out0;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_4_0_q <= 1'b0;
            aux_d_flip_flop_4_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_4_0_q <= w_level4_bus_mux_4bit_inst_1_out1;
            aux_d_flip_flop_4_1_q <= ~w_level4_bus_mux_4bit_inst_1_out1;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_5_0_q <= 1'b0;
            aux_d_flip_flop_5_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_5_0_q <= w_level4_bus_mux_4bit_inst_1_out2;
            aux_d_flip_flop_5_1_q <= ~w_level4_bus_mux_4bit_inst_1_out2;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_6_0_q <= 1'b0;
            aux_d_flip_flop_6_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_6_0_q <= w_level4_bus_mux_4bit_inst_1_out3;
            aux_d_flip_flop_6_1_q <= ~w_level4_bus_mux_4bit_inst_1_out3;
        end
    end
    //End of D FlipFlop

assign q0 = aux_d_flip_flop_3_0_q;
assign q1 = aux_d_flip_flop_4_0_q;
assign q2 = aux_d_flip_flop_5_0_q;
assign q3 = aux_d_flip_flop_6_0_q;
endmodule

module level4_register_4bit (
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
// IC instance: LEVEL4_REGISTER_4BIT (level4_register_4bit_ic)
wire w_level4_register_4bit_ic_inst_1_q0;
wire w_level4_register_4bit_ic_inst_1_q1;
wire w_level4_register_4bit_ic_inst_1_q2;
wire w_level4_register_4bit_ic_inst_1_q3;


// Assigning aux variables. //
level4_register_4bit_ic level4_register_4bit_ic_inst_1 (
    .data0(input_switch1),
    .data1(input_switch2),
    .data2(input_switch3),
    .data3(input_switch4),
    .clock(input_switch5),
    .writeenable(input_switch6),
    .reset(input_switch7),
    .q0(w_level4_register_4bit_ic_inst_1_q0),
    .q1(w_level4_register_4bit_ic_inst_1_q1),
    .q2(w_level4_register_4bit_ic_inst_1_q2),
    .q3(w_level4_register_4bit_ic_inst_1_q3)
);

// Writing output data. //
assign led1_1 = w_level4_register_4bit_ic_inst_1_q0;
assign led2_1 = w_level4_register_4bit_ic_inst_1_q1;
assign led3_1 = w_level4_register_4bit_ic_inst_1_q2;
assign led4_1 = w_level4_register_4bit_ic_inst_1_q3;
endmodule
