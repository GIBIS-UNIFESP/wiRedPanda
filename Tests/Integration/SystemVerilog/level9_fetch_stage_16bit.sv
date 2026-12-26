// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for WHICH WORD (generated from level2_decoder_3to8.panda)
module level2_decoder_3to8 (
    input addr0,
    input addr1,
    input addr2,
    input enable,
    output out0,
    output out1,
    output out2,
    output out3,
    output out4,
    output out5,
    output out6,
    output out7
);

wire aux_and_1;
wire aux_and_2;
wire aux_and_3;
wire aux_and_4;
wire aux_and_5;
wire aux_and_6;
wire aux_and_7;
wire aux_and_8;
wire aux_node_9;
wire aux_not_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_not_20;
wire aux_node_21;
wire aux_node_22;
wire aux_node_23;
wire aux_node_24;
wire aux_node_25;
wire aux_node_26;
wire aux_node_27;
wire aux_node_28;
wire aux_node_29;
wire aux_not_30;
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

// Internal logic
assign aux_and_1 = (aux_node_11 & aux_node_21 & aux_node_31 & aux_node_40);
assign aux_and_2 = (aux_node_15 & aux_node_22 & aux_node_32 & aux_node_41);
assign aux_and_3 = (aux_node_12 & aux_node_25 & aux_node_33 & aux_node_42);
assign aux_and_4 = (aux_node_16 & aux_node_26 & aux_node_34 & aux_node_43);
assign aux_and_5 = (aux_node_13 & aux_node_23 & aux_node_35 & aux_node_44);
assign aux_and_6 = (aux_node_17 & aux_node_24 & aux_node_36 & aux_node_45);
assign aux_and_7 = (aux_node_14 & aux_node_27 & aux_node_37 & aux_node_46);
assign aux_and_8 = (aux_node_18 & aux_node_28 & aux_node_38 & aux_node_47);
assign aux_node_9 = addr0;
assign aux_not_10 = ~aux_node_9;
assign aux_node_11 = aux_not_10;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_9;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = addr1;
assign aux_not_20 = ~aux_node_19;
assign aux_node_21 = aux_not_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_19;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = addr2;
assign aux_not_30 = ~aux_node_29;
assign aux_node_31 = aux_not_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_29;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = enable;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;

assign out0 = aux_and_1;
assign out1 = aux_and_2;
assign out2 = aux_and_3;
assign out3 = aux_and_4;
assign out4 = aux_and_5;
assign out5 = aux_and_6;
assign out6 = aux_and_7;
assign out7 = aux_and_8;
endmodule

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

// Module for READ (generated from level2_mux_8to1.panda)
module level2_mux_8to1 (
    input data0,
    input data1,
    input data2,
    input data3,
    input data4,
    input data5,
    input data6,
    input data7,
    input sel0,
    input sel1,
    input sel2,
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
        case({sel2, sel1, sel0})
            3'd0: aux_mux_1 = data0;
            3'd1: aux_mux_1 = data1;
            3'd2: aux_mux_1 = data2;
            3'd3: aux_mux_1 = data3;
            3'd4: aux_mux_1 = data4;
            3'd5: aux_mux_1 = data5;
            3'd6: aux_mux_1 = data6;
            3'd7: aux_mux_1 = data7;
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

// Module for BIT 0 (generated from level4_ram_8x1.panda)
module level4_ram_8x1 (
    input address0,
    input address1,
    input address2,
    input datain,
    input writeenable,
    input clock,
    input reset,
    output dataout
);

// IC instance: WHICH WORD (level2_decoder_3to8)
wire w_level2_decoder_3to8_inst_1_out0;
wire w_level2_decoder_3to8_inst_1_out1;
wire w_level2_decoder_3to8_inst_1_out2;
wire w_level2_decoder_3to8_inst_1_out3;
wire w_level2_decoder_3to8_inst_1_out4;
wire w_level2_decoder_3to8_inst_1_out5;
wire w_level2_decoder_3to8_inst_1_out6;
wire w_level2_decoder_3to8_inst_1_out7;
wire aux_node_2;
wire aux_node_3;
wire aux_node_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
// IC instance: READ (level2_mux_8to1)
wire w_level2_mux_8to1_inst_10_out;
reg aux_mux_11 = 1'b0;
reg aux_d_flip_flop_12_0_q = 1'b0;
reg aux_d_flip_flop_12_1_q = 1'b1;
wire aux_node_13;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;
reg aux_mux_22 = 1'b0;
reg aux_d_flip_flop_23_0_q = 1'b0;
reg aux_d_flip_flop_23_1_q = 1'b1;
wire aux_node_24;
wire aux_node_25;
wire aux_node_26;
wire aux_node_27;
wire aux_node_28;
wire aux_node_29;
wire aux_node_30;
wire aux_node_31;
wire aux_node_32;
reg aux_mux_33 = 1'b0;
reg aux_d_flip_flop_34_0_q = 1'b0;
reg aux_d_flip_flop_34_1_q = 1'b1;
wire aux_node_35;
wire aux_node_36;
wire aux_node_37;
wire aux_node_38;
wire aux_node_39;
wire aux_node_40;
wire aux_node_41;
wire aux_node_42;
wire aux_node_43;
reg aux_mux_44 = 1'b0;
reg aux_d_flip_flop_45_0_q = 1'b0;
reg aux_d_flip_flop_45_1_q = 1'b1;
wire aux_node_46;
wire aux_node_47;
wire aux_node_48;
wire aux_node_49;
wire aux_node_50;
wire aux_node_51;
wire aux_node_52;
wire aux_node_53;
wire aux_node_54;
reg aux_mux_55 = 1'b0;
reg aux_d_flip_flop_56_0_q = 1'b0;
reg aux_d_flip_flop_56_1_q = 1'b1;
wire aux_node_57;
wire aux_node_58;
wire aux_node_59;
wire aux_node_60;
wire aux_node_61;
wire aux_node_62;
wire aux_node_63;
wire aux_node_64;
wire aux_node_65;
reg aux_mux_66 = 1'b0;
reg aux_d_flip_flop_67_0_q = 1'b0;
reg aux_d_flip_flop_67_1_q = 1'b1;
wire aux_node_68;
wire aux_node_69;
wire aux_node_70;
wire aux_node_71;
wire aux_node_72;
wire aux_node_73;
wire aux_node_74;
wire aux_node_75;
wire aux_node_76;
reg aux_mux_77 = 1'b0;
reg aux_d_flip_flop_78_0_q = 1'b0;
reg aux_d_flip_flop_78_1_q = 1'b1;
wire aux_node_79;
wire aux_node_80;
wire aux_node_81;
wire aux_node_82;
wire aux_node_83;
wire aux_node_84;
wire aux_node_85;
wire aux_node_86;
wire aux_node_87;
reg aux_mux_88 = 1'b0;
reg aux_d_flip_flop_89_0_q = 1'b0;
reg aux_d_flip_flop_89_1_q = 1'b1;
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
wire aux_node_111;
wire aux_node_112;
wire aux_node_113;
wire aux_node_114;
wire aux_node_115;
wire aux_node_116;
wire aux_not_117;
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
wire aux_node_129;
wire aux_node_130;
wire aux_node_131;
wire aux_node_132;
wire aux_node_133;
wire aux_node_134;
wire aux_node_135;
wire aux_node_136;
wire aux_node_137;
wire aux_node_138;
wire aux_node_139;
wire aux_node_140;

// Internal logic
level2_decoder_3to8 level2_decoder_3to8_inst_1 (
    .addr0(aux_node_3),
    .addr1(aux_node_5),
    .addr2(aux_node_7),
    .enable(aux_node_9),
    .out0(w_level2_decoder_3to8_inst_1_out0),
    .out1(w_level2_decoder_3to8_inst_1_out1),
    .out2(w_level2_decoder_3to8_inst_1_out2),
    .out3(w_level2_decoder_3to8_inst_1_out3),
    .out4(w_level2_decoder_3to8_inst_1_out4),
    .out5(w_level2_decoder_3to8_inst_1_out5),
    .out6(w_level2_decoder_3to8_inst_1_out6),
    .out7(w_level2_decoder_3to8_inst_1_out7)
);
assign aux_node_2 = address0;
assign aux_node_3 = aux_node_2;
assign aux_node_4 = address1;
assign aux_node_5 = aux_node_4;
assign aux_node_6 = address2;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = writeenable;
assign aux_node_9 = aux_node_8;
level2_mux_8to1 level2_mux_8to1_inst_10 (
    .data0(aux_node_21),
    .data1(aux_node_32),
    .data2(aux_node_43),
    .data3(aux_node_54),
    .data4(aux_node_65),
    .data5(aux_node_76),
    .data6(aux_node_87),
    .data7(aux_node_98),
    .sel0(aux_node_136),
    .sel1(aux_node_138),
    .sel2(aux_node_140),
    .enable(1'b1),
    .out(w_level2_mux_8to1_inst_10_out)
);
    //Multiplexer
    always @(*)
    begin
        case({aux_node_15})
            1'd0: aux_mux_11 = aux_node_19;
            1'd1: aux_mux_11 = aux_node_107;
            default: aux_mux_11 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_116 or negedge aux_node_134)
    begin
        if (~aux_node_134)
        begin
            aux_d_flip_flop_12_0_q <= 1'b0;
            aux_d_flip_flop_12_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_12_0_q <= aux_mux_11;
            aux_d_flip_flop_12_1_q <= ~aux_mux_11;
        end
    end
    //End of D FlipFlop
assign aux_node_13 = w_level2_decoder_3to8_inst_1_out0;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_d_flip_flop_12_0_q;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_16;
assign aux_node_21 = aux_node_20;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_26})
            1'd0: aux_mux_22 = aux_node_30;
            1'd1: aux_mux_22 = aux_node_106;
            default: aux_mux_22 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_115 or negedge aux_node_132)
    begin
        if (~aux_node_132)
        begin
            aux_d_flip_flop_23_0_q <= 1'b0;
            aux_d_flip_flop_23_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_23_0_q <= aux_mux_22;
            aux_d_flip_flop_23_1_q <= ~aux_mux_22;
        end
    end
    //End of D FlipFlop
assign aux_node_24 = w_level2_decoder_3to8_inst_1_out1;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_d_flip_flop_23_0_q;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_27;
assign aux_node_32 = aux_node_31;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_37})
            1'd0: aux_mux_33 = aux_node_41;
            1'd1: aux_mux_33 = aux_node_105;
            default: aux_mux_33 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_114 or negedge aux_node_130)
    begin
        if (~aux_node_130)
        begin
            aux_d_flip_flop_34_0_q <= 1'b0;
            aux_d_flip_flop_34_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_34_0_q <= aux_mux_33;
            aux_d_flip_flop_34_1_q <= ~aux_mux_33;
        end
    end
    //End of D FlipFlop
assign aux_node_35 = w_level2_decoder_3to8_inst_1_out2;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_d_flip_flop_34_0_q;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_38;
assign aux_node_43 = aux_node_42;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_48})
            1'd0: aux_mux_44 = aux_node_52;
            1'd1: aux_mux_44 = aux_node_104;
            default: aux_mux_44 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_113 or negedge aux_node_128)
    begin
        if (~aux_node_128)
        begin
            aux_d_flip_flop_45_0_q <= 1'b0;
            aux_d_flip_flop_45_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_45_0_q <= aux_mux_44;
            aux_d_flip_flop_45_1_q <= ~aux_mux_44;
        end
    end
    //End of D FlipFlop
