// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for BIT 0 (generated from level2_full_adder_1bit.panda)
module level2_full_adder_1bit (
    input a,
    input b,
    input carryin,
    output sum,
    output carryout
);

wire aux_xor_1;
wire aux_and_2;
wire aux_node_3;
wire aux_node_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_xor_8;
wire aux_and_9;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_node_14;
wire aux_or_15;
wire aux_node_16;
wire aux_node_17;

// Internal logic
assign aux_xor_1 = (aux_node_3 ^ aux_node_6);
assign aux_and_2 = (aux_node_7 & aux_node_4);
assign aux_node_3 = a;
assign aux_node_4 = aux_node_3;
assign aux_node_5 = b;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = aux_node_5;
assign aux_xor_8 = (aux_node_10 ^ aux_node_14);
assign aux_and_9 = (aux_node_11 & aux_node_13);
assign aux_node_10 = aux_xor_1;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = carryin;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_or_15 = (aux_node_17 | aux_and_2);
assign aux_node_16 = aux_and_9;
assign aux_node_17 = aux_node_16;

assign sum = aux_xor_8;
assign carryout = aux_or_15;
endmodule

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

// Module for BIT 0 (generated from level3_register_1bit.panda)
module level3_register_1bit (
    input data,
    input clock,
    input writeenable,
    input reset,
    output q,
    output q_bar
);

reg aux_mux_1 = 1'b0;
reg aux_d_flip_flop_2_0_q = 1'b0;
reg aux_d_flip_flop_2_1_q = 1'b1;
wire aux_not_3;
wire aux_node_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;

// Internal logic
    //Multiplexer
    always @(*)
    begin
        case({aux_node_4})
            1'd0: aux_mux_1 = aux_node_11;
            1'd1: aux_mux_1 = data;
            default: aux_mux_1 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_6 or negedge aux_node_7)
    begin
        if (~aux_node_7)
        begin
            aux_d_flip_flop_2_0_q <= 1'b0;
            aux_d_flip_flop_2_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_2_0_q <= aux_mux_1;
            aux_d_flip_flop_2_1_q <= ~aux_mux_1;
        end
    end
    //End of D FlipFlop
assign aux_not_3 = ~reset;
assign aux_node_4 = writeenable;
assign aux_node_5 = clock;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = aux_not_3;
assign aux_node_8 = aux_d_flip_flop_2_0_q;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = aux_d_flip_flop_2_1_q;
assign aux_node_13 = aux_node_12;

assign q = aux_node_8;
assign q_bar = aux_node_13;
endmodule

// Module for BITS 0 TO 3 (generated from level4_bus_mux_4bit.panda)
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

// Module for NEXT (generated from level4_bus_mux_8bit.panda)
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

// IC instance: BITS 0 TO 3 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_1_out0;
wire w_level4_bus_mux_4bit_inst_1_out1;
wire w_level4_bus_mux_4bit_inst_1_out2;
wire w_level4_bus_mux_4bit_inst_1_out3;
// IC instance: BITS 4 TO 7 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_2_out0;
wire w_level4_bus_mux_4bit_inst_2_out1;
wire w_level4_bus_mux_4bit_inst_2_out2;
wire w_level4_bus_mux_4bit_inst_2_out3;
wire aux_node_3;
wire aux_node_4;
wire aux_node_5;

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
    .sel(aux_node_5),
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
    .sel(aux_node_4),
    .out0(w_level4_bus_mux_4bit_inst_2_out0),
    .out1(w_level4_bus_mux_4bit_inst_2_out1),
    .out2(w_level4_bus_mux_4bit_inst_2_out2),
    .out3(w_level4_bus_mux_4bit_inst_2_out3)
);
assign aux_node_3 = sel;
assign aux_node_4 = aux_node_3;
assign aux_node_5 = aux_node_4;

