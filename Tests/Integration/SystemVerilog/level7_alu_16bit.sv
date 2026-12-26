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

// Module for ADD (generated from level4_ripple_adder_4bit.panda)
module level4_ripple_adder_4bit (
    input a0,
    input a1,
    input a2,
    input a3,
    input b0,
    input b1,
    input b2,
    input b3,
    input carryin,
    output sum0,
    output sum1,
    output sum2,
    output sum3,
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
wire aux_node_29;
wire aux_node_30;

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
assign aux_node_29 = w_level2_full_adder_1bit_inst_22_carryout;
assign aux_node_30 = aux_node_29;

assign sum0 = aux_node_7;
assign sum1 = aux_node_14;
assign sum2 = aux_node_21;
assign sum3 = aux_node_28;
assign carryout = aux_node_30;
endmodule

// Module for LOW (generated from level4_ripple_alu_4bit.panda)
module level4_ripple_alu_4bit (
    input a0,
    input a1,
    input a2,
    input a3,
    input b0,
    input b1,
    input b2,
    input b3,
    input carryin,
    input subcarryin,
    output resultadd0,
    output resultadd1,
    output resultadd2,
    output resultadd3,
    output resultsub0,
    output resultsub1,
    output resultsub2,
    output resultsub3,
    output resultand0,
    output resultand1,
    output resultand2,
    output resultand3,
    output resultor0,
    output resultor1,
    output resultor2,
    output resultor3,
    output carryout,
    output subcarryout
);

// IC instance: ADD (level4_ripple_adder_4bit)
wire w_level4_ripple_adder_4bit_inst_1_sum0;
wire w_level4_ripple_adder_4bit_inst_1_sum1;
wire w_level4_ripple_adder_4bit_inst_1_sum2;
wire w_level4_ripple_adder_4bit_inst_1_sum3;
wire w_level4_ripple_adder_4bit_inst_1_carryout;
// IC instance: SUBTRACT (level4_ripple_adder_4bit)
wire w_level4_ripple_adder_4bit_inst_2_sum0;
wire w_level4_ripple_adder_4bit_inst_2_sum1;
wire w_level4_ripple_adder_4bit_inst_2_sum2;
wire w_level4_ripple_adder_4bit_inst_2_sum3;
wire w_level4_ripple_adder_4bit_inst_2_carryout;
wire aux_and_3;
wire aux_and_4;
wire aux_and_5;
wire aux_and_6;
wire aux_or_7;
wire aux_or_8;
wire aux_or_9;
wire aux_or_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_not_17;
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
wire aux_not_28;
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
wire aux_not_39;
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
wire aux_not_50;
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

// Internal logic
level4_ripple_adder_4bit level4_ripple_adder_4bit_inst_1 (
    .a0(aux_node_12),
    .a1(aux_node_23),
    .a2(aux_node_34),
    .a3(aux_node_45),
    .b0(aux_node_18),
    .b1(aux_node_29),
    .b2(aux_node_40),
    .b3(aux_node_51),
    .carryin(aux_node_56),
    .sum0(w_level4_ripple_adder_4bit_inst_1_sum0),
    .sum1(w_level4_ripple_adder_4bit_inst_1_sum1),
    .sum2(w_level4_ripple_adder_4bit_inst_1_sum2),
    .sum3(w_level4_ripple_adder_4bit_inst_1_sum3),
    .carryout(w_level4_ripple_adder_4bit_inst_1_carryout)
);
level4_ripple_adder_4bit level4_ripple_adder_4bit_inst_2 (
    .a0(aux_node_13),
    .a1(aux_node_24),
    .a2(aux_node_35),
    .a3(aux_node_46),
    .b0(aux_node_21),
    .b1(aux_node_32),
    .b2(aux_node_43),
    .b3(aux_node_54),
    .carryin(aux_node_58),
    .sum0(w_level4_ripple_adder_4bit_inst_2_sum0),
    .sum1(w_level4_ripple_adder_4bit_inst_2_sum1),
    .sum2(w_level4_ripple_adder_4bit_inst_2_sum2),
    .sum3(w_level4_ripple_adder_4bit_inst_2_sum3),
    .carryout(w_level4_ripple_adder_4bit_inst_2_carryout)
);
assign aux_and_3 = (aux_node_14 & aux_node_19);
assign aux_and_4 = (aux_node_25 & aux_node_30);
assign aux_and_5 = (aux_node_36 & aux_node_41);
assign aux_and_6 = (aux_node_47 & aux_node_52);
assign aux_or_7 = (aux_node_15 | aux_node_20);
assign aux_or_8 = (aux_node_26 | aux_node_31);
assign aux_or_9 = (aux_node_37 | aux_node_42);
assign aux_or_10 = (aux_node_48 | aux_node_53);
assign aux_node_11 = a0;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = b0;
assign aux_not_17 = ~aux_node_16;
assign aux_node_18 = aux_node_16;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_not_17;
assign aux_node_22 = a1;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = b1;
assign aux_not_28 = ~aux_node_27;
assign aux_node_29 = aux_node_27;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_not_28;
assign aux_node_33 = a2;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = b2;
assign aux_not_39 = ~aux_node_38;
assign aux_node_40 = aux_node_38;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_not_39;
assign aux_node_44 = a3;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = b3;
assign aux_not_50 = ~aux_node_49;
assign aux_node_51 = aux_node_49;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = aux_not_50;
assign aux_node_55 = carryin;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = subcarryin;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = w_level4_ripple_adder_4bit_inst_1_carryout;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = w_level4_ripple_adder_4bit_inst_2_carryout;
assign aux_node_62 = aux_node_61;

assign resultadd0 = w_level4_ripple_adder_4bit_inst_1_sum0;
assign resultadd1 = w_level4_ripple_adder_4bit_inst_1_sum1;
assign resultadd2 = w_level4_ripple_adder_4bit_inst_1_sum2;
assign resultadd3 = w_level4_ripple_adder_4bit_inst_1_sum3;
assign resultsub0 = w_level4_ripple_adder_4bit_inst_2_sum0;
assign resultsub1 = w_level4_ripple_adder_4bit_inst_2_sum1;
assign resultsub2 = w_level4_ripple_adder_4bit_inst_2_sum2;
assign resultsub3 = w_level4_ripple_adder_4bit_inst_2_sum3;
assign resultand0 = aux_and_3;
assign resultand1 = aux_and_4;
assign resultand2 = aux_and_5;
assign resultand3 = aux_and_6;
assign resultor0 = aux_or_7;
assign resultor1 = aux_or_8;
assign resultor2 = aux_or_9;
assign resultor3 = aux_or_10;
assign carryout = aux_node_60;
assign subcarryout = aux_node_62;
endmodule

// Module for LOW (generated from level6_alu_8bit.panda)
module level6_alu_8bit (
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
    input aluop0,
    input aluop1,
    input aluop2,
    input carryin,
    input subcarryin,
    input shrin,
    input shlin,
    output result0,
    output result1,
    output result2,
    output result3,
    output result4,
    output result5,
    output result6,
    output result7,
    output zero,
    output sign,
    output carryout,
    output subcarryout
);

// IC instance: LOW (level4_ripple_alu_4bit)
wire w_level4_ripple_alu_4bit_inst_1_resultadd0;
wire w_level4_ripple_alu_4bit_inst_1_resultadd1;
wire w_level4_ripple_alu_4bit_inst_1_resultadd2;
wire w_level4_ripple_alu_4bit_inst_1_resultadd3;
wire w_level4_ripple_alu_4bit_inst_1_resultsub0;
wire w_level4_ripple_alu_4bit_inst_1_resultsub1;
wire w_level4_ripple_alu_4bit_inst_1_resultsub2;
wire w_level4_ripple_alu_4bit_inst_1_resultsub3;
wire w_level4_ripple_alu_4bit_inst_1_resultand0;
wire w_level4_ripple_alu_4bit_inst_1_resultand1;
wire w_level4_ripple_alu_4bit_inst_1_resultand2;
wire w_level4_ripple_alu_4bit_inst_1_resultand3;
wire w_level4_ripple_alu_4bit_inst_1_resultor0;
wire w_level4_ripple_alu_4bit_inst_1_resultor1;
wire w_level4_ripple_alu_4bit_inst_1_resultor2;
wire w_level4_ripple_alu_4bit_inst_1_resultor3;
wire w_level4_ripple_alu_4bit_inst_1_carryout;
wire w_level4_ripple_alu_4bit_inst_1_subcarryout;
// IC instance: HIGH (level4_ripple_alu_4bit)
wire w_level4_ripple_alu_4bit_inst_2_resultadd0;
wire w_level4_ripple_alu_4bit_inst_2_resultadd1;
wire w_level4_ripple_alu_4bit_inst_2_resultadd2;
wire w_level4_ripple_alu_4bit_inst_2_resultadd3;
wire w_level4_ripple_alu_4bit_inst_2_resultsub0;
wire w_level4_ripple_alu_4bit_inst_2_resultsub1;
wire w_level4_ripple_alu_4bit_inst_2_resultsub2;
wire w_level4_ripple_alu_4bit_inst_2_resultsub3;
wire w_level4_ripple_alu_4bit_inst_2_resultand0;
wire w_level4_ripple_alu_4bit_inst_2_resultand1;
wire w_level4_ripple_alu_4bit_inst_2_resultand2;
wire w_level4_ripple_alu_4bit_inst_2_resultand3;
wire w_level4_ripple_alu_4bit_inst_2_resultor0;
wire w_level4_ripple_alu_4bit_inst_2_resultor1;
wire w_level4_ripple_alu_4bit_inst_2_resultor2;
wire w_level4_ripple_alu_4bit_inst_2_resultor3;
wire w_level4_ripple_alu_4bit_inst_2_carryout;
wire w_level4_ripple_alu_4bit_inst_2_subcarryout;
wire aux_not_3;
wire aux_xor_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_not_14;
wire aux_xor_15;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;
wire aux_node_22;
wire aux_node_23;
wire aux_node_24;
wire aux_not_25;
wire aux_xor_26;
wire aux_node_27;
wire aux_node_28;
wire aux_node_29;
wire aux_node_30;
wire aux_node_31;
wire aux_node_32;
wire aux_node_33;
wire aux_node_34;
wire aux_node_35;
wire aux_not_36;
wire aux_xor_37;
wire aux_node_38;
wire aux_node_39;
wire aux_node_40;
wire aux_node_41;
wire aux_node_42;
wire aux_node_43;
wire aux_node_44;
wire aux_node_45;
wire aux_node_46;
wire aux_not_47;
wire aux_xor_48;
wire aux_node_49;
wire aux_node_50;
wire aux_node_51;
wire aux_node_52;
wire aux_node_53;
wire aux_node_54;
wire aux_node_55;
wire aux_node_56;
wire aux_node_57;
wire aux_not_58;
wire aux_xor_59;
wire aux_node_60;
wire aux_node_61;
wire aux_node_62;
wire aux_node_63;
wire aux_node_64;
wire aux_node_65;
wire aux_node_66;
wire aux_node_67;
wire aux_node_68;
wire aux_not_69;
wire aux_xor_70;
wire aux_node_71;
wire aux_node_72;
wire aux_node_73;
wire aux_node_74;
wire aux_node_75;
wire aux_node_76;
wire aux_node_77;
wire aux_node_78;
wire aux_node_79;
wire aux_not_80;
wire aux_xor_81;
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
reg aux_mux_109 = 1'b0;
reg aux_mux_110 = 1'b0;
reg aux_mux_111 = 1'b0;
reg aux_mux_112 = 1'b0;
reg aux_mux_113 = 1'b0;
reg aux_mux_114 = 1'b0;
reg aux_mux_115 = 1'b0;
reg aux_mux_116 = 1'b0;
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
wire aux_nor_168;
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

// Internal logic
level4_ripple_alu_4bit level4_ripple_alu_4bit_inst_1 (
    .a0(aux_node_6),
    .a1(aux_node_17),
    .a2(aux_node_28),
    .a3(aux_node_39),
    .b0(aux_node_12),
    .b1(aux_node_23),
    .b2(aux_node_34),
    .b3(aux_node_45),
    .carryin(aux_node_92),
    .subcarryin(aux_node_94),
    .resultadd0(w_level4_ripple_alu_4bit_inst_1_resultadd0),
    .resultadd1(w_level4_ripple_alu_4bit_inst_1_resultadd1),
    .resultadd2(w_level4_ripple_alu_4bit_inst_1_resultadd2),
    .resultadd3(w_level4_ripple_alu_4bit_inst_1_resultadd3),
    .resultsub0(w_level4_ripple_alu_4bit_inst_1_resultsub0),
    .resultsub1(w_level4_ripple_alu_4bit_inst_1_resultsub1),
    .resultsub2(w_level4_ripple_alu_4bit_inst_1_resultsub2),
    .resultsub3(w_level4_ripple_alu_4bit_inst_1_resultsub3),
    .resultand0(w_level4_ripple_alu_4bit_inst_1_resultand0),
    .resultand1(w_level4_ripple_alu_4bit_inst_1_resultand1),
    .resultand2(w_level4_ripple_alu_4bit_inst_1_resultand2),
    .resultand3(w_level4_ripple_alu_4bit_inst_1_resultand3),
    .resultor0(w_level4_ripple_alu_4bit_inst_1_resultor0),
    .resultor1(w_level4_ripple_alu_4bit_inst_1_resultor1),
    .resultor2(w_level4_ripple_alu_4bit_inst_1_resultor2),
    .resultor3(w_level4_ripple_alu_4bit_inst_1_resultor3),
    .carryout(w_level4_ripple_alu_4bit_inst_1_carryout),
    .subcarryout(w_level4_ripple_alu_4bit_inst_1_subcarryout)
);
level4_ripple_alu_4bit level4_ripple_alu_4bit_inst_2 (
    .a0(aux_node_50),
    .a1(aux_node_61),
    .a2(aux_node_72),
    .a3(aux_node_83),
    .b0(aux_node_56),
    .b1(aux_node_67),
    .b2(aux_node_78),
    .b3(aux_node_89),
    .carryin(aux_node_108),
    .subcarryin(aux_node_104),
    .resultadd0(w_level4_ripple_alu_4bit_inst_2_resultadd0),
    .resultadd1(w_level4_ripple_alu_4bit_inst_2_resultadd1),
    .resultadd2(w_level4_ripple_alu_4bit_inst_2_resultadd2),
    .resultadd3(w_level4_ripple_alu_4bit_inst_2_resultadd3),
    .resultsub0(w_level4_ripple_alu_4bit_inst_2_resultsub0),
    .resultsub1(w_level4_ripple_alu_4bit_inst_2_resultsub1),
    .resultsub2(w_level4_ripple_alu_4bit_inst_2_resultsub2),
    .resultsub3(w_level4_ripple_alu_4bit_inst_2_resultsub3),
    .resultand0(w_level4_ripple_alu_4bit_inst_2_resultand0),
    .resultand1(w_level4_ripple_alu_4bit_inst_2_resultand1),
    .resultand2(w_level4_ripple_alu_4bit_inst_2_resultand2),
    .resultand3(w_level4_ripple_alu_4bit_inst_2_resultand3),
    .resultor0(w_level4_ripple_alu_4bit_inst_2_resultor0),
    .resultor1(w_level4_ripple_alu_4bit_inst_2_resultor1),
    .resultor2(w_level4_ripple_alu_4bit_inst_2_resultor2),
    .resultor3(w_level4_ripple_alu_4bit_inst_2_resultor3),
    .carryout(w_level4_ripple_alu_4bit_inst_2_carryout),
    .subcarryout(w_level4_ripple_alu_4bit_inst_2_subcarryout)
);
assign aux_not_3 = ~aux_node_8;
assign aux_xor_4 = (aux_node_7 ^ aux_node_13);
assign aux_node_5 = a0;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = b0;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_not_14 = ~aux_node_19;
assign aux_xor_15 = (aux_node_18 ^ aux_node_24);
assign aux_node_16 = a1;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = b1;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_not_25 = ~aux_node_30;
assign aux_xor_26 = (aux_node_29 ^ aux_node_35);
assign aux_node_27 = a2;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = b2;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_not_36 = ~aux_node_41;
assign aux_xor_37 = (aux_node_40 ^ aux_node_46);
assign aux_node_38 = a3;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = b3;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_not_47 = ~aux_node_52;
assign aux_xor_48 = (aux_node_51 ^ aux_node_57);
assign aux_node_49 = a4;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = b4;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = aux_node_56;
assign aux_not_58 = ~aux_node_63;
assign aux_xor_59 = (aux_node_62 ^ aux_node_68);
assign aux_node_60 = a5;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_node_62;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = b5;
assign aux_node_67 = aux_node_66;
assign aux_node_68 = aux_node_67;
assign aux_not_69 = ~aux_node_74;
assign aux_xor_70 = (aux_node_73 ^ aux_node_79);
assign aux_node_71 = a6;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = aux_node_72;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = b6;
assign aux_node_78 = aux_node_77;
assign aux_node_79 = aux_node_78;
assign aux_not_80 = ~aux_node_85;
assign aux_xor_81 = (aux_node_84 ^ aux_node_90);
assign aux_node_82 = a7;
assign aux_node_83 = aux_node_82;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = aux_node_84;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = aux_node_86;
assign aux_node_88 = b7;
assign aux_node_89 = aux_node_88;
assign aux_node_90 = aux_node_89;
assign aux_node_91 = carryin;
assign aux_node_92 = aux_node_91;
assign aux_node_93 = subcarryin;
assign aux_node_94 = aux_node_93;
assign aux_node_95 = shrin;
assign aux_node_96 = aux_node_95;
assign aux_node_97 = aux_node_96;
assign aux_node_98 = shlin;
assign aux_node_99 = aux_node_98;
assign aux_node_100 = aux_node_99;
assign aux_node_101 = w_level4_ripple_alu_4bit_inst_1_subcarryout;
assign aux_node_102 = aux_node_101;
assign aux_node_103 = aux_node_102;
assign aux_node_104 = aux_node_103;
assign aux_node_105 = w_level4_ripple_alu_4bit_inst_1_carryout;
assign aux_node_106 = aux_node_105;
assign aux_node_107 = aux_node_106;
assign aux_node_108 = aux_node_107;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_167, aux_node_150, aux_node_133})
            3'd0: aux_mux_109 = w_level4_ripple_alu_4bit_inst_1_resultadd0;
            3'd1: aux_mux_109 = w_level4_ripple_alu_4bit_inst_1_resultsub0;
            3'd2: aux_mux_109 = w_level4_ripple_alu_4bit_inst_1_resultand0;
            3'd3: aux_mux_109 = w_level4_ripple_alu_4bit_inst_1_resultor0;
            3'd4: aux_mux_109 = aux_xor_4;
            3'd5: aux_mux_109 = aux_not_3;
            3'd6: aux_mux_109 = aux_node_100;
            3'd7: aux_mux_109 = aux_node_21;
            default: aux_mux_109 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_165, aux_node_148, aux_node_131})
            3'd0: aux_mux_110 = w_level4_ripple_alu_4bit_inst_1_resultadd1;
            3'd1: aux_mux_110 = w_level4_ripple_alu_4bit_inst_1_resultsub1;
            3'd2: aux_mux_110 = w_level4_ripple_alu_4bit_inst_1_resultand1;
            3'd3: aux_mux_110 = w_level4_ripple_alu_4bit_inst_1_resultor1;
            3'd4: aux_mux_110 = aux_xor_15;
            3'd5: aux_mux_110 = aux_not_14;
            3'd6: aux_mux_110 = aux_node_10;
            3'd7: aux_mux_110 = aux_node_32;
            default: aux_mux_110 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_163, aux_node_146, aux_node_129})
            3'd0: aux_mux_111 = w_level4_ripple_alu_4bit_inst_1_resultadd2;
            3'd1: aux_mux_111 = w_level4_ripple_alu_4bit_inst_1_resultsub2;
            3'd2: aux_mux_111 = w_level4_ripple_alu_4bit_inst_1_resultand2;
            3'd3: aux_mux_111 = w_level4_ripple_alu_4bit_inst_1_resultor2;
            3'd4: aux_mux_111 = aux_xor_26;
            3'd5: aux_mux_111 = aux_not_25;
            3'd6: aux_mux_111 = aux_node_21;
            3'd7: aux_mux_111 = aux_node_43;
            default: aux_mux_111 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_161, aux_node_144, aux_node_127})
            3'd0: aux_mux_112 = w_level4_ripple_alu_4bit_inst_1_resultadd3;
            3'd1: aux_mux_112 = w_level4_ripple_alu_4bit_inst_1_resultsub3;
            3'd2: aux_mux_112 = w_level4_ripple_alu_4bit_inst_1_resultand3;
            3'd3: aux_mux_112 = w_level4_ripple_alu_4bit_inst_1_resultor3;
            3'd4: aux_mux_112 = aux_xor_37;
            3'd5: aux_mux_112 = aux_not_36;
            3'd6: aux_mux_112 = aux_node_32;
            3'd7: aux_mux_112 = aux_node_54;
            default: aux_mux_112 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_159, aux_node_142, aux_node_125})
            3'd0: aux_mux_113 = w_level4_ripple_alu_4bit_inst_2_resultadd0;
            3'd1: aux_mux_113 = w_level4_ripple_alu_4bit_inst_2_resultsub0;
            3'd2: aux_mux_113 = w_level4_ripple_alu_4bit_inst_2_resultand0;
            3'd3: aux_mux_113 = w_level4_ripple_alu_4bit_inst_2_resultor0;
            3'd4: aux_mux_113 = aux_xor_48;
            3'd5: aux_mux_113 = aux_not_47;
            3'd6: aux_mux_113 = aux_node_43;
            3'd7: aux_mux_113 = aux_node_65;
            default: aux_mux_113 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_157, aux_node_140, aux_node_123})
            3'd0: aux_mux_114 = w_level4_ripple_alu_4bit_inst_2_resultadd1;
            3'd1: aux_mux_114 = w_level4_ripple_alu_4bit_inst_2_resultsub1;
            3'd2: aux_mux_114 = w_level4_ripple_alu_4bit_inst_2_resultand1;
            3'd3: aux_mux_114 = w_level4_ripple_alu_4bit_inst_2_resultor1;
            3'd4: aux_mux_114 = aux_xor_59;
            3'd5: aux_mux_114 = aux_not_58;
            3'd6: aux_mux_114 = aux_node_54;
            3'd7: aux_mux_114 = aux_node_76;
            default: aux_mux_114 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_155, aux_node_138, aux_node_121})
            3'd0: aux_mux_115 = w_level4_ripple_alu_4bit_inst_2_resultadd2;
            3'd1: aux_mux_115 = w_level4_ripple_alu_4bit_inst_2_resultsub2;
            3'd2: aux_mux_115 = w_level4_ripple_alu_4bit_inst_2_resultand2;
            3'd3: aux_mux_115 = w_level4_ripple_alu_4bit_inst_2_resultor2;
            3'd4: aux_mux_115 = aux_xor_70;
            3'd5: aux_mux_115 = aux_not_69;
            3'd6: aux_mux_115 = aux_node_65;
            3'd7: aux_mux_115 = aux_node_87;
            default: aux_mux_115 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_153, aux_node_136, aux_node_119})
            3'd0: aux_mux_116 = w_level4_ripple_alu_4bit_inst_2_resultadd3;
            3'd1: aux_mux_116 = w_level4_ripple_alu_4bit_inst_2_resultsub3;
            3'd2: aux_mux_116 = w_level4_ripple_alu_4bit_inst_2_resultand3;
            3'd3: aux_mux_116 = w_level4_ripple_alu_4bit_inst_2_resultor3;
            3'd4: aux_mux_116 = aux_xor_81;
            3'd5: aux_mux_116 = aux_not_80;
            3'd6: aux_mux_116 = aux_node_76;
            3'd7: aux_mux_116 = aux_node_97;
            default: aux_mux_116 = 1'b0;
        endcase
    end
    //End of Multiplexer