assign aux_node_46 = w_level2_decoder_3to8_inst_1_out3;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_d_flip_flop_45_0_q;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = aux_node_49;
assign aux_node_54 = aux_node_53;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_59})
            1'd0: aux_mux_55 = aux_node_63;
            1'd1: aux_mux_55 = aux_node_103;
            default: aux_mux_55 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_112 or negedge aux_node_126)
    begin
        if (~aux_node_126)
        begin
            aux_d_flip_flop_56_0_q <= 1'b0;
            aux_d_flip_flop_56_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_56_0_q <= aux_mux_55;
            aux_d_flip_flop_56_1_q <= ~aux_mux_55;
        end
    end
    //End of D FlipFlop
assign aux_node_57 = w_level2_decoder_3to8_inst_1_out4;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_d_flip_flop_56_0_q;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_node_62;
assign aux_node_64 = aux_node_60;
assign aux_node_65 = aux_node_64;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_70})
            1'd0: aux_mux_66 = aux_node_74;
            1'd1: aux_mux_66 = aux_node_102;
            default: aux_mux_66 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_111 or negedge aux_node_124)
    begin
        if (~aux_node_124)
        begin
            aux_d_flip_flop_67_0_q <= 1'b0;
            aux_d_flip_flop_67_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_67_0_q <= aux_mux_66;
            aux_d_flip_flop_67_1_q <= ~aux_mux_66;
        end
    end
    //End of D FlipFlop
assign aux_node_68 = w_level2_decoder_3to8_inst_1_out5;
assign aux_node_69 = aux_node_68;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = aux_d_flip_flop_67_0_q;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = aux_node_72;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_71;
assign aux_node_76 = aux_node_75;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_81})
            1'd0: aux_mux_77 = aux_node_85;
            1'd1: aux_mux_77 = aux_node_101;
            default: aux_mux_77 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_110 or negedge aux_node_122)
    begin
        if (~aux_node_122)
        begin
            aux_d_flip_flop_78_0_q <= 1'b0;
            aux_d_flip_flop_78_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_78_0_q <= aux_mux_77;
            aux_d_flip_flop_78_1_q <= ~aux_mux_77;
        end
    end
    //End of D FlipFlop
assign aux_node_79 = w_level2_decoder_3to8_inst_1_out6;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = aux_node_80;
assign aux_node_82 = aux_d_flip_flop_78_0_q;
assign aux_node_83 = aux_node_82;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = aux_node_84;
assign aux_node_86 = aux_node_82;
assign aux_node_87 = aux_node_86;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_92})
            1'd0: aux_mux_88 = aux_node_96;
            1'd1: aux_mux_88 = aux_node_100;
            default: aux_mux_88 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_109 or negedge aux_node_120)
    begin
        if (~aux_node_120)
        begin
            aux_d_flip_flop_89_0_q <= 1'b0;
            aux_d_flip_flop_89_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_89_0_q <= aux_mux_88;
            aux_d_flip_flop_89_1_q <= ~aux_mux_88;
        end
    end
    //End of D FlipFlop
assign aux_node_90 = w_level2_decoder_3to8_inst_1_out7;
assign aux_node_91 = aux_node_90;
assign aux_node_92 = aux_node_91;
assign aux_node_93 = aux_d_flip_flop_89_0_q;
assign aux_node_94 = aux_node_93;
assign aux_node_95 = aux_node_94;
assign aux_node_96 = aux_node_95;
assign aux_node_97 = aux_node_93;
assign aux_node_98 = aux_node_97;
assign aux_node_99 = datain;
assign aux_node_100 = aux_node_99;
assign aux_node_101 = aux_node_100;
assign aux_node_102 = aux_node_101;
assign aux_node_103 = aux_node_102;
assign aux_node_104 = aux_node_103;
assign aux_node_105 = aux_node_104;
assign aux_node_106 = aux_node_105;
assign aux_node_107 = aux_node_106;
assign aux_node_108 = clock;
assign aux_node_109 = aux_node_108;
assign aux_node_110 = aux_node_109;
assign aux_node_111 = aux_node_110;
assign aux_node_112 = aux_node_111;
assign aux_node_113 = aux_node_112;
assign aux_node_114 = aux_node_113;
assign aux_node_115 = aux_node_114;
assign aux_node_116 = aux_node_115;
assign aux_not_117 = ~reset;
assign aux_node_118 = aux_not_117;
assign aux_node_119 = aux_node_118;
assign aux_node_120 = aux_node_119;
assign aux_node_121 = aux_node_119;
assign aux_node_122 = aux_node_121;
assign aux_node_123 = aux_node_121;
assign aux_node_124 = aux_node_123;
assign aux_node_125 = aux_node_123;
assign aux_node_126 = aux_node_125;
assign aux_node_127 = aux_node_125;
assign aux_node_128 = aux_node_127;
assign aux_node_129 = aux_node_127;
assign aux_node_130 = aux_node_129;
assign aux_node_131 = aux_node_129;
assign aux_node_132 = aux_node_131;
assign aux_node_133 = aux_node_131;
assign aux_node_134 = aux_node_133;
assign aux_node_135 = aux_node_2;
assign aux_node_136 = aux_node_135;
assign aux_node_137 = aux_node_4;
assign aux_node_138 = aux_node_137;
assign aux_node_139 = aux_node_6;
assign aux_node_140 = aux_node_139;

assign dataout = w_level2_mux_8to1_inst_10_out;
endmodule

// Module for BANK 0 (generated from level6_ram_8x8.panda)
module level6_ram_8x8 (
    input address0,
    input address1,
    input address2,
    input datain0,
    input datain1,
    input datain2,
    input datain3,
    input datain4,
    input datain5,
    input datain6,
    input datain7,
    input writeenable,
    input clock,
    input reset,
    output dataout0,
    output dataout1,
    output dataout2,
    output dataout3,
    output dataout4,
    output dataout5,
    output dataout6,
    output dataout7
);

// IC instance: BIT 0 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_1_dataout;
// IC instance: BIT 1 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_2_dataout;
// IC instance: BIT 2 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_3_dataout;
// IC instance: BIT 3 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_4_dataout;
// IC instance: BIT 4 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_5_dataout;
// IC instance: BIT 5 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_6_dataout;
// IC instance: BIT 6 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_7_dataout;
// IC instance: BIT 7 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_8_dataout;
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