assign out0 = w_level4_bus_mux_4bit_inst_1_out0;
assign out1 = w_level4_bus_mux_4bit_inst_1_out1;
assign out2 = w_level4_bus_mux_4bit_inst_1_out2;
assign out3 = w_level4_bus_mux_4bit_inst_1_out3;
assign out4 = w_level4_bus_mux_4bit_inst_2_out0;
assign out5 = w_level4_bus_mux_4bit_inst_2_out1;
assign out6 = w_level4_bus_mux_4bit_inst_2_out2;
assign out7 = w_level4_bus_mux_4bit_inst_2_out3;
endmodule

// Module for PC (generated from level6_register_8bit.panda)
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

// IC instance: BIT 0 (level3_register_1bit)
wire w_level3_register_1bit_inst_1_q;
wire w_level3_register_1bit_inst_1_q_bar;
// IC instance: BIT 1 (level3_register_1bit)
wire w_level3_register_1bit_inst_2_q;
wire w_level3_register_1bit_inst_2_q_bar;
// IC instance: BIT 2 (level3_register_1bit)
wire w_level3_register_1bit_inst_3_q;
wire w_level3_register_1bit_inst_3_q_bar;
// IC instance: BIT 3 (level3_register_1bit)
wire w_level3_register_1bit_inst_4_q;
wire w_level3_register_1bit_inst_4_q_bar;
// IC instance: BIT 4 (level3_register_1bit)
wire w_level3_register_1bit_inst_5_q;
wire w_level3_register_1bit_inst_5_q_bar;
// IC instance: BIT 5 (level3_register_1bit)
wire w_level3_register_1bit_inst_6_q;
wire w_level3_register_1bit_inst_6_q_bar;
// IC instance: BIT 6 (level3_register_1bit)
wire w_level3_register_1bit_inst_7_q;
wire w_level3_register_1bit_inst_7_q_bar;
// IC instance: BIT 7 (level3_register_1bit)
wire w_level3_register_1bit_inst_8_q;
wire w_level3_register_1bit_inst_8_q_bar;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;
wire aux_node_22;
wire aux_node_23;
wire aux_node_24;
wire aux_node_25;
wire aux_node_26;
wire aux_node_27;
wire aux_node_28;
wire aux_node_29;
wire aux_node_30;
wire aux_node_31;
wire aux_node_32;
wire aux_node_33;
wire aux_node_34;
wire aux_node_35;
wire aux_node_36;
wire aux_node_37;
wire aux_node_38;
wire aux_node_39;
wire aux_node_40;
wire aux_node_41;
wire aux_node_42;
wire aux_node_43;
wire aux_node_44;
wire aux_node_45;
wire aux_node_46;
wire aux_node_47;
wire aux_node_48;
wire aux_node_49;
wire aux_node_50;
wire aux_node_51;

// Internal logic
level3_register_1bit level3_register_1bit_inst_1 (
    .data(aux_node_10),
    .clock(aux_node_33),
    .writeenable(aux_node_42),
    .reset(aux_node_51),
    .q(w_level3_register_1bit_inst_1_q),
    .q_bar(w_level3_register_1bit_inst_1_q_bar)
);
level3_register_1bit level3_register_1bit_inst_2 (
    .data(aux_node_12),
    .clock(aux_node_32),
    .writeenable(aux_node_41),
    .reset(aux_node_50),
    .q(w_level3_register_1bit_inst_2_q),
    .q_bar(w_level3_register_1bit_inst_2_q_bar)
);
level3_register_1bit level3_register_1bit_inst_3 (
    .data(aux_node_14),
    .clock(aux_node_31),
    .writeenable(aux_node_40),
    .reset(aux_node_49),
    .q(w_level3_register_1bit_inst_3_q),
    .q_bar(w_level3_register_1bit_inst_3_q_bar)
);
level3_register_1bit level3_register_1bit_inst_4 (
    .data(aux_node_16),
    .clock(aux_node_30),
    .writeenable(aux_node_39),
    .reset(aux_node_48),
    .q(w_level3_register_1bit_inst_4_q),
    .q_bar(w_level3_register_1bit_inst_4_q_bar)
);
level3_register_1bit level3_register_1bit_inst_5 (
    .data(aux_node_18),
    .clock(aux_node_29),
    .writeenable(aux_node_38),
    .reset(aux_node_47),
    .q(w_level3_register_1bit_inst_5_q),
    .q_bar(w_level3_register_1bit_inst_5_q_bar)
);
level3_register_1bit level3_register_1bit_inst_6 (
    .data(aux_node_20),
    .clock(aux_node_28),
    .writeenable(aux_node_37),
    .reset(aux_node_46),
    .q(w_level3_register_1bit_inst_6_q),
    .q_bar(w_level3_register_1bit_inst_6_q_bar)
);
level3_register_1bit level3_register_1bit_inst_7 (
    .data(aux_node_22),
    .clock(aux_node_27),
    .writeenable(aux_node_36),
    .reset(aux_node_45),
    .q(w_level3_register_1bit_inst_7_q),
    .q_bar(w_level3_register_1bit_inst_7_q_bar)
);
level3_register_1bit level3_register_1bit_inst_8 (
    .data(aux_node_24),
    .clock(aux_node_26),
    .writeenable(aux_node_35),
    .reset(aux_node_44),
    .q(w_level3_register_1bit_inst_8_q),
    .q_bar(w_level3_register_1bit_inst_8_q_bar)
);
assign aux_node_9 = data0;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = data1;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = data2;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = data3;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = data4;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = data5;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = data6;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = data7;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = clock;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = writeenable;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = reset;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_50;

