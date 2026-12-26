// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL4_COMPARATOR_4BIT (generated from level4_comparator_4bit.panda)
module level4_comparator_4bit_ic (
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

module level4_comparator_4bit (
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

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL4_COMPARATOR_4BIT (level4_comparator_4bit_ic)
wire w_level4_comparator_4bit_ic_inst_1_greater;
wire w_level4_comparator_4bit_ic_inst_1_equal;
wire w_level4_comparator_4bit_ic_inst_1_less;


// Assigning aux variables. //
level4_comparator_4bit_ic level4_comparator_4bit_ic_inst_1 (
    .a0(input_switch1),
    .a1(input_switch2),
    .a2(input_switch3),
    .a3(input_switch4),
    .b0(input_switch5),
    .b1(input_switch6),
    .b2(input_switch7),
    .b3(input_switch8),
    .greaterin(input_switch9),
    .equalin(input_switch10),
    .lessin(input_switch11),
    .greater(w_level4_comparator_4bit_ic_inst_1_greater),
    .equal(w_level4_comparator_4bit_ic_inst_1_equal),
    .less(w_level4_comparator_4bit_ic_inst_1_less)
);

// Writing output data. //
assign led1_1 = w_level4_comparator_4bit_ic_inst_1_greater;
assign led2_1 = w_level4_comparator_4bit_ic_inst_1_equal;
assign led3_1 = w_level4_comparator_4bit_ic_inst_1_less;
endmodule
