// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for Write_Decoder (generated from level2_decoder_3to8.panda)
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

wire aux_not_1;
wire aux_not_2;
wire aux_not_3;
wire aux_and_4;
wire aux_and_5;
wire aux_and_6;
wire aux_and_7;
wire aux_and_8;
wire aux_and_9;
wire aux_and_10;
wire aux_and_11;

// Internal logic
assign aux_not_1 = ~addr0;
assign aux_not_2 = ~addr1;
assign aux_not_3 = ~addr2;
assign aux_and_4 = (aux_not_1 & aux_not_2 & aux_not_3 & enable);
assign aux_and_5 = (addr0 & aux_not_2 & aux_not_3 & enable);
assign aux_and_6 = (aux_not_1 & addr1 & aux_not_3 & enable);
assign aux_and_7 = (addr0 & addr1 & aux_not_3 & enable);
assign aux_and_8 = (aux_not_1 & aux_not_2 & addr2 & enable);
assign aux_and_9 = (addr0 & aux_not_2 & addr2 & enable);
assign aux_and_10 = (aux_not_1 & addr1 & addr2 & enable);
assign aux_and_11 = (addr0 & addr1 & addr2 & enable);

assign out0 = aux_and_4;
assign out1 = aux_and_5;
assign out2 = aux_and_6;
assign out3 = aux_and_7;
assign out4 = aux_and_8;
assign out5 = aux_and_9;
assign out6 = aux_and_10;
assign out7 = aux_and_11;
endmodule

// Module for LEVEL5_REGISTER_FILE_8X8 (generated from level5_register_file_8x8.panda)
module level5_register_file_8x8_ic (
    input writeaddr0,
    input writeaddr1,
    input writeaddr2,
    input readaddr10,
    input readaddr11,
    input readaddr12,
    input readaddr20,
    input readaddr21,
    input readaddr22,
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
    output readdata10,
    output readdata11,
    output readdata12,
    output readdata13,
    output readdata14,
    output readdata15,
    output readdata16,
    output readdata17,
    output readdata20,
    output readdata21,
    output readdata22,
    output readdata23,
    output readdata24,
    output readdata25,
    output readdata26,
    output readdata27
);