assign aux_node_117 = aluop0;
assign aux_node_118 = aux_node_117;
assign aux_node_119 = aux_node_118;
assign aux_node_120 = aux_node_118;
assign aux_node_121 = aux_node_120;
assign aux_node_122 = aux_node_120;
assign aux_node_123 = aux_node_122;
assign aux_node_124 = aux_node_122;
assign aux_node_125 = aux_node_124;
assign aux_node_126 = aux_node_124;
assign aux_node_127 = aux_node_126;
assign aux_node_128 = aux_node_126;
assign aux_node_129 = aux_node_128;
assign aux_node_130 = aux_node_128;
assign aux_node_131 = aux_node_130;
assign aux_node_132 = aux_node_130;
assign aux_node_133 = aux_node_132;
assign aux_node_134 = aluop1;
assign aux_node_135 = aux_node_134;
assign aux_node_136 = aux_node_135;
assign aux_node_137 = aux_node_135;
assign aux_node_138 = aux_node_137;
assign aux_node_139 = aux_node_137;
assign aux_node_140 = aux_node_139;
assign aux_node_141 = aux_node_139;
assign aux_node_142 = aux_node_141;
assign aux_node_143 = aux_node_141;
assign aux_node_144 = aux_node_143;
assign aux_node_145 = aux_node_143;
assign aux_node_146 = aux_node_145;
assign aux_node_147 = aux_node_145;
assign aux_node_148 = aux_node_147;
assign aux_node_149 = aux_node_147;
assign aux_node_150 = aux_node_149;
assign aux_node_151 = aluop2;
assign aux_node_152 = aux_node_151;
assign aux_node_153 = aux_node_152;
assign aux_node_154 = aux_node_152;
assign aux_node_155 = aux_node_154;
assign aux_node_156 = aux_node_154;
assign aux_node_157 = aux_node_156;
assign aux_node_158 = aux_node_156;
assign aux_node_159 = aux_node_158;
assign aux_node_160 = aux_node_158;
assign aux_node_161 = aux_node_160;
assign aux_node_162 = aux_node_160;
assign aux_node_163 = aux_node_162;
assign aux_node_164 = aux_node_162;
assign aux_node_165 = aux_node_164;
assign aux_node_166 = aux_node_164;
assign aux_node_167 = aux_node_166;
assign aux_nor_168 = ~(aux_node_171 | aux_node_173 | aux_node_175 | aux_node_177 | aux_node_179 | aux_node_181 | aux_node_183 | aux_node_185);
assign aux_node_169 = aux_mux_116;
assign aux_node_170 = aux_mux_109;
assign aux_node_171 = aux_node_170;
assign aux_node_172 = aux_mux_110;
assign aux_node_173 = aux_node_172;
assign aux_node_174 = aux_mux_111;
assign aux_node_175 = aux_node_174;
assign aux_node_176 = aux_mux_112;
assign aux_node_177 = aux_node_176;
assign aux_node_178 = aux_mux_113;
assign aux_node_179 = aux_node_178;
assign aux_node_180 = aux_mux_114;
assign aux_node_181 = aux_node_180;
assign aux_node_182 = aux_mux_115;
assign aux_node_183 = aux_node_182;
assign aux_node_184 = aux_node_169;
assign aux_node_185 = aux_node_184;
assign aux_node_186 = aux_node_169;
assign aux_node_187 = w_level4_ripple_alu_4bit_inst_2_subcarryout;
assign aux_node_188 = aux_node_187;

