// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for BIT 0 (generated from level1_d_flip_flop.panda)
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
wire aux_not_4;
wire aux_and_5;
wire aux_and_6;
wire aux_or_7;
wire aux_or_8;
reg aux_nor_9 = 1'b0;
reg aux_nor_10 = 1'b0;
wire aux_node_11;
wire aux_node_12;
wire aux_and_13;
wire aux_and_14;
wire aux_or_15;
wire aux_or_16;
reg aux_nor_17 = 1'b0;
reg aux_nor_18 = 1'b0;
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

// Internal logic
assign aux_not_1 = ~aux_node_19;
assign aux_not_2 = ~preset;
assign aux_not_3 = ~clear;
assign aux_not_4 = ~aux_node_12;
assign aux_and_5 = (aux_node_11 & aux_node_21);
assign aux_and_6 = (aux_node_22 & aux_not_4);
assign aux_or_7 = (aux_and_5 | aux_node_28);
assign aux_or_8 = (aux_and_6 | aux_node_32);
always @(*) aux_nor_9 = ~(aux_or_7 | aux_nor_10);
always @(*) aux_nor_10 = ~(aux_nor_9 | aux_or_8);
assign aux_node_11 = d;
assign aux_node_12 = aux_node_11;
assign aux_and_13 = (aux_nor_9 & aux_node_26);
assign aux_and_14 = (aux_nor_10 & aux_node_25);
assign aux_or_15 = (aux_and_14 | aux_node_30);
assign aux_or_16 = (aux_and_13 | aux_node_34);
always @(*) aux_nor_17 = ~(aux_or_16 | aux_nor_18);
always @(*) aux_nor_18 = ~(aux_nor_17 | aux_or_15);
assign aux_node_19 = clock;
assign aux_node_20 = aux_not_1;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_20;
assign aux_node_23 = aux_node_19;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_not_2;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_27;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_not_3;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_31;
assign aux_node_34 = aux_node_33;

assign q = aux_nor_17;
assign q_bar = aux_nor_18;
/* verilator lint_on UNOPTFLAT */
endmodule

// Module for COMPARE (generated from level3_comparator_4bit.panda)
module level3_comparator_4bit (
    input a0,
    input a1,
    input a2,
    input a3,
    input b0,
    input b1,
    input b2,
    input b3,
    input greaterin,
    input equalin,
    input lessin,
    output greater,
    output equal,
    output less
);

wire aux_node_1;
wire aux_not_2;
wire aux_node_3;
wire aux_not_4;
wire aux_and_5;
wire aux_xnor_6;
wire aux_and_7;
wire aux_node_8;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_and_14;
wire aux_and_15;
wire aux_and_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;
wire aux_or_22;
wire aux_or_23;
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
wire aux_not_35;
wire aux_node_36;
wire aux_not_37;
wire aux_and_38;
wire aux_xnor_39;
wire aux_and_40;
wire aux_node_41;
wire aux_node_42;
wire aux_node_43;
wire aux_node_44;
wire aux_node_45;
wire aux_node_46;
wire aux_and_47;
wire aux_and_48;
wire aux_and_49;
wire aux_node_50;
wire aux_node_51;
wire aux_node_52;
wire aux_node_53;
wire aux_node_54;
wire aux_or_55;
wire aux_or_56;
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
wire aux_not_68;
wire aux_node_69;
wire aux_not_70;
wire aux_and_71;
wire aux_xnor_72;
wire aux_and_73;
wire aux_node_74;
wire aux_node_75;
wire aux_node_76;
wire aux_node_77;
wire aux_node_78;
wire aux_node_79;
wire aux_and_80;
wire aux_and_81;
wire aux_and_82;
wire aux_node_83;
wire aux_node_84;
wire aux_node_85;
wire aux_node_86;
wire aux_node_87;
wire aux_or_88;
wire aux_or_89;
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
wire aux_not_101;
wire aux_node_102;
wire aux_not_103;
wire aux_and_104;
wire aux_xnor_105;
wire aux_and_106;
wire aux_node_107;
wire aux_node_108;
wire aux_node_109;
wire aux_node_110;
wire aux_node_111;
wire aux_node_112;
wire aux_and_113;
wire aux_and_114;
wire aux_and_115;
wire aux_node_116;
wire aux_node_117;
wire aux_node_118;
wire aux_node_119;
wire aux_node_120;
wire aux_or_121;
wire aux_or_122;
wire aux_node_123;
wire aux_node_124;
wire aux_node_125;
wire aux_node_126;

