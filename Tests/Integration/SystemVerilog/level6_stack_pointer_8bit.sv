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

// Module for COUNT (generated from level4_bus_mux_8bit.panda)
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

// Module for ADD 1 OR -1 (generated from level6_ripple_adder_8bit.panda)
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

// IC instance: ADD 1 OR -1 (level6_ripple_adder_8bit)
wire w_level6_ripple_adder_8bit_inst_1_sum0;
wire w_level6_ripple_adder_8bit_inst_1_sum1;
wire w_level6_ripple_adder_8bit_inst_1_sum2;
wire w_level6_ripple_adder_8bit_inst_1_sum3;
wire w_level6_ripple_adder_8bit_inst_1_sum4;
wire w_level6_ripple_adder_8bit_inst_1_sum5;
wire w_level6_ripple_adder_8bit_inst_1_sum6;
wire w_level6_ripple_adder_8bit_inst_1_sum7;
wire w_level6_ripple_adder_8bit_inst_1_carryout;
// IC instance: COUNT (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_2_out0;
wire w_level4_bus_mux_8bit_inst_2_out1;
wire w_level4_bus_mux_8bit_inst_2_out2;
wire w_level4_bus_mux_8bit_inst_2_out3;
wire w_level4_bus_mux_8bit_inst_2_out4;
wire w_level4_bus_mux_8bit_inst_2_out5;
wire w_level4_bus_mux_8bit_inst_2_out6;
wire w_level4_bus_mux_8bit_inst_2_out7;
// IC instance: LOAD (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_3_out0;
wire w_level4_bus_mux_8bit_inst_3_out1;
wire w_level4_bus_mux_8bit_inst_3_out2;
wire w_level4_bus_mux_8bit_inst_3_out3;
wire w_level4_bus_mux_8bit_inst_3_out4;
wire w_level4_bus_mux_8bit_inst_3_out5;
wire w_level4_bus_mux_8bit_inst_3_out6;
wire w_level4_bus_mux_8bit_inst_3_out7;
reg aux_d_flip_flop_4_0_q = 1'b0;
reg aux_d_flip_flop_4_1_q = 1'b1;
reg aux_d_flip_flop_5_0_q = 1'b0;
reg aux_d_flip_flop_5_1_q = 1'b1;
reg aux_d_flip_flop_6_0_q = 1'b0;
reg aux_d_flip_flop_6_1_q = 1'b1;
reg aux_d_flip_flop_7_0_q = 1'b0;
reg aux_d_flip_flop_7_1_q = 1'b1;
reg aux_d_flip_flop_8_0_q = 1'b0;
reg aux_d_flip_flop_8_1_q = 1'b1;
reg aux_d_flip_flop_9_0_q = 1'b0;
reg aux_d_flip_flop_9_1_q = 1'b1;
reg aux_d_flip_flop_10_0_q = 1'b0;
reg aux_d_flip_flop_10_1_q = 1'b1;
reg aux_d_flip_flop_11_0_q = 1'b0;
reg aux_d_flip_flop_11_1_q = 1'b1;
wire aux_node_12;
wire aux_xor_13;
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
wire aux_node_88;
wire aux_node_89;
wire aux_node_90;
wire aux_node_91;
wire aux_node_92;
wire aux_node_93;
wire aux_node_94;
wire aux_node_95;
wire aux_node_96;
wire aux_node_97;
wire aux_node_98;
wire aux_node_99;
wire aux_node_100;
wire aux_node_101;
wire aux_node_102;
wire aux_node_103;
wire aux_node_104;
wire aux_node_105;
wire aux_node_106;
wire aux_node_107;
wire aux_node_108;
wire aux_node_109;
wire aux_node_110;
wire aux_not_111;
wire aux_node_112;
wire aux_node_113;
wire aux_node_114;
wire aux_node_115;
wire aux_node_116;
wire aux_node_117;
wire aux_node_118;
wire aux_node_119;
wire aux_node_120;
wire aux_node_121;
wire aux_node_122;
wire aux_node_123;
wire aux_node_124;
wire aux_node_125;
wire aux_node_126;
wire aux_node_127;
wire aux_node_128;