assign result0 = aux_node_170;
assign result1 = aux_node_172;
assign result2 = aux_node_174;
assign result3 = aux_node_176;
assign result4 = aux_node_178;
assign result5 = aux_node_180;
assign result6 = aux_node_182;
assign result7 = aux_node_184;
assign zero = aux_nor_168;
assign sign = aux_node_186;
assign carryout = w_level4_ripple_alu_4bit_inst_2_carryout;
assign subcarryout = aux_node_188;
endmodule

// Module for LEVEL7_ALU_16BIT (generated from level7_alu_16bit.panda)
module level7_alu_16bit_ic (
    input a0,
    input a1,
    input a2,
    input a3,
    input a4,
    input a5,
    input a6,
    input a7,
    input a8,
    input a9,
    input a10,
    input a11,
    input a12,
    input a13,
    input a14,
    input a15,
    input b0,
    input b1,
    input b2,
    input b3,
    input b4,
    input b5,
    input b6,
    input b7,
    input b8,
    input b9,
    input b10,
    input b11,
    input b12,
    input b13,
    input b14,
    input b15,
    input aluop0,
    input aluop1,
    input aluop2,
    output result0,
    output result1,
    output result2,
    output result3,
    output result4,
    output result5,
    output result6,
    output result7,
    output result8,
    output result9,
    output result10,
    output result11,
    output result12,
    output result13,
    output result14,
    output result15,
    output zero,
    output sign,
    output carryout,
    output subcarryout
);