// Internal logic
assign aux_node_1 = b0;
assign aux_not_2 = ~aux_node_1;
assign aux_node_3 = a0;
assign aux_not_4 = ~aux_node_3;
assign aux_and_5 = (aux_node_8 & aux_node_10);
assign aux_xnor_6 = ~(aux_node_9 ^ aux_node_11);
assign aux_and_7 = (aux_node_13 & aux_node_12);
assign aux_node_8 = aux_node_3;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = aux_not_2;
assign aux_node_11 = aux_node_1;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_not_4;
assign aux_and_14 = (greaterin & aux_node_18);
assign aux_and_15 = (aux_node_17 & aux_node_21);
assign aux_and_16 = (aux_node_19 & lessin);
assign aux_node_17 = aux_xnor_6;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_17;
assign aux_node_20 = equalin;
assign aux_node_21 = aux_node_20;
assign aux_or_22 = (aux_and_5 | aux_node_25);
assign aux_or_23 = (aux_node_27 | aux_and_7);
assign aux_node_24 = aux_and_14;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_and_16;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = aux_or_22;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_and_15;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_or_23;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = b1;
assign aux_not_35 = ~aux_node_34;
assign aux_node_36 = a1;
assign aux_not_37 = ~aux_node_36;
assign aux_and_38 = (aux_node_41 & aux_node_43);
assign aux_xnor_39 = ~(aux_node_42 ^ aux_node_44);
assign aux_and_40 = (aux_node_46 & aux_node_45);
assign aux_node_41 = aux_node_36;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_not_35;
assign aux_node_44 = aux_node_34;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_not_37;
assign aux_and_47 = (aux_node_29 & aux_node_51);
assign aux_and_48 = (aux_node_50 & aux_node_54);
assign aux_and_49 = (aux_node_52 & aux_node_33);
assign aux_node_50 = aux_xnor_39;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_50;
assign aux_node_53 = aux_node_31;
assign aux_node_54 = aux_node_53;
assign aux_or_55 = (aux_and_38 | aux_node_58);
assign aux_or_56 = (aux_node_60 | aux_and_40);
assign aux_node_57 = aux_and_47;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_and_49;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = aux_or_55;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_and_48;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = aux_or_56;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = b2;
assign aux_not_68 = ~aux_node_67;
assign aux_node_69 = a2;
assign aux_not_70 = ~aux_node_69;
assign aux_and_71 = (aux_node_74 & aux_node_76);
assign aux_xnor_72 = ~(aux_node_75 ^ aux_node_77);
assign aux_and_73 = (aux_node_79 & aux_node_78);
assign aux_node_74 = aux_node_69;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_not_68;
assign aux_node_77 = aux_node_67;
assign aux_node_78 = aux_node_77;
assign aux_node_79 = aux_not_70;
assign aux_and_80 = (aux_node_62 & aux_node_84);
assign aux_and_81 = (aux_node_83 & aux_node_87);
assign aux_and_82 = (aux_node_85 & aux_node_66);
assign aux_node_83 = aux_xnor_72;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = aux_node_83;
assign aux_node_86 = aux_node_64;
assign aux_node_87 = aux_node_86;
assign aux_or_88 = (aux_and_71 | aux_node_91);
assign aux_or_89 = (aux_node_93 | aux_and_73);
assign aux_node_90 = aux_and_80;
assign aux_node_91 = aux_node_90;
assign aux_node_92 = aux_and_82;
assign aux_node_93 = aux_node_92;
assign aux_node_94 = aux_or_88;
assign aux_node_95 = aux_node_94;
assign aux_node_96 = aux_and_81;
assign aux_node_97 = aux_node_96;
assign aux_node_98 = aux_or_89;
assign aux_node_99 = aux_node_98;
assign aux_node_100 = b3;
assign aux_not_101 = ~aux_node_100;
assign aux_node_102 = a3;
assign aux_not_103 = ~aux_node_102;
assign aux_and_104 = (aux_node_107 & aux_node_109);
assign aux_xnor_105 = ~(aux_node_108 ^ aux_node_110);
assign aux_and_106 = (aux_node_112 & aux_node_111);
assign aux_node_107 = aux_node_102;
assign aux_node_108 = aux_node_107;
assign aux_node_109 = aux_not_101;
assign aux_node_110 = aux_node_100;
assign aux_node_111 = aux_node_110;
assign aux_node_112 = aux_not_103;
assign aux_and_113 = (aux_node_95 & aux_node_117);
assign aux_and_114 = (aux_node_116 & aux_node_120);
assign aux_and_115 = (aux_node_118 & aux_node_99);
assign aux_node_116 = aux_xnor_105;
assign aux_node_117 = aux_node_116;
assign aux_node_118 = aux_node_116;
assign aux_node_119 = aux_node_97;
assign aux_node_120 = aux_node_119;
assign aux_or_121 = (aux_and_104 | aux_node_124);
assign aux_or_122 = (aux_node_126 | aux_and_106);
assign aux_node_123 = aux_and_113;
assign aux_node_124 = aux_node_123;
assign aux_node_125 = aux_and_115;
assign aux_node_126 = aux_node_125;