// Internal logic
level4_ram_8x1 level4_ram_8x1_inst_1 (
    .address0(aux_node_17),
    .address1(aux_node_26),
    .address2(aux_node_35),
    .datain(aux_node_37),
    .writeenable(aux_node_60),
    .clock(aux_node_69),
    .reset(aux_node_78),
    .dataout(w_level4_ram_8x1_inst_1_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_2 (
    .address0(aux_node_16),
    .address1(aux_node_25),
    .address2(aux_node_34),
    .datain(aux_node_39),
    .writeenable(aux_node_59),
    .clock(aux_node_68),
    .reset(aux_node_77),
    .dataout(w_level4_ram_8x1_inst_2_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_3 (
    .address0(aux_node_15),
    .address1(aux_node_24),
    .address2(aux_node_33),
    .datain(aux_node_41),
    .writeenable(aux_node_58),
    .clock(aux_node_67),
    .reset(aux_node_76),
    .dataout(w_level4_ram_8x1_inst_3_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_4 (
    .address0(aux_node_14),
    .address1(aux_node_23),
    .address2(aux_node_32),
    .datain(aux_node_43),
    .writeenable(aux_node_57),
    .clock(aux_node_66),
    .reset(aux_node_75),
    .dataout(w_level4_ram_8x1_inst_4_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_5 (
    .address0(aux_node_13),
    .address1(aux_node_22),
    .address2(aux_node_31),
    .datain(aux_node_45),
    .writeenable(aux_node_56),
    .clock(aux_node_65),
    .reset(aux_node_74),
    .dataout(w_level4_ram_8x1_inst_5_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_6 (
    .address0(aux_node_12),
    .address1(aux_node_21),
    .address2(aux_node_30),
    .datain(aux_node_47),
    .writeenable(aux_node_55),
    .clock(aux_node_64),
    .reset(aux_node_73),
    .dataout(w_level4_ram_8x1_inst_6_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_7 (
    .address0(aux_node_11),
    .address1(aux_node_20),
    .address2(aux_node_29),
    .datain(aux_node_49),
    .writeenable(aux_node_54),
    .clock(aux_node_63),
    .reset(aux_node_72),
    .dataout(w_level4_ram_8x1_inst_7_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_8 (
    .address0(aux_node_10),
    .address1(aux_node_19),
    .address2(aux_node_28),
    .datain(aux_node_51),
    .writeenable(aux_node_53),
    .clock(aux_node_62),
    .reset(aux_node_71),
    .dataout(w_level4_ram_8x1_inst_8_dataout)
);
assign aux_node_9 = address0;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = address1;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = address2;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = datain0;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = datain1;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = datain2;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = datain3;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = datain4;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = datain5;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = datain6;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = datain7;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = writeenable;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = clock;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_node_62;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = aux_node_66;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = aux_node_68;
assign aux_node_70 = reset;
assign aux_node_71 = aux_node_70;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = aux_node_72;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = aux_node_77;

assign dataout0 = w_level4_ram_8x1_inst_1_dataout;
assign dataout1 = w_level4_ram_8x1_inst_2_dataout;
assign dataout2 = w_level4_ram_8x1_inst_3_dataout;
assign dataout3 = w_level4_ram_8x1_inst_4_dataout;
assign dataout4 = w_level4_ram_8x1_inst_5_dataout;
assign dataout5 = w_level4_ram_8x1_inst_6_dataout;
assign dataout6 = w_level4_ram_8x1_inst_7_dataout;
assign dataout7 = w_level4_ram_8x1_inst_8_dataout;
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

// Module for PROGRAM (generated from level6_ram_64x8.panda)
module level6_ram_64x8 (
    input address0,
    input address1,
    input address2,
    input address3,
    input address4,
    input address5,
    input datain0,
    input datain1,
    input datain2,
    input datain3,
    input datain4,
    input datain5,
    input datain6,
    input datain7,
    input writeenable,
    input clock,
    input reset,
    output dataout0,
    output dataout1,
    output dataout2,
    output dataout3,
    output dataout4,
    output dataout5,
    output dataout6,
    output dataout7
);

// IC instance: BANK 0 (level6_ram_8x8)
wire w_level6_ram_8x8_inst_1_dataout0;
wire w_level6_ram_8x8_inst_1_dataout1;
wire w_level6_ram_8x8_inst_1_dataout2;
wire w_level6_ram_8x8_inst_1_dataout3;
wire w_level6_ram_8x8_inst_1_dataout4;
wire w_level6_ram_8x8_inst_1_dataout5;
wire w_level6_ram_8x8_inst_1_dataout6;
wire w_level6_ram_8x8_inst_1_dataout7;
// IC instance: BANK 1 (level6_ram_8x8)
wire w_level6_ram_8x8_inst_2_dataout0;
wire w_level6_ram_8x8_inst_2_dataout1;
wire w_level6_ram_8x8_inst_2_dataout2;
wire w_level6_ram_8x8_inst_2_dataout3;
wire w_level6_ram_8x8_inst_2_dataout4;
wire w_level6_ram_8x8_inst_2_dataout5;
wire w_level6_ram_8x8_inst_2_dataout6;
wire w_level6_ram_8x8_inst_2_dataout7;
// IC instance: BANK 2 (level6_ram_8x8)
wire w_level6_ram_8x8_inst_3_dataout0;
wire w_level6_ram_8x8_inst_3_dataout1;
wire w_level6_ram_8x8_inst_3_dataout2;
wire w_level6_ram_8x8_inst_3_dataout3;
wire w_level6_ram_8x8_inst_3_dataout4;
wire w_level6_ram_8x8_inst_3_dataout5;
wire w_level6_ram_8x8_inst_3_dataout6;
wire w_level6_ram_8x8_inst_3_dataout7;
// IC instance: BANK 3 (level6_ram_8x8)
wire w_level6_ram_8x8_inst_4_dataout0;
wire w_level6_ram_8x8_inst_4_dataout1;
wire w_level6_ram_8x8_inst_4_dataout2;
wire w_level6_ram_8x8_inst_4_dataout3;
wire w_level6_ram_8x8_inst_4_dataout4;
wire w_level6_ram_8x8_inst_4_dataout5;
wire w_level6_ram_8x8_inst_4_dataout6;
wire w_level6_ram_8x8_inst_4_dataout7;
// IC instance: BANK 4 (level6_ram_8x8)
wire w_level6_ram_8x8_inst_5_dataout0;
wire w_level6_ram_8x8_inst_5_dataout1;
wire w_level6_ram_8x8_inst_5_dataout2;
wire w_level6_ram_8x8_inst_5_dataout3;
wire w_level6_ram_8x8_inst_5_dataout4;
wire w_level6_ram_8x8_inst_5_dataout5;
wire w_level6_ram_8x8_inst_5_dataout6;
wire w_level6_ram_8x8_inst_5_dataout7;
// IC instance: BANK 5 (level6_ram_8x8)
wire w_level6_ram_8x8_inst_6_dataout0;
wire w_level6_ram_8x8_inst_6_dataout1;
wire w_level6_ram_8x8_inst_6_dataout2;
wire w_level6_ram_8x8_inst_6_dataout3;
wire w_level6_ram_8x8_inst_6_dataout4;
wire w_level6_ram_8x8_inst_6_dataout5;
wire w_level6_ram_8x8_inst_6_dataout6;
wire w_level6_ram_8x8_inst_6_dataout7;
// IC instance: BANK 6 (level6_ram_8x8)
wire w_level6_ram_8x8_inst_7_dataout0;
wire w_level6_ram_8x8_inst_7_dataout1;
wire w_level6_ram_8x8_inst_7_dataout2;
wire w_level6_ram_8x8_inst_7_dataout3;
wire w_level6_ram_8x8_inst_7_dataout4;
wire w_level6_ram_8x8_inst_7_dataout5;
wire w_level6_ram_8x8_inst_7_dataout6;
wire w_level6_ram_8x8_inst_7_dataout7;
// IC instance: BANK 7 (level6_ram_8x8)
wire w_level6_ram_8x8_inst_8_dataout0;
wire w_level6_ram_8x8_inst_8_dataout1;
wire w_level6_ram_8x8_inst_8_dataout2;
wire w_level6_ram_8x8_inst_8_dataout3;
wire w_level6_ram_8x8_inst_8_dataout4;
wire w_level6_ram_8x8_inst_8_dataout5;
wire w_level6_ram_8x8_inst_8_dataout6;
wire w_level6_ram_8x8_inst_8_dataout7;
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
wire aux_node_111;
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
// IC instance: WHICH BANK (level2_decoder_3to8)
wire w_level2_decoder_3to8_inst_126_out0;
wire w_level2_decoder_3to8_inst_126_out1;
wire w_level2_decoder_3to8_inst_126_out2;
wire w_level2_decoder_3to8_inst_126_out3;
wire w_level2_decoder_3to8_inst_126_out4;
wire w_level2_decoder_3to8_inst_126_out5;
wire w_level2_decoder_3to8_inst_126_out6;
wire w_level2_decoder_3to8_inst_126_out7;
wire aux_node_127;
wire aux_node_128;
wire aux_node_129;
wire aux_node_130;
wire aux_node_131;
wire aux_node_132;
wire aux_node_133;
wire aux_node_134;
wire aux_node_135;
wire aux_node_136;
wire aux_node_137;
wire aux_node_138;
wire aux_node_139;
wire aux_node_140;
wire aux_node_141;
wire aux_node_142;
wire aux_node_143;
wire aux_node_144;
wire aux_node_145;
wire aux_node_146;
wire aux_node_147;
wire aux_node_148;
wire aux_node_149;
wire aux_node_150;
wire aux_node_151;
wire aux_node_152;
wire aux_node_153;
wire aux_node_154;
wire aux_node_155;
wire aux_node_156;
wire aux_node_157;
wire aux_node_158;
wire aux_node_159;
wire aux_node_160;
wire aux_node_161;
wire aux_node_162;
wire aux_node_163;
wire aux_node_164;
wire aux_node_165;
wire aux_node_166;
reg aux_mux_167 = 1'b0;
reg aux_mux_168 = 1'b0;
reg aux_mux_169 = 1'b0;
reg aux_mux_170 = 1'b0;
reg aux_mux_171 = 1'b0;
reg aux_mux_172 = 1'b0;
reg aux_mux_173 = 1'b0;
reg aux_mux_174 = 1'b0;
wire aux_node_175;
wire aux_node_176;
wire aux_node_177;
wire aux_node_178;
wire aux_node_179;
wire aux_node_180;
wire aux_node_181;
wire aux_node_182;
wire aux_node_183;
wire aux_node_184;
wire aux_node_185;
wire aux_node_186;
wire aux_node_187;
wire aux_node_188;
wire aux_node_189;
wire aux_node_190;
wire aux_node_191;
wire aux_node_192;
wire aux_node_193;
wire aux_node_194;
wire aux_node_195;
wire aux_node_196;
wire aux_node_197;
wire aux_node_198;
wire aux_node_199;
wire aux_node_200;
wire aux_node_201;
wire aux_node_202;
wire aux_node_203;
wire aux_node_204;
wire aux_node_205;
wire aux_node_206;
wire aux_node_207;
wire aux_node_208;
wire aux_node_209;
wire aux_node_210;
wire aux_node_211;
wire aux_node_212;
wire aux_node_213;
wire aux_node_214;
wire aux_node_215;
wire aux_node_216;
wire aux_node_217;
wire aux_node_218;
wire aux_node_219;
wire aux_node_220;
wire aux_node_221;
wire aux_node_222;
wire aux_node_223;
wire aux_node_224;
wire aux_node_225;

// Internal logic
level6_ram_8x8 level6_ram_8x8_inst_1 (
    .address0(aux_node_17),
    .address1(aux_node_26),
    .address2(aux_node_35),
    .datain0(aux_node_44),
    .datain1(aux_node_53),
    .datain2(aux_node_62),
    .datain3(aux_node_71),
    .datain4(aux_node_80),
    .datain5(aux_node_89),
    .datain6(aux_node_98),
    .datain7(aux_node_107),
    .writeenable(aux_node_138),
    .clock(aux_node_116),
    .reset(aux_node_125),
    .dataout0(w_level6_ram_8x8_inst_1_dataout0),
    .dataout1(w_level6_ram_8x8_inst_1_dataout1),
    .dataout2(w_level6_ram_8x8_inst_1_dataout2),
    .dataout3(w_level6_ram_8x8_inst_1_dataout3),
    .dataout4(w_level6_ram_8x8_inst_1_dataout4),
    .dataout5(w_level6_ram_8x8_inst_1_dataout5),
    .dataout6(w_level6_ram_8x8_inst_1_dataout6),
    .dataout7(w_level6_ram_8x8_inst_1_dataout7)
);
level6_ram_8x8 level6_ram_8x8_inst_2 (
    .address0(aux_node_16),
    .address1(aux_node_25),
    .address2(aux_node_34),
    .datain0(aux_node_43),
    .datain1(aux_node_52),
    .datain2(aux_node_61),
    .datain3(aux_node_70),
    .datain4(aux_node_79),
    .datain5(aux_node_88),
    .datain6(aux_node_97),
    .datain7(aux_node_106),
    .writeenable(aux_node_142),
    .clock(aux_node_115),
    .reset(aux_node_124),
    .dataout0(w_level6_ram_8x8_inst_2_dataout0),
    .dataout1(w_level6_ram_8x8_inst_2_dataout1),
    .dataout2(w_level6_ram_8x8_inst_2_dataout2),
    .dataout3(w_level6_ram_8x8_inst_2_dataout3),
    .dataout4(w_level6_ram_8x8_inst_2_dataout4),
    .dataout5(w_level6_ram_8x8_inst_2_dataout5),
    .dataout6(w_level6_ram_8x8_inst_2_dataout6),
    .dataout7(w_level6_ram_8x8_inst_2_dataout7)
);
level6_ram_8x8 level6_ram_8x8_inst_3 (
    .address0(aux_node_15),
    .address1(aux_node_24),
    .address2(aux_node_33),
    .datain0(aux_node_42),
    .datain1(aux_node_51),
    .datain2(aux_node_60),
    .datain3(aux_node_69),
    .datain4(aux_node_78),
    .datain5(aux_node_87),
    .datain6(aux_node_96),
    .datain7(aux_node_105),
    .writeenable(aux_node_146),
    .clock(aux_node_114),
    .reset(aux_node_123),
    .dataout0(w_level6_ram_8x8_inst_3_dataout0),
    .dataout1(w_level6_ram_8x8_inst_3_dataout1),
    .dataout2(w_level6_ram_8x8_inst_3_dataout2),
    .dataout3(w_level6_ram_8x8_inst_3_dataout3),
    .dataout4(w_level6_ram_8x8_inst_3_dataout4),
    .dataout5(w_level6_ram_8x8_inst_3_dataout5),
    .dataout6(w_level6_ram_8x8_inst_3_dataout6),
    .dataout7(w_level6_ram_8x8_inst_3_dataout7)
);
level6_ram_8x8 level6_ram_8x8_inst_4 (
    .address0(aux_node_14),
    .address1(aux_node_23),
    .address2(aux_node_32),
    .datain0(aux_node_41),
    .datain1(aux_node_50),
    .datain2(aux_node_59),
    .datain3(aux_node_68),
    .datain4(aux_node_77),
    .datain5(aux_node_86),
    .datain6(aux_node_95),
    .datain7(aux_node_104),
    .writeenable(aux_node_150),
    .clock(aux_node_113),
    .reset(aux_node_122),
    .dataout0(w_level6_ram_8x8_inst_4_dataout0),
    .dataout1(w_level6_ram_8x8_inst_4_dataout1),
    .dataout2(w_level6_ram_8x8_inst_4_dataout2),
    .dataout3(w_level6_ram_8x8_inst_4_dataout3),
    .dataout4(w_level6_ram_8x8_inst_4_dataout4),
    .dataout5(w_level6_ram_8x8_inst_4_dataout5),
    .dataout6(w_level6_ram_8x8_inst_4_dataout6),
    .dataout7(w_level6_ram_8x8_inst_4_dataout7)
);
level6_ram_8x8 level6_ram_8x8_inst_5 (
    .address0(aux_node_13),
    .address1(aux_node_22),
    .address2(aux_node_31),
    .datain0(aux_node_40),
    .datain1(aux_node_49),
    .datain2(aux_node_58),
    .datain3(aux_node_67),
    .datain4(aux_node_76),
    .datain5(aux_node_85),
    .datain6(aux_node_94),
    .datain7(aux_node_103),
    .writeenable(aux_node_154),
    .clock(aux_node_112),
    .reset(aux_node_121),
    .dataout0(w_level6_ram_8x8_inst_5_dataout0),
    .dataout1(w_level6_ram_8x8_inst_5_dataout1),
    .dataout2(w_level6_ram_8x8_inst_5_dataout2),
    .dataout3(w_level6_ram_8x8_inst_5_dataout3),
    .dataout4(w_level6_ram_8x8_inst_5_dataout4),
    .dataout5(w_level6_ram_8x8_inst_5_dataout5),
    .dataout6(w_level6_ram_8x8_inst_5_dataout6),
    .dataout7(w_level6_ram_8x8_inst_5_dataout7)
);
level6_ram_8x8 level6_ram_8x8_inst_6 (
    .address0(aux_node_12),
    .address1(aux_node_21),
    .address2(aux_node_30),
    .datain0(aux_node_39),
    .datain1(aux_node_48),
    .datain2(aux_node_57),
    .datain3(aux_node_66),
    .datain4(aux_node_75),
    .datain5(aux_node_84),
    .datain6(aux_node_93),
    .datain7(aux_node_102),
    .writeenable(aux_node_158),
    .clock(aux_node_111),
    .reset(aux_node_120),
    .dataout0(w_level6_ram_8x8_inst_6_dataout0),
    .dataout1(w_level6_ram_8x8_inst_6_dataout1),
    .dataout2(w_level6_ram_8x8_inst_6_dataout2),
    .dataout3(w_level6_ram_8x8_inst_6_dataout3),
    .dataout4(w_level6_ram_8x8_inst_6_dataout4),
    .dataout5(w_level6_ram_8x8_inst_6_dataout5),
    .dataout6(w_level6_ram_8x8_inst_6_dataout6),
    .dataout7(w_level6_ram_8x8_inst_6_dataout7)
);
level6_ram_8x8 level6_ram_8x8_inst_7 (
    .address0(aux_node_11),
    .address1(aux_node_20),
    .address2(aux_node_29),
    .datain0(aux_node_38),
    .datain1(aux_node_47),
    .datain2(aux_node_56),
    .datain3(aux_node_65),
    .datain4(aux_node_74),
    .datain5(aux_node_83),
    .datain6(aux_node_92),
    .datain7(aux_node_101),
    .writeenable(aux_node_162),
    .clock(aux_node_110),
    .reset(aux_node_119),
    .dataout0(w_level6_ram_8x8_inst_7_dataout0),
    .dataout1(w_level6_ram_8x8_inst_7_dataout1),
    .dataout2(w_level6_ram_8x8_inst_7_dataout2),
    .dataout3(w_level6_ram_8x8_inst_7_dataout3),
    .dataout4(w_level6_ram_8x8_inst_7_dataout4),
    .dataout5(w_level6_ram_8x8_inst_7_dataout5),
    .dataout6(w_level6_ram_8x8_inst_7_dataout6),
    .dataout7(w_level6_ram_8x8_inst_7_dataout7)
);
level6_ram_8x8 level6_ram_8x8_inst_8 (
    .address0(aux_node_10),
    .address1(aux_node_19),
    .address2(aux_node_28),
    .datain0(aux_node_37),
    .datain1(aux_node_46),
    .datain2(aux_node_55),
    .datain3(aux_node_64),
    .datain4(aux_node_73),
    .datain5(aux_node_82),
    .datain6(aux_node_91),
    .datain7(aux_node_100),
    .writeenable(aux_node_166),
    .clock(aux_node_109),
    .reset(aux_node_118),
    .dataout0(w_level6_ram_8x8_inst_8_dataout0),
    .dataout1(w_level6_ram_8x8_inst_8_dataout1),
    .dataout2(w_level6_ram_8x8_inst_8_dataout2),
    .dataout3(w_level6_ram_8x8_inst_8_dataout3),
    .dataout4(w_level6_ram_8x8_inst_8_dataout4),
    .dataout5(w_level6_ram_8x8_inst_8_dataout5),
    .dataout6(w_level6_ram_8x8_inst_8_dataout6),
    .dataout7(w_level6_ram_8x8_inst_8_dataout7)
);
assign aux_node_9 = address0;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = address1;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = address2;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = datain0;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = datain1;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = datain2;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = datain3;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = aux_node_66;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = aux_node_68;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = aux_node_70;
assign aux_node_72 = datain4;
assign aux_node_73 = aux_node_72;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = aux_node_77;
assign aux_node_79 = aux_node_78;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = datain5;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = aux_node_82;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = aux_node_84;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = aux_node_86;
assign aux_node_88 = aux_node_87;
assign aux_node_89 = aux_node_88;
assign aux_node_90 = datain6;
assign aux_node_91 = aux_node_90;
assign aux_node_92 = aux_node_91;
assign aux_node_93 = aux_node_92;
assign aux_node_94 = aux_node_93;
assign aux_node_95 = aux_node_94;
assign aux_node_96 = aux_node_95;
assign aux_node_97 = aux_node_96;
assign aux_node_98 = aux_node_97;
assign aux_node_99 = datain7;
assign aux_node_100 = aux_node_99;
assign aux_node_101 = aux_node_100;
assign aux_node_102 = aux_node_101;
assign aux_node_103 = aux_node_102;
assign aux_node_104 = aux_node_103;
assign aux_node_105 = aux_node_104;
assign aux_node_106 = aux_node_105;
assign aux_node_107 = aux_node_106;
assign aux_node_108 = clock;
assign aux_node_109 = aux_node_108;
assign aux_node_110 = aux_node_109;
assign aux_node_111 = aux_node_110;
assign aux_node_112 = aux_node_111;
assign aux_node_113 = aux_node_112;
assign aux_node_114 = aux_node_113;
assign aux_node_115 = aux_node_114;
assign aux_node_116 = aux_node_115;
assign aux_node_117 = reset;
assign aux_node_118 = aux_node_117;
assign aux_node_119 = aux_node_118;
assign aux_node_120 = aux_node_119;
assign aux_node_121 = aux_node_120;
assign aux_node_122 = aux_node_121;
assign aux_node_123 = aux_node_122;
assign aux_node_124 = aux_node_123;
assign aux_node_125 = aux_node_124;
level2_decoder_3to8 level2_decoder_3to8_inst_126 (
    .addr0(aux_node_128),
    .addr1(aux_node_130),
    .addr2(aux_node_132),
    .enable(aux_node_134),
    .out0(w_level2_decoder_3to8_inst_126_out0),
    .out1(w_level2_decoder_3to8_inst_126_out1),
    .out2(w_level2_decoder_3to8_inst_126_out2),
    .out3(w_level2_decoder_3to8_inst_126_out3),
    .out4(w_level2_decoder_3to8_inst_126_out4),
    .out5(w_level2_decoder_3to8_inst_126_out5),
    .out6(w_level2_decoder_3to8_inst_126_out6),
    .out7(w_level2_decoder_3to8_inst_126_out7)
);
assign aux_node_127 = address3;
assign aux_node_128 = aux_node_127;
assign aux_node_129 = address4;
assign aux_node_130 = aux_node_129;
assign aux_node_131 = address5;
assign aux_node_132 = aux_node_131;
assign aux_node_133 = writeenable;
assign aux_node_134 = aux_node_133;
assign aux_node_135 = w_level2_decoder_3to8_inst_126_out0;
assign aux_node_136 = aux_node_135;
assign aux_node_137 = aux_node_136;
assign aux_node_138 = aux_node_137;
assign aux_node_139 = w_level2_decoder_3to8_inst_126_out1;
assign aux_node_140 = aux_node_139;
assign aux_node_141 = aux_node_140;
assign aux_node_142 = aux_node_141;
assign aux_node_143 = w_level2_decoder_3to8_inst_126_out2;
assign aux_node_144 = aux_node_143;
assign aux_node_145 = aux_node_144;
assign aux_node_146 = aux_node_145;
assign aux_node_147 = w_level2_decoder_3to8_inst_126_out3;
assign aux_node_148 = aux_node_147;
assign aux_node_149 = aux_node_148;
assign aux_node_150 = aux_node_149;
assign aux_node_151 = w_level2_decoder_3to8_inst_126_out4;
assign aux_node_152 = aux_node_151;
assign aux_node_153 = aux_node_152;
assign aux_node_154 = aux_node_153;
assign aux_node_155 = w_level2_decoder_3to8_inst_126_out5;
assign aux_node_156 = aux_node_155;
assign aux_node_157 = aux_node_156;
assign aux_node_158 = aux_node_157;
assign aux_node_159 = w_level2_decoder_3to8_inst_126_out6;
assign aux_node_160 = aux_node_159;
assign aux_node_161 = aux_node_160;
assign aux_node_162 = aux_node_161;
assign aux_node_163 = w_level2_decoder_3to8_inst_126_out7;
assign aux_node_164 = aux_node_163;
assign aux_node_165 = aux_node_164;
assign aux_node_166 = aux_node_165;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_225, aux_node_208, aux_node_191})
            3'd0: aux_mux_167 = w_level6_ram_8x8_inst_1_dataout0;
            3'd1: aux_mux_167 = w_level6_ram_8x8_inst_2_dataout0;
            3'd2: aux_mux_167 = w_level6_ram_8x8_inst_3_dataout0;
            3'd3: aux_mux_167 = w_level6_ram_8x8_inst_4_dataout0;
            3'd4: aux_mux_167 = w_level6_ram_8x8_inst_5_dataout0;
            3'd5: aux_mux_167 = w_level6_ram_8x8_inst_6_dataout0;
            3'd6: aux_mux_167 = w_level6_ram_8x8_inst_7_dataout0;
            3'd7: aux_mux_167 = w_level6_ram_8x8_inst_8_dataout0;
            default: aux_mux_167 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_223, aux_node_206, aux_node_189})
            3'd0: aux_mux_168 = w_level6_ram_8x8_inst_1_dataout1;
            3'd1: aux_mux_168 = w_level6_ram_8x8_inst_2_dataout1;
            3'd2: aux_mux_168 = w_level6_ram_8x8_inst_3_dataout1;
            3'd3: aux_mux_168 = w_level6_ram_8x8_inst_4_dataout1;
            3'd4: aux_mux_168 = w_level6_ram_8x8_inst_5_dataout1;
            3'd5: aux_mux_168 = w_level6_ram_8x8_inst_6_dataout1;
            3'd6: aux_mux_168 = w_level6_ram_8x8_inst_7_dataout1;
            3'd7: aux_mux_168 = w_level6_ram_8x8_inst_8_dataout1;
            default: aux_mux_168 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_221, aux_node_204, aux_node_187})
            3'd0: aux_mux_169 = w_level6_ram_8x8_inst_1_dataout2;
            3'd1: aux_mux_169 = w_level6_ram_8x8_inst_2_dataout2;
            3'd2: aux_mux_169 = w_level6_ram_8x8_inst_3_dataout2;
            3'd3: aux_mux_169 = w_level6_ram_8x8_inst_4_dataout2;
            3'd4: aux_mux_169 = w_level6_ram_8x8_inst_5_dataout2;
            3'd5: aux_mux_169 = w_level6_ram_8x8_inst_6_dataout2;
            3'd6: aux_mux_169 = w_level6_ram_8x8_inst_7_dataout2;
            3'd7: aux_mux_169 = w_level6_ram_8x8_inst_8_dataout2;
            default: aux_mux_169 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_219, aux_node_202, aux_node_185})
            3'd0: aux_mux_170 = w_level6_ram_8x8_inst_1_dataout3;
            3'd1: aux_mux_170 = w_level6_ram_8x8_inst_2_dataout3;
            3'd2: aux_mux_170 = w_level6_ram_8x8_inst_3_dataout3;
            3'd3: aux_mux_170 = w_level6_ram_8x8_inst_4_dataout3;
            3'd4: aux_mux_170 = w_level6_ram_8x8_inst_5_dataout3;
            3'd5: aux_mux_170 = w_level6_ram_8x8_inst_6_dataout3;
            3'd6: aux_mux_170 = w_level6_ram_8x8_inst_7_dataout3;
            3'd7: aux_mux_170 = w_level6_ram_8x8_inst_8_dataout3;
            default: aux_mux_170 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_217, aux_node_200, aux_node_183})
            3'd0: aux_mux_171 = w_level6_ram_8x8_inst_1_dataout4;
            3'd1: aux_mux_171 = w_level6_ram_8x8_inst_2_dataout4;
            3'd2: aux_mux_171 = w_level6_ram_8x8_inst_3_dataout4;
            3'd3: aux_mux_171 = w_level6_ram_8x8_inst_4_dataout4;
            3'd4: aux_mux_171 = w_level6_ram_8x8_inst_5_dataout4;
            3'd5: aux_mux_171 = w_level6_ram_8x8_inst_6_dataout4;
            3'd6: aux_mux_171 = w_level6_ram_8x8_inst_7_dataout4;
            3'd7: aux_mux_171 = w_level6_ram_8x8_inst_8_dataout4;
            default: aux_mux_171 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_215, aux_node_198, aux_node_181})
            3'd0: aux_mux_172 = w_level6_ram_8x8_inst_1_dataout5;
            3'd1: aux_mux_172 = w_level6_ram_8x8_inst_2_dataout5;
            3'd2: aux_mux_172 = w_level6_ram_8x8_inst_3_dataout5;
            3'd3: aux_mux_172 = w_level6_ram_8x8_inst_4_dataout5;
            3'd4: aux_mux_172 = w_level6_ram_8x8_inst_5_dataout5;
            3'd5: aux_mux_172 = w_level6_ram_8x8_inst_6_dataout5;
            3'd6: aux_mux_172 = w_level6_ram_8x8_inst_7_dataout5;
            3'd7: aux_mux_172 = w_level6_ram_8x8_inst_8_dataout5;
            default: aux_mux_172 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_213, aux_node_196, aux_node_179})
            3'd0: aux_mux_173 = w_level6_ram_8x8_inst_1_dataout6;
            3'd1: aux_mux_173 = w_level6_ram_8x8_inst_2_dataout6;
            3'd2: aux_mux_173 = w_level6_ram_8x8_inst_3_dataout6;
            3'd3: aux_mux_173 = w_level6_ram_8x8_inst_4_dataout6;
            3'd4: aux_mux_173 = w_level6_ram_8x8_inst_5_dataout6;
            3'd5: aux_mux_173 = w_level6_ram_8x8_inst_6_dataout6;
            3'd6: aux_mux_173 = w_level6_ram_8x8_inst_7_dataout6;
            3'd7: aux_mux_173 = w_level6_ram_8x8_inst_8_dataout6;
            default: aux_mux_173 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_211, aux_node_194, aux_node_177})
            3'd0: aux_mux_174 = w_level6_ram_8x8_inst_1_dataout7;
            3'd1: aux_mux_174 = w_level6_ram_8x8_inst_2_dataout7;
            3'd2: aux_mux_174 = w_level6_ram_8x8_inst_3_dataout7;
            3'd3: aux_mux_174 = w_level6_ram_8x8_inst_4_dataout7;
            3'd4: aux_mux_174 = w_level6_ram_8x8_inst_5_dataout7;
            3'd5: aux_mux_174 = w_level6_ram_8x8_inst_6_dataout7;
            3'd6: aux_mux_174 = w_level6_ram_8x8_inst_7_dataout7;
            3'd7: aux_mux_174 = w_level6_ram_8x8_inst_8_dataout7;
            default: aux_mux_174 = 1'b0;
        endcase
    end
    //End of Multiplexer