assign q0 = w_level3_register_1bit_inst_1_q;
assign q1 = w_level3_register_1bit_inst_2_q;
assign q2 = w_level3_register_1bit_inst_3_q;
assign q3 = w_level3_register_1bit_inst_4_q;
assign q4 = w_level3_register_1bit_inst_5_q;
assign q5 = w_level3_register_1bit_inst_6_q;
assign q6 = w_level3_register_1bit_inst_7_q;
assign q7 = w_level3_register_1bit_inst_8_q;
endmodule

// Module for PLUS 1 (generated from level6_ripple_adder_8bit.panda)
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

// IC instance: BIT 0 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_1_sum;
wire w_level2_full_adder_1bit_inst_1_carryout;
wire aux_node_2;
wire aux_node_3;
wire aux_node_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
// IC instance: BIT 1 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_8_sum;
wire w_level2_full_adder_1bit_inst_8_carryout;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_node_14;
// IC instance: BIT 2 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_15_sum;
wire w_level2_full_adder_1bit_inst_15_carryout;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;
// IC instance: BIT 3 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_22_sum;
wire w_level2_full_adder_1bit_inst_22_carryout;
wire aux_node_23;
wire aux_node_24;
wire aux_node_25;
wire aux_node_26;
wire aux_node_27;
wire aux_node_28;
// IC instance: BIT 4 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_29_sum;
wire w_level2_full_adder_1bit_inst_29_carryout;
wire aux_node_30;
wire aux_node_31;
wire aux_node_32;
wire aux_node_33;
wire aux_node_34;
wire aux_node_35;
// IC instance: BIT 5 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_36_sum;
wire w_level2_full_adder_1bit_inst_36_carryout;
wire aux_node_37;
wire aux_node_38;
wire aux_node_39;
wire aux_node_40;
wire aux_node_41;
wire aux_node_42;
// IC instance: BIT 6 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_43_sum;
wire w_level2_full_adder_1bit_inst_43_carryout;
wire aux_node_44;
wire aux_node_45;
wire aux_node_46;
wire aux_node_47;
wire aux_node_48;
wire aux_node_49;
// IC instance: BIT 7 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_50_sum;
wire w_level2_full_adder_1bit_inst_50_carryout;
wire aux_node_51;
wire aux_node_52;
wire aux_node_53;
wire aux_node_54;
wire aux_node_55;
wire aux_node_56;
wire aux_node_57;
wire aux_node_58;

