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

// Module for LEVEL6_RAM_8X8 (generated from level6_ram_8x8.panda)
module level6_ram_8x8_ic (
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

module level6_ram_8x8 (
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
// IC instance: LEVEL6_RAM_8X8 (level6_ram_8x8_ic)
wire w_level6_ram_8x8_ic_inst_1_dataout0;
wire w_level6_ram_8x8_ic_inst_1_dataout1;
wire w_level6_ram_8x8_ic_inst_1_dataout2;
wire w_level6_ram_8x8_ic_inst_1_dataout3;
wire w_level6_ram_8x8_ic_inst_1_dataout4;
wire w_level6_ram_8x8_ic_inst_1_dataout5;
wire w_level6_ram_8x8_ic_inst_1_dataout6;
wire w_level6_ram_8x8_ic_inst_1_dataout7;


// Assigning aux variables. //
level6_ram_8x8_ic level6_ram_8x8_ic_inst_1 (
    .address0(input_switch1),
    .address1(input_switch2),
    .address2(input_switch3),
    .datain0(input_switch4),
    .datain1(input_switch5),
    .datain2(input_switch6),
    .datain3(input_switch7),
    .datain4(input_switch8),
    .datain5(input_switch9),
    .datain6(input_switch10),
    .datain7(input_switch11),
    .writeenable(input_switch12),
    .clock(input_switch13),
    .reset(input_switch14),
    .dataout0(w_level6_ram_8x8_ic_inst_1_dataout0),
    .dataout1(w_level6_ram_8x8_ic_inst_1_dataout1),
    .dataout2(w_level6_ram_8x8_ic_inst_1_dataout2),
    .dataout3(w_level6_ram_8x8_ic_inst_1_dataout3),
    .dataout4(w_level6_ram_8x8_ic_inst_1_dataout4),
    .dataout5(w_level6_ram_8x8_ic_inst_1_dataout5),
    .dataout6(w_level6_ram_8x8_ic_inst_1_dataout6),
    .dataout7(w_level6_ram_8x8_ic_inst_1_dataout7)
);

// Writing output data. //
assign led1_1 = w_level6_ram_8x8_ic_inst_1_dataout0;
assign led2_1 = w_level6_ram_8x8_ic_inst_1_dataout1;
assign led3_1 = w_level6_ram_8x8_ic_inst_1_dataout2;
assign led4_1 = w_level6_ram_8x8_ic_inst_1_dataout3;
assign led5_1 = w_level6_ram_8x8_ic_inst_1_dataout4;
assign led6_1 = w_level6_ram_8x8_ic_inst_1_dataout5;
assign led7_1 = w_level6_ram_8x8_ic_inst_1_dataout6;
assign led8_1 = w_level6_ram_8x8_ic_inst_1_dataout7;
endmodule