// IC instance: LOW (level6_alu_8bit)
wire w_level6_alu_8bit_inst_1_result0;
wire w_level6_alu_8bit_inst_1_result1;
wire w_level6_alu_8bit_inst_1_result2;
wire w_level6_alu_8bit_inst_1_result3;
wire w_level6_alu_8bit_inst_1_result4;
wire w_level6_alu_8bit_inst_1_result5;
wire w_level6_alu_8bit_inst_1_result6;
wire w_level6_alu_8bit_inst_1_result7;
wire w_level6_alu_8bit_inst_1_zero;
wire w_level6_alu_8bit_inst_1_sign;
wire w_level6_alu_8bit_inst_1_carryout;
wire w_level6_alu_8bit_inst_1_subcarryout;
// IC instance: HIGH (level6_alu_8bit)
wire w_level6_alu_8bit_inst_2_result0;
wire w_level6_alu_8bit_inst_2_result1;
wire w_level6_alu_8bit_inst_2_result2;
wire w_level6_alu_8bit_inst_2_result3;
wire w_level6_alu_8bit_inst_2_result4;
wire w_level6_alu_8bit_inst_2_result5;
wire w_level6_alu_8bit_inst_2_result6;
wire w_level6_alu_8bit_inst_2_result7;
wire w_level6_alu_8bit_inst_2_zero;
wire w_level6_alu_8bit_inst_2_sign;
wire w_level6_alu_8bit_inst_2_carryout;
wire w_level6_alu_8bit_inst_2_subcarryout;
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
wire aux_and_119;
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