// Internal logic
level2_full_adder_1bit level2_full_adder_1bit_inst_1 (
    .a(aux_node_3),
    .b(aux_node_5),
    .carryin(carryin),
    .sum(w_level2_full_adder_1bit_inst_1_sum),
    .carryout(w_level2_full_adder_1bit_inst_1_carryout)
);
assign aux_node_2 = a0;
assign aux_node_3 = aux_node_2;
assign aux_node_4 = b0;
assign aux_node_5 = aux_node_4;
assign aux_node_6 = w_level2_full_adder_1bit_inst_1_sum;
assign aux_node_7 = aux_node_6;
level2_full_adder_1bit level2_full_adder_1bit_inst_8 (
    .a(aux_node_10),
    .b(aux_node_12),
    .carryin(w_level2_full_adder_1bit_inst_1_carryout),
    .sum(w_level2_full_adder_1bit_inst_8_sum),
    .carryout(w_level2_full_adder_1bit_inst_8_carryout)
);
assign aux_node_9 = a1;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = b1;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = w_level2_full_adder_1bit_inst_8_sum;
assign aux_node_14 = aux_node_13;
level2_full_adder_1bit level2_full_adder_1bit_inst_15 (
    .a(aux_node_17),
    .b(aux_node_19),
    .carryin(w_level2_full_adder_1bit_inst_8_carryout),
    .sum(w_level2_full_adder_1bit_inst_15_sum),
    .carryout(w_level2_full_adder_1bit_inst_15_carryout)
);
assign aux_node_16 = a2;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = b2;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = w_level2_full_adder_1bit_inst_15_sum;
assign aux_node_21 = aux_node_20;
level2_full_adder_1bit level2_full_adder_1bit_inst_22 (
    .a(aux_node_24),
    .b(aux_node_26),
    .carryin(w_level2_full_adder_1bit_inst_15_carryout),
    .sum(w_level2_full_adder_1bit_inst_22_sum),
    .carryout(w_level2_full_adder_1bit_inst_22_carryout)
);
assign aux_node_23 = a3;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = b3;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = w_level2_full_adder_1bit_inst_22_sum;
assign aux_node_28 = aux_node_27;
level2_full_adder_1bit level2_full_adder_1bit_inst_29 (
    .a(aux_node_31),
    .b(aux_node_33),
    .carryin(w_level2_full_adder_1bit_inst_22_carryout),
    .sum(w_level2_full_adder_1bit_inst_29_sum),
    .carryout(w_level2_full_adder_1bit_inst_29_carryout)
);
assign aux_node_30 = a4;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = b4;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = w_level2_full_adder_1bit_inst_29_sum;
assign aux_node_35 = aux_node_34;
level2_full_adder_1bit level2_full_adder_1bit_inst_36 (
    .a(aux_node_38),
    .b(aux_node_40),
    .carryin(w_level2_full_adder_1bit_inst_29_carryout),
    .sum(w_level2_full_adder_1bit_inst_36_sum),
    .carryout(w_level2_full_adder_1bit_inst_36_carryout)
);
assign aux_node_37 = a5;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = b5;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = w_level2_full_adder_1bit_inst_36_sum;
assign aux_node_42 = aux_node_41;
level2_full_adder_1bit level2_full_adder_1bit_inst_43 (
    .a(aux_node_45),
    .b(aux_node_47),
    .carryin(w_level2_full_adder_1bit_inst_36_carryout),
    .sum(w_level2_full_adder_1bit_inst_43_sum),
    .carryout(w_level2_full_adder_1bit_inst_43_carryout)
);
assign aux_node_44 = a6;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = b6;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = w_level2_full_adder_1bit_inst_43_sum;
assign aux_node_49 = aux_node_48;
level2_full_adder_1bit level2_full_adder_1bit_inst_50 (
    .a(aux_node_52),
    .b(aux_node_54),
    .carryin(w_level2_full_adder_1bit_inst_43_carryout),
    .sum(w_level2_full_adder_1bit_inst_50_sum),
    .carryout(w_level2_full_adder_1bit_inst_50_carryout)
);
assign aux_node_51 = a7;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = b7;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = w_level2_full_adder_1bit_inst_50_sum;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = w_level2_full_adder_1bit_inst_50_carryout;
assign aux_node_58 = aux_node_57;

