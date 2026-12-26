// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for FF0 (generated from level1_d_flip_flop.panda)
module level1_d_flip_flop (
    input d,
    input clock,
    input preset,
    input clear,
    output q,
    output q_bar
);

/* verilator lint_off UNOPTFLAT */ // intentional latch feedback
wire aux_not_1;
wire aux_not_2;
wire aux_not_3;
wire aux_or_4;
wire aux_or_5;
wire aux_or_6;
wire aux_or_7;
wire aux_not_8;
wire aux_and_9;
wire aux_and_10;
reg aux_nor_11 = 1'b0;
reg aux_nor_12 = 1'b0;
wire aux_and_13;
wire aux_and_14;
reg aux_nor_15 = 1'b0;
reg aux_nor_16 = 1'b0;

// Internal logic
assign aux_not_1 = ~clock;
assign aux_not_2 = ~preset;
assign aux_not_3 = ~clear;
assign aux_or_4 = (aux_and_14 | aux_not_3);
assign aux_or_5 = (aux_and_13 | aux_not_2);
assign aux_or_6 = (aux_and_10 | aux_not_3);
assign aux_or_7 = (aux_and_9 | aux_not_2);
assign aux_not_8 = ~d;
assign aux_and_9 = (d & aux_not_1);
assign aux_and_10 = (aux_not_8 & aux_not_1);
always @(*) aux_nor_11 = ~(aux_or_6 | aux_nor_12);
always @(*) aux_nor_12 = ~(aux_or_7 | aux_nor_11);
assign aux_and_13 = (aux_nor_11 & clock);
assign aux_and_14 = (aux_nor_12 & clock);
always @(*) aux_nor_15 = ~(aux_or_4 | aux_nor_16);
always @(*) aux_nor_16 = ~(aux_or_5 | aux_nor_15);

assign q = aux_nor_15;
assign q_bar = aux_nor_16;
/* verilator lint_on UNOPTFLAT */
endmodule

// Module for FA0 (generated from level2_full_adder_1bit.panda)
module level2_full_adder_1bit (
    input a,
    input b,
    input carryin,
    output sum,
    output carryout
);

wire aux_xor_1;
wire aux_and_2;
wire aux_xor_3;
wire aux_and_4;
wire aux_or_5;

// Internal logic
assign aux_xor_1 = (a ^ b);
assign aux_and_2 = (a & b);
assign aux_xor_3 = (aux_xor_1 ^ carryin);
assign aux_and_4 = (aux_xor_1 & carryin);
assign aux_or_5 = (aux_and_2 | aux_and_4);

assign sum = aux_xor_3;
assign carryout = aux_or_5;
endmodule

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

// Module for MuxLow (generated from level4_bus_mux_4bit.panda)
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

// Module for CountMux (generated from level4_bus_mux_8bit.panda)
module level4_bus_mux_8bit (
    input in00,
    input in01,
    input in02,
    input in03,
    input in04,
    input in05,
    input in06,
    input in07,
    input in10,
    input in11,
    input in12,
    input in13,
    input in14,
    input in15,
    input in16,
    input in17,
    input sel,
    output out0,
    output out1,
    output out2,
    output out3,
    output out4,
    output out5,
    output out6,
    output out7
);

// IC instance: MuxLow (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_1_out0;
wire w_level4_bus_mux_4bit_inst_1_out1;
wire w_level4_bus_mux_4bit_inst_1_out2;
wire w_level4_bus_mux_4bit_inst_1_out3;
// IC instance: MuxHigh (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_2_out0;
wire w_level4_bus_mux_4bit_inst_2_out1;
wire w_level4_bus_mux_4bit_inst_2_out2;
wire w_level4_bus_mux_4bit_inst_2_out3;