// IC instance: Write_Decoder (level2_decoder_3to8)
wire w_level2_decoder_3to8_inst_1_out0;
wire w_level2_decoder_3to8_inst_1_out1;
wire w_level2_decoder_3to8_inst_1_out2;
wire w_level2_decoder_3to8_inst_1_out3;
wire w_level2_decoder_3to8_inst_1_out4;
wire w_level2_decoder_3to8_inst_1_out5;
wire w_level2_decoder_3to8_inst_1_out6;
wire w_level2_decoder_3to8_inst_1_out7;
wire aux_and_2;
wire aux_and_3;
wire aux_and_4;
wire aux_and_5;
wire aux_and_6;
wire aux_and_7;
wire aux_and_8;
wire aux_and_9;
reg aux_d_flip_flop_10_0_q = 1'b0;
reg aux_d_flip_flop_10_1_q = 1'b1;
reg aux_d_flip_flop_11_0_q = 1'b0;
reg aux_d_flip_flop_11_1_q = 1'b1;
reg aux_d_flip_flop_12_0_q = 1'b0;
reg aux_d_flip_flop_12_1_q = 1'b1;
reg aux_d_flip_flop_13_0_q = 1'b0;
reg aux_d_flip_flop_13_1_q = 1'b1;
reg aux_d_flip_flop_14_0_q = 1'b0;
reg aux_d_flip_flop_14_1_q = 1'b1;
reg aux_d_flip_flop_15_0_q = 1'b0;
reg aux_d_flip_flop_15_1_q = 1'b1;
reg aux_d_flip_flop_16_0_q = 1'b0;
reg aux_d_flip_flop_16_1_q = 1'b1;
reg aux_d_flip_flop_17_0_q = 1'b0;
reg aux_d_flip_flop_17_1_q = 1'b1;
reg aux_mux_18 = 1'b0;
reg aux_mux_19 = 1'b0;
reg aux_mux_20 = 1'b0;
reg aux_mux_21 = 1'b0;
reg aux_mux_22 = 1'b0;
reg aux_mux_23 = 1'b0;
reg aux_mux_24 = 1'b0;
reg aux_mux_25 = 1'b0;
reg aux_d_flip_flop_26_0_q = 1'b0;
reg aux_d_flip_flop_26_1_q = 1'b1;
reg aux_d_flip_flop_27_0_q = 1'b0;
reg aux_d_flip_flop_27_1_q = 1'b1;
reg aux_d_flip_flop_28_0_q = 1'b0;
reg aux_d_flip_flop_28_1_q = 1'b1;
reg aux_d_flip_flop_29_0_q = 1'b0;
reg aux_d_flip_flop_29_1_q = 1'b1;
reg aux_d_flip_flop_30_0_q = 1'b0;
reg aux_d_flip_flop_30_1_q = 1'b1;
reg aux_d_flip_flop_31_0_q = 1'b0;
reg aux_d_flip_flop_31_1_q = 1'b1;
reg aux_d_flip_flop_32_0_q = 1'b0;
reg aux_d_flip_flop_32_1_q = 1'b1;
reg aux_d_flip_flop_33_0_q = 1'b0;
reg aux_d_flip_flop_33_1_q = 1'b1;
reg aux_mux_34 = 1'b0;
reg aux_mux_35 = 1'b0;
reg aux_mux_36 = 1'b0;
reg aux_mux_37 = 1'b0;
reg aux_mux_38 = 1'b0;
reg aux_mux_39 = 1'b0;
reg aux_mux_40 = 1'b0;
reg aux_mux_41 = 1'b0;
reg aux_d_flip_flop_42_0_q = 1'b0;
reg aux_d_flip_flop_42_1_q = 1'b1;
reg aux_d_flip_flop_43_0_q = 1'b0;
reg aux_d_flip_flop_43_1_q = 1'b1;
reg aux_d_flip_flop_44_0_q = 1'b0;
reg aux_d_flip_flop_44_1_q = 1'b1;
reg aux_d_flip_flop_45_0_q = 1'b0;
reg aux_d_flip_flop_45_1_q = 1'b1;
reg aux_d_flip_flop_46_0_q = 1'b0;
reg aux_d_flip_flop_46_1_q = 1'b1;
reg aux_d_flip_flop_47_0_q = 1'b0;
reg aux_d_flip_flop_47_1_q = 1'b1;
reg aux_d_flip_flop_48_0_q = 1'b0;
reg aux_d_flip_flop_48_1_q = 1'b1;
reg aux_d_flip_flop_49_0_q = 1'b0;
reg aux_d_flip_flop_49_1_q = 1'b1;
reg aux_mux_50 = 1'b0;
reg aux_mux_51 = 1'b0;
reg aux_mux_52 = 1'b0;
reg aux_mux_53 = 1'b0;
reg aux_mux_54 = 1'b0;
reg aux_mux_55 = 1'b0;
reg aux_mux_56 = 1'b0;
reg aux_mux_57 = 1'b0;
reg aux_d_flip_flop_58_0_q = 1'b0;
reg aux_d_flip_flop_58_1_q = 1'b1;
reg aux_d_flip_flop_59_0_q = 1'b0;
reg aux_d_flip_flop_59_1_q = 1'b1;
reg aux_d_flip_flop_60_0_q = 1'b0;
reg aux_d_flip_flop_60_1_q = 1'b1;
reg aux_d_flip_flop_61_0_q = 1'b0;
reg aux_d_flip_flop_61_1_q = 1'b1;
reg aux_d_flip_flop_62_0_q = 1'b0;
reg aux_d_flip_flop_62_1_q = 1'b1;
reg aux_d_flip_flop_63_0_q = 1'b0;
reg aux_d_flip_flop_63_1_q = 1'b1;
reg aux_d_flip_flop_64_0_q = 1'b0;
reg aux_d_flip_flop_64_1_q = 1'b1;
reg aux_d_flip_flop_65_0_q = 1'b0;
reg aux_d_flip_flop_65_1_q = 1'b1;
reg aux_mux_66 = 1'b0;
reg aux_mux_67 = 1'b0;
reg aux_mux_68 = 1'b0;
reg aux_mux_69 = 1'b0;
reg aux_mux_70 = 1'b0;
reg aux_mux_71 = 1'b0;
reg aux_mux_72 = 1'b0;
reg aux_mux_73 = 1'b0;
reg aux_d_flip_flop_74_0_q = 1'b0;
reg aux_d_flip_flop_74_1_q = 1'b1;
reg aux_d_flip_flop_75_0_q = 1'b0;
reg aux_d_flip_flop_75_1_q = 1'b1;
reg aux_d_flip_flop_76_0_q = 1'b0;
reg aux_d_flip_flop_76_1_q = 1'b1;
reg aux_d_flip_flop_77_0_q = 1'b0;
reg aux_d_flip_flop_77_1_q = 1'b1;
reg aux_d_flip_flop_78_0_q = 1'b0;
reg aux_d_flip_flop_78_1_q = 1'b1;
reg aux_d_flip_flop_79_0_q = 1'b0;
reg aux_d_flip_flop_79_1_q = 1'b1;
reg aux_d_flip_flop_80_0_q = 1'b0;
reg aux_d_flip_flop_80_1_q = 1'b1;
reg aux_d_flip_flop_81_0_q = 1'b0;
reg aux_d_flip_flop_81_1_q = 1'b1;
reg aux_mux_82 = 1'b0;
reg aux_mux_83 = 1'b0;
reg aux_mux_84 = 1'b0;
reg aux_mux_85 = 1'b0;
reg aux_mux_86 = 1'b0;
reg aux_mux_87 = 1'b0;
reg aux_mux_88 = 1'b0;
reg aux_mux_89 = 1'b0;
reg aux_d_flip_flop_90_0_q = 1'b0;
reg aux_d_flip_flop_90_1_q = 1'b1;
reg aux_d_flip_flop_91_0_q = 1'b0;
reg aux_d_flip_flop_91_1_q = 1'b1;
reg aux_d_flip_flop_92_0_q = 1'b0;
reg aux_d_flip_flop_92_1_q = 1'b1;
reg aux_d_flip_flop_93_0_q = 1'b0;
reg aux_d_flip_flop_93_1_q = 1'b1;
reg aux_d_flip_flop_94_0_q = 1'b0;
reg aux_d_flip_flop_94_1_q = 1'b1;
reg aux_d_flip_flop_95_0_q = 1'b0;
reg aux_d_flip_flop_95_1_q = 1'b1;
reg aux_d_flip_flop_96_0_q = 1'b0;
reg aux_d_flip_flop_96_1_q = 1'b1;
reg aux_d_flip_flop_97_0_q = 1'b0;
reg aux_d_flip_flop_97_1_q = 1'b1;
reg aux_mux_98 = 1'b0;
reg aux_mux_99 = 1'b0;
reg aux_mux_100 = 1'b0;
reg aux_mux_101 = 1'b0;
reg aux_mux_102 = 1'b0;
reg aux_mux_103 = 1'b0;
reg aux_mux_104 = 1'b0;
reg aux_mux_105 = 1'b0;
reg aux_d_flip_flop_106_0_q = 1'b0;
reg aux_d_flip_flop_106_1_q = 1'b1;
reg aux_d_flip_flop_107_0_q = 1'b0;
reg aux_d_flip_flop_107_1_q = 1'b1;
reg aux_d_flip_flop_108_0_q = 1'b0;
reg aux_d_flip_flop_108_1_q = 1'b1;
reg aux_d_flip_flop_109_0_q = 1'b0;
reg aux_d_flip_flop_109_1_q = 1'b1;
reg aux_d_flip_flop_110_0_q = 1'b0;
reg aux_d_flip_flop_110_1_q = 1'b1;
reg aux_d_flip_flop_111_0_q = 1'b0;
reg aux_d_flip_flop_111_1_q = 1'b1;
reg aux_d_flip_flop_112_0_q = 1'b0;
reg aux_d_flip_flop_112_1_q = 1'b1;
reg aux_d_flip_flop_113_0_q = 1'b0;
reg aux_d_flip_flop_113_1_q = 1'b1;
reg aux_mux_114 = 1'b0;
reg aux_mux_115 = 1'b0;
reg aux_mux_116 = 1'b0;
reg aux_mux_117 = 1'b0;
reg aux_mux_118 = 1'b0;
reg aux_mux_119 = 1'b0;
reg aux_mux_120 = 1'b0;
reg aux_mux_121 = 1'b0;
reg aux_d_flip_flop_122_0_q = 1'b0;
reg aux_d_flip_flop_122_1_q = 1'b1;
reg aux_d_flip_flop_123_0_q = 1'b0;
reg aux_d_flip_flop_123_1_q = 1'b1;
reg aux_d_flip_flop_124_0_q = 1'b0;
reg aux_d_flip_flop_124_1_q = 1'b1;
reg aux_d_flip_flop_125_0_q = 1'b0;
reg aux_d_flip_flop_125_1_q = 1'b1;
reg aux_d_flip_flop_126_0_q = 1'b0;
reg aux_d_flip_flop_126_1_q = 1'b1;
reg aux_d_flip_flop_127_0_q = 1'b0;
reg aux_d_flip_flop_127_1_q = 1'b1;
reg aux_d_flip_flop_128_0_q = 1'b0;
reg aux_d_flip_flop_128_1_q = 1'b1;
reg aux_d_flip_flop_129_0_q = 1'b0;
reg aux_d_flip_flop_129_1_q = 1'b1;
reg aux_mux_130 = 1'b0;
reg aux_mux_131 = 1'b0;
reg aux_mux_132 = 1'b0;
reg aux_mux_133 = 1'b0;
reg aux_mux_134 = 1'b0;
reg aux_mux_135 = 1'b0;
reg aux_mux_136 = 1'b0;
reg aux_mux_137 = 1'b0;
reg aux_mux_138 = 1'b0;
reg aux_mux_139 = 1'b0;
reg aux_mux_140 = 1'b0;
reg aux_mux_141 = 1'b0;
reg aux_mux_142 = 1'b0;
reg aux_mux_143 = 1'b0;
reg aux_mux_144 = 1'b0;
reg aux_mux_145 = 1'b0;
reg aux_mux_146 = 1'b0;
reg aux_mux_147 = 1'b0;
reg aux_mux_148 = 1'b0;
reg aux_mux_149 = 1'b0;
reg aux_mux_150 = 1'b0;
reg aux_mux_151 = 1'b0;
reg aux_mux_152 = 1'b0;
reg aux_mux_153 = 1'b0;