// Internal logic
level6_alu_8bit level6_alu_8bit_inst_1 (
    .a0(aux_node_4),
    .a1(aux_node_14),
    .a2(aux_node_22),
    .a3(aux_node_30),
    .a4(aux_node_38),
    .a5(aux_node_46),
    .a6(aux_node_54),
    .a7(aux_node_62),
    .b0(aux_node_10),
    .b1(aux_node_18),
    .b2(aux_node_26),
    .b3(aux_node_34),
    .b4(aux_node_42),
    .b5(aux_node_50),
    .b6(aux_node_58),
    .b7(aux_node_68),
    .aluop0(aux_node_72),
    .aluop1(aux_node_76),
    .aluop2(aux_node_80),
    .carryin(1'b0),
    .subcarryin(1'b1),
    .shrin(aux_node_6),
    .shlin(1'b0),
    .result0(w_level6_alu_8bit_inst_1_result0),
    .result1(w_level6_alu_8bit_inst_1_result1),
    .result2(w_level6_alu_8bit_inst_1_result2),
    .result3(w_level6_alu_8bit_inst_1_result3),
    .result4(w_level6_alu_8bit_inst_1_result4),
    .result5(w_level6_alu_8bit_inst_1_result5),
    .result6(w_level6_alu_8bit_inst_1_result6),
    .result7(w_level6_alu_8bit_inst_1_result7),
    .zero(w_level6_alu_8bit_inst_1_zero),
    .sign(w_level6_alu_8bit_inst_1_sign),
    .carryout(w_level6_alu_8bit_inst_1_carryout),
    .subcarryout(w_level6_alu_8bit_inst_1_subcarryout)
);
level6_alu_8bit level6_alu_8bit_inst_2 (
    .a0(aux_node_8),
    .a1(aux_node_16),
    .a2(aux_node_24),
    .a3(aux_node_32),
    .a4(aux_node_40),
    .a5(aux_node_48),
    .a6(aux_node_56),
    .a7(aux_node_66),
    .b0(aux_node_12),
    .b1(aux_node_20),
    .b2(aux_node_28),
    .b3(aux_node_36),
    .b4(aux_node_44),
    .b5(aux_node_52),
    .b6(aux_node_60),
    .b7(aux_node_70),
    .aluop0(aux_node_74),
    .aluop1(aux_node_78),
    .aluop2(aux_node_82),
    .carryin(aux_node_84),
    .subcarryin(aux_node_86),
    .shrin(1'b0),
    .shlin(aux_node_64),
    .result0(w_level6_alu_8bit_inst_2_result0),
    .result1(w_level6_alu_8bit_inst_2_result1),
    .result2(w_level6_alu_8bit_inst_2_result2),
    .result3(w_level6_alu_8bit_inst_2_result3),
    .result4(w_level6_alu_8bit_inst_2_result4),
    .result5(w_level6_alu_8bit_inst_2_result5),
    .result6(w_level6_alu_8bit_inst_2_result6),
    .result7(w_level6_alu_8bit_inst_2_result7),
    .zero(w_level6_alu_8bit_inst_2_zero),
    .sign(w_level6_alu_8bit_inst_2_sign),
    .carryout(w_level6_alu_8bit_inst_2_carryout),
    .subcarryout(w_level6_alu_8bit_inst_2_subcarryout)
);
assign aux_node_3 = a0;
assign aux_node_4 = aux_node_3;
assign aux_node_5 = a8;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = aux_node_5;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = b0;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = b8;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = a1;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = a9;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = b1;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = b9;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = a2;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = a10;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = b2;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = b10;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = a3;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = a11;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = b3;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = b11;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = a4;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = a12;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = b4;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = b12;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = a5;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = a13;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = b5;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = b13;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = a6;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = a14;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = b6;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = b14;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = a7;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_node_61;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = a15;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = b7;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = b15;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = aluop0;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = aux_node_71;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aluop1;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_node_75;
assign aux_node_78 = aux_node_77;
assign aux_node_79 = aluop2;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = aux_node_79;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = w_level6_alu_8bit_inst_1_carryout;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = w_level6_alu_8bit_inst_1_subcarryout;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = w_level6_alu_8bit_inst_1_result0;
assign aux_node_88 = aux_node_87;
assign aux_node_89 = w_level6_alu_8bit_inst_2_result0;
assign aux_node_90 = aux_node_89;
assign aux_node_91 = w_level6_alu_8bit_inst_1_result1;
assign aux_node_92 = aux_node_91;
assign aux_node_93 = w_level6_alu_8bit_inst_2_result1;
assign aux_node_94 = aux_node_93;
assign aux_node_95 = w_level6_alu_8bit_inst_1_result2;
assign aux_node_96 = aux_node_95;
assign aux_node_97 = w_level6_alu_8bit_inst_2_result2;
assign aux_node_98 = aux_node_97;
assign aux_node_99 = w_level6_alu_8bit_inst_1_result3;
assign aux_node_100 = aux_node_99;
assign aux_node_101 = w_level6_alu_8bit_inst_2_result3;
assign aux_node_102 = aux_node_101;
assign aux_node_103 = w_level6_alu_8bit_inst_1_result4;
assign aux_node_104 = aux_node_103;
assign aux_node_105 = w_level6_alu_8bit_inst_2_result4;
assign aux_node_106 = aux_node_105;
assign aux_node_107 = w_level6_alu_8bit_inst_1_result5;
assign aux_node_108 = aux_node_107;
assign aux_node_109 = w_level6_alu_8bit_inst_2_result5;
assign aux_node_110 = aux_node_109;
assign aux_node_111 = w_level6_alu_8bit_inst_1_result6;
assign aux_node_112 = aux_node_111;
assign aux_node_113 = w_level6_alu_8bit_inst_2_result6;
assign aux_node_114 = aux_node_113;
assign aux_node_115 = w_level6_alu_8bit_inst_1_result7;
assign aux_node_116 = aux_node_115;
assign aux_node_117 = w_level6_alu_8bit_inst_2_result7;
assign aux_node_118 = aux_node_117;
assign aux_and_119 = (w_level6_alu_8bit_inst_2_zero & aux_node_123);
assign aux_node_120 = w_level6_alu_8bit_inst_1_zero;
assign aux_node_121 = aux_node_120;
assign aux_node_122 = aux_node_121;
assign aux_node_123 = aux_node_122;
assign aux_node_124 = w_level6_alu_8bit_inst_2_sign;
assign aux_node_125 = aux_node_124;
assign aux_node_126 = w_level6_alu_8bit_inst_2_carryout;
assign aux_node_127 = aux_node_126;
assign aux_node_128 = w_level6_alu_8bit_inst_2_subcarryout;
assign aux_node_129 = aux_node_128;

assign result0 = aux_node_88;
assign result1 = aux_node_92;
assign result2 = aux_node_96;
assign result3 = aux_node_100;
assign result4 = aux_node_104;
assign result5 = aux_node_108;
assign result6 = aux_node_112;
assign result7 = aux_node_116;
assign result8 = aux_node_90;
assign result9 = aux_node_94;
assign result10 = aux_node_98;
assign result11 = aux_node_102;
assign result12 = aux_node_106;
assign result13 = aux_node_110;
assign result14 = aux_node_114;
assign result15 = aux_node_118;
assign zero = aux_and_119;
assign sign = aux_node_125;
assign carryout = aux_node_127;
assign subcarryout = aux_node_129;
endmodule

module level7_alu_16bit (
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
output led20_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL7_ALU_16BIT (level7_alu_16bit_ic)
wire w_level7_alu_16bit_ic_inst_1_result0;
wire w_level7_alu_16bit_ic_inst_1_result1;
wire w_level7_alu_16bit_ic_inst_1_result2;
wire w_level7_alu_16bit_ic_inst_1_result3;
wire w_level7_alu_16bit_ic_inst_1_result4;
wire w_level7_alu_16bit_ic_inst_1_result5;
wire w_level7_alu_16bit_ic_inst_1_result6;
wire w_level7_alu_16bit_ic_inst_1_result7;
wire w_level7_alu_16bit_ic_inst_1_result8;
wire w_level7_alu_16bit_ic_inst_1_result9;
wire w_level7_alu_16bit_ic_inst_1_result10;
wire w_level7_alu_16bit_ic_inst_1_result11;
wire w_level7_alu_16bit_ic_inst_1_result12;
wire w_level7_alu_16bit_ic_inst_1_result13;
wire w_level7_alu_16bit_ic_inst_1_result14;
wire w_level7_alu_16bit_ic_inst_1_result15;
wire w_level7_alu_16bit_ic_inst_1_zero;
wire w_level7_alu_16bit_ic_inst_1_sign;
wire w_level7_alu_16bit_ic_inst_1_carryout;
wire w_level7_alu_16bit_ic_inst_1_subcarryout;


// Assigning aux variables. //
level7_alu_16bit_ic level7_alu_16bit_ic_inst_1 (
    .a0(input_switch1),
    .a1(input_switch2),
    .a2(input_switch3),
    .a3(input_switch4),
    .a4(input_switch5),
    .a5(input_switch6),
    .a6(input_switch7),
    .a7(input_switch8),
    .a8(input_switch9),
    .a9(input_switch10),
    .a10(input_switch11),
    .a11(input_switch12),
    .a12(input_switch13),
    .a13(input_switch14),
    .a14(input_switch15),
    .a15(input_switch16),
    .b0(input_switch17),
    .b1(input_switch18),
    .b2(input_switch19),
    .b3(input_switch20),
    .b4(input_switch21),
    .b5(input_switch22),
    .b6(input_switch23),
    .b7(input_switch24),
    .b8(input_switch25),
    .b9(input_switch26),
    .b10(input_switch27),
    .b11(input_switch28),
    .b12(input_switch29),
    .b13(input_switch30),
    .b14(input_switch31),
    .b15(input_switch32),
    .aluop0(input_switch33),
    .aluop1(input_switch34),
    .aluop2(input_switch35),
    .result0(w_level7_alu_16bit_ic_inst_1_result0),
    .result1(w_level7_alu_16bit_ic_inst_1_result1),
    .result2(w_level7_alu_16bit_ic_inst_1_result2),
    .result3(w_level7_alu_16bit_ic_inst_1_result3),
    .result4(w_level7_alu_16bit_ic_inst_1_result4),
    .result5(w_level7_alu_16bit_ic_inst_1_result5),
    .result6(w_level7_alu_16bit_ic_inst_1_result6),
    .result7(w_level7_alu_16bit_ic_inst_1_result7),
    .result8(w_level7_alu_16bit_ic_inst_1_result8),
    .result9(w_level7_alu_16bit_ic_inst_1_result9),
    .result10(w_level7_alu_16bit_ic_inst_1_result10),
    .result11(w_level7_alu_16bit_ic_inst_1_result11),
    .result12(w_level7_alu_16bit_ic_inst_1_result12),
    .result13(w_level7_alu_16bit_ic_inst_1_result13),
    .result14(w_level7_alu_16bit_ic_inst_1_result14),
    .result15(w_level7_alu_16bit_ic_inst_1_result15),
    .zero(w_level7_alu_16bit_ic_inst_1_zero),
    .sign(w_level7_alu_16bit_ic_inst_1_sign),
    .carryout(w_level7_alu_16bit_ic_inst_1_carryout),
    .subcarryout(w_level7_alu_16bit_ic_inst_1_subcarryout)
);

// Writing output data. //
assign led1_1 = w_level7_alu_16bit_ic_inst_1_result0;
assign led2_1 = w_level7_alu_16bit_ic_inst_1_result1;
assign led3_1 = w_level7_alu_16bit_ic_inst_1_result2;
assign led4_1 = w_level7_alu_16bit_ic_inst_1_result3;
assign led5_1 = w_level7_alu_16bit_ic_inst_1_result4;
assign led6_1 = w_level7_alu_16bit_ic_inst_1_result5;
assign led7_1 = w_level7_alu_16bit_ic_inst_1_result6;
assign led8_1 = w_level7_alu_16bit_ic_inst_1_result7;
assign led9_1 = w_level7_alu_16bit_ic_inst_1_result8;
assign led10_1 = w_level7_alu_16bit_ic_inst_1_result9;
assign led11_1 = w_level7_alu_16bit_ic_inst_1_result10;
assign led12_1 = w_level7_alu_16bit_ic_inst_1_result11;
assign led13_1 = w_level7_alu_16bit_ic_inst_1_result12;
assign led14_1 = w_level7_alu_16bit_ic_inst_1_result13;
assign led15_1 = w_level7_alu_16bit_ic_inst_1_result14;
assign led16_1 = w_level7_alu_16bit_ic_inst_1_result15;
assign led17_1 = w_level7_alu_16bit_ic_inst_1_zero;
assign led18_1 = w_level7_alu_16bit_ic_inst_1_sign;
assign led19_1 = w_level7_alu_16bit_ic_inst_1_carryout;
assign led20_1 = w_level7_alu_16bit_ic_inst_1_subcarryout;
endmodule