assign greater = aux_or_121;
assign equal = aux_and_114;
assign less = aux_or_122;
endmodule

// Module for LEVEL5_MODULO_COUNTER_4BIT (generated from level5_modulo_counter_4bit.panda)
module level5_modulo_counter_4bit_ic (
    input clock,
    input modulo0,
    input modulo1,
    input modulo2,
    input modulo3,
    input reset,
    output q0,
    output q1,
    output q2,
    output q3,
    output overflow
);

wire aux_not_1;
wire aux_not_2;
wire aux_and_3;
// IC instance: BIT 0 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_4_q;
wire w_level1_d_flip_flop_inst_4_q_bar;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
wire aux_xor_10;
wire aux_node_11;
wire aux_and_12;
// IC instance: BIT 1 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_13_q;
wire w_level1_d_flip_flop_inst_13_q_bar;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;
wire aux_and_18;
wire aux_node_19;
wire aux_xor_20;
wire aux_node_21;
wire aux_and_22;
// IC instance: BIT 2 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_23_q;
wire w_level1_d_flip_flop_inst_23_q_bar;
wire aux_node_24;
wire aux_node_25;
wire aux_node_26;
wire aux_node_27;
wire aux_and_28;
wire aux_node_29;
wire aux_xor_30;
wire aux_node_31;
wire aux_and_32;
// IC instance: BIT 3 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_33_q;
wire w_level1_d_flip_flop_inst_33_q_bar;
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
wire aux_not_48;
wire aux_xnor_49;
wire aux_xnor_50;
wire aux_xnor_51;
wire aux_or_52;
wire aux_or_53;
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
// IC instance: COMPARE (level3_comparator_4bit)
wire w_level3_comparator_4bit_inst_66_greater;
wire w_level3_comparator_4bit_inst_66_equal;
wire w_level3_comparator_4bit_inst_66_less;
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
wire aux_not_84;
wire aux_node_85;
wire aux_node_86;
wire aux_node_87;
wire aux_node_88;
wire aux_node_89;
wire aux_node_90;

