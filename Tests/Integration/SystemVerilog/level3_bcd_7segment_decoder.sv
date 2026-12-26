// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL3_BCD_7SEGMENT_DECODER (generated from level3_bcd_7segment_decoder.panda)
module level3_bcd_7segment_decoder_ic (
    input bcd0,
    input bcd1,
    input bcd2,
    input bcd3,
    output segmenta,
    output segmentb,
    output segmentc,
    output segmentd,
    output segmente,
    output segmentf,
    output segmentg
);

wire aux_and_1;
wire aux_and_2;
wire aux_and_3;
wire aux_and_4;
wire aux_and_5;
wire aux_and_6;
wire aux_and_7;
wire aux_and_8;
wire aux_and_9;
wire aux_and_10;
wire aux_node_11;
wire aux_not_12;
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
wire aux_not_25;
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
wire aux_not_38;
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
wire aux_not_51;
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
wire aux_or_63;
wire aux_or_64;
wire aux_or_65;
wire aux_or_66;
wire aux_node_67;
wire aux_node_68;
wire aux_or_69;
wire aux_or_70;
wire aux_or_71;
wire aux_or_72;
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

// Internal logic
assign aux_and_1 = (aux_node_14 & aux_node_27 & aux_node_40 & aux_node_53);
assign aux_and_2 = (aux_node_19 & aux_node_28 & aux_node_41 & aux_node_54);
assign aux_and_3 = (aux_node_15 & aux_node_33 & aux_node_42 & aux_node_55);
assign aux_and_4 = (aux_node_20 & aux_node_34 & aux_node_43 & aux_node_56);
assign aux_and_5 = (aux_node_16 & aux_node_29 & aux_node_46 & aux_node_57);
assign aux_and_6 = (aux_node_21 & aux_node_30 & aux_node_47 & aux_node_58);
assign aux_and_7 = (aux_node_17 & aux_node_35 & aux_node_48 & aux_node_59);
assign aux_and_8 = (aux_node_22 & aux_node_36 & aux_node_49 & aux_node_60);
assign aux_and_9 = (aux_node_18 & aux_node_31 & aux_node_44 & aux_node_61);
assign aux_and_10 = (aux_node_23 & aux_node_32 & aux_node_45 & aux_node_62);
assign aux_node_11 = bcd0;
assign aux_not_12 = ~aux_node_13;
assign aux_node_13 = aux_node_11;
assign aux_node_14 = aux_not_12;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_11;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = bcd1;
assign aux_not_25 = ~aux_node_26;
assign aux_node_26 = aux_node_24;
assign aux_node_27 = aux_not_25;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_24;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = bcd2;
assign aux_not_38 = ~aux_node_39;
assign aux_node_39 = aux_node_37;
assign aux_node_40 = aux_not_38;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_37;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = bcd3;
assign aux_not_51 = ~aux_node_52;
assign aux_node_52 = aux_node_50;
assign aux_node_53 = aux_not_51;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = aux_node_50;
assign aux_node_62 = aux_node_61;
assign aux_or_63 = (aux_node_116 | aux_node_109 | aux_node_106 | aux_node_100 | aux_node_95 | aux_node_86 | aux_node_81 | aux_node_73);
assign aux_or_64 = (aux_node_117 | aux_node_110 | aux_node_107 | aux_node_91 | aux_node_87 | aux_node_82 | aux_node_79 | aux_node_74);
assign aux_or_65 = (aux_node_118 | aux_node_111 | aux_node_108 | aux_node_101 | aux_node_96 | aux_node_92 | aux_node_88 | aux_node_80);
assign aux_or_66 = (aux_or_65 | aux_node_68);
assign aux_node_67 = aux_node_75;
assign aux_node_68 = aux_node_67;
assign aux_or_69 = (aux_node_119 | aux_node_112 | aux_node_102 | aux_node_97 | aux_node_89 | aux_node_83 | aux_node_76);
assign aux_or_70 = (aux_node_113 | aux_node_103 | aux_node_84 | aux_node_77);
assign aux_or_71 = (aux_node_120 | aux_node_114 | aux_node_104 | aux_node_98 | aux_node_93 | aux_node_78);
assign aux_or_72 = (aux_node_121 | aux_node_115 | aux_node_105 | aux_node_99 | aux_node_94 | aux_node_90 | aux_node_85);
assign aux_node_73 = aux_and_1;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = aux_node_77;
assign aux_node_79 = aux_and_2;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = aux_and_3;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = aux_node_82;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = aux_node_84;
assign aux_node_86 = aux_and_4;
assign aux_node_87 = aux_node_86;
assign aux_node_88 = aux_node_87;
assign aux_node_89 = aux_node_88;
assign aux_node_90 = aux_node_89;
assign aux_node_91 = aux_and_5;
assign aux_node_92 = aux_node_91;
assign aux_node_93 = aux_node_92;
assign aux_node_94 = aux_node_93;
assign aux_node_95 = aux_and_6;
assign aux_node_96 = aux_node_95;
assign aux_node_97 = aux_node_96;
assign aux_node_98 = aux_node_97;
assign aux_node_99 = aux_node_98;
assign aux_node_100 = aux_and_7;
assign aux_node_101 = aux_node_100;
assign aux_node_102 = aux_node_101;
assign aux_node_103 = aux_node_102;
assign aux_node_104 = aux_node_103;
assign aux_node_105 = aux_node_104;
assign aux_node_106 = aux_and_8;
assign aux_node_107 = aux_node_106;
assign aux_node_108 = aux_node_107;
assign aux_node_109 = aux_and_9;
assign aux_node_110 = aux_node_109;
assign aux_node_111 = aux_node_110;
assign aux_node_112 = aux_node_111;
assign aux_node_113 = aux_node_112;
assign aux_node_114 = aux_node_113;
assign aux_node_115 = aux_node_114;
assign aux_node_116 = aux_and_10;
assign aux_node_117 = aux_node_116;
assign aux_node_118 = aux_node_117;
assign aux_node_119 = aux_node_118;
assign aux_node_120 = aux_node_119;
assign aux_node_121 = aux_node_120;