// Internal logic
level2_decoder_3to8 level2_decoder_3to8_inst_1 (
    .addr0(writeaddr0),
    .addr1(writeaddr1),
    .addr2(writeaddr2),
    .enable(1'b1),
    .out0(w_level2_decoder_3to8_inst_1_out0),
    .out1(w_level2_decoder_3to8_inst_1_out1),
    .out2(w_level2_decoder_3to8_inst_1_out2),
    .out3(w_level2_decoder_3to8_inst_1_out3),
    .out4(w_level2_decoder_3to8_inst_1_out4),
    .out5(w_level2_decoder_3to8_inst_1_out5),
    .out6(w_level2_decoder_3to8_inst_1_out6),
    .out7(w_level2_decoder_3to8_inst_1_out7)
);
assign aux_and_2 = (w_level2_decoder_3to8_inst_1_out0 & writeenable);
assign aux_and_3 = (w_level2_decoder_3to8_inst_1_out1 & writeenable);
assign aux_and_4 = (w_level2_decoder_3to8_inst_1_out2 & writeenable);
assign aux_and_5 = (w_level2_decoder_3to8_inst_1_out3 & writeenable);
assign aux_and_6 = (w_level2_decoder_3to8_inst_1_out4 & writeenable);
assign aux_and_7 = (w_level2_decoder_3to8_inst_1_out5 & writeenable);
assign aux_and_8 = (w_level2_decoder_3to8_inst_1_out6 & writeenable);
assign aux_and_9 = (w_level2_decoder_3to8_inst_1_out7 & writeenable);
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_10_0_q <= aux_mux_18;
            aux_d_flip_flop_10_1_q <= ~aux_mux_18;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_11_0_q <= aux_mux_19;
            aux_d_flip_flop_11_1_q <= ~aux_mux_19;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_12_0_q <= aux_mux_20;
            aux_d_flip_flop_12_1_q <= ~aux_mux_20;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_13_0_q <= aux_mux_21;
            aux_d_flip_flop_13_1_q <= ~aux_mux_21;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_14_0_q <= aux_mux_22;
            aux_d_flip_flop_14_1_q <= ~aux_mux_22;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_15_0_q <= aux_mux_23;
            aux_d_flip_flop_15_1_q <= ~aux_mux_23;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_16_0_q <= aux_mux_24;
            aux_d_flip_flop_16_1_q <= ~aux_mux_24;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_17_0_q <= aux_mux_25;
            aux_d_flip_flop_17_1_q <= ~aux_mux_25;
    end
    //End of D FlipFlop
    //Multiplexer
    always @(*)
    begin
        case({aux_and_2})
            1'd0: aux_mux_18 = aux_d_flip_flop_10_0_q;
            1'd1: aux_mux_18 = datain0;
            default: aux_mux_18 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_2})
            1'd0: aux_mux_19 = aux_d_flip_flop_11_0_q;
            1'd1: aux_mux_19 = datain1;
            default: aux_mux_19 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_2})
            1'd0: aux_mux_20 = aux_d_flip_flop_12_0_q;
            1'd1: aux_mux_20 = datain2;
            default: aux_mux_20 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_2})
            1'd0: aux_mux_21 = aux_d_flip_flop_13_0_q;
            1'd1: aux_mux_21 = datain3;
            default: aux_mux_21 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_2})
            1'd0: aux_mux_22 = aux_d_flip_flop_14_0_q;
            1'd1: aux_mux_22 = datain4;
            default: aux_mux_22 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_2})
            1'd0: aux_mux_23 = aux_d_flip_flop_15_0_q;
            1'd1: aux_mux_23 = datain5;
            default: aux_mux_23 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_2})
            1'd0: aux_mux_24 = aux_d_flip_flop_16_0_q;
            1'd1: aux_mux_24 = datain6;
            default: aux_mux_24 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_2})
            1'd0: aux_mux_25 = aux_d_flip_flop_17_0_q;
            1'd1: aux_mux_25 = datain7;
            default: aux_mux_25 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_26_0_q <= aux_mux_34;
            aux_d_flip_flop_26_1_q <= ~aux_mux_34;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_27_0_q <= aux_mux_35;
            aux_d_flip_flop_27_1_q <= ~aux_mux_35;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_28_0_q <= aux_mux_36;
            aux_d_flip_flop_28_1_q <= ~aux_mux_36;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_29_0_q <= aux_mux_37;
            aux_d_flip_flop_29_1_q <= ~aux_mux_37;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_30_0_q <= aux_mux_38;
            aux_d_flip_flop_30_1_q <= ~aux_mux_38;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_31_0_q <= aux_mux_39;
            aux_d_flip_flop_31_1_q <= ~aux_mux_39;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_32_0_q <= aux_mux_40;
            aux_d_flip_flop_32_1_q <= ~aux_mux_40;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_33_0_q <= aux_mux_41;
            aux_d_flip_flop_33_1_q <= ~aux_mux_41;
    end
    //End of D FlipFlop
    //Multiplexer
    always @(*)
    begin
        case({aux_and_3})
            1'd0: aux_mux_34 = aux_d_flip_flop_26_0_q;
            1'd1: aux_mux_34 = datain0;
            default: aux_mux_34 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_3})
            1'd0: aux_mux_35 = aux_d_flip_flop_27_0_q;
            1'd1: aux_mux_35 = datain1;
            default: aux_mux_35 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_3})
            1'd0: aux_mux_36 = aux_d_flip_flop_28_0_q;
            1'd1: aux_mux_36 = datain2;
            default: aux_mux_36 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_3})
            1'd0: aux_mux_37 = aux_d_flip_flop_29_0_q;
            1'd1: aux_mux_37 = datain3;
            default: aux_mux_37 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_3})
            1'd0: aux_mux_38 = aux_d_flip_flop_30_0_q;
            1'd1: aux_mux_38 = datain4;
            default: aux_mux_38 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_3})
            1'd0: aux_mux_39 = aux_d_flip_flop_31_0_q;
            1'd1: aux_mux_39 = datain5;
            default: aux_mux_39 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_3})
            1'd0: aux_mux_40 = aux_d_flip_flop_32_0_q;
            1'd1: aux_mux_40 = datain6;
            default: aux_mux_40 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_3})
            1'd0: aux_mux_41 = aux_d_flip_flop_33_0_q;
            1'd1: aux_mux_41 = datain7;
            default: aux_mux_41 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_42_0_q <= aux_mux_50;
            aux_d_flip_flop_42_1_q <= ~aux_mux_50;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_43_0_q <= aux_mux_51;
            aux_d_flip_flop_43_1_q <= ~aux_mux_51;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_44_0_q <= aux_mux_52;
            aux_d_flip_flop_44_1_q <= ~aux_mux_52;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_45_0_q <= aux_mux_53;
            aux_d_flip_flop_45_1_q <= ~aux_mux_53;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_46_0_q <= aux_mux_54;
            aux_d_flip_flop_46_1_q <= ~aux_mux_54;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_47_0_q <= aux_mux_55;
            aux_d_flip_flop_47_1_q <= ~aux_mux_55;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_48_0_q <= aux_mux_56;
            aux_d_flip_flop_48_1_q <= ~aux_mux_56;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_49_0_q <= aux_mux_57;
            aux_d_flip_flop_49_1_q <= ~aux_mux_57;
    end
    //End of D FlipFlop
    //Multiplexer
    always @(*)
    begin
        case({aux_and_4})
            1'd0: aux_mux_50 = aux_d_flip_flop_42_0_q;
            1'd1: aux_mux_50 = datain0;
            default: aux_mux_50 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_4})
            1'd0: aux_mux_51 = aux_d_flip_flop_43_0_q;
            1'd1: aux_mux_51 = datain1;
            default: aux_mux_51 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_4})
            1'd0: aux_mux_52 = aux_d_flip_flop_44_0_q;
            1'd1: aux_mux_52 = datain2;
            default: aux_mux_52 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_4})
            1'd0: aux_mux_53 = aux_d_flip_flop_45_0_q;
            1'd1: aux_mux_53 = datain3;
            default: aux_mux_53 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_4})
            1'd0: aux_mux_54 = aux_d_flip_flop_46_0_q;
            1'd1: aux_mux_54 = datain4;
            default: aux_mux_54 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_4})
            1'd0: aux_mux_55 = aux_d_flip_flop_47_0_q;
            1'd1: aux_mux_55 = datain5;
            default: aux_mux_55 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_4})
            1'd0: aux_mux_56 = aux_d_flip_flop_48_0_q;
            1'd1: aux_mux_56 = datain6;
            default: aux_mux_56 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_4})
            1'd0: aux_mux_57 = aux_d_flip_flop_49_0_q;
            1'd1: aux_mux_57 = datain7;
            default: aux_mux_57 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_58_0_q <= aux_mux_66;
            aux_d_flip_flop_58_1_q <= ~aux_mux_66;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_59_0_q <= aux_mux_67;
            aux_d_flip_flop_59_1_q <= ~aux_mux_67;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_60_0_q <= aux_mux_68;
            aux_d_flip_flop_60_1_q <= ~aux_mux_68;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_61_0_q <= aux_mux_69;
            aux_d_flip_flop_61_1_q <= ~aux_mux_69;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_62_0_q <= aux_mux_70;
            aux_d_flip_flop_62_1_q <= ~aux_mux_70;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_63_0_q <= aux_mux_71;
            aux_d_flip_flop_63_1_q <= ~aux_mux_71;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_64_0_q <= aux_mux_72;
            aux_d_flip_flop_64_1_q <= ~aux_mux_72;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_65_0_q <= aux_mux_73;
            aux_d_flip_flop_65_1_q <= ~aux_mux_73;
    end
    //End of D FlipFlop
    //Multiplexer
    always @(*)
    begin
        case({aux_and_5})
            1'd0: aux_mux_66 = aux_d_flip_flop_58_0_q;
            1'd1: aux_mux_66 = datain0;
            default: aux_mux_66 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_5})
            1'd0: aux_mux_67 = aux_d_flip_flop_59_0_q;
            1'd1: aux_mux_67 = datain1;
            default: aux_mux_67 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_5})
            1'd0: aux_mux_68 = aux_d_flip_flop_60_0_q;
            1'd1: aux_mux_68 = datain2;
            default: aux_mux_68 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_5})
            1'd0: aux_mux_69 = aux_d_flip_flop_61_0_q;
            1'd1: aux_mux_69 = datain3;
            default: aux_mux_69 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_5})
            1'd0: aux_mux_70 = aux_d_flip_flop_62_0_q;
            1'd1: aux_mux_70 = datain4;
            default: aux_mux_70 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_5})
            1'd0: aux_mux_71 = aux_d_flip_flop_63_0_q;
            1'd1: aux_mux_71 = datain5;
            default: aux_mux_71 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_5})
            1'd0: aux_mux_72 = aux_d_flip_flop_64_0_q;
            1'd1: aux_mux_72 = datain6;
            default: aux_mux_72 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_5})
            1'd0: aux_mux_73 = aux_d_flip_flop_65_0_q;
            1'd1: aux_mux_73 = datain7;
            default: aux_mux_73 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_74_0_q <= aux_mux_82;
            aux_d_flip_flop_74_1_q <= ~aux_mux_82;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_75_0_q <= aux_mux_83;
            aux_d_flip_flop_75_1_q <= ~aux_mux_83;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_76_0_q <= aux_mux_84;
            aux_d_flip_flop_76_1_q <= ~aux_mux_84;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_77_0_q <= aux_mux_85;
            aux_d_flip_flop_77_1_q <= ~aux_mux_85;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_78_0_q <= aux_mux_86;
            aux_d_flip_flop_78_1_q <= ~aux_mux_86;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_79_0_q <= aux_mux_87;
            aux_d_flip_flop_79_1_q <= ~aux_mux_87;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_80_0_q <= aux_mux_88;
            aux_d_flip_flop_80_1_q <= ~aux_mux_88;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_81_0_q <= aux_mux_89;
            aux_d_flip_flop_81_1_q <= ~aux_mux_89;
    end
    //End of D FlipFlop
    //Multiplexer
    always @(*)
    begin
        case({aux_and_6})
            1'd0: aux_mux_82 = aux_d_flip_flop_74_0_q;
            1'd1: aux_mux_82 = datain0;
            default: aux_mux_82 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_6})
            1'd0: aux_mux_83 = aux_d_flip_flop_75_0_q;
            1'd1: aux_mux_83 = datain1;
            default: aux_mux_83 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_6})
            1'd0: aux_mux_84 = aux_d_flip_flop_76_0_q;
            1'd1: aux_mux_84 = datain2;
            default: aux_mux_84 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_6})
            1'd0: aux_mux_85 = aux_d_flip_flop_77_0_q;
            1'd1: aux_mux_85 = datain3;
            default: aux_mux_85 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_6})
            1'd0: aux_mux_86 = aux_d_flip_flop_78_0_q;
            1'd1: aux_mux_86 = datain4;
            default: aux_mux_86 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_6})
            1'd0: aux_mux_87 = aux_d_flip_flop_79_0_q;
            1'd1: aux_mux_87 = datain5;
            default: aux_mux_87 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_6})
            1'd0: aux_mux_88 = aux_d_flip_flop_80_0_q;
            1'd1: aux_mux_88 = datain6;
            default: aux_mux_88 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_6})
            1'd0: aux_mux_89 = aux_d_flip_flop_81_0_q;
            1'd1: aux_mux_89 = datain7;
            default: aux_mux_89 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_90_0_q <= aux_mux_98;
            aux_d_flip_flop_90_1_q <= ~aux_mux_98;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_91_0_q <= aux_mux_99;
            aux_d_flip_flop_91_1_q <= ~aux_mux_99;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_92_0_q <= aux_mux_100;
            aux_d_flip_flop_92_1_q <= ~aux_mux_100;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_93_0_q <= aux_mux_101;
            aux_d_flip_flop_93_1_q <= ~aux_mux_101;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_94_0_q <= aux_mux_102;
            aux_d_flip_flop_94_1_q <= ~aux_mux_102;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_95_0_q <= aux_mux_103;
            aux_d_flip_flop_95_1_q <= ~aux_mux_103;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_96_0_q <= aux_mux_104;
            aux_d_flip_flop_96_1_q <= ~aux_mux_104;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_97_0_q <= aux_mux_105;
            aux_d_flip_flop_97_1_q <= ~aux_mux_105;
    end
    //End of D FlipFlop
    //Multiplexer
    always @(*)
    begin
        case({aux_and_7})
            1'd0: aux_mux_98 = aux_d_flip_flop_90_0_q;
            1'd1: aux_mux_98 = datain0;
            default: aux_mux_98 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_7})
            1'd0: aux_mux_99 = aux_d_flip_flop_91_0_q;
            1'd1: aux_mux_99 = datain1;
            default: aux_mux_99 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_7})
            1'd0: aux_mux_100 = aux_d_flip_flop_92_0_q;
            1'd1: aux_mux_100 = datain2;
            default: aux_mux_100 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_7})
            1'd0: aux_mux_101 = aux_d_flip_flop_93_0_q;
            1'd1: aux_mux_101 = datain3;
            default: aux_mux_101 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_7})
            1'd0: aux_mux_102 = aux_d_flip_flop_94_0_q;
            1'd1: aux_mux_102 = datain4;
            default: aux_mux_102 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_7})
            1'd0: aux_mux_103 = aux_d_flip_flop_95_0_q;
            1'd1: aux_mux_103 = datain5;
            default: aux_mux_103 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_7})
            1'd0: aux_mux_104 = aux_d_flip_flop_96_0_q;
            1'd1: aux_mux_104 = datain6;
            default: aux_mux_104 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_7})
            1'd0: aux_mux_105 = aux_d_flip_flop_97_0_q;
            1'd1: aux_mux_105 = datain7;
            default: aux_mux_105 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_106_0_q <= aux_mux_114;
            aux_d_flip_flop_106_1_q <= ~aux_mux_114;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_107_0_q <= aux_mux_115;
            aux_d_flip_flop_107_1_q <= ~aux_mux_115;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_108_0_q <= aux_mux_116;
            aux_d_flip_flop_108_1_q <= ~aux_mux_116;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_109_0_q <= aux_mux_117;
            aux_d_flip_flop_109_1_q <= ~aux_mux_117;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_110_0_q <= aux_mux_118;
            aux_d_flip_flop_110_1_q <= ~aux_mux_118;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_111_0_q <= aux_mux_119;
            aux_d_flip_flop_111_1_q <= ~aux_mux_119;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_112_0_q <= aux_mux_120;
            aux_d_flip_flop_112_1_q <= ~aux_mux_120;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_113_0_q <= aux_mux_121;
            aux_d_flip_flop_113_1_q <= ~aux_mux_121;
    end
    //End of D FlipFlop
    //Multiplexer
    always @(*)
    begin
        case({aux_and_8})
            1'd0: aux_mux_114 = aux_d_flip_flop_106_0_q;
            1'd1: aux_mux_114 = datain0;
            default: aux_mux_114 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_8})
            1'd0: aux_mux_115 = aux_d_flip_flop_107_0_q;
            1'd1: aux_mux_115 = datain1;
            default: aux_mux_115 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_8})
            1'd0: aux_mux_116 = aux_d_flip_flop_108_0_q;
            1'd1: aux_mux_116 = datain2;
            default: aux_mux_116 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_8})
            1'd0: aux_mux_117 = aux_d_flip_flop_109_0_q;
            1'd1: aux_mux_117 = datain3;
            default: aux_mux_117 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_8})
            1'd0: aux_mux_118 = aux_d_flip_flop_110_0_q;
            1'd1: aux_mux_118 = datain4;
            default: aux_mux_118 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_8})
            1'd0: aux_mux_119 = aux_d_flip_flop_111_0_q;
            1'd1: aux_mux_119 = datain5;
            default: aux_mux_119 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_8})
            1'd0: aux_mux_120 = aux_d_flip_flop_112_0_q;
            1'd1: aux_mux_120 = datain6;
            default: aux_mux_120 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_8})
            1'd0: aux_mux_121 = aux_d_flip_flop_113_0_q;
            1'd1: aux_mux_121 = datain7;
            default: aux_mux_121 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_122_0_q <= aux_mux_130;
            aux_d_flip_flop_122_1_q <= ~aux_mux_130;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_123_0_q <= aux_mux_131;
            aux_d_flip_flop_123_1_q <= ~aux_mux_131;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_124_0_q <= aux_mux_132;
            aux_d_flip_flop_124_1_q <= ~aux_mux_132;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_125_0_q <= aux_mux_133;
            aux_d_flip_flop_125_1_q <= ~aux_mux_133;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_126_0_q <= aux_mux_134;
            aux_d_flip_flop_126_1_q <= ~aux_mux_134;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_127_0_q <= aux_mux_135;
            aux_d_flip_flop_127_1_q <= ~aux_mux_135;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_128_0_q <= aux_mux_136;
            aux_d_flip_flop_128_1_q <= ~aux_mux_136;
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock)
    begin
            aux_d_flip_flop_129_0_q <= aux_mux_137;
            aux_d_flip_flop_129_1_q <= ~aux_mux_137;
    end
    //End of D FlipFlop
    //Multiplexer
    always @(*)
    begin
        case({aux_and_9})
            1'd0: aux_mux_130 = aux_d_flip_flop_122_0_q;
            1'd1: aux_mux_130 = datain0;
            default: aux_mux_130 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_9})
            1'd0: aux_mux_131 = aux_d_flip_flop_123_0_q;
            1'd1: aux_mux_131 = datain1;
            default: aux_mux_131 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_9})
            1'd0: aux_mux_132 = aux_d_flip_flop_124_0_q;
            1'd1: aux_mux_132 = datain2;
            default: aux_mux_132 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_9})
            1'd0: aux_mux_133 = aux_d_flip_flop_125_0_q;
            1'd1: aux_mux_133 = datain3;
            default: aux_mux_133 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_9})
            1'd0: aux_mux_134 = aux_d_flip_flop_126_0_q;
            1'd1: aux_mux_134 = datain4;
            default: aux_mux_134 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_9})
            1'd0: aux_mux_135 = aux_d_flip_flop_127_0_q;
            1'd1: aux_mux_135 = datain5;
            default: aux_mux_135 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_9})
            1'd0: aux_mux_136 = aux_d_flip_flop_128_0_q;
            1'd1: aux_mux_136 = datain6;
            default: aux_mux_136 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_and_9})
            1'd0: aux_mux_137 = aux_d_flip_flop_129_0_q;
            1'd1: aux_mux_137 = datain7;
            default: aux_mux_137 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr12, readaddr11, readaddr10})
            3'd0: aux_mux_138 = aux_d_flip_flop_10_0_q;
            3'd1: aux_mux_138 = aux_d_flip_flop_26_0_q;
            3'd2: aux_mux_138 = aux_d_flip_flop_42_0_q;
            3'd3: aux_mux_138 = aux_d_flip_flop_58_0_q;
            3'd4: aux_mux_138 = aux_d_flip_flop_74_0_q;
            3'd5: aux_mux_138 = aux_d_flip_flop_90_0_q;
            3'd6: aux_mux_138 = aux_d_flip_flop_106_0_q;
            3'd7: aux_mux_138 = aux_d_flip_flop_122_0_q;
            default: aux_mux_138 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr22, readaddr21, readaddr20})
            3'd0: aux_mux_139 = aux_d_flip_flop_10_0_q;
            3'd1: aux_mux_139 = aux_d_flip_flop_26_0_q;
            3'd2: aux_mux_139 = aux_d_flip_flop_42_0_q;
            3'd3: aux_mux_139 = aux_d_flip_flop_58_0_q;
            3'd4: aux_mux_139 = aux_d_flip_flop_74_0_q;
            3'd5: aux_mux_139 = aux_d_flip_flop_90_0_q;
            3'd6: aux_mux_139 = aux_d_flip_flop_106_0_q;
            3'd7: aux_mux_139 = aux_d_flip_flop_122_0_q;
            default: aux_mux_139 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr12, readaddr11, readaddr10})
            3'd0: aux_mux_140 = aux_d_flip_flop_11_0_q;
            3'd1: aux_mux_140 = aux_d_flip_flop_27_0_q;
            3'd2: aux_mux_140 = aux_d_flip_flop_43_0_q;
            3'd3: aux_mux_140 = aux_d_flip_flop_59_0_q;
            3'd4: aux_mux_140 = aux_d_flip_flop_75_0_q;
            3'd5: aux_mux_140 = aux_d_flip_flop_91_0_q;
            3'd6: aux_mux_140 = aux_d_flip_flop_107_0_q;
            3'd7: aux_mux_140 = aux_d_flip_flop_123_0_q;
            default: aux_mux_140 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr22, readaddr21, readaddr20})
            3'd0: aux_mux_141 = aux_d_flip_flop_11_0_q;
            3'd1: aux_mux_141 = aux_d_flip_flop_27_0_q;
            3'd2: aux_mux_141 = aux_d_flip_flop_43_0_q;
            3'd3: aux_mux_141 = aux_d_flip_flop_59_0_q;
            3'd4: aux_mux_141 = aux_d_flip_flop_75_0_q;
            3'd5: aux_mux_141 = aux_d_flip_flop_91_0_q;
            3'd6: aux_mux_141 = aux_d_flip_flop_107_0_q;
            3'd7: aux_mux_141 = aux_d_flip_flop_123_0_q;
            default: aux_mux_141 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr12, readaddr11, readaddr10})
            3'd0: aux_mux_142 = aux_d_flip_flop_12_0_q;
            3'd1: aux_mux_142 = aux_d_flip_flop_28_0_q;
            3'd2: aux_mux_142 = aux_d_flip_flop_44_0_q;
            3'd3: aux_mux_142 = aux_d_flip_flop_60_0_q;
            3'd4: aux_mux_142 = aux_d_flip_flop_76_0_q;
            3'd5: aux_mux_142 = aux_d_flip_flop_92_0_q;
            3'd6: aux_mux_142 = aux_d_flip_flop_108_0_q;
            3'd7: aux_mux_142 = aux_d_flip_flop_124_0_q;
            default: aux_mux_142 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr22, readaddr21, readaddr20})
            3'd0: aux_mux_143 = aux_d_flip_flop_12_0_q;
            3'd1: aux_mux_143 = aux_d_flip_flop_28_0_q;
            3'd2: aux_mux_143 = aux_d_flip_flop_44_0_q;
            3'd3: aux_mux_143 = aux_d_flip_flop_60_0_q;
            3'd4: aux_mux_143 = aux_d_flip_flop_76_0_q;
            3'd5: aux_mux_143 = aux_d_flip_flop_92_0_q;
            3'd6: aux_mux_143 = aux_d_flip_flop_108_0_q;
            3'd7: aux_mux_143 = aux_d_flip_flop_124_0_q;
            default: aux_mux_143 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr12, readaddr11, readaddr10})
            3'd0: aux_mux_144 = aux_d_flip_flop_13_0_q;
            3'd1: aux_mux_144 = aux_d_flip_flop_29_0_q;
            3'd2: aux_mux_144 = aux_d_flip_flop_45_0_q;
            3'd3: aux_mux_144 = aux_d_flip_flop_61_0_q;
            3'd4: aux_mux_144 = aux_d_flip_flop_77_0_q;
            3'd5: aux_mux_144 = aux_d_flip_flop_93_0_q;
            3'd6: aux_mux_144 = aux_d_flip_flop_109_0_q;
            3'd7: aux_mux_144 = aux_d_flip_flop_125_0_q;
            default: aux_mux_144 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr22, readaddr21, readaddr20})
            3'd0: aux_mux_145 = aux_d_flip_flop_13_0_q;
            3'd1: aux_mux_145 = aux_d_flip_flop_29_0_q;
            3'd2: aux_mux_145 = aux_d_flip_flop_45_0_q;
            3'd3: aux_mux_145 = aux_d_flip_flop_61_0_q;
            3'd4: aux_mux_145 = aux_d_flip_flop_77_0_q;
            3'd5: aux_mux_145 = aux_d_flip_flop_93_0_q;
            3'd6: aux_mux_145 = aux_d_flip_flop_109_0_q;
            3'd7: aux_mux_145 = aux_d_flip_flop_125_0_q;
            default: aux_mux_145 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr12, readaddr11, readaddr10})
            3'd0: aux_mux_146 = aux_d_flip_flop_14_0_q;
            3'd1: aux_mux_146 = aux_d_flip_flop_30_0_q;
            3'd2: aux_mux_146 = aux_d_flip_flop_46_0_q;
            3'd3: aux_mux_146 = aux_d_flip_flop_62_0_q;
            3'd4: aux_mux_146 = aux_d_flip_flop_78_0_q;
            3'd5: aux_mux_146 = aux_d_flip_flop_94_0_q;
            3'd6: aux_mux_146 = aux_d_flip_flop_110_0_q;
            3'd7: aux_mux_146 = aux_d_flip_flop_126_0_q;
            default: aux_mux_146 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr22, readaddr21, readaddr20})
            3'd0: aux_mux_147 = aux_d_flip_flop_14_0_q;
            3'd1: aux_mux_147 = aux_d_flip_flop_30_0_q;
            3'd2: aux_mux_147 = aux_d_flip_flop_46_0_q;
            3'd3: aux_mux_147 = aux_d_flip_flop_62_0_q;
            3'd4: aux_mux_147 = aux_d_flip_flop_78_0_q;
            3'd5: aux_mux_147 = aux_d_flip_flop_94_0_q;
            3'd6: aux_mux_147 = aux_d_flip_flop_110_0_q;
            3'd7: aux_mux_147 = aux_d_flip_flop_126_0_q;
            default: aux_mux_147 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr12, readaddr11, readaddr10})
            3'd0: aux_mux_148 = aux_d_flip_flop_15_0_q;
            3'd1: aux_mux_148 = aux_d_flip_flop_31_0_q;
            3'd2: aux_mux_148 = aux_d_flip_flop_47_0_q;
            3'd3: aux_mux_148 = aux_d_flip_flop_63_0_q;
            3'd4: aux_mux_148 = aux_d_flip_flop_79_0_q;
            3'd5: aux_mux_148 = aux_d_flip_flop_95_0_q;
            3'd6: aux_mux_148 = aux_d_flip_flop_111_0_q;
            3'd7: aux_mux_148 = aux_d_flip_flop_127_0_q;
            default: aux_mux_148 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr22, readaddr21, readaddr20})
            3'd0: aux_mux_149 = aux_d_flip_flop_15_0_q;
            3'd1: aux_mux_149 = aux_d_flip_flop_31_0_q;
            3'd2: aux_mux_149 = aux_d_flip_flop_47_0_q;
            3'd3: aux_mux_149 = aux_d_flip_flop_63_0_q;
            3'd4: aux_mux_149 = aux_d_flip_flop_79_0_q;
            3'd5: aux_mux_149 = aux_d_flip_flop_95_0_q;
            3'd6: aux_mux_149 = aux_d_flip_flop_111_0_q;
            3'd7: aux_mux_149 = aux_d_flip_flop_127_0_q;
            default: aux_mux_149 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr12, readaddr11, readaddr10})
            3'd0: aux_mux_150 = aux_d_flip_flop_16_0_q;
            3'd1: aux_mux_150 = aux_d_flip_flop_32_0_q;
            3'd2: aux_mux_150 = aux_d_flip_flop_48_0_q;
            3'd3: aux_mux_150 = aux_d_flip_flop_64_0_q;
            3'd4: aux_mux_150 = aux_d_flip_flop_80_0_q;
            3'd5: aux_mux_150 = aux_d_flip_flop_96_0_q;
            3'd6: aux_mux_150 = aux_d_flip_flop_112_0_q;
            3'd7: aux_mux_150 = aux_d_flip_flop_128_0_q;
            default: aux_mux_150 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr22, readaddr21, readaddr20})
            3'd0: aux_mux_151 = aux_d_flip_flop_16_0_q;
            3'd1: aux_mux_151 = aux_d_flip_flop_32_0_q;
            3'd2: aux_mux_151 = aux_d_flip_flop_48_0_q;
            3'd3: aux_mux_151 = aux_d_flip_flop_64_0_q;
            3'd4: aux_mux_151 = aux_d_flip_flop_80_0_q;
            3'd5: aux_mux_151 = aux_d_flip_flop_96_0_q;
            3'd6: aux_mux_151 = aux_d_flip_flop_112_0_q;
            3'd7: aux_mux_151 = aux_d_flip_flop_128_0_q;
            default: aux_mux_151 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr12, readaddr11, readaddr10})
            3'd0: aux_mux_152 = aux_d_flip_flop_17_0_q;
            3'd1: aux_mux_152 = aux_d_flip_flop_33_0_q;
            3'd2: aux_mux_152 = aux_d_flip_flop_49_0_q;
            3'd3: aux_mux_152 = aux_d_flip_flop_65_0_q;
            3'd4: aux_mux_152 = aux_d_flip_flop_81_0_q;
            3'd5: aux_mux_152 = aux_d_flip_flop_97_0_q;
            3'd6: aux_mux_152 = aux_d_flip_flop_113_0_q;
            3'd7: aux_mux_152 = aux_d_flip_flop_129_0_q;
            default: aux_mux_152 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({readaddr22, readaddr21, readaddr20})
            3'd0: aux_mux_153 = aux_d_flip_flop_17_0_q;
            3'd1: aux_mux_153 = aux_d_flip_flop_33_0_q;
            3'd2: aux_mux_153 = aux_d_flip_flop_49_0_q;
            3'd3: aux_mux_153 = aux_d_flip_flop_65_0_q;
            3'd4: aux_mux_153 = aux_d_flip_flop_81_0_q;
            3'd5: aux_mux_153 = aux_d_flip_flop_97_0_q;
            3'd6: aux_mux_153 = aux_d_flip_flop_113_0_q;
            3'd7: aux_mux_153 = aux_d_flip_flop_129_0_q;
            default: aux_mux_153 = 1'b0;
        endcase
    end
    //End of Multiplexer

