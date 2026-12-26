// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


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

// Module for Reg0 (generated from level3_register_1bit.panda)
module level3_register_1bit (
    input data,
    input clock,
    input writeenable,
    input reset,
    output q,
    output q_bar
);

reg aux_mux_1 = 1'b0;
wire aux_not_2;
reg aux_d_flip_flop_4_0_q = 1'b0;
reg aux_d_flip_flop_4_1_q = 1'b1;

// Internal logic
    //Multiplexer
    always @(*)
    begin
        case({writeenable})
            1'd0: aux_mux_1 = aux_d_flip_flop_4_0_q;
            1'd1: aux_mux_1 = data;
            default: aux_mux_1 = 1'b0;
        endcase
    end
    //End of Multiplexer
assign aux_not_2 = ~reset;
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
            aux_d_flip_flop_4_0_q <= aux_mux_1;
            aux_d_flip_flop_4_1_q <= ~aux_mux_1;
        end
    end
    //End of D FlipFlop

assign q = aux_d_flip_flop_4_0_q;
assign q_bar = aux_d_flip_flop_4_1_q;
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

// Module for LoadMux (generated from level4_bus_mux_8bit.panda)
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

// Module for Register (generated from level6_register_8bit.panda)
module level6_register_8bit (
    input data0,
    input data1,
    input data2,
    input data3,
    input data4,
    input data5,
    input data6,
    input data7,
    input clock,
    input writeenable,
    input reset,
    output q0,
    output q1,
    output q2,
    output q3,
    output q4,
    output q5,
    output q6,
    output q7
);

// IC instance: Reg0 (level3_register_1bit)
wire w_level3_register_1bit_inst_1_q;
wire w_level3_register_1bit_inst_1_q_bar;
// IC instance: Reg1 (level3_register_1bit)
wire w_level3_register_1bit_inst_2_q;
wire w_level3_register_1bit_inst_2_q_bar;
// IC instance: Reg2 (level3_register_1bit)
wire w_level3_register_1bit_inst_3_q;
wire w_level3_register_1bit_inst_3_q_bar;
// IC instance: Reg3 (level3_register_1bit)
wire w_level3_register_1bit_inst_4_q;
wire w_level3_register_1bit_inst_4_q_bar;
// IC instance: Reg4 (level3_register_1bit)
wire w_level3_register_1bit_inst_5_q;
wire w_level3_register_1bit_inst_5_q_bar;
// IC instance: Reg5 (level3_register_1bit)
wire w_level3_register_1bit_inst_6_q;
wire w_level3_register_1bit_inst_6_q_bar;
// IC instance: Reg6 (level3_register_1bit)
wire w_level3_register_1bit_inst_7_q;
wire w_level3_register_1bit_inst_7_q_bar;
// IC instance: Reg7 (level3_register_1bit)
wire w_level3_register_1bit_inst_8_q;
wire w_level3_register_1bit_inst_8_q_bar;

// Internal logic
level3_register_1bit level3_register_1bit_inst_1 (
    .data(data0),
    .clock(clock),
    .writeenable(writeenable),
    .reset(reset),
    .q(w_level3_register_1bit_inst_1_q),
    .q_bar(w_level3_register_1bit_inst_1_q_bar)
);
level3_register_1bit level3_register_1bit_inst_2 (
    .data(data1),
    .clock(clock),
    .writeenable(writeenable),
    .reset(reset),
    .q(w_level3_register_1bit_inst_2_q),
    .q_bar(w_level3_register_1bit_inst_2_q_bar)
);
level3_register_1bit level3_register_1bit_inst_3 (
    .data(data2),
    .clock(clock),
    .writeenable(writeenable),
    .reset(reset),
    .q(w_level3_register_1bit_inst_3_q),
    .q_bar(w_level3_register_1bit_inst_3_q_bar)
);
level3_register_1bit level3_register_1bit_inst_4 (
    .data(data3),
    .clock(clock),
    .writeenable(writeenable),
    .reset(reset),
    .q(w_level3_register_1bit_inst_4_q),
    .q_bar(w_level3_register_1bit_inst_4_q_bar)
);
level3_register_1bit level3_register_1bit_inst_5 (
    .data(data4),
    .clock(clock),
    .writeenable(writeenable),
    .reset(reset),
    .q(w_level3_register_1bit_inst_5_q),
    .q_bar(w_level3_register_1bit_inst_5_q_bar)
);
level3_register_1bit level3_register_1bit_inst_6 (
    .data(data5),
    .clock(clock),
    .writeenable(writeenable),
    .reset(reset),
    .q(w_level3_register_1bit_inst_6_q),
    .q_bar(w_level3_register_1bit_inst_6_q_bar)
);
level3_register_1bit level3_register_1bit_inst_7 (
    .data(data6),
    .clock(clock),
    .writeenable(writeenable),
    .reset(reset),
    .q(w_level3_register_1bit_inst_7_q),
    .q_bar(w_level3_register_1bit_inst_7_q_bar)
);
level3_register_1bit level3_register_1bit_inst_8 (
    .data(data7),
    .clock(clock),
    .writeenable(writeenable),
    .reset(reset),
    .q(w_level3_register_1bit_inst_8_q),
    .q_bar(w_level3_register_1bit_inst_8_q_bar)
);