assign aux_node_175 = aux_node_127;
assign aux_node_176 = aux_node_175;
assign aux_node_177 = aux_node_176;
assign aux_node_178 = aux_node_176;
assign aux_node_179 = aux_node_178;
assign aux_node_180 = aux_node_178;
assign aux_node_181 = aux_node_180;
assign aux_node_182 = aux_node_180;
assign aux_node_183 = aux_node_182;
assign aux_node_184 = aux_node_182;
assign aux_node_185 = aux_node_184;
assign aux_node_186 = aux_node_184;
assign aux_node_187 = aux_node_186;
assign aux_node_188 = aux_node_186;
assign aux_node_189 = aux_node_188;
assign aux_node_190 = aux_node_188;
assign aux_node_191 = aux_node_190;
assign aux_node_192 = aux_node_129;
assign aux_node_193 = aux_node_192;
assign aux_node_194 = aux_node_193;
assign aux_node_195 = aux_node_193;
assign aux_node_196 = aux_node_195;
assign aux_node_197 = aux_node_195;
assign aux_node_198 = aux_node_197;
assign aux_node_199 = aux_node_197;
assign aux_node_200 = aux_node_199;
assign aux_node_201 = aux_node_199;
assign aux_node_202 = aux_node_201;
assign aux_node_203 = aux_node_201;
assign aux_node_204 = aux_node_203;
assign aux_node_205 = aux_node_203;
assign aux_node_206 = aux_node_205;
assign aux_node_207 = aux_node_205;
assign aux_node_208 = aux_node_207;
assign aux_node_209 = aux_node_131;
assign aux_node_210 = aux_node_209;
assign aux_node_211 = aux_node_210;
assign aux_node_212 = aux_node_210;
assign aux_node_213 = aux_node_212;
assign aux_node_214 = aux_node_212;
assign aux_node_215 = aux_node_214;
assign aux_node_216 = aux_node_214;
assign aux_node_217 = aux_node_216;
assign aux_node_218 = aux_node_216;
assign aux_node_219 = aux_node_218;
assign aux_node_220 = aux_node_218;
assign aux_node_221 = aux_node_220;
assign aux_node_222 = aux_node_220;
assign aux_node_223 = aux_node_222;
assign aux_node_224 = aux_node_222;
assign aux_node_225 = aux_node_224;