// Internal logic
assign aux_not_1 = ~reset;
assign aux_not_2 = ~aux_node_8;
assign aux_and_3 = (aux_not_2 & aux_node_90);
level1_d_flip_flop level1_d_flip_flop_inst_4 (
    .d(aux_and_3),
    .clock(aux_node_42),
    .preset(1'b1),
    .clear(aux_node_47),
    .q(w_level1_d_flip_flop_inst_4_q),
    .q_bar(w_level1_d_flip_flop_inst_4_q_bar)
);
assign aux_node_5 = w_level1_d_flip_flop_inst_4_q;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = aux_node_7;
assign aux_xor_10 = (aux_node_17 ^ aux_node_11);
assign aux_node_11 = aux_node_9;
assign aux_and_12 = (aux_xor_10 & aux_node_89);
level1_d_flip_flop level1_d_flip_flop_inst_13 (
    .d(aux_and_12),
    .clock(aux_node_41),
    .preset(1'b1),
    .clear(aux_node_46),
    .q(w_level1_d_flip_flop_inst_13_q),
    .q_bar(w_level1_d_flip_flop_inst_13_q_bar)
);
assign aux_node_14 = w_level1_d_flip_flop_inst_13_q;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_and_18 = (aux_node_19 & aux_node_11);
assign aux_node_19 = aux_node_16;
assign aux_xor_20 = (aux_node_27 ^ aux_node_21);
assign aux_node_21 = aux_and_18;
assign aux_and_22 = (aux_xor_20 & aux_node_88);
level1_d_flip_flop level1_d_flip_flop_inst_23 (
    .d(aux_and_22),
    .clock(aux_node_40),
    .preset(1'b1),
    .clear(aux_node_45),
    .q(w_level1_d_flip_flop_inst_23_q),
    .q_bar(w_level1_d_flip_flop_inst_23_q_bar)
);
assign aux_node_24 = w_level1_d_flip_flop_inst_23_q;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_26;
assign aux_and_28 = (aux_node_29 & aux_node_21);
assign aux_node_29 = aux_node_26;
assign aux_xor_30 = (aux_node_37 ^ aux_node_31);
assign aux_node_31 = aux_and_28;
assign aux_and_32 = (aux_xor_30 & aux_node_87);
level1_d_flip_flop level1_d_flip_flop_inst_33 (
    .d(aux_and_32),
    .clock(aux_node_39),
    .preset(1'b1),
    .clear(aux_node_44),
    .q(w_level1_d_flip_flop_inst_33_q),
    .q_bar(w_level1_d_flip_flop_inst_33_q_bar)
);
assign aux_node_34 = w_level1_d_flip_flop_inst_33_q;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = clock;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_not_1;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_not_48 = ~aux_node_54;
assign aux_xnor_49 = ~(aux_node_55 ^ aux_node_57);
assign aux_xnor_50 = ~(aux_node_62 ^ aux_node_59);
assign aux_xnor_51 = ~(aux_node_65 ^ modulo3);
assign aux_or_52 = (aux_node_58 | aux_node_56);
assign aux_or_53 = (aux_node_63 | aux_node_60);
assign aux_node_54 = modulo0;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = modulo1;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = modulo2;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = aux_or_52;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_node_62;
assign aux_node_64 = aux_or_53;
assign aux_node_65 = aux_node_64;
level3_comparator_4bit level3_comparator_4bit_inst_66 (
    .a0(aux_node_68),
    .a1(aux_node_72),
    .a2(aux_node_76),
    .a3(aux_node_80),
    .b0(aux_node_70),
    .b1(aux_node_74),
    .b2(aux_node_78),
    .b3(aux_node_82),
    .greaterin(1'b0),
    .equalin(1'b1),
    .lessin(1'b0),
    .greater(w_level3_comparator_4bit_inst_66_greater),
    .equal(w_level3_comparator_4bit_inst_66_equal),
    .less(w_level3_comparator_4bit_inst_66_less)
);
assign aux_node_67 = aux_node_5;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = aux_not_48;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = aux_node_14;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = aux_xnor_49;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_24;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_xnor_50;
assign aux_node_78 = aux_node_77;
assign aux_node_79 = aux_node_34;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = aux_xnor_51;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = w_level3_comparator_4bit_inst_66_less;
assign aux_not_84 = ~aux_node_83;
assign aux_node_85 = aux_node_83;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = aux_node_86;
assign aux_node_88 = aux_node_87;
assign aux_node_89 = aux_node_88;
assign aux_node_90 = aux_node_89;

assign q0 = aux_node_67;
assign q1 = aux_node_71;
assign q2 = aux_node_75;
assign q3 = aux_node_79;
assign overflow = aux_not_84;
endmodule

module level5_modulo_counter_4bit (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,
input input_switch6,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1,
output led5_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL5_MODULO_COUNTER_4BIT (level5_modulo_counter_4bit_ic)
wire w_level5_modulo_counter_4bit_ic_inst_1_q0;
wire w_level5_modulo_counter_4bit_ic_inst_1_q1;
wire w_level5_modulo_counter_4bit_ic_inst_1_q2;
wire w_level5_modulo_counter_4bit_ic_inst_1_q3;
wire w_level5_modulo_counter_4bit_ic_inst_1_overflow;


// Assigning aux variables. //
level5_modulo_counter_4bit_ic level5_modulo_counter_4bit_ic_inst_1 (
    .clock(input_switch1),
    .modulo0(input_switch2),
    .modulo1(input_switch3),
    .modulo2(input_switch4),
    .modulo3(input_switch5),
    .reset(input_switch6),
    .q0(w_level5_modulo_counter_4bit_ic_inst_1_q0),
    .q1(w_level5_modulo_counter_4bit_ic_inst_1_q1),
    .q2(w_level5_modulo_counter_4bit_ic_inst_1_q2),
    .q3(w_level5_modulo_counter_4bit_ic_inst_1_q3),
    .overflow(w_level5_modulo_counter_4bit_ic_inst_1_overflow)
);

// Writing output data. //
assign led1_1 = w_level5_modulo_counter_4bit_ic_inst_1_q0;
assign led2_1 = w_level5_modulo_counter_4bit_ic_inst_1_q1;
assign led3_1 = w_level5_modulo_counter_4bit_ic_inst_1_q2;
assign led4_1 = w_level5_modulo_counter_4bit_ic_inst_1_q3;
assign led5_1 = w_level5_modulo_counter_4bit_ic_inst_1_overflow;
endmodule