// Internal logic
level6_ripple_adder_8bit level6_ripple_adder_8bit_inst_1 (
    .a0(aux_node_31),
    .a1(aux_node_41),
    .a2(aux_node_51),
    .a3(aux_node_61),
    .a4(aux_node_71),
    .a5(aux_node_81),
    .a6(aux_node_91),
    .a7(aux_node_101),
    .b0(aux_node_19),
    .b1(aux_node_17),
    .b2(aux_node_17),
    .b3(aux_node_17),
    .b4(aux_node_17),
    .b5(aux_node_17),
    .b6(aux_node_17),
    .b7(aux_node_17),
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
    .in00(aux_node_29),
    .in01(aux_node_39),
    .in02(aux_node_49),
    .in03(aux_node_59),
    .in04(aux_node_69),
    .in05(aux_node_79),
    .in06(aux_node_89),
    .in07(aux_node_99),
    .in10(w_level6_ripple_adder_8bit_inst_1_sum0),
    .in11(w_level6_ripple_adder_8bit_inst_1_sum1),
    .in12(w_level6_ripple_adder_8bit_inst_1_sum2),
    .in13(w_level6_ripple_adder_8bit_inst_1_sum3),
    .in14(w_level6_ripple_adder_8bit_inst_1_sum4),
    .in15(w_level6_ripple_adder_8bit_inst_1_sum5),
    .in16(w_level6_ripple_adder_8bit_inst_1_sum6),
    .in17(w_level6_ripple_adder_8bit_inst_1_sum7),
    .sel(aux_node_21),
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
    .in10(aux_node_25),
    .in11(aux_node_33),
    .in12(aux_node_43),
    .in13(aux_node_53),
    .in14(aux_node_63),
    .in15(aux_node_73),
    .in16(aux_node_83),
    .in17(aux_node_93),
    .sel(aux_node_23),
    .out0(w_level4_bus_mux_8bit_inst_3_out0),
    .out1(w_level4_bus_mux_8bit_inst_3_out1),
    .out2(w_level4_bus_mux_8bit_inst_3_out2),
    .out3(w_level4_bus_mux_8bit_inst_3_out3),
    .out4(w_level4_bus_mux_8bit_inst_3_out4),
    .out5(w_level4_bus_mux_8bit_inst_3_out5),
    .out6(w_level4_bus_mux_8bit_inst_3_out6),
    .out7(w_level4_bus_mux_8bit_inst_3_out7)
);
    //D FlipFlop
    always @(posedge aux_node_110 or negedge aux_node_128)
    begin
        if (~aux_node_128)
        begin
            aux_d_flip_flop_4_0_q <= 1'b1;
            aux_d_flip_flop_4_1_q <= 1'b0;
        end
        else
        begin
            aux_d_flip_flop_4_0_q <= w_level4_bus_mux_8bit_inst_3_out0;
            aux_d_flip_flop_4_1_q <= ~w_level4_bus_mux_8bit_inst_3_out0;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_109 or negedge aux_node_126)
    begin
        if (~aux_node_126)
        begin
            aux_d_flip_flop_5_0_q <= 1'b1;
            aux_d_flip_flop_5_1_q <= 1'b0;
        end
        else
        begin
            aux_d_flip_flop_5_0_q <= aux_node_35;
            aux_d_flip_flop_5_1_q <= ~aux_node_35;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_108 or negedge aux_node_124)
    begin
        if (~aux_node_124)
        begin
            aux_d_flip_flop_6_0_q <= 1'b1;
            aux_d_flip_flop_6_1_q <= 1'b0;
        end
        else
        begin
            aux_d_flip_flop_6_0_q <= aux_node_45;
            aux_d_flip_flop_6_1_q <= ~aux_node_45;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_107 or negedge aux_node_122)
    begin
        if (~aux_node_122)
        begin
            aux_d_flip_flop_7_0_q <= 1'b1;
            aux_d_flip_flop_7_1_q <= 1'b0;
        end
        else
        begin
            aux_d_flip_flop_7_0_q <= aux_node_55;
            aux_d_flip_flop_7_1_q <= ~aux_node_55;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_106 or negedge aux_node_120)
    begin
        if (~aux_node_120)
        begin
            aux_d_flip_flop_8_0_q <= 1'b1;
            aux_d_flip_flop_8_1_q <= 1'b0;
        end
        else
        begin
            aux_d_flip_flop_8_0_q <= aux_node_65;
            aux_d_flip_flop_8_1_q <= ~aux_node_65;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_105 or negedge aux_node_118)
    begin
        if (~aux_node_118)
        begin
            aux_d_flip_flop_9_0_q <= 1'b1;
            aux_d_flip_flop_9_1_q <= 1'b0;
        end
        else
        begin
            aux_d_flip_flop_9_0_q <= aux_node_75;
            aux_d_flip_flop_9_1_q <= ~aux_node_75;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_104 or negedge aux_node_116)
    begin
        if (~aux_node_116)
        begin
            aux_d_flip_flop_10_0_q <= 1'b1;
            aux_d_flip_flop_10_1_q <= 1'b0;
        end
        else
        begin
            aux_d_flip_flop_10_0_q <= aux_node_85;
            aux_d_flip_flop_10_1_q <= ~aux_node_85;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_103 or negedge aux_node_114)
    begin
        if (~aux_node_114)
        begin
            aux_d_flip_flop_11_0_q <= 1'b1;
            aux_d_flip_flop_11_1_q <= 1'b0;
        end
        else
        begin
            aux_d_flip_flop_11_0_q <= aux_node_95;
            aux_d_flip_flop_11_1_q <= ~aux_node_95;
        end
    end
    //End of D FlipFlop
