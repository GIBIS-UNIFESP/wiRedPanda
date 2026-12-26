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

// Module for RESULT OR MEMORY 0 TO 7 (generated from level4_bus_mux_8bit.panda)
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

// Module for MEMORY 0 TO 7 (generated from level6_ram_64x8.panda)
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

// Module for LEVEL9_MEMORY_STAGE_16BIT (generated from level9_memory_stage_16bit.panda)
module level9_memory_stage_16bit_ic (
    input clock,
    input reset,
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
    input datain8,
    input datain9,
    input datain10,
    input datain11,
    input datain12,
    input datain13,
    input datain14,
    input datain15,
    input result0,
    input result1,
    input result2,
    input result3,
    input result4,
    input result5,
    input result6,
    input result7,
    input result8,
    input result9,
    input result10,
    input result11,
    input result12,
    input result13,
    input result14,
    input result15,
    input memread,
    input memwrite,
    output dataout0,
    output dataout1,
    output dataout2,
    output dataout3,
    output dataout4,
    output dataout5,
    output dataout6,
    output dataout7,
    output dataout8,
    output dataout9,
    output dataout10,
    output dataout11,
    output dataout12,
    output dataout13,
    output dataout14,
    output dataout15
);

// IC instance: MEMORY 0 TO 7 (level6_ram_64x8)
wire w_level6_ram_64x8_inst_1_dataout0;
wire w_level6_ram_64x8_inst_1_dataout1;
wire w_level6_ram_64x8_inst_1_dataout2;
wire w_level6_ram_64x8_inst_1_dataout3;
wire w_level6_ram_64x8_inst_1_dataout4;
wire w_level6_ram_64x8_inst_1_dataout5;
wire w_level6_ram_64x8_inst_1_dataout6;
wire w_level6_ram_64x8_inst_1_dataout7;
// IC instance: RESULT OR MEMORY 0 TO 7 (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_2_out0;
wire w_level4_bus_mux_8bit_inst_2_out1;
wire w_level4_bus_mux_8bit_inst_2_out2;
wire w_level4_bus_mux_8bit_inst_2_out3;
wire w_level4_bus_mux_8bit_inst_2_out4;
wire w_level4_bus_mux_8bit_inst_2_out5;
wire w_level4_bus_mux_8bit_inst_2_out6;
wire w_level4_bus_mux_8bit_inst_2_out7;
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
// IC instance: MEMORY 8 TO 15 (level6_ram_64x8)
wire w_level6_ram_64x8_inst_51_dataout0;
wire w_level6_ram_64x8_inst_51_dataout1;
wire w_level6_ram_64x8_inst_51_dataout2;
wire w_level6_ram_64x8_inst_51_dataout3;
wire w_level6_ram_64x8_inst_51_dataout4;
wire w_level6_ram_64x8_inst_51_dataout5;
wire w_level6_ram_64x8_inst_51_dataout6;
wire w_level6_ram_64x8_inst_51_dataout7;
// IC instance: RESULT OR MEMORY 8 TO 15 (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_52_out0;
wire w_level4_bus_mux_8bit_inst_52_out1;
wire w_level4_bus_mux_8bit_inst_52_out2;
wire w_level4_bus_mux_8bit_inst_52_out3;
wire w_level4_bus_mux_8bit_inst_52_out4;
wire w_level4_bus_mux_8bit_inst_52_out5;
wire w_level4_bus_mux_8bit_inst_52_out6;
wire w_level4_bus_mux_8bit_inst_52_out7;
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