assign segmenta = aux_or_63;
assign segmentb = aux_or_64;
assign segmentc = aux_or_66;
assign segmentd = aux_or_69;
assign segmente = aux_or_70;
assign segmentf = aux_or_71;
assign segmentg = aux_or_72;
endmodule

module level3_bcd_7segment_decoder (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1,
output led5_1,
output led6_1,
output led7_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL3_BCD_7SEGMENT_DECODER (level3_bcd_7segment_decoder_ic)
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmenta;
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmentb;
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmentc;
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmentd;
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmente;
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmentf;
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmentg;


// Assigning aux variables. //
level3_bcd_7segment_decoder_ic level3_bcd_7segment_decoder_ic_inst_1 (
    .bcd0(input_switch1),
    .bcd1(input_switch2),
    .bcd2(input_switch3),
    .bcd3(input_switch4),
    .segmenta(w_level3_bcd_7segment_decoder_ic_inst_1_segmenta),
    .segmentb(w_level3_bcd_7segment_decoder_ic_inst_1_segmentb),
    .segmentc(w_level3_bcd_7segment_decoder_ic_inst_1_segmentc),
    .segmentd(w_level3_bcd_7segment_decoder_ic_inst_1_segmentd),
    .segmente(w_level3_bcd_7segment_decoder_ic_inst_1_segmente),
    .segmentf(w_level3_bcd_7segment_decoder_ic_inst_1_segmentf),
    .segmentg(w_level3_bcd_7segment_decoder_ic_inst_1_segmentg)
);

// Writing output data. //
assign led1_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmenta;
assign led2_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmentb;
assign led3_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmentc;
assign led4_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmentd;
assign led5_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmente;
assign led6_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmentf;
assign led7_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmentg;
endmodule