assign aux_node_12 = push;
assign aux_xor_13 = (aux_node_12 ^ aux_node_15);
assign aux_node_14 = pop;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_node_12;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_xor_13;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_18;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = load;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = loadvalue0;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_d_flip_flop_4_0_q;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_28;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = loadvalue1;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = w_level4_bus_mux_8bit_inst_3_out1;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_d_flip_flop_5_0_q;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_38;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = loadvalue2;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = w_level4_bus_mux_8bit_inst_3_out2;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_d_flip_flop_6_0_q;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_48;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = loadvalue3;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = w_level4_bus_mux_8bit_inst_3_out3;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = aux_d_flip_flop_7_0_q;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_58;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = loadvalue4;
assign aux_node_63 = aux_node_62;
assign aux_node_64 = w_level4_bus_mux_8bit_inst_3_out4;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = aux_d_flip_flop_8_0_q;
assign aux_node_67 = aux_node_66;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = aux_node_68;
assign aux_node_70 = aux_node_68;
assign aux_node_71 = aux_node_70;
assign aux_node_72 = loadvalue5;
assign aux_node_73 = aux_node_72;
assign aux_node_74 = w_level4_bus_mux_8bit_inst_3_out5;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_d_flip_flop_9_0_q;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = aux_node_77;
assign aux_node_79 = aux_node_78;
assign aux_node_80 = aux_node_78;
assign aux_node_81 = aux_node_80;
assign aux_node_82 = loadvalue6;
assign aux_node_83 = aux_node_82;
assign aux_node_84 = w_level4_bus_mux_8bit_inst_3_out6;
assign aux_node_85 = aux_node_84;
assign aux_node_86 = aux_d_flip_flop_10_0_q;
assign aux_node_87 = aux_node_86;
assign aux_node_88 = aux_node_87;
assign aux_node_89 = aux_node_88;
assign aux_node_90 = aux_node_88;
assign aux_node_91 = aux_node_90;
assign aux_node_92 = loadvalue7;
assign aux_node_93 = aux_node_92;
assign aux_node_94 = w_level4_bus_mux_8bit_inst_3_out7;
assign aux_node_95 = aux_node_94;
assign aux_node_96 = aux_d_flip_flop_11_0_q;
assign aux_node_97 = aux_node_96;
assign aux_node_98 = aux_node_97;
assign aux_node_99 = aux_node_98;
assign aux_node_100 = aux_node_98;
assign aux_node_101 = aux_node_100;
assign aux_node_102 = clock;
assign aux_node_103 = aux_node_102;
assign aux_node_104 = aux_node_103;
assign aux_node_105 = aux_node_104;
assign aux_node_106 = aux_node_105;
assign aux_node_107 = aux_node_106;
assign aux_node_108 = aux_node_107;
assign aux_node_109 = aux_node_108;
assign aux_node_110 = aux_node_109;
assign aux_not_111 = ~reset;
assign aux_node_112 = aux_not_111;
assign aux_node_113 = aux_node_112;
assign aux_node_114 = aux_node_113;
assign aux_node_115 = aux_node_113;
assign aux_node_116 = aux_node_115;
assign aux_node_117 = aux_node_115;
assign aux_node_118 = aux_node_117;
assign aux_node_119 = aux_node_117;
assign aux_node_120 = aux_node_119;
assign aux_node_121 = aux_node_119;
assign aux_node_122 = aux_node_121;
assign aux_node_123 = aux_node_121;
assign aux_node_124 = aux_node_123;
assign aux_node_125 = aux_node_123;
assign aux_node_126 = aux_node_125;
assign aux_node_127 = aux_node_125;
assign aux_node_128 = aux_node_127;

assign sp0 = aux_node_26;
assign sp1 = aux_node_36;
assign sp2 = aux_node_46;
assign sp3 = aux_node_56;
assign sp4 = aux_node_66;
assign sp5 = aux_node_76;
assign sp6 = aux_node_86;
assign sp7 = aux_node_96;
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