assign sum0 = aux_node_7;
assign sum1 = aux_node_14;
assign sum2 = aux_node_21;
assign sum3 = aux_node_28;
assign sum4 = aux_node_35;
assign sum5 = aux_node_42;
assign sum6 = aux_node_49;
assign sum7 = aux_node_56;
assign carryout = aux_node_58;
endmodule

// Module for PROGRAM COUNTER (generated from level6_program_counter_8bit_arithmetic.panda)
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

// IC instance: NEXT (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_1_out0;
wire w_level4_bus_mux_8bit_inst_1_out1;
wire w_level4_bus_mux_8bit_inst_1_out2;
wire w_level4_bus_mux_8bit_inst_1_out3;
wire w_level4_bus_mux_8bit_inst_1_out4;
wire w_level4_bus_mux_8bit_inst_1_out5;
wire w_level4_bus_mux_8bit_inst_1_out6;
wire w_level4_bus_mux_8bit_inst_1_out7;
// IC instance: PC (level6_register_8bit)
wire w_level6_register_8bit_inst_2_q0;
wire w_level6_register_8bit_inst_2_q1;
wire w_level6_register_8bit_inst_2_q2;
wire w_level6_register_8bit_inst_2_q3;
wire w_level6_register_8bit_inst_2_q4;
wire w_level6_register_8bit_inst_2_q5;
wire w_level6_register_8bit_inst_2_q6;
wire w_level6_register_8bit_inst_2_q7;
// IC instance: PLUS 1 (level6_ripple_adder_8bit)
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
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;
wire aux_node_22;
wire aux_node_23;
wire aux_node_24;
wire aux_node_25;
wire aux_node_26;
wire aux_node_27;
wire aux_node_28;
wire aux_node_29;
wire aux_node_30;
wire aux_node_31;
wire aux_node_32;
wire aux_node_33;
wire aux_node_34;
wire aux_node_35;
wire aux_node_36;
wire aux_node_37;
wire aux_node_38;
wire aux_node_39;
wire aux_node_40;
wire aux_node_41;
wire aux_node_42;
wire aux_node_43;
wire aux_node_44;
wire aux_node_45;
wire aux_node_46;
wire aux_node_47;
wire aux_node_48;
wire aux_node_49;
wire aux_node_50;
wire aux_node_51;
wire aux_node_52;
wire aux_node_53;
wire aux_node_54;
wire aux_node_55;
wire aux_node_56;
wire aux_node_57;
wire aux_node_58;
wire aux_node_59;
wire aux_node_60;
wire aux_node_61;
wire aux_node_62;
wire aux_node_63;
wire aux_node_64;
wire aux_node_65;
wire aux_node_66;
wire aux_node_67;
wire aux_node_68;
wire aux_node_69;
wire aux_node_70;
wire aux_node_71;
wire aux_node_72;
wire aux_node_73;
wire aux_node_74;
wire aux_node_75;
wire aux_node_76;
wire aux_node_77;
wire aux_node_78;
wire aux_node_79;
wire aux_node_80;
wire aux_node_81;
wire aux_node_82;
wire aux_node_83;
wire aux_node_84;
wire aux_node_85;
wire aux_node_86;
wire aux_node_87;