assign readdata10 = aux_mux_138;
assign readdata11 = aux_mux_140;
assign readdata12 = aux_mux_142;
assign readdata13 = aux_mux_144;
assign readdata14 = aux_mux_146;
assign readdata15 = aux_mux_148;
assign readdata16 = aux_mux_150;
assign readdata17 = aux_mux_152;
assign readdata20 = aux_mux_139;
assign readdata21 = aux_mux_141;
assign readdata22 = aux_mux_143;
assign readdata23 = aux_mux_145;
assign readdata24 = aux_mux_147;
assign readdata25 = aux_mux_149;
assign readdata26 = aux_mux_151;
assign readdata27 = aux_mux_153;
endmodule

module level5_register_file_8x8 (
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
// IC instance: LEVEL5_REGISTER_FILE_8X8 (level5_register_file_8x8_ic)
wire w_level5_register_file_8x8_ic_inst_1_readdata10;
wire w_level5_register_file_8x8_ic_inst_1_readdata11;
wire w_level5_register_file_8x8_ic_inst_1_readdata12;
wire w_level5_register_file_8x8_ic_inst_1_readdata13;
wire w_level5_register_file_8x8_ic_inst_1_readdata14;
wire w_level5_register_file_8x8_ic_inst_1_readdata15;
wire w_level5_register_file_8x8_ic_inst_1_readdata16;
wire w_level5_register_file_8x8_ic_inst_1_readdata17;
wire w_level5_register_file_8x8_ic_inst_1_readdata20;
wire w_level5_register_file_8x8_ic_inst_1_readdata21;
wire w_level5_register_file_8x8_ic_inst_1_readdata22;
wire w_level5_register_file_8x8_ic_inst_1_readdata23;
wire w_level5_register_file_8x8_ic_inst_1_readdata24;
wire w_level5_register_file_8x8_ic_inst_1_readdata25;
wire w_level5_register_file_8x8_ic_inst_1_readdata26;
wire w_level5_register_file_8x8_ic_inst_1_readdata27;


// Assigning aux variables. //
level5_register_file_8x8_ic level5_register_file_8x8_ic_inst_1 (
    .writeaddr0(input_switch1),
    .writeaddr1(input_switch2),
    .writeaddr2(input_switch3),
    .readaddr10(input_switch4),
    .readaddr11(input_switch5),
    .readaddr12(input_switch6),
    .readaddr20(input_switch7),
    .readaddr21(input_switch8),
    .readaddr22(input_switch9),
    .datain0(input_switch10),
    .datain1(input_switch11),
    .datain2(input_switch12),
    .datain3(input_switch13),
    .datain4(input_switch14),
    .datain5(input_switch15),
    .datain6(input_switch16),
    .datain7(input_switch17),
    .writeenable(input_switch18),
    .clock(input_switch19),
    .readdata10(w_level5_register_file_8x8_ic_inst_1_readdata10),
    .readdata11(w_level5_register_file_8x8_ic_inst_1_readdata11),
    .readdata12(w_level5_register_file_8x8_ic_inst_1_readdata12),
    .readdata13(w_level5_register_file_8x8_ic_inst_1_readdata13),
    .readdata14(w_level5_register_file_8x8_ic_inst_1_readdata14),
    .readdata15(w_level5_register_file_8x8_ic_inst_1_readdata15),
    .readdata16(w_level5_register_file_8x8_ic_inst_1_readdata16),
    .readdata17(w_level5_register_file_8x8_ic_inst_1_readdata17),
    .readdata20(w_level5_register_file_8x8_ic_inst_1_readdata20),
    .readdata21(w_level5_register_file_8x8_ic_inst_1_readdata21),
    .readdata22(w_level5_register_file_8x8_ic_inst_1_readdata22),
    .readdata23(w_level5_register_file_8x8_ic_inst_1_readdata23),
    .readdata24(w_level5_register_file_8x8_ic_inst_1_readdata24),
    .readdata25(w_level5_register_file_8x8_ic_inst_1_readdata25),
    .readdata26(w_level5_register_file_8x8_ic_inst_1_readdata26),
    .readdata27(w_level5_register_file_8x8_ic_inst_1_readdata27)
);

// Writing output data. //
assign led1_1 = w_level5_register_file_8x8_ic_inst_1_readdata10;
assign led2_1 = w_level5_register_file_8x8_ic_inst_1_readdata11;
assign led3_1 = w_level5_register_file_8x8_ic_inst_1_readdata12;
assign led4_1 = w_level5_register_file_8x8_ic_inst_1_readdata13;
assign led5_1 = w_level5_register_file_8x8_ic_inst_1_readdata14;
assign led6_1 = w_level5_register_file_8x8_ic_inst_1_readdata15;
assign led7_1 = w_level5_register_file_8x8_ic_inst_1_readdata16;
assign led8_1 = w_level5_register_file_8x8_ic_inst_1_readdata17;
assign led9_1 = w_level5_register_file_8x8_ic_inst_1_readdata20;
assign led10_1 = w_level5_register_file_8x8_ic_inst_1_readdata21;
assign led11_1 = w_level5_register_file_8x8_ic_inst_1_readdata22;
assign led12_1 = w_level5_register_file_8x8_ic_inst_1_readdata23;
assign led13_1 = w_level5_register_file_8x8_ic_inst_1_readdata24;
assign led14_1 = w_level5_register_file_8x8_ic_inst_1_readdata25;
assign led15_1 = w_level5_register_file_8x8_ic_inst_1_readdata26;
assign led16_1 = w_level5_register_file_8x8_ic_inst_1_readdata27;
endmodule