assign q0 = w_level3_register_1bit_inst_1_q;
assign q1 = w_level3_register_1bit_inst_2_q;
assign q2 = w_level3_register_1bit_inst_3_q;
assign q3 = w_level3_register_1bit_inst_4_q;
assign q4 = w_level3_register_1bit_inst_5_q;
assign q5 = w_level3_register_1bit_inst_6_q;
assign q6 = w_level3_register_1bit_inst_7_q;
assign q7 = w_level3_register_1bit_inst_8_q;
endmodule

// Module for PlusOne (generated from level6_ripple_adder_8bit.panda)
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

// Module for Counter (generated from level6_program_counter_8bit_arithmetic.panda)
module level6_program_counter_8bit_arithmetic (
    input loadvalue0,
    input loadvalue1,
    input loadvalue2,
    input loadvalue3,
    input loadvalue4,
    input loadvalue5,
    input loadvalue6,
    input loadvalue7,
    input load,
    input inc,
    input reset,
    input clock,
    output pc0,
    output pc1,
    output pc2,
    output pc3,
    output pc4,
    output pc5,
    output pc6,
    output pc7,
    output pcplus10,
    output pcplus11,
    output pcplus12,
    output pcplus13,
    output pcplus14,
    output pcplus15,
    output pcplus16,
    output pcplus17
);

// IC instance: LoadMux (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_1_out0;
wire w_level4_bus_mux_8bit_inst_1_out1;
wire w_level4_bus_mux_8bit_inst_1_out2;
wire w_level4_bus_mux_8bit_inst_1_out3;
wire w_level4_bus_mux_8bit_inst_1_out4;
wire w_level4_bus_mux_8bit_inst_1_out5;
wire w_level4_bus_mux_8bit_inst_1_out6;
wire w_level4_bus_mux_8bit_inst_1_out7;
// IC instance: Register (level6_register_8bit)
wire w_level6_register_8bit_inst_2_q0;
wire w_level6_register_8bit_inst_2_q1;
wire w_level6_register_8bit_inst_2_q2;
wire w_level6_register_8bit_inst_2_q3;
wire w_level6_register_8bit_inst_2_q4;
wire w_level6_register_8bit_inst_2_q5;
wire w_level6_register_8bit_inst_2_q6;
wire w_level6_register_8bit_inst_2_q7;
// IC instance: PlusOne (level6_ripple_adder_8bit)
wire w_level6_ripple_adder_8bit_inst_3_sum0;
wire w_level6_ripple_adder_8bit_inst_3_sum1;
wire w_level6_ripple_adder_8bit_inst_3_sum2;
wire w_level6_ripple_adder_8bit_inst_3_sum3;
wire w_level6_ripple_adder_8bit_inst_3_sum4;
wire w_level6_ripple_adder_8bit_inst_3_sum5;
wire w_level6_ripple_adder_8bit_inst_3_sum6;
wire w_level6_ripple_adder_8bit_inst_3_sum7;
wire w_level6_ripple_adder_8bit_inst_3_carryout;
wire aux_or_4;