// Internal logic
level6_ram_64x8 level6_ram_64x8_inst_1 (
    .address0(aux_node_103),
    .address1(aux_node_106),
    .address2(aux_node_109),
    .address3(aux_node_112),
    .address4(aux_node_115),
    .address5(aux_node_118),
    .datain0(aux_node_4),
    .datain1(aux_node_10),
    .datain2(aux_node_16),
    .datain3(aux_node_22),
    .datain4(aux_node_28),
    .datain5(aux_node_34),
    .datain6(aux_node_40),
    .datain7(aux_node_46),
    .writeenable(aux_node_121),
    .clock(aux_node_124),
    .reset(aux_node_127),
    .dataout0(w_level6_ram_64x8_inst_1_dataout0),
    .dataout1(w_level6_ram_64x8_inst_1_dataout1),
    .dataout2(w_level6_ram_64x8_inst_1_dataout2),
    .dataout3(w_level6_ram_64x8_inst_1_dataout3),
    .dataout4(w_level6_ram_64x8_inst_1_dataout4),
    .dataout5(w_level6_ram_64x8_inst_1_dataout5),
    .dataout6(w_level6_ram_64x8_inst_1_dataout6),
    .dataout7(w_level6_ram_64x8_inst_1_dataout7)
);
level4_bus_mux_8bit level4_bus_mux_8bit_inst_2 (
    .in00(aux_node_6),
    .in01(aux_node_12),
    .in02(aux_node_18),
    .in03(aux_node_24),
    .in04(aux_node_30),
    .in05(aux_node_36),
    .in06(aux_node_42),
    .in07(aux_node_48),
    .in10(aux_node_8),
    .in11(aux_node_14),
    .in12(aux_node_20),
    .in13(aux_node_26),
    .in14(aux_node_32),
    .in15(aux_node_38),
    .in16(aux_node_44),
    .in17(aux_node_50),
    .sel(aux_node_130),
    .out0(w_level4_bus_mux_8bit_inst_2_out0),
    .out1(w_level4_bus_mux_8bit_inst_2_out1),
    .out2(w_level4_bus_mux_8bit_inst_2_out2),
    .out3(w_level4_bus_mux_8bit_inst_2_out3),
    .out4(w_level4_bus_mux_8bit_inst_2_out4),
    .out5(w_level4_bus_mux_8bit_inst_2_out5),
    .out6(w_level4_bus_mux_8bit_inst_2_out6),
    .out7(w_level4_bus_mux_8bit_inst_2_out7)
);
assign aux_node_3 = datain0;
assign aux_node_4 = aux_node_3;
assign aux_node_5 = result0;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = w_level6_ram_64x8_inst_1_dataout0;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = datain1;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = result1;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = w_level6_ram_64x8_inst_1_dataout1;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = datain2;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = result2;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = w_level6_ram_64x8_inst_1_dataout2;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = datain3;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = result3;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = w_level6_ram_64x8_inst_1_dataout3;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = datain4;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = result4;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = w_level6_ram_64x8_inst_1_dataout4;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = datain5;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = result5;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = w_level6_ram_64x8_inst_1_dataout5;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = datain6;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = result6;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = w_level6_ram_64x8_inst_1_dataout6;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = datain7;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = result7;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = w_level6_ram_64x8_inst_1_dataout7;
assign aux_node_50 = aux_node_49;
level6_ram_64x8 level6_ram_64x8_inst_51 (
    .address0(aux_node_102),
    .address1(aux_node_105),
    .address2(aux_node_108),
    .address3(aux_node_111),
    .address4(aux_node_114),
    .address5(aux_node_117),
    .datain0(aux_node_54),
    .datain1(aux_node_60),
    .datain2(aux_node_66),
    .datain3(aux_node_72),
    .datain4(aux_node_78),
    .datain5(aux_node_84),
    .datain6(aux_node_90),
    .datain7(aux_node_96),
    .writeenable(aux_node_120),
    .clock(aux_node_123),
    .reset(aux_node_126),
    .dataout0(w_level6_ram_64x8_inst_51_dataout0),
    .dataout1(w_level6_ram_64x8_inst_51_dataout1),
    .dataout2(w_level6_ram_64x8_inst_51_dataout2),
    .dataout3(w_level6_ram_64x8_inst_51_dataout3),
    .dataout4(w_level6_ram_64x8_inst_51_dataout4),
    .dataout5(w_level6_ram_64x8_inst_51_dataout5),
    .dataout6(w_level6_ram_64x8_inst_51_dataout6),
    .dataout7(w_level6_ram_64x8_inst_51_dataout7)
);
level4_bus_mux_8bit level4_bus_mux_8bit_inst_52 (
    .in00(aux_node_56),
    .in01(aux_node_62),
    .in02(aux_node_68),
    .in03(aux_node_74),
    .in04(aux_node_80),
    .in05(aux_node_86),
    .in06(aux_node_92),
    .in07(aux_node_98),
    .in10(aux_node_58),
    .in11(aux_node_64),
    .in12(aux_node_70),
    .in13(aux_node_76),
    .in14(aux_node_82),
    .in15(aux_node_88),
    .in16(aux_node_94),
    .in17(aux_node_100),
    .sel(aux_node_129),
    .out0(w_level4_bus_mux_8bit_inst_52_out0),
    .out1(w_level4_bus_mux_8bit_inst_52_out1),
    .out2(w_level4_bus_mux_8bit_inst_52_out2),
    .out3(w_level4_bus_mux_8bit_inst_52_out3),
    .out4(w_level4_bus_mux_8bit_inst_52_out4),
    .out5(w_level4_bus_mux_8bit_inst_52_out5),
    .out6(w_level4_bus_mux_8bit_inst_52_out6),
    .out7(w_level4_bus_mux_8bit_inst_52_out7)
);
assign aux_node_53 = datain8;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = result8;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = w_level6_ram_64x8_inst_51_dataout0;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = datain9;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = result9;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = w_level6_ram_64x8_inst_51_dataout1;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = datain10;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = result10;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = w_level6_ram_64x8_inst_51_dataout2;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = datain11;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = result11;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = w_level6_ram_64x8_inst_51_dataout3;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = datain12;
assign aux_node_78 = aux_node_77;
assign aux_node_79 = result12;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = w_level6_ram_64x8_inst_51_dataout4;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = datain13;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = result13;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = w_level6_ram_64x8_inst_51_dataout5;
assign aux_node_88 = aux_node_87;
assign aux_node_89 = datain14;
assign aux_node_90 = aux_node_89;
assign aux_node_91 = result14;
assign aux_node_92 = aux_node_91;
assign aux_node_93 = w_level6_ram_64x8_inst_51_dataout6;
assign aux_node_94 = aux_node_93;
assign aux_node_95 = datain15;
assign aux_node_96 = aux_node_95;
assign aux_node_97 = result15;
assign aux_node_98 = aux_node_97;
assign aux_node_99 = w_level6_ram_64x8_inst_51_dataout7;
assign aux_node_100 = aux_node_99;
assign aux_node_101 = address0;
assign aux_node_102 = aux_node_101;
assign aux_node_103 = aux_node_102;
assign aux_node_104 = address1;
assign aux_node_105 = aux_node_104;
assign aux_node_106 = aux_node_105;
assign aux_node_107 = address2;
assign aux_node_108 = aux_node_107;
assign aux_node_109 = aux_node_108;
assign aux_node_110 = address3;
assign aux_node_111 = aux_node_110;
assign aux_node_112 = aux_node_111;
assign aux_node_113 = address4;
assign aux_node_114 = aux_node_113;
assign aux_node_115 = aux_node_114;
assign aux_node_116 = address5;
assign aux_node_117 = aux_node_116;
assign aux_node_118 = aux_node_117;
assign aux_node_119 = memwrite;
assign aux_node_120 = aux_node_119;
assign aux_node_121 = aux_node_120;
assign aux_node_122 = clock;
assign aux_node_123 = aux_node_122;
assign aux_node_124 = aux_node_123;
assign aux_node_125 = reset;
assign aux_node_126 = aux_node_125;
assign aux_node_127 = aux_node_126;
assign aux_node_128 = memread;
assign aux_node_129 = aux_node_128;
assign aux_node_130 = aux_node_129;