// Internal logic
level4_bus_mux_8bit level4_bus_mux_8bit_inst_1 (
    .in00(aux_node_23),
    .in01(aux_node_32),
    .in02(aux_node_41),
    .in03(aux_node_50),
    .in04(aux_node_59),
    .in05(aux_node_68),
    .in06(aux_node_77),
    .in07(aux_node_86),
    .in10(aux_node_17),
    .in11(aux_node_26),
    .in12(aux_node_35),
    .in13(aux_node_44),
    .in14(aux_node_53),
    .in15(aux_node_62),
    .in16(aux_node_71),
    .in17(aux_node_80),
    .sel(aux_node_6),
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
    .clock(aux_node_10),
    .writeenable(aux_node_12),
    .reset(aux_node_14),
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
    .a0(aux_node_18),
    .a1(aux_node_27),
    .a2(aux_node_36),
    .a3(aux_node_45),
    .a4(aux_node_54),
    .a5(aux_node_63),
    .a6(aux_node_72),
    .a7(aux_node_81),
    .b0(1'b0),
    .b1(1'b0),
    .b2(1'b0),
    .b3(1'b0),
    .b4(1'b0),
    .b5(1'b0),
    .b6(1'b0),
    .b7(1'b0),
    .carryin(1'b1),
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
assign aux_or_4 = (aux_node_5 | aux_node_8);
assign aux_node_5 = load;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = inc;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = clock;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = aux_or_4;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = reset;
assign aux_node_14 = aux_node_13;
assign aux_node_16 = loadvalue0;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = w_level6_register_8bit_inst_2_q0;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = w_level6_ripple_adder_8bit_inst_3_sum0;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_20;
assign aux_node_25 = loadvalue1;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = w_level6_register_8bit_inst_2_q1;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = w_level6_ripple_adder_8bit_inst_3_sum1;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_29;
assign aux_node_34 = loadvalue2;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = w_level6_register_8bit_inst_2_q2;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = w_level6_ripple_adder_8bit_inst_3_sum2;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_38;
assign aux_node_43 = loadvalue3;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = w_level6_register_8bit_inst_2_q3;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = w_level6_ripple_adder_8bit_inst_3_sum3;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_47;
assign aux_node_52 = loadvalue4;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = w_level6_register_8bit_inst_2_q4;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = w_level6_ripple_adder_8bit_inst_3_sum4;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_56;
assign aux_node_61 = loadvalue5;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = w_level6_register_8bit_inst_2_q5;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = w_level6_ripple_adder_8bit_inst_3_sum5;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = aux_node_66;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = aux_node_65;
assign aux_node_70 = loadvalue6;
assign aux_node_71 = aux_node_70;
assign aux_node_72 = w_level6_register_8bit_inst_2_q6;
assign aux_node_73 = aux_node_72;
assign aux_node_74 = w_level6_ripple_adder_8bit_inst_3_sum6;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = aux_node_74;
assign aux_node_79 = loadvalue7;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = w_level6_register_8bit_inst_2_q7;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = w_level6_ripple_adder_8bit_inst_3_sum7;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = aux_node_84;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = aux_node_83;

assign pc0 = aux_node_19;
assign pc1 = aux_node_28;
assign pc2 = aux_node_37;
assign pc3 = aux_node_46;
assign pc4 = aux_node_55;
assign pc5 = aux_node_64;
assign pc6 = aux_node_73;
assign pc7 = aux_node_82;
assign pcplus10 = aux_node_24;
assign pcplus11 = aux_node_33;
assign pcplus12 = aux_node_42;
assign pcplus13 = aux_node_51;
assign pcplus14 = aux_node_60;
assign pcplus15 = aux_node_69;
assign pcplus16 = aux_node_78;
assign pcplus17 = aux_node_87;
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

// IC instance: PROGRAM COUNTER (level6_program_counter_8bit_arithmetic)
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
wire aux_node_2;
wire aux_node_3;
wire aux_node_4;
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
wire aux_node_18;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;
wire aux_node_22;
wire aux_node_23;
wire aux_node_24;
wire aux_node_25;

// Internal logic
level6_program_counter_8bit_arithmetic level6_program_counter_8bit_arithmetic_inst_1 (
    .loadvalue0(aux_node_3),
    .loadvalue1(aux_node_5),
    .loadvalue2(aux_node_7),
    .loadvalue3(aux_node_9),
    .loadvalue4(aux_node_11),
    .loadvalue5(aux_node_13),
    .loadvalue6(aux_node_15),
    .loadvalue7(aux_node_17),
    .load(aux_node_19),
    .inc(aux_node_21),
    .reset(aux_node_23),
    .clock(aux_node_25),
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
assign aux_node_2 = loadvalue0;
assign aux_node_3 = aux_node_2;
assign aux_node_4 = loadvalue1;
assign aux_node_5 = aux_node_4;
assign aux_node_6 = loadvalue2;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = loadvalue3;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = loadvalue4;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = loadvalue5;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = loadvalue6;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = loadvalue7;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = load;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = inc;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = reset;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = clock;
assign aux_node_25 = aux_node_24;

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