// Internal logic
level4_bus_mux_8bit level4_bus_mux_8bit_inst_1 (
    .in00(w_level6_ripple_adder_8bit_inst_3_sum0),
    .in01(w_level6_ripple_adder_8bit_inst_3_sum1),
    .in02(w_level6_ripple_adder_8bit_inst_3_sum2),
    .in03(w_level6_ripple_adder_8bit_inst_3_sum3),
    .in04(w_level6_ripple_adder_8bit_inst_3_sum4),
    .in05(w_level6_ripple_adder_8bit_inst_3_sum5),
    .in06(w_level6_ripple_adder_8bit_inst_3_sum6),
    .in07(w_level6_ripple_adder_8bit_inst_3_sum7),
    .in10(loadvalue0),
    .in11(loadvalue1),
    .in12(loadvalue2),
    .in13(loadvalue3),
    .in14(loadvalue4),
    .in15(loadvalue5),
    .in16(loadvalue6),
    .in17(loadvalue7),
    .sel(load),
    .out0(w_level4_bus_mux_8bit_inst_1_out0),
    .out1(w_level4_bus_mux_8bit_inst_1_out1),
    .out2(w_level4_bus_mux_8bit_inst_1_out2),
    .out3(w_level4_bus_mux_8bit_inst_1_out3),
    .out4(w_level4_bus_mux_8bit_inst_1_out4),
    .out5(w_level4_bus_mux_8bit_inst_1_out5),
    .out6(w_level4_bus_mux_8bit_inst_1_out6),
    .out7(w_level4_bus_mux_8bit_inst_1_out7)
);
level6_register_8bit level6_register_8bit_inst_2 (
    .data0(w_level4_bus_mux_8bit_inst_1_out0),
    .data1(w_level4_bus_mux_8bit_inst_1_out1),
    .data2(w_level4_bus_mux_8bit_inst_1_out2),
    .data3(w_level4_bus_mux_8bit_inst_1_out3),
    .data4(w_level4_bus_mux_8bit_inst_1_out4),
    .data5(w_level4_bus_mux_8bit_inst_1_out5),
    .data6(w_level4_bus_mux_8bit_inst_1_out6),
    .data7(w_level4_bus_mux_8bit_inst_1_out7),
    .clock(clock),
    .writeenable(aux_or_4),
    .reset(reset),
    .q0(w_level6_register_8bit_inst_2_q0),
    .q1(w_level6_register_8bit_inst_2_q1),
    .q2(w_level6_register_8bit_inst_2_q2),
    .q3(w_level6_register_8bit_inst_2_q3),
    .q4(w_level6_register_8bit_inst_2_q4),
    .q5(w_level6_register_8bit_inst_2_q5),
    .q6(w_level6_register_8bit_inst_2_q6),
    .q7(w_level6_register_8bit_inst_2_q7)
);
level6_ripple_adder_8bit level6_ripple_adder_8bit_inst_3 (
    .a0(w_level6_register_8bit_inst_2_q0),
    .a1(w_level6_register_8bit_inst_2_q1),
    .a2(w_level6_register_8bit_inst_2_q2),
    .a3(w_level6_register_8bit_inst_2_q3),
    .a4(w_level6_register_8bit_inst_2_q4),
    .a5(w_level6_register_8bit_inst_2_q5),
    .a6(w_level6_register_8bit_inst_2_q6),
    .a7(w_level6_register_8bit_inst_2_q7),
    .b0(1'b1),
    .b1(1'b0),
    .b2(1'b0),
    .b3(1'b0),
    .b4(1'b0),
    .b5(1'b0),
    .b6(1'b0),
    .b7(1'b0),
    .carryin(1'b0),
    .sum0(w_level6_ripple_adder_8bit_inst_3_sum0),
    .sum1(w_level6_ripple_adder_8bit_inst_3_sum1),
    .sum2(w_level6_ripple_adder_8bit_inst_3_sum2),
    .sum3(w_level6_ripple_adder_8bit_inst_3_sum3),
    .sum4(w_level6_ripple_adder_8bit_inst_3_sum4),
    .sum5(w_level6_ripple_adder_8bit_inst_3_sum5),
    .sum6(w_level6_ripple_adder_8bit_inst_3_sum6),
    .sum7(w_level6_ripple_adder_8bit_inst_3_sum7),
    .carryout(w_level6_ripple_adder_8bit_inst_3_carryout)
);
assign aux_or_4 = (load | inc);

assign pc0 = w_level6_register_8bit_inst_2_q0;
assign pc1 = w_level6_register_8bit_inst_2_q1;
assign pc2 = w_level6_register_8bit_inst_2_q2;
assign pc3 = w_level6_register_8bit_inst_2_q3;
assign pc4 = w_level6_register_8bit_inst_2_q4;
assign pc5 = w_level6_register_8bit_inst_2_q5;
assign pc6 = w_level6_register_8bit_inst_2_q6;
assign pc7 = w_level6_register_8bit_inst_2_q7;
assign pcplus10 = w_level6_ripple_adder_8bit_inst_3_sum0;
assign pcplus11 = w_level6_ripple_adder_8bit_inst_3_sum1;
assign pcplus12 = w_level6_ripple_adder_8bit_inst_3_sum2;
assign pcplus13 = w_level6_ripple_adder_8bit_inst_3_sum3;
assign pcplus14 = w_level6_ripple_adder_8bit_inst_3_sum4;
assign pcplus15 = w_level6_ripple_adder_8bit_inst_3_sum5;
assign pcplus16 = w_level6_ripple_adder_8bit_inst_3_sum6;
assign pcplus17 = w_level6_ripple_adder_8bit_inst_3_sum7;
endmodule

// Module for LEVEL7_CPU_PROGRAM_COUNTER_8BIT (generated from level7_cpu_program_counter_8bit.panda)
module level7_cpu_program_counter_8bit_ic (
    input loadvalue0,
    input loadvalue1,
    input loadvalue2,
    input loadvalue3,
    input loadvalue4,
    input loadvalue5,
    input loadvalue6,
    input loadvalue7,
    input load,
    input inc,
    input reset,
    input clock,
    output pc0,
    output pc1,
    output pc2,
    output pc3,
    output pc4,
    output pc5,
    output pc6,
    output pc7
);

// IC instance: Counter (level6_program_counter_8bit_arithmetic)
wire w_level6_program_counter_8bit_arithmetic_inst_1_pc0;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pc1;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pc2;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pc3;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pc4;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pc5;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pc6;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pc7;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pcplus10;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pcplus11;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pcplus12;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pcplus13;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pcplus14;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pcplus15;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pcplus16;
wire w_level6_program_counter_8bit_arithmetic_inst_1_pcplus17;

// Internal logic
level6_program_counter_8bit_arithmetic level6_program_counter_8bit_arithmetic_inst_1 (
    .loadvalue0(loadvalue0),
    .loadvalue1(loadvalue1),
    .loadvalue2(loadvalue2),
    .loadvalue3(loadvalue3),
    .loadvalue4(loadvalue4),
    .loadvalue5(loadvalue5),
    .loadvalue6(loadvalue6),
    .loadvalue7(loadvalue7),
    .load(load),
    .inc(inc),
    .reset(reset),
    .clock(clock),
    .pc0(w_level6_program_counter_8bit_arithmetic_inst_1_pc0),
    .pc1(w_level6_program_counter_8bit_arithmetic_inst_1_pc1),
    .pc2(w_level6_program_counter_8bit_arithmetic_inst_1_pc2),
    .pc3(w_level6_program_counter_8bit_arithmetic_inst_1_pc3),
    .pc4(w_level6_program_counter_8bit_arithmetic_inst_1_pc4),
    .pc5(w_level6_program_counter_8bit_arithmetic_inst_1_pc5),
    .pc6(w_level6_program_counter_8bit_arithmetic_inst_1_pc6),
    .pc7(w_level6_program_counter_8bit_arithmetic_inst_1_pc7),
    .pcplus10(w_level6_program_counter_8bit_arithmetic_inst_1_pcplus10),
    .pcplus11(w_level6_program_counter_8bit_arithmetic_inst_1_pcplus11),
    .pcplus12(w_level6_program_counter_8bit_arithmetic_inst_1_pcplus12),
    .pcplus13(w_level6_program_counter_8bit_arithmetic_inst_1_pcplus13),
    .pcplus14(w_level6_program_counter_8bit_arithmetic_inst_1_pcplus14),
    .pcplus15(w_level6_program_counter_8bit_arithmetic_inst_1_pcplus15),
    .pcplus16(w_level6_program_counter_8bit_arithmetic_inst_1_pcplus16),
    .pcplus17(w_level6_program_counter_8bit_arithmetic_inst_1_pcplus17)
);

assign pc0 = w_level6_program_counter_8bit_arithmetic_inst_1_pc0;
assign pc1 = w_level6_program_counter_8bit_arithmetic_inst_1_pc1;
assign pc2 = w_level6_program_counter_8bit_arithmetic_inst_1_pc2;
assign pc3 = w_level6_program_counter_8bit_arithmetic_inst_1_pc3;
assign pc4 = w_level6_program_counter_8bit_arithmetic_inst_1_pc4;
assign pc5 = w_level6_program_counter_8bit_arithmetic_inst_1_pc5;
assign pc6 = w_level6_program_counter_8bit_arithmetic_inst_1_pc6;
assign pc7 = w_level6_program_counter_8bit_arithmetic_inst_1_pc7;
endmodule

module level7_cpu_program_counter_8bit (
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
// IC instance: LEVEL7_CPU_PROGRAM_COUNTER_8BIT (level7_cpu_program_counter_8bit_ic)
wire w_level7_cpu_program_counter_8bit_ic_inst_1_pc0;
wire w_level7_cpu_program_counter_8bit_ic_inst_1_pc1;
wire w_level7_cpu_program_counter_8bit_ic_inst_1_pc2;
wire w_level7_cpu_program_counter_8bit_ic_inst_1_pc3;
wire w_level7_cpu_program_counter_8bit_ic_inst_1_pc4;
wire w_level7_cpu_program_counter_8bit_ic_inst_1_pc5;
wire w_level7_cpu_program_counter_8bit_ic_inst_1_pc6;
wire w_level7_cpu_program_counter_8bit_ic_inst_1_pc7;


// Assigning aux variables. //
level7_cpu_program_counter_8bit_ic level7_cpu_program_counter_8bit_ic_inst_1 (
    .loadvalue0(input_switch1),
    .loadvalue1(input_switch2),
    .loadvalue2(input_switch3),
    .loadvalue3(input_switch4),
    .loadvalue4(input_switch5),
    .loadvalue5(input_switch6),
    .loadvalue6(input_switch7),
    .loadvalue7(input_switch8),
    .load(input_switch9),
    .inc(input_switch10),
    .reset(input_switch11),
    .clock(input_switch12),
    .pc0(w_level7_cpu_program_counter_8bit_ic_inst_1_pc0),
    .pc1(w_level7_cpu_program_counter_8bit_ic_inst_1_pc1),
    .pc2(w_level7_cpu_program_counter_8bit_ic_inst_1_pc2),
    .pc3(w_level7_cpu_program_counter_8bit_ic_inst_1_pc3),
    .pc4(w_level7_cpu_program_counter_8bit_ic_inst_1_pc4),
    .pc5(w_level7_cpu_program_counter_8bit_ic_inst_1_pc5),
    .pc6(w_level7_cpu_program_counter_8bit_ic_inst_1_pc6),
    .pc7(w_level7_cpu_program_counter_8bit_ic_inst_1_pc7)
);

// Writing output data. //
assign led1_1 = w_level7_cpu_program_counter_8bit_ic_inst_1_pc0;
assign led2_1 = w_level7_cpu_program_counter_8bit_ic_inst_1_pc1;
assign led3_1 = w_level7_cpu_program_counter_8bit_ic_inst_1_pc2;
assign led4_1 = w_level7_cpu_program_counter_8bit_ic_inst_1_pc3;
assign led5_1 = w_level7_cpu_program_counter_8bit_ic_inst_1_pc4;
assign led6_1 = w_level7_cpu_program_counter_8bit_ic_inst_1_pc5;
assign led7_1 = w_level7_cpu_program_counter_8bit_ic_inst_1_pc6;
assign led8_1 = w_level7_cpu_program_counter_8bit_ic_inst_1_pc7;
endmodule