assign dataout0 = w_level4_bus_mux_8bit_inst_2_out0;
assign dataout1 = w_level4_bus_mux_8bit_inst_2_out1;
assign dataout2 = w_level4_bus_mux_8bit_inst_2_out2;
assign dataout3 = w_level4_bus_mux_8bit_inst_2_out3;
assign dataout4 = w_level4_bus_mux_8bit_inst_2_out4;
assign dataout5 = w_level4_bus_mux_8bit_inst_2_out5;
assign dataout6 = w_level4_bus_mux_8bit_inst_2_out6;
assign dataout7 = w_level4_bus_mux_8bit_inst_2_out7;
assign dataout8 = w_level4_bus_mux_8bit_inst_52_out0;
assign dataout9 = w_level4_bus_mux_8bit_inst_52_out1;
assign dataout10 = w_level4_bus_mux_8bit_inst_52_out2;
assign dataout11 = w_level4_bus_mux_8bit_inst_52_out3;
assign dataout12 = w_level4_bus_mux_8bit_inst_52_out4;
assign dataout13 = w_level4_bus_mux_8bit_inst_52_out5;
assign dataout14 = w_level4_bus_mux_8bit_inst_52_out6;
assign dataout15 = w_level4_bus_mux_8bit_inst_52_out7;
endmodule