assign dataout0 = aux_mux_167;
assign dataout1 = aux_mux_168;
assign dataout2 = aux_mux_169;
assign dataout3 = aux_mux_170;
assign dataout4 = aux_mux_171;
assign dataout5 = aux_mux_172;
assign dataout6 = aux_mux_173;
assign dataout7 = aux_mux_174;
endmodule

// Module for PROGRAM COUNTER (generated from level7_cpu_program_counter_8bit.panda)
module level7_cpu_program_counter_8bit (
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

// Module for PROGRAM 0 TO 7 (generated from level7_instruction_memory_interface.panda)
module level7_instruction_memory_interface (
    input address0,
    input address1,
    input address2,
    input address3,
    input address4,
    input address5,
    input address6,
    input address7,
    input datain0,
    input datain1,
    input datain2,
    input datain3,
    input datain4,
    input datain5,
    input datain6,
    input datain7,
    input writeenable,
    input clock,
    output instruction0,
    output instruction1,
    output instruction2,
    output instruction3,
    output instruction4,
    output instruction5,
    output instruction6,
    output instruction7
);

// IC instance: PROGRAM (level6_ram_64x8)
wire w_level6_ram_64x8_inst_1_dataout0;
wire w_level6_ram_64x8_inst_1_dataout1;
wire w_level6_ram_64x8_inst_1_dataout2;
wire w_level6_ram_64x8_inst_1_dataout3;
wire w_level6_ram_64x8_inst_1_dataout4;
wire w_level6_ram_64x8_inst_1_dataout5;
wire w_level6_ram_64x8_inst_1_dataout6;
wire w_level6_ram_64x8_inst_1_dataout7;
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
wire aux_node_26;
wire aux_node_27;
wire aux_node_28;
wire aux_node_29;
wire aux_node_30;
wire aux_node_31;
wire aux_node_32;
wire aux_node_33;

// Internal logic
level6_ram_64x8 level6_ram_64x8_inst_1 (
    .address0(aux_node_3),
    .address1(aux_node_5),
    .address2(aux_node_7),
    .address3(aux_node_9),
    .address4(aux_node_11),
    .address5(aux_node_13),
    .datain0(aux_node_15),
    .datain1(aux_node_17),
    .datain2(aux_node_19),
    .datain3(aux_node_21),
    .datain4(aux_node_23),
    .datain5(aux_node_25),
    .datain6(aux_node_27),
    .datain7(aux_node_29),
    .writeenable(aux_node_31),
    .clock(aux_node_33),
    .reset(1'b0),
    .dataout0(w_level6_ram_64x8_inst_1_dataout0),
    .dataout1(w_level6_ram_64x8_inst_1_dataout1),
    .dataout2(w_level6_ram_64x8_inst_1_dataout2),
    .dataout3(w_level6_ram_64x8_inst_1_dataout3),
    .dataout4(w_level6_ram_64x8_inst_1_dataout4),
    .dataout5(w_level6_ram_64x8_inst_1_dataout5),
    .dataout6(w_level6_ram_64x8_inst_1_dataout6),
    .dataout7(w_level6_ram_64x8_inst_1_dataout7)
);
assign aux_node_2 = address0;
assign aux_node_3 = aux_node_2;
assign aux_node_4 = address1;
assign aux_node_5 = aux_node_4;
assign aux_node_6 = address2;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = address3;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = address4;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = address5;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = datain0;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = datain1;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = datain2;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = datain3;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = datain4;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = datain5;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = datain6;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = datain7;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = writeenable;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = clock;
assign aux_node_33 = aux_node_32;

assign instruction0 = w_level6_ram_64x8_inst_1_dataout0;
assign instruction1 = w_level6_ram_64x8_inst_1_dataout1;
assign instruction2 = w_level6_ram_64x8_inst_1_dataout2;
assign instruction3 = w_level6_ram_64x8_inst_1_dataout3;
assign instruction4 = w_level6_ram_64x8_inst_1_dataout4;
assign instruction5 = w_level6_ram_64x8_inst_1_dataout5;
assign instruction6 = w_level6_ram_64x8_inst_1_dataout6;
assign instruction7 = w_level6_ram_64x8_inst_1_dataout7;
endmodule

// Module for LEVEL9_FETCH_STAGE_16BIT (generated from level9_fetch_stage_16bit.panda)
module level9_fetch_stage_16bit_ic (
    input clock,
    input reset,
    input pcloadvalue0,
    input pcloadvalue1,
    input pcloadvalue2,
    input pcloadvalue3,
    input pcloadvalue4,
    input pcloadvalue5,
    input pcloadvalue6,
    input pcloadvalue7,
    input pcload,
    input pcinc,
    input instrload,
    input progaddr0,
    input progaddr1,
    input progaddr2,
    input progaddr3,
    input progaddr4,
    input progaddr5,
    input progaddr6,
    input progaddr7,
    input progdata0,
    input progdata1,
    input progdata2,
    input progdata3,
    input progdata4,
    input progdata5,
    input progdata6,
    input progdata7,
    input progdata8,
    input progdata9,
    input progdata10,
    input progdata11,
    input progdata12,
    input progdata13,
    input progdata14,
    input progdata15,
    input progwrite,
    output pc0,
    output pc1,
    output pc2,
    output pc3,
    output pc4,
    output pc5,
    output pc6,
    output pc7,
    output rawinstr0,
    output rawinstr1,
    output rawinstr2,
    output rawinstr3,
    output rawinstr4,
    output rawinstr5,
    output rawinstr6,
    output rawinstr7,
    output rawinstr8,
    output rawinstr9,
    output rawinstr10,
    output rawinstr11,
    output rawinstr12,
    output rawinstr13,
    output rawinstr14,
    output rawinstr15,
    output instruction0,
    output instruction1,
    output instruction2,
    output instruction3,
    output instruction4,
    output instruction5,
    output instruction6,
    output instruction7,
    output instruction8,
    output instruction9,
    output instruction10,
    output instruction11,
    output instruction12,
    output instruction13,
    output instruction14,
    output instruction15,
    output opcode0,
    output opcode1,
    output opcode2,
    output opcode3,
    output opcode4,
    output destreg0,
    output destreg1,
    output destreg2,
    output destreg3,
    output destreg4,
    output srcbits0,
    output srcbits1,
    output srcbits2,
    output srcbits3,
    output srcbits4,
    output srcbits5
);

// IC instance: PROGRAM COUNTER (level7_cpu_program_counter_8bit)
wire w_level7_cpu_program_counter_8bit_inst_1_pc0;
wire w_level7_cpu_program_counter_8bit_inst_1_pc1;
wire w_level7_cpu_program_counter_8bit_inst_1_pc2;
wire w_level7_cpu_program_counter_8bit_inst_1_pc3;
wire w_level7_cpu_program_counter_8bit_inst_1_pc4;
wire w_level7_cpu_program_counter_8bit_inst_1_pc5;
wire w_level7_cpu_program_counter_8bit_inst_1_pc6;
wire w_level7_cpu_program_counter_8bit_inst_1_pc7;
// IC instance: PC OR PROGADDR (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_2_out0;
wire w_level4_bus_mux_8bit_inst_2_out1;
wire w_level4_bus_mux_8bit_inst_2_out2;
wire w_level4_bus_mux_8bit_inst_2_out3;
wire w_level4_bus_mux_8bit_inst_2_out4;
wire w_level4_bus_mux_8bit_inst_2_out5;
wire w_level4_bus_mux_8bit_inst_2_out6;
wire w_level4_bus_mux_8bit_inst_2_out7;
// IC instance: PROGRAM 0 TO 7 (level7_instruction_memory_interface)
wire w_level7_instruction_memory_interface_inst_3_instruction0;
wire w_level7_instruction_memory_interface_inst_3_instruction1;
wire w_level7_instruction_memory_interface_inst_3_instruction2;
wire w_level7_instruction_memory_interface_inst_3_instruction3;
wire w_level7_instruction_memory_interface_inst_3_instruction4;
wire w_level7_instruction_memory_interface_inst_3_instruction5;
wire w_level7_instruction_memory_interface_inst_3_instruction6;
wire w_level7_instruction_memory_interface_inst_3_instruction7;
// IC instance: INSTRUCTION 0 TO 7 (level6_register_8bit)
wire w_level6_register_8bit_inst_4_q0;
wire w_level6_register_8bit_inst_4_q1;
wire w_level6_register_8bit_inst_4_q2;
wire w_level6_register_8bit_inst_4_q3;
wire w_level6_register_8bit_inst_4_q4;
wire w_level6_register_8bit_inst_4_q5;
wire w_level6_register_8bit_inst_4_q6;
wire w_level6_register_8bit_inst_4_q7;
// IC instance: PROGRAM 8 TO 15 (level7_instruction_memory_interface)
wire w_level7_instruction_memory_interface_inst_5_instruction0;
wire w_level7_instruction_memory_interface_inst_5_instruction1;
wire w_level7_instruction_memory_interface_inst_5_instruction2;
wire w_level7_instruction_memory_interface_inst_5_instruction3;
wire w_level7_instruction_memory_interface_inst_5_instruction4;
wire w_level7_instruction_memory_interface_inst_5_instruction5;
wire w_level7_instruction_memory_interface_inst_5_instruction6;
wire w_level7_instruction_memory_interface_inst_5_instruction7;
// IC instance: INSTRUCTION 8 TO 15 (level6_register_8bit)
wire w_level6_register_8bit_inst_6_q0;
wire w_level6_register_8bit_inst_6_q1;
wire w_level6_register_8bit_inst_6_q2;
wire w_level6_register_8bit_inst_6_q3;
wire w_level6_register_8bit_inst_6_q4;
wire w_level6_register_8bit_inst_6_q5;
wire w_level6_register_8bit_inst_6_q6;
wire w_level6_register_8bit_inst_6_q7;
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
wire aux_node_111;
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
wire aux_node_129;
wire aux_node_130;
wire aux_node_131;
wire aux_node_132;
wire aux_node_133;
wire aux_node_134;
wire aux_node_135;
wire aux_node_136;
wire aux_node_137;
wire aux_node_138;
wire aux_node_139;
wire aux_node_140;
wire aux_node_141;
wire aux_node_142;
wire aux_node_143;
wire aux_node_144;
wire aux_node_145;
wire aux_node_146;
wire aux_node_147;
wire aux_node_148;
wire aux_node_149;
wire aux_node_150;
wire aux_node_151;
wire aux_node_152;
wire aux_node_153;
wire aux_node_154;
wire aux_node_155;
wire aux_node_156;
wire aux_node_157;
wire aux_node_158;
wire aux_node_159;
wire aux_node_160;
wire aux_node_161;
wire aux_node_162;
wire aux_node_163;
wire aux_node_164;
wire aux_node_165;
wire aux_node_166;
wire aux_node_167;
wire aux_node_168;
wire aux_node_169;
wire aux_node_170;
wire aux_node_171;
wire aux_node_172;
wire aux_node_173;
wire aux_node_174;
wire aux_node_175;
wire aux_node_176;
wire aux_node_177;
wire aux_node_178;
wire aux_node_179;
wire aux_node_180;
wire aux_node_181;
wire aux_node_182;
wire aux_node_183;
wire aux_node_184;
wire aux_node_185;
wire aux_node_186;
wire aux_node_187;
wire aux_node_188;
wire aux_node_189;
wire aux_node_190;
wire aux_node_191;
wire aux_node_192;
wire aux_node_193;
wire aux_node_194;
wire aux_node_195;
wire aux_node_196;
wire aux_node_197;
wire aux_node_198;
wire aux_node_199;
wire aux_node_200;
wire aux_node_201;
wire aux_node_202;
wire aux_node_203;
wire aux_node_204;
wire aux_node_205;
wire aux_node_206;
wire aux_node_207;

// Internal logic
level7_cpu_program_counter_8bit level7_cpu_program_counter_8bit_inst_1 (
    .loadvalue0(aux_node_8),
    .loadvalue1(aux_node_16),
    .loadvalue2(aux_node_24),
    .loadvalue3(aux_node_32),
    .loadvalue4(aux_node_40),
    .loadvalue5(aux_node_48),
    .loadvalue6(aux_node_56),
    .loadvalue7(aux_node_64),
    .load(aux_node_184),
    .inc(aux_node_186),
    .reset(aux_node_188),
    .clock(aux_node_190),
    .pc0(w_level7_cpu_program_counter_8bit_inst_1_pc0),
    .pc1(w_level7_cpu_program_counter_8bit_inst_1_pc1),
    .pc2(w_level7_cpu_program_counter_8bit_inst_1_pc2),
    .pc3(w_level7_cpu_program_counter_8bit_inst_1_pc3),
    .pc4(w_level7_cpu_program_counter_8bit_inst_1_pc4),
    .pc5(w_level7_cpu_program_counter_8bit_inst_1_pc5),
    .pc6(w_level7_cpu_program_counter_8bit_inst_1_pc6),
    .pc7(w_level7_cpu_program_counter_8bit_inst_1_pc7)
);
level4_bus_mux_8bit level4_bus_mux_8bit_inst_2 (
    .in00(aux_node_9),
    .in01(aux_node_17),
    .in02(aux_node_25),
    .in03(aux_node_33),
    .in04(aux_node_41),
    .in05(aux_node_49),
    .in06(aux_node_57),
    .in07(aux_node_65),
    .in10(aux_node_12),
    .in11(aux_node_20),
    .in12(aux_node_28),
    .in13(aux_node_36),
    .in14(aux_node_44),
    .in15(aux_node_52),
    .in16(aux_node_60),
    .in17(aux_node_68),
    .sel(aux_node_192),
    .out0(w_level4_bus_mux_8bit_inst_2_out0),
    .out1(w_level4_bus_mux_8bit_inst_2_out1),
    .out2(w_level4_bus_mux_8bit_inst_2_out2),
    .out3(w_level4_bus_mux_8bit_inst_2_out3),
    .out4(w_level4_bus_mux_8bit_inst_2_out4),
    .out5(w_level4_bus_mux_8bit_inst_2_out5),
    .out6(w_level4_bus_mux_8bit_inst_2_out6),
    .out7(w_level4_bus_mux_8bit_inst_2_out7)
);
level7_instruction_memory_interface level7_instruction_memory_interface_inst_3 (
    .address0(aux_node_13),
    .address1(aux_node_21),
    .address2(aux_node_29),
    .address3(aux_node_37),
    .address4(aux_node_45),
    .address5(aux_node_53),
    .address6(aux_node_61),
    .address7(aux_node_69),
    .datain0(aux_node_72),
    .datain1(aux_node_79),
    .datain2(aux_node_86),
    .datain3(aux_node_93),
    .datain4(aux_node_100),
    .datain5(aux_node_107),
    .datain6(aux_node_114),
    .datain7(aux_node_121),
    .writeenable(aux_node_195),
    .clock(aux_node_198),
    .instruction0(w_level7_instruction_memory_interface_inst_3_instruction0),
    .instruction1(w_level7_instruction_memory_interface_inst_3_instruction1),
    .instruction2(w_level7_instruction_memory_interface_inst_3_instruction2),
    .instruction3(w_level7_instruction_memory_interface_inst_3_instruction3),
    .instruction4(w_level7_instruction_memory_interface_inst_3_instruction4),
    .instruction5(w_level7_instruction_memory_interface_inst_3_instruction5),
    .instruction6(w_level7_instruction_memory_interface_inst_3_instruction6),
    .instruction7(w_level7_instruction_memory_interface_inst_3_instruction7)
);
level6_register_8bit level6_register_8bit_inst_4 (
    .data0(aux_node_73),
    .data1(aux_node_80),
    .data2(aux_node_87),
    .data3(aux_node_94),
    .data4(aux_node_101),
    .data5(aux_node_108),
    .data6(aux_node_115),
    .data7(aux_node_122),
    .clock(aux_node_201),
    .writeenable(aux_node_204),
    .reset(aux_node_207),
    .q0(w_level6_register_8bit_inst_4_q0),
    .q1(w_level6_register_8bit_inst_4_q1),
    .q2(w_level6_register_8bit_inst_4_q2),
    .q3(w_level6_register_8bit_inst_4_q3),
    .q4(w_level6_register_8bit_inst_4_q4),
    .q5(w_level6_register_8bit_inst_4_q5),
    .q6(w_level6_register_8bit_inst_4_q6),
    .q7(w_level6_register_8bit_inst_4_q7)
);
level7_instruction_memory_interface level7_instruction_memory_interface_inst_5 (
    .address0(aux_node_14),
    .address1(aux_node_22),
    .address2(aux_node_30),
    .address3(aux_node_38),
    .address4(aux_node_46),
    .address5(aux_node_54),
    .address6(aux_node_62),
    .address7(aux_node_70),
    .datain0(aux_node_128),
    .datain1(aux_node_135),
    .datain2(aux_node_142),
    .datain3(aux_node_149),
    .datain4(aux_node_156),
    .datain5(aux_node_163),
    .datain6(aux_node_170),
    .datain7(aux_node_177),
    .writeenable(aux_node_194),
    .clock(aux_node_197),
    .instruction0(w_level7_instruction_memory_interface_inst_5_instruction0),
    .instruction1(w_level7_instruction_memory_interface_inst_5_instruction1),
    .instruction2(w_level7_instruction_memory_interface_inst_5_instruction2),
    .instruction3(w_level7_instruction_memory_interface_inst_5_instruction3),
    .instruction4(w_level7_instruction_memory_interface_inst_5_instruction4),
    .instruction5(w_level7_instruction_memory_interface_inst_5_instruction5),
    .instruction6(w_level7_instruction_memory_interface_inst_5_instruction6),
    .instruction7(w_level7_instruction_memory_interface_inst_5_instruction7)
);
level6_register_8bit level6_register_8bit_inst_6 (
    .data0(aux_node_129),
    .data1(aux_node_136),
    .data2(aux_node_143),
    .data3(aux_node_150),
    .data4(aux_node_157),
    .data5(aux_node_164),
    .data6(aux_node_171),
    .data7(aux_node_178),
    .clock(aux_node_200),
    .writeenable(aux_node_203),
    .reset(aux_node_206),
    .q0(w_level6_register_8bit_inst_6_q0),
    .q1(w_level6_register_8bit_inst_6_q1),
    .q2(w_level6_register_8bit_inst_6_q2),
    .q3(w_level6_register_8bit_inst_6_q3),
    .q4(w_level6_register_8bit_inst_6_q4),
    .q5(w_level6_register_8bit_inst_6_q5),
    .q6(w_level6_register_8bit_inst_6_q6),
    .q7(w_level6_register_8bit_inst_6_q7)
);
assign aux_node_7 = pcloadvalue0;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = w_level7_cpu_program_counter_8bit_inst_1_pc0;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = progaddr0;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = w_level4_bus_mux_8bit_inst_2_out0;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = pcloadvalue1;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = w_level7_cpu_program_counter_8bit_inst_1_pc1;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = progaddr1;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = w_level4_bus_mux_8bit_inst_2_out1;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = pcloadvalue2;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = w_level7_cpu_program_counter_8bit_inst_1_pc2;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = progaddr2;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = w_level4_bus_mux_8bit_inst_2_out2;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = pcloadvalue3;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = w_level7_cpu_program_counter_8bit_inst_1_pc3;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = progaddr3;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = w_level4_bus_mux_8bit_inst_2_out3;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = pcloadvalue4;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = w_level7_cpu_program_counter_8bit_inst_1_pc4;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = progaddr4;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = w_level4_bus_mux_8bit_inst_2_out4;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = pcloadvalue5;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = w_level7_cpu_program_counter_8bit_inst_1_pc5;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = progaddr5;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = w_level4_bus_mux_8bit_inst_2_out5;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = pcloadvalue6;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = w_level7_cpu_program_counter_8bit_inst_1_pc6;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = progaddr6;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = w_level4_bus_mux_8bit_inst_2_out6;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = pcloadvalue7;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = w_level7_cpu_program_counter_8bit_inst_1_pc7;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = progaddr7;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = w_level4_bus_mux_8bit_inst_2_out7;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = progdata0;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = w_level7_instruction_memory_interface_inst_3_instruction0;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = w_level6_register_8bit_inst_4_q0;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = progdata1;
assign aux_node_79 = aux_node_78;
assign aux_node_80 = w_level7_instruction_memory_interface_inst_3_instruction1;
assign aux_node_81 = aux_node_80;
assign aux_node_82 = w_level6_register_8bit_inst_4_q1;
assign aux_node_83 = aux_node_82;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = progdata2;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = w_level7_instruction_memory_interface_inst_3_instruction2;
assign aux_node_88 = aux_node_87;
assign aux_node_89 = w_level6_register_8bit_inst_4_q2;
assign aux_node_90 = aux_node_89;
assign aux_node_91 = aux_node_90;
assign aux_node_92 = progdata3;
assign aux_node_93 = aux_node_92;
assign aux_node_94 = w_level7_instruction_memory_interface_inst_3_instruction3;
assign aux_node_95 = aux_node_94;
assign aux_node_96 = w_level6_register_8bit_inst_4_q3;
assign aux_node_97 = aux_node_96;
assign aux_node_98 = aux_node_97;
assign aux_node_99 = progdata4;
assign aux_node_100 = aux_node_99;
assign aux_node_101 = w_level7_instruction_memory_interface_inst_3_instruction4;
assign aux_node_102 = aux_node_101;
assign aux_node_103 = w_level6_register_8bit_inst_4_q4;
assign aux_node_104 = aux_node_103;
assign aux_node_105 = aux_node_104;
assign aux_node_106 = progdata5;
assign aux_node_107 = aux_node_106;
assign aux_node_108 = w_level7_instruction_memory_interface_inst_3_instruction5;
assign aux_node_109 = aux_node_108;
assign aux_node_110 = w_level6_register_8bit_inst_4_q5;
assign aux_node_111 = aux_node_110;
assign aux_node_112 = aux_node_111;
assign aux_node_113 = progdata6;
assign aux_node_114 = aux_node_113;
assign aux_node_115 = w_level7_instruction_memory_interface_inst_3_instruction6;
assign aux_node_116 = aux_node_115;
assign aux_node_117 = w_level6_register_8bit_inst_4_q6;
assign aux_node_118 = aux_node_117;
assign aux_node_119 = aux_node_118;
assign aux_node_120 = progdata7;
assign aux_node_121 = aux_node_120;
assign aux_node_122 = w_level7_instruction_memory_interface_inst_3_instruction7;
assign aux_node_123 = aux_node_122;
assign aux_node_124 = w_level6_register_8bit_inst_4_q7;
assign aux_node_125 = aux_node_124;
assign aux_node_126 = aux_node_125;
assign aux_node_127 = progdata8;
assign aux_node_128 = aux_node_127;
assign aux_node_129 = w_level7_instruction_memory_interface_inst_5_instruction0;
assign aux_node_130 = aux_node_129;
assign aux_node_131 = w_level6_register_8bit_inst_6_q0;
assign aux_node_132 = aux_node_131;
assign aux_node_133 = aux_node_132;
assign aux_node_134 = progdata9;
assign aux_node_135 = aux_node_134;
assign aux_node_136 = w_level7_instruction_memory_interface_inst_5_instruction1;
assign aux_node_137 = aux_node_136;
assign aux_node_138 = w_level6_register_8bit_inst_6_q1;
assign aux_node_139 = aux_node_138;
assign aux_node_140 = aux_node_139;
assign aux_node_141 = progdata10;
assign aux_node_142 = aux_node_141;
assign aux_node_143 = w_level7_instruction_memory_interface_inst_5_instruction2;
assign aux_node_144 = aux_node_143;
assign aux_node_145 = w_level6_register_8bit_inst_6_q2;
assign aux_node_146 = aux_node_145;
assign aux_node_147 = aux_node_146;
assign aux_node_148 = progdata11;
assign aux_node_149 = aux_node_148;
assign aux_node_150 = w_level7_instruction_memory_interface_inst_5_instruction3;
assign aux_node_151 = aux_node_150;
assign aux_node_152 = w_level6_register_8bit_inst_6_q3;
assign aux_node_153 = aux_node_152;
assign aux_node_154 = aux_node_153;
assign aux_node_155 = progdata12;
assign aux_node_156 = aux_node_155;
assign aux_node_157 = w_level7_instruction_memory_interface_inst_5_instruction4;
assign aux_node_158 = aux_node_157;
assign aux_node_159 = w_level6_register_8bit_inst_6_q4;
assign aux_node_160 = aux_node_159;
assign aux_node_161 = aux_node_160;
assign aux_node_162 = progdata13;
assign aux_node_163 = aux_node_162;
assign aux_node_164 = w_level7_instruction_memory_interface_inst_5_instruction5;
assign aux_node_165 = aux_node_164;
assign aux_node_166 = w_level6_register_8bit_inst_6_q5;
assign aux_node_167 = aux_node_166;
assign aux_node_168 = aux_node_167;
assign aux_node_169 = progdata14;
assign aux_node_170 = aux_node_169;
assign aux_node_171 = w_level7_instruction_memory_interface_inst_5_instruction6;
assign aux_node_172 = aux_node_171;
assign aux_node_173 = w_level6_register_8bit_inst_6_q6;
assign aux_node_174 = aux_node_173;
assign aux_node_175 = aux_node_174;
assign aux_node_176 = progdata15;
assign aux_node_177 = aux_node_176;
assign aux_node_178 = w_level7_instruction_memory_interface_inst_5_instruction7;
assign aux_node_179 = aux_node_178;
assign aux_node_180 = w_level6_register_8bit_inst_6_q7;
assign aux_node_181 = aux_node_180;
assign aux_node_182 = aux_node_181;
assign aux_node_183 = pcload;
assign aux_node_184 = aux_node_183;
assign aux_node_185 = pcinc;
assign aux_node_186 = aux_node_185;
assign aux_node_187 = reset;
assign aux_node_188 = aux_node_187;
assign aux_node_189 = clock;
assign aux_node_190 = aux_node_189;
assign aux_node_191 = progwrite;
assign aux_node_192 = aux_node_191;
assign aux_node_193 = aux_node_191;
assign aux_node_194 = aux_node_193;
assign aux_node_195 = aux_node_194;
assign aux_node_196 = aux_node_189;
assign aux_node_197 = aux_node_196;
assign aux_node_198 = aux_node_197;
assign aux_node_199 = aux_node_196;
assign aux_node_200 = aux_node_199;
assign aux_node_201 = aux_node_200;
assign aux_node_202 = instrload;
assign aux_node_203 = aux_node_202;
assign aux_node_204 = aux_node_203;
assign aux_node_205 = aux_node_187;
assign aux_node_206 = aux_node_205;
assign aux_node_207 = aux_node_206;

assign pc0 = aux_node_10;
assign pc1 = aux_node_18;
assign pc2 = aux_node_26;
assign pc3 = aux_node_34;
assign pc4 = aux_node_42;
assign pc5 = aux_node_50;
assign pc6 = aux_node_58;
assign pc7 = aux_node_66;
assign rawinstr0 = aux_node_74;
assign rawinstr1 = aux_node_81;
assign rawinstr2 = aux_node_88;
assign rawinstr3 = aux_node_95;
assign rawinstr4 = aux_node_102;
assign rawinstr5 = aux_node_109;
assign rawinstr6 = aux_node_116;
assign rawinstr7 = aux_node_123;
assign rawinstr8 = aux_node_130;
assign rawinstr9 = aux_node_137;
assign rawinstr10 = aux_node_144;
assign rawinstr11 = aux_node_151;
assign rawinstr12 = aux_node_158;
assign rawinstr13 = aux_node_165;
assign rawinstr14 = aux_node_172;
assign rawinstr15 = aux_node_179;
assign instruction0 = aux_node_76;
assign instruction1 = aux_node_83;
assign instruction2 = aux_node_90;
assign instruction3 = aux_node_97;
assign instruction4 = aux_node_104;
assign instruction5 = aux_node_111;
assign instruction6 = aux_node_118;
assign instruction7 = aux_node_125;
assign instruction8 = aux_node_132;
assign instruction9 = aux_node_139;
assign instruction10 = aux_node_146;
assign instruction11 = aux_node_153;
assign instruction12 = aux_node_160;
assign instruction13 = aux_node_167;
assign instruction14 = aux_node_174;
assign instruction15 = aux_node_181;
assign opcode0 = aux_node_154;
assign opcode1 = aux_node_161;
assign opcode2 = aux_node_168;
assign opcode3 = aux_node_175;
assign opcode4 = aux_node_182;
assign destreg0 = aux_node_119;
assign destreg1 = aux_node_126;
assign destreg2 = aux_node_133;
assign destreg3 = aux_node_140;
assign destreg4 = aux_node_147;
assign srcbits0 = aux_node_77;
assign srcbits1 = aux_node_84;
assign srcbits2 = aux_node_91;
assign srcbits3 = aux_node_98;
assign srcbits4 = aux_node_105;
assign srcbits5 = aux_node_112;
endmodule

module level9_fetch_stage_16bit (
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
input input_switch14,
input input_switch15,
input input_switch16,
input input_switch17,
input input_switch18,
input input_switch19,
input input_switch20,
input input_switch21,
input input_switch22,
input input_switch23,
input input_switch24,
input input_switch25,
input input_switch26,
input input_switch27,
input input_switch28,
input input_switch29,
input input_switch30,
input input_switch31,
input input_switch32,
input input_switch33,
input input_switch34,
input input_switch35,
input input_switch36,
input input_switch37,
input input_switch38,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1,
output led5_1,
output led6_1,
output led7_1,
output led8_1,
output led9_1,
output led10_1,
output led11_1,
output led12_1,
output led13_1,
output led14_1,
output led15_1,
output led16_1,
output led17_1,
output led18_1,
output led19_1,
output led20_1,
output led21_1,
output led22_1,
output led23_1,
output led24_1,
output led25_1,
output led26_1,
output led27_1,
output led28_1,
output led29_1,
output led30_1,
output led31_1,
output led32_1,
output led33_1,
output led34_1,
output led35_1,
output led36_1,
output led37_1,
output led38_1,
output led39_1,
output led40_1,
output led41_1,
output led42_1,
output led43_1,
output led44_1,
output led45_1,
output led46_1,
output led47_1,
output led48_1,
output led49_1,
output led50_1,
output led51_1,
output led52_1,
output led53_1,
output led54_1,
output led55_1,
output led56_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL9_FETCH_STAGE_16BIT (level9_fetch_stage_16bit_ic)
wire w_level9_fetch_stage_16bit_ic_inst_1_pc0;
wire w_level9_fetch_stage_16bit_ic_inst_1_pc1;
wire w_level9_fetch_stage_16bit_ic_inst_1_pc2;
wire w_level9_fetch_stage_16bit_ic_inst_1_pc3;
wire w_level9_fetch_stage_16bit_ic_inst_1_pc4;
wire w_level9_fetch_stage_16bit_ic_inst_1_pc5;
wire w_level9_fetch_stage_16bit_ic_inst_1_pc6;
wire w_level9_fetch_stage_16bit_ic_inst_1_pc7;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr0;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr1;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr2;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr3;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr4;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr5;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr6;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr7;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr8;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr9;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr10;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr11;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr12;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr13;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr14;
wire w_level9_fetch_stage_16bit_ic_inst_1_rawinstr15;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction0;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction1;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction2;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction3;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction4;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction5;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction6;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction7;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction8;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction9;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction10;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction11;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction12;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction13;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction14;
wire w_level9_fetch_stage_16bit_ic_inst_1_instruction15;
wire w_level9_fetch_stage_16bit_ic_inst_1_opcode0;
wire w_level9_fetch_stage_16bit_ic_inst_1_opcode1;
wire w_level9_fetch_stage_16bit_ic_inst_1_opcode2;
wire w_level9_fetch_stage_16bit_ic_inst_1_opcode3;
wire w_level9_fetch_stage_16bit_ic_inst_1_opcode4;
wire w_level9_fetch_stage_16bit_ic_inst_1_destreg0;
wire w_level9_fetch_stage_16bit_ic_inst_1_destreg1;
wire w_level9_fetch_stage_16bit_ic_inst_1_destreg2;
wire w_level9_fetch_stage_16bit_ic_inst_1_destreg3;
wire w_level9_fetch_stage_16bit_ic_inst_1_destreg4;
wire w_level9_fetch_stage_16bit_ic_inst_1_srcbits0;
wire w_level9_fetch_stage_16bit_ic_inst_1_srcbits1;
wire w_level9_fetch_stage_16bit_ic_inst_1_srcbits2;
wire w_level9_fetch_stage_16bit_ic_inst_1_srcbits3;
wire w_level9_fetch_stage_16bit_ic_inst_1_srcbits4;
wire w_level9_fetch_stage_16bit_ic_inst_1_srcbits5;


// Assigning aux variables. //
level9_fetch_stage_16bit_ic level9_fetch_stage_16bit_ic_inst_1 (
    .clock(input_switch1),
    .reset(input_switch2),
    .pcloadvalue0(input_switch3),
    .pcloadvalue1(input_switch4),
    .pcloadvalue2(input_switch5),
    .pcloadvalue3(input_switch6),
    .pcloadvalue4(input_switch7),
    .pcloadvalue5(input_switch8),
    .pcloadvalue6(input_switch9),
    .pcloadvalue7(input_switch10),
    .pcload(input_switch11),
    .pcinc(input_switch12),
    .instrload(input_switch13),
    .progaddr0(input_switch14),
    .progaddr1(input_switch15),
    .progaddr2(input_switch16),
    .progaddr3(input_switch17),
    .progaddr4(input_switch18),
    .progaddr5(input_switch19),
    .progaddr6(input_switch20),
    .progaddr7(input_switch21),
    .progdata0(input_switch22),
    .progdata1(input_switch23),
    .progdata2(input_switch24),
    .progdata3(input_switch25),
    .progdata4(input_switch26),
    .progdata5(input_switch27),
    .progdata6(input_switch28),
    .progdata7(input_switch29),
    .progdata8(input_switch30),
    .progdata9(input_switch31),
    .progdata10(input_switch32),
    .progdata11(input_switch33),
    .progdata12(input_switch34),
    .progdata13(input_switch35),
    .progdata14(input_switch36),
    .progdata15(input_switch37),
    .progwrite(input_switch38),
    .pc0(w_level9_fetch_stage_16bit_ic_inst_1_pc0),
    .pc1(w_level9_fetch_stage_16bit_ic_inst_1_pc1),
    .pc2(w_level9_fetch_stage_16bit_ic_inst_1_pc2),
    .pc3(w_level9_fetch_stage_16bit_ic_inst_1_pc3),
    .pc4(w_level9_fetch_stage_16bit_ic_inst_1_pc4),
    .pc5(w_level9_fetch_stage_16bit_ic_inst_1_pc5),
    .pc6(w_level9_fetch_stage_16bit_ic_inst_1_pc6),
    .pc7(w_level9_fetch_stage_16bit_ic_inst_1_pc7),
    .rawinstr0(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr0),
    .rawinstr1(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr1),
    .rawinstr2(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr2),
    .rawinstr3(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr3),
    .rawinstr4(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr4),
    .rawinstr5(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr5),
    .rawinstr6(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr6),
    .rawinstr7(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr7),
    .rawinstr8(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr8),
    .rawinstr9(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr9),
    .rawinstr10(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr10),
    .rawinstr11(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr11),
    .rawinstr12(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr12),
    .rawinstr13(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr13),
    .rawinstr14(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr14),
    .rawinstr15(w_level9_fetch_stage_16bit_ic_inst_1_rawinstr15),
    .instruction0(w_level9_fetch_stage_16bit_ic_inst_1_instruction0),
    .instruction1(w_level9_fetch_stage_16bit_ic_inst_1_instruction1),
    .instruction2(w_level9_fetch_stage_16bit_ic_inst_1_instruction2),
    .instruction3(w_level9_fetch_stage_16bit_ic_inst_1_instruction3),
    .instruction4(w_level9_fetch_stage_16bit_ic_inst_1_instruction4),
    .instruction5(w_level9_fetch_stage_16bit_ic_inst_1_instruction5),
    .instruction6(w_level9_fetch_stage_16bit_ic_inst_1_instruction6),
    .instruction7(w_level9_fetch_stage_16bit_ic_inst_1_instruction7),
    .instruction8(w_level9_fetch_stage_16bit_ic_inst_1_instruction8),
    .instruction9(w_level9_fetch_stage_16bit_ic_inst_1_instruction9),
    .instruction10(w_level9_fetch_stage_16bit_ic_inst_1_instruction10),
    .instruction11(w_level9_fetch_stage_16bit_ic_inst_1_instruction11),
    .instruction12(w_level9_fetch_stage_16bit_ic_inst_1_instruction12),
    .instruction13(w_level9_fetch_stage_16bit_ic_inst_1_instruction13),
    .instruction14(w_level9_fetch_stage_16bit_ic_inst_1_instruction14),
    .instruction15(w_level9_fetch_stage_16bit_ic_inst_1_instruction15),
    .opcode0(w_level9_fetch_stage_16bit_ic_inst_1_opcode0),
    .opcode1(w_level9_fetch_stage_16bit_ic_inst_1_opcode1),
    .opcode2(w_level9_fetch_stage_16bit_ic_inst_1_opcode2),
    .opcode3(w_level9_fetch_stage_16bit_ic_inst_1_opcode3),
    .opcode4(w_level9_fetch_stage_16bit_ic_inst_1_opcode4),
    .destreg0(w_level9_fetch_stage_16bit_ic_inst_1_destreg0),
    .destreg1(w_level9_fetch_stage_16bit_ic_inst_1_destreg1),
    .destreg2(w_level9_fetch_stage_16bit_ic_inst_1_destreg2),
    .destreg3(w_level9_fetch_stage_16bit_ic_inst_1_destreg3),
    .destreg4(w_level9_fetch_stage_16bit_ic_inst_1_destreg4),
    .srcbits0(w_level9_fetch_stage_16bit_ic_inst_1_srcbits0),
    .srcbits1(w_level9_fetch_stage_16bit_ic_inst_1_srcbits1),
    .srcbits2(w_level9_fetch_stage_16bit_ic_inst_1_srcbits2),
    .srcbits3(w_level9_fetch_stage_16bit_ic_inst_1_srcbits3),
    .srcbits4(w_level9_fetch_stage_16bit_ic_inst_1_srcbits4),
    .srcbits5(w_level9_fetch_stage_16bit_ic_inst_1_srcbits5)
);

// Writing output data. //
assign led1_1 = w_level9_fetch_stage_16bit_ic_inst_1_pc0;
assign led2_1 = w_level9_fetch_stage_16bit_ic_inst_1_pc1;
assign led3_1 = w_level9_fetch_stage_16bit_ic_inst_1_pc2;
assign led4_1 = w_level9_fetch_stage_16bit_ic_inst_1_pc3;
assign led5_1 = w_level9_fetch_stage_16bit_ic_inst_1_pc4;
assign led6_1 = w_level9_fetch_stage_16bit_ic_inst_1_pc5;
assign led7_1 = w_level9_fetch_stage_16bit_ic_inst_1_pc6;
assign led8_1 = w_level9_fetch_stage_16bit_ic_inst_1_pc7;
assign led9_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr0;
assign led10_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr1;
assign led11_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr2;
assign led12_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr3;
assign led13_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr4;
assign led14_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr5;
assign led15_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr6;
assign led16_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr7;
assign led17_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr8;
assign led18_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr9;
assign led19_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr10;
assign led20_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr11;
assign led21_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr12;
assign led22_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr13;
assign led23_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr14;
assign led24_1 = w_level9_fetch_stage_16bit_ic_inst_1_rawinstr15;
assign led25_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction0;
assign led26_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction1;
assign led27_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction2;
assign led28_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction3;
assign led29_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction4;
assign led30_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction5;
assign led31_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction6;
assign led32_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction7;
assign led33_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction8;
assign led34_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction9;
assign led35_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction10;
assign led36_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction11;
assign led37_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction12;
assign led38_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction13;
assign led39_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction14;
assign led40_1 = w_level9_fetch_stage_16bit_ic_inst_1_instruction15;
assign led41_1 = w_level9_fetch_stage_16bit_ic_inst_1_opcode0;
assign led42_1 = w_level9_fetch_stage_16bit_ic_inst_1_opcode1;
assign led43_1 = w_level9_fetch_stage_16bit_ic_inst_1_opcode2;
assign led44_1 = w_level9_fetch_stage_16bit_ic_inst_1_opcode3;
assign led45_1 = w_level9_fetch_stage_16bit_ic_inst_1_opcode4;
assign led46_1 = w_level9_fetch_stage_16bit_ic_inst_1_destreg0;
assign led47_1 = w_level9_fetch_stage_16bit_ic_inst_1_destreg1;
assign led48_1 = w_level9_fetch_stage_16bit_ic_inst_1_destreg2;
assign led49_1 = w_level9_fetch_stage_16bit_ic_inst_1_destreg3;
assign led50_1 = w_level9_fetch_stage_16bit_ic_inst_1_destreg4;
assign led51_1 = w_level9_fetch_stage_16bit_ic_inst_1_srcbits0;
assign led52_1 = w_level9_fetch_stage_16bit_ic_inst_1_srcbits1;
assign led53_1 = w_level9_fetch_stage_16bit_ic_inst_1_srcbits2;
assign led54_1 = w_level9_fetch_stage_16bit_ic_inst_1_srcbits3;
assign led55_1 = w_level9_fetch_stage_16bit_ic_inst_1_srcbits4;
assign led56_1 = w_level9_fetch_stage_16bit_ic_inst_1_srcbits5;
endmodule