// Internal logic
level4_bus_mux_4bit level4_bus_mux_4bit_inst_1 (
    .in00(in00),
    .in01(in01),
    .in02(in02),
    .in03(in03),
    .in10(in10),
    .in11(in11),
    .in12(in12),
    .in13(in13),
    .sel(sel),
    .out0(w_level4_bus_mux_4bit_inst_1_out0),
    .out1(w_level4_bus_mux_4bit_inst_1_out1),
    .out2(w_level4_bus_mux_4bit_inst_1_out2),
    .out3(w_level4_bus_mux_4bit_inst_1_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_2 (
    .in00(in04),
    .in01(in05),
    .in02(in06),
    .in03(in07),
    .in10(in14),
    .in11(in15),
    .in12(in16),
    .in13(in17),
    .sel(sel),
    .out0(w_level4_bus_mux_4bit_inst_2_out0),
    .out1(w_level4_bus_mux_4bit_inst_2_out1),
    .out2(w_level4_bus_mux_4bit_inst_2_out2),
    .out3(w_level4_bus_mux_4bit_inst_2_out3)
);

assign out0 = w_level4_bus_mux_4bit_inst_1_out0;
assign out1 = w_level4_bus_mux_4bit_inst_1_out1;
assign out2 = w_level4_bus_mux_4bit_inst_1_out2;
assign out3 = w_level4_bus_mux_4bit_inst_1_out3;
assign out4 = w_level4_bus_mux_4bit_inst_2_out0;
assign out5 = w_level4_bus_mux_4bit_inst_2_out1;
assign out6 = w_level4_bus_mux_4bit_inst_2_out2;
assign out7 = w_level4_bus_mux_4bit_inst_2_out3;
endmodule

// Module for Adder (generated from level6_ripple_adder_8bit.panda)
module level6_ripple_adder_8bit (
    input a0,
    input a1,
    input a2,
    input a3,
    input a4,
    input a5,
    input a6,
    input a7,
    input b0,
    input b1,
    input b2,
    input b3,
    input b4,
    input b5,
    input b6,
    input b7,
    input carryin,
    output sum0,
    output sum1,
    output sum2,
    output sum3,
    output sum4,
    output sum5,
    output sum6,
    output sum7,
    output carryout
);

// IC instance: FA0 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_1_sum;
wire w_level2_full_adder_1bit_inst_1_carryout;
// IC instance: FA1 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_2_sum;
wire w_level2_full_adder_1bit_inst_2_carryout;
// IC instance: FA2 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_3_sum;
wire w_level2_full_adder_1bit_inst_3_carryout;
// IC instance: FA3 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_4_sum;
wire w_level2_full_adder_1bit_inst_4_carryout;
// IC instance: FA4 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_5_sum;
wire w_level2_full_adder_1bit_inst_5_carryout;
// IC instance: FA5 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_6_sum;
wire w_level2_full_adder_1bit_inst_6_carryout;
// IC instance: FA6 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_7_sum;
wire w_level2_full_adder_1bit_inst_7_carryout;
// IC instance: FA7 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_8_sum;
wire w_level2_full_adder_1bit_inst_8_carryout;

// Internal logic
level2_full_adder_1bit level2_full_adder_1bit_inst_1 (
    .a(a0),
    .b(b0),
    .carryin(carryin),
    .sum(w_level2_full_adder_1bit_inst_1_sum),
    .carryout(w_level2_full_adder_1bit_inst_1_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_2 (
    .a(a1),
    .b(b1),
    .carryin(w_level2_full_adder_1bit_inst_1_carryout),
    .sum(w_level2_full_adder_1bit_inst_2_sum),
    .carryout(w_level2_full_adder_1bit_inst_2_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_3 (
    .a(a2),
    .b(b2),
    .carryin(w_level2_full_adder_1bit_inst_2_carryout),
    .sum(w_level2_full_adder_1bit_inst_3_sum),
    .carryout(w_level2_full_adder_1bit_inst_3_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_4 (
    .a(a3),
    .b(b3),
    .carryin(w_level2_full_adder_1bit_inst_3_carryout),
    .sum(w_level2_full_adder_1bit_inst_4_sum),
    .carryout(w_level2_full_adder_1bit_inst_4_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_5 (
    .a(a4),
    .b(b4),
    .carryin(w_level2_full_adder_1bit_inst_4_carryout),
    .sum(w_level2_full_adder_1bit_inst_5_sum),
    .carryout(w_level2_full_adder_1bit_inst_5_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_6 (
    .a(a5),
    .b(b5),
    .carryin(w_level2_full_adder_1bit_inst_5_carryout),
    .sum(w_level2_full_adder_1bit_inst_6_sum),
    .carryout(w_level2_full_adder_1bit_inst_6_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_7 (
    .a(a6),
    .b(b6),
    .carryin(w_level2_full_adder_1bit_inst_6_carryout),
    .sum(w_level2_full_adder_1bit_inst_7_sum),
    .carryout(w_level2_full_adder_1bit_inst_7_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_8 (
    .a(a7),
    .b(b7),
    .carryin(w_level2_full_adder_1bit_inst_7_carryout),
    .sum(w_level2_full_adder_1bit_inst_8_sum),
    .carryout(w_level2_full_adder_1bit_inst_8_carryout)
);

assign sum0 = w_level2_full_adder_1bit_inst_1_sum;
assign sum1 = w_level2_full_adder_1bit_inst_2_sum;
assign sum2 = w_level2_full_adder_1bit_inst_3_sum;
assign sum3 = w_level2_full_adder_1bit_inst_4_sum;
assign sum4 = w_level2_full_adder_1bit_inst_5_sum;
assign sum5 = w_level2_full_adder_1bit_inst_6_sum;
assign sum6 = w_level2_full_adder_1bit_inst_7_sum;
assign sum7 = w_level2_full_adder_1bit_inst_8_sum;
assign carryout = w_level2_full_adder_1bit_inst_8_carryout;
endmodule

// Module for LEVEL6_STACK_POINTER_8BIT (generated from level6_stack_pointer_8bit.panda)
module level6_stack_pointer_8bit_ic (
    input loadvalue0,
    input loadvalue1,
    input loadvalue2,
    input loadvalue3,
    input loadvalue4,
    input loadvalue5,
    input loadvalue6,
    input loadvalue7,
    input load,
    input push,
    input pop,
    input reset,
    input clock,
    output sp0,
    output sp1,
    output sp2,
    output sp3,
    output sp4,
    output sp5,
    output sp6,
    output sp7
);

// IC instance: Adder (level6_ripple_adder_8bit)
wire w_level6_ripple_adder_8bit_inst_1_sum0;
wire w_level6_ripple_adder_8bit_inst_1_sum1;
wire w_level6_ripple_adder_8bit_inst_1_sum2;
wire w_level6_ripple_adder_8bit_inst_1_sum3;
wire w_level6_ripple_adder_8bit_inst_1_sum4;
wire w_level6_ripple_adder_8bit_inst_1_sum5;
wire w_level6_ripple_adder_8bit_inst_1_sum6;
wire w_level6_ripple_adder_8bit_inst_1_sum7;
wire w_level6_ripple_adder_8bit_inst_1_carryout;
// IC instance: CountMux (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_2_out0;
wire w_level4_bus_mux_8bit_inst_2_out1;
wire w_level4_bus_mux_8bit_inst_2_out2;
wire w_level4_bus_mux_8bit_inst_2_out3;
wire w_level4_bus_mux_8bit_inst_2_out4;
wire w_level4_bus_mux_8bit_inst_2_out5;
wire w_level4_bus_mux_8bit_inst_2_out6;
wire w_level4_bus_mux_8bit_inst_2_out7;
// IC instance: LoadMux (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_3_out0;
wire w_level4_bus_mux_8bit_inst_3_out1;
wire w_level4_bus_mux_8bit_inst_3_out2;
wire w_level4_bus_mux_8bit_inst_3_out3;
wire w_level4_bus_mux_8bit_inst_3_out4;
wire w_level4_bus_mux_8bit_inst_3_out5;
wire w_level4_bus_mux_8bit_inst_3_out6;
wire w_level4_bus_mux_8bit_inst_3_out7;
wire aux_xor_4;
wire aux_not_5;
// IC instance: FF0 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_8_q;
wire w_level1_d_flip_flop_inst_8_q_bar;
// IC instance: FF1 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_9_q;
wire w_level1_d_flip_flop_inst_9_q_bar;
// IC instance: FF2 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_10_q;
wire w_level1_d_flip_flop_inst_10_q_bar;
// IC instance: FF3 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_11_q;
wire w_level1_d_flip_flop_inst_11_q_bar;
// IC instance: FF4 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_12_q;
wire w_level1_d_flip_flop_inst_12_q_bar;
// IC instance: FF5 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_13_q;
wire w_level1_d_flip_flop_inst_13_q_bar;
// IC instance: FF6 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_14_q;
wire w_level1_d_flip_flop_inst_14_q_bar;
// IC instance: FF7 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_15_q;
wire w_level1_d_flip_flop_inst_15_q_bar;

// Internal logic
level6_ripple_adder_8bit level6_ripple_adder_8bit_inst_1 (
    .a0(w_level1_d_flip_flop_inst_8_q),
    .a1(w_level1_d_flip_flop_inst_9_q),
    .a2(w_level1_d_flip_flop_inst_10_q),
    .a3(w_level1_d_flip_flop_inst_11_q),
    .a4(w_level1_d_flip_flop_inst_12_q),
    .a5(w_level1_d_flip_flop_inst_13_q),
    .a6(w_level1_d_flip_flop_inst_14_q),
    .a7(w_level1_d_flip_flop_inst_15_q),
    .b0(aux_xor_4),
    .b1(push),
    .b2(push),
    .b3(push),
    .b4(push),
    .b5(push),
    .b6(push),
    .b7(push),
    .carryin(1'b0),
    .sum0(w_level6_ripple_adder_8bit_inst_1_sum0),
    .sum1(w_level6_ripple_adder_8bit_inst_1_sum1),
    .sum2(w_level6_ripple_adder_8bit_inst_1_sum2),
    .sum3(w_level6_ripple_adder_8bit_inst_1_sum3),
    .sum4(w_level6_ripple_adder_8bit_inst_1_sum4),
    .sum5(w_level6_ripple_adder_8bit_inst_1_sum5),
    .sum6(w_level6_ripple_adder_8bit_inst_1_sum6),
    .sum7(w_level6_ripple_adder_8bit_inst_1_sum7),
    .carryout(w_level6_ripple_adder_8bit_inst_1_carryout)
);
level4_bus_mux_8bit level4_bus_mux_8bit_inst_2 (
    .in00(w_level1_d_flip_flop_inst_8_q),
    .in01(w_level1_d_flip_flop_inst_9_q),
    .in02(w_level1_d_flip_flop_inst_10_q),
    .in03(w_level1_d_flip_flop_inst_11_q),
    .in04(w_level1_d_flip_flop_inst_12_q),
    .in05(w_level1_d_flip_flop_inst_13_q),
    .in06(w_level1_d_flip_flop_inst_14_q),
    .in07(w_level1_d_flip_flop_inst_15_q),
    .in10(w_level6_ripple_adder_8bit_inst_1_sum0),
    .in11(w_level6_ripple_adder_8bit_inst_1_sum1),
    .in12(w_level6_ripple_adder_8bit_inst_1_sum2),
    .in13(w_level6_ripple_adder_8bit_inst_1_sum3),
    .in14(w_level6_ripple_adder_8bit_inst_1_sum4),
    .in15(w_level6_ripple_adder_8bit_inst_1_sum5),
    .in16(w_level6_ripple_adder_8bit_inst_1_sum6),
    .in17(w_level6_ripple_adder_8bit_inst_1_sum7),
    .sel(aux_xor_4),
    .out0(w_level4_bus_mux_8bit_inst_2_out0),
    .out1(w_level4_bus_mux_8bit_inst_2_out1),
    .out2(w_level4_bus_mux_8bit_inst_2_out2),
    .out3(w_level4_bus_mux_8bit_inst_2_out3),
    .out4(w_level4_bus_mux_8bit_inst_2_out4),
    .out5(w_level4_bus_mux_8bit_inst_2_out5),
    .out6(w_level4_bus_mux_8bit_inst_2_out6),
    .out7(w_level4_bus_mux_8bit_inst_2_out7)
);
level4_bus_mux_8bit level4_bus_mux_8bit_inst_3 (
    .in00(w_level4_bus_mux_8bit_inst_2_out0),
    .in01(w_level4_bus_mux_8bit_inst_2_out1),
    .in02(w_level4_bus_mux_8bit_inst_2_out2),
    .in03(w_level4_bus_mux_8bit_inst_2_out3),
    .in04(w_level4_bus_mux_8bit_inst_2_out4),
    .in05(w_level4_bus_mux_8bit_inst_2_out5),
    .in06(w_level4_bus_mux_8bit_inst_2_out6),
    .in07(w_level4_bus_mux_8bit_inst_2_out7),
    .in10(loadvalue0),
    .in11(loadvalue1),
    .in12(loadvalue2),
    .in13(loadvalue3),
    .in14(loadvalue4),
    .in15(loadvalue5),
    .in16(loadvalue6),
    .in17(loadvalue7),
    .sel(load),
    .out0(w_level4_bus_mux_8bit_inst_3_out0),
    .out1(w_level4_bus_mux_8bit_inst_3_out1),
    .out2(w_level4_bus_mux_8bit_inst_3_out2),
    .out3(w_level4_bus_mux_8bit_inst_3_out3),
    .out4(w_level4_bus_mux_8bit_inst_3_out4),
    .out5(w_level4_bus_mux_8bit_inst_3_out5),
    .out6(w_level4_bus_mux_8bit_inst_3_out6),
    .out7(w_level4_bus_mux_8bit_inst_3_out7)
);
assign aux_xor_4 = (push ^ pop);
assign aux_not_5 = ~reset;
level1_d_flip_flop level1_d_flip_flop_inst_8 (
    .d(w_level4_bus_mux_8bit_inst_3_out0),
    .clock(clock),
    .preset(aux_not_5),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_8_q),
    .q_bar(w_level1_d_flip_flop_inst_8_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_9 (
    .d(w_level4_bus_mux_8bit_inst_3_out1),
    .clock(clock),
    .preset(aux_not_5),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_9_q),
    .q_bar(w_level1_d_flip_flop_inst_9_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_10 (
    .d(w_level4_bus_mux_8bit_inst_3_out2),
    .clock(clock),
    .preset(aux_not_5),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_10_q),
    .q_bar(w_level1_d_flip_flop_inst_10_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_11 (
    .d(w_level4_bus_mux_8bit_inst_3_out3),
    .clock(clock),
    .preset(aux_not_5),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_11_q),
    .q_bar(w_level1_d_flip_flop_inst_11_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_12 (
    .d(w_level4_bus_mux_8bit_inst_3_out4),
    .clock(clock),
    .preset(aux_not_5),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_12_q),
    .q_bar(w_level1_d_flip_flop_inst_12_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_13 (
    .d(w_level4_bus_mux_8bit_inst_3_out5),
    .clock(clock),
    .preset(aux_not_5),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_13_q),
    .q_bar(w_level1_d_flip_flop_inst_13_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_14 (
    .d(w_level4_bus_mux_8bit_inst_3_out6),
    .clock(clock),
    .preset(aux_not_5),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_14_q),
    .q_bar(w_level1_d_flip_flop_inst_14_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_15 (
    .d(w_level4_bus_mux_8bit_inst_3_out7),
    .clock(clock),
    .preset(aux_not_5),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_15_q),
    .q_bar(w_level1_d_flip_flop_inst_15_q_bar)
);

assign sp0 = w_level1_d_flip_flop_inst_8_q;
assign sp1 = w_level1_d_flip_flop_inst_9_q;
assign sp2 = w_level1_d_flip_flop_inst_10_q;
assign sp3 = w_level1_d_flip_flop_inst_11_q;
assign sp4 = w_level1_d_flip_flop_inst_12_q;
assign sp5 = w_level1_d_flip_flop_inst_13_q;
assign sp6 = w_level1_d_flip_flop_inst_14_q;
assign sp7 = w_level1_d_flip_flop_inst_15_q;
endmodule

module level6_stack_pointer_8bit (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,
input input_switch6,
input input_switch7,
input input_switch8,
input input_switch9,
input input_switch10,
input input_switch11,
input input_switch12,
input input_switch13,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1,
output led5_1,
output led6_1,
output led7_1,
output led8_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL6_STACK_POINTER_8BIT (level6_stack_pointer_8bit_ic)
wire w_level6_stack_pointer_8bit_ic_inst_1_sp0;
wire w_level6_stack_pointer_8bit_ic_inst_1_sp1;
wire w_level6_stack_pointer_8bit_ic_inst_1_sp2;
wire w_level6_stack_pointer_8bit_ic_inst_1_sp3;
wire w_level6_stack_pointer_8bit_ic_inst_1_sp4;
wire w_level6_stack_pointer_8bit_ic_inst_1_sp5;
wire w_level6_stack_pointer_8bit_ic_inst_1_sp6;
wire w_level6_stack_pointer_8bit_ic_inst_1_sp7;


// Assigning aux variables. //
level6_stack_pointer_8bit_ic level6_stack_pointer_8bit_ic_inst_1 (
    .loadvalue0(input_switch1),
    .loadvalue1(input_switch2),
    .loadvalue2(input_switch3),
    .loadvalue3(input_switch4),
    .loadvalue4(input_switch5),
    .loadvalue5(input_switch6),
    .loadvalue6(input_switch7),
    .loadvalue7(input_switch8),
    .load(input_switch9),
    .push(input_switch10),
    .pop(input_switch11),
    .reset(input_switch12),
    .clock(input_switch13),
    .sp0(w_level6_stack_pointer_8bit_ic_inst_1_sp0),
    .sp1(w_level6_stack_pointer_8bit_ic_inst_1_sp1),
    .sp2(w_level6_stack_pointer_8bit_ic_inst_1_sp2),
    .sp3(w_level6_stack_pointer_8bit_ic_inst_1_sp3),
    .sp4(w_level6_stack_pointer_8bit_ic_inst_1_sp4),
    .sp5(w_level6_stack_pointer_8bit_ic_inst_1_sp5),
    .sp6(w_level6_stack_pointer_8bit_ic_inst_1_sp6),
    .sp7(w_level6_stack_pointer_8bit_ic_inst_1_sp7)
);

// Writing output data. //
assign led1_1 = w_level6_stack_pointer_8bit_ic_inst_1_sp0;
assign led2_1 = w_level6_stack_pointer_8bit_ic_inst_1_sp1;
assign led3_1 = w_level6_stack_pointer_8bit_ic_inst_1_sp2;
assign led4_1 = w_level6_stack_pointer_8bit_ic_inst_1_sp3;
assign led5_1 = w_level6_stack_pointer_8bit_ic_inst_1_sp4;
assign led6_1 = w_level6_stack_pointer_8bit_ic_inst_1_sp5;
assign led7_1 = w_level6_stack_pointer_8bit_ic_inst_1_sp6;
assign led8_1 = w_level6_stack_pointer_8bit_ic_inst_1_sp7;
endmodule