module level9_memory_stage_16bit (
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
input input_switch39,
input input_switch40,
input input_switch41,
input input_switch42,
input input_switch43,
input input_switch44,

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
output led16_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL9_MEMORY_STAGE_16BIT (level9_memory_stage_16bit_ic)
wire w_level9_memory_stage_16bit_ic_inst_1_dataout0;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout1;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout2;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout3;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout4;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout5;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout6;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout7;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout8;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout9;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout10;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout11;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout12;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout13;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout14;
wire w_level9_memory_stage_16bit_ic_inst_1_dataout15;


// Assigning aux variables. //
level9_memory_stage_16bit_ic level9_memory_stage_16bit_ic_inst_1 (
    .clock(input_switch1),
    .reset(input_switch2),
    .address0(input_switch3),
    .address1(input_switch4),
    .address2(input_switch5),
    .address3(input_switch6),
    .address4(input_switch7),
    .address5(input_switch8),
    .address6(input_switch9),
    .address7(input_switch10),
    .datain0(input_switch11),
    .datain1(input_switch12),
    .datain2(input_switch13),
    .datain3(input_switch14),
    .datain4(input_switch15),
    .datain5(input_switch16),
    .datain6(input_switch17),
    .datain7(input_switch18),
    .datain8(input_switch19),
    .datain9(input_switch20),
    .datain10(input_switch21),
    .datain11(input_switch22),
    .datain12(input_switch23),
    .datain13(input_switch24),
    .datain14(input_switch25),
    .datain15(input_switch26),
    .result0(input_switch27),
    .result1(input_switch28),
    .result2(input_switch29),
    .result3(input_switch30),
    .result4(input_switch31),
    .result5(input_switch32),
    .result6(input_switch33),
    .result7(input_switch34),
    .result8(input_switch35),
    .result9(input_switch36),
    .result10(input_switch37),
    .result11(input_switch38),
    .result12(input_switch39),
    .result13(input_switch40),
    .result14(input_switch41),
    .result15(input_switch42),
    .memread(input_switch43),
    .memwrite(input_switch44),
    .dataout0(w_level9_memory_stage_16bit_ic_inst_1_dataout0),
    .dataout1(w_level9_memory_stage_16bit_ic_inst_1_dataout1),
    .dataout2(w_level9_memory_stage_16bit_ic_inst_1_dataout2),
    .dataout3(w_level9_memory_stage_16bit_ic_inst_1_dataout3),
    .dataout4(w_level9_memory_stage_16bit_ic_inst_1_dataout4),
    .dataout5(w_level9_memory_stage_16bit_ic_inst_1_dataout5),
    .dataout6(w_level9_memory_stage_16bit_ic_inst_1_dataout6),
    .dataout7(w_level9_memory_stage_16bit_ic_inst_1_dataout7),
    .dataout8(w_level9_memory_stage_16bit_ic_inst_1_dataout8),
    .dataout9(w_level9_memory_stage_16bit_ic_inst_1_dataout9),
    .dataout10(w_level9_memory_stage_16bit_ic_inst_1_dataout10),
    .dataout11(w_level9_memory_stage_16bit_ic_inst_1_dataout11),
    .dataout12(w_level9_memory_stage_16bit_ic_inst_1_dataout12),
    .dataout13(w_level9_memory_stage_16bit_ic_inst_1_dataout13),
    .dataout14(w_level9_memory_stage_16bit_ic_inst_1_dataout14),
    .dataout15(w_level9_memory_stage_16bit_ic_inst_1_dataout15)
);

// Writing output data. //
assign led1_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout0;
assign led2_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout1;
assign led3_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout2;
assign led4_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout3;
assign led5_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout4;
assign led6_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout5;
assign led7_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout6;
assign led8_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout7;
assign led9_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout8;
assign led10_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout9;
assign led11_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout10;
assign led12_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout11;
assign led13_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout12;
assign led14_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout13;
assign led15_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout14;
assign led16_1 = w_level9_memory_stage_16bit_ic_inst_1_dataout15;
endmodule
