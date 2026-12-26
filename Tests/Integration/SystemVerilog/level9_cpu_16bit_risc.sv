// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for WHICH WORD (generated from level2_decoder_2to4.panda)
module level2_decoder_2to4 (
    input addr0,
    input addr1,
    input enable,
    output out0,
    output out1,
    output out2,
    output out3
);

wire aux_and_1;
wire aux_and_2;
wire aux_and_3;
wire aux_and_4;
wire aux_node_5;
wire aux_not_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
wire aux_node_10;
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

// Internal logic
assign aux_and_1 = (aux_node_7 & aux_node_13 & aux_node_18);
assign aux_and_2 = (aux_node_9 & aux_node_14 & aux_node_19);
assign aux_and_3 = (aux_node_8 & aux_node_15 & aux_node_20);
assign aux_and_4 = (aux_node_10 & aux_node_16 & aux_node_21);
assign aux_node_5 = addr0;
assign aux_not_6 = ~aux_node_5;
assign aux_node_7 = aux_not_6;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = aux_node_5;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = addr1;
assign aux_not_12 = ~aux_node_11;
assign aux_node_13 = aux_not_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_11;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = enable;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;

assign out0 = aux_and_1;
assign out1 = aux_and_2;
assign out2 = aux_and_3;
assign out3 = aux_and_4;
endmodule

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

// Module for OPCODE (generated from level2_decoder_5to32.panda)
module level2_decoder_5to32 (
    input addr0,
    input addr1,
    input addr2,
    input addr3,
    input addr4,
    input enable,
    output out0,
    output out1,
    output out2,
    output out3,
    output out4,
    output out5,
    output out6,
    output out7,
    output out8,
    output out9,
    output out10,
    output out11,
    output out12,
    output out13,
    output out14,
    output out15,
    output out16,
    output out17,
    output out18,
    output out19,
    output out20,
    output out21,
    output out22,
    output out23,
    output out24,
    output out25,
    output out26,
    output out27,
    output out28,
    output out29,
    output out30,
    output out31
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
wire aux_and_11;
wire aux_and_12;
wire aux_and_13;
wire aux_and_14;
wire aux_and_15;
wire aux_and_16;
wire aux_and_17;
wire aux_and_18;
wire aux_and_19;
wire aux_and_20;
wire aux_and_21;
wire aux_and_22;
wire aux_and_23;
wire aux_and_24;
wire aux_and_25;
wire aux_and_26;
wire aux_and_27;
wire aux_and_28;
wire aux_and_29;
wire aux_and_30;
wire aux_and_31;
wire aux_and_32;
wire aux_node_33;
wire aux_not_34;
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
wire aux_not_68;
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
wire aux_not_102;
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
wire aux_not_136;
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
wire aux_not_170;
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
wire aux_node_226;
wire aux_node_227;
wire aux_node_228;
wire aux_node_229;
wire aux_node_230;
wire aux_node_231;
wire aux_node_232;
wire aux_node_233;
wire aux_node_234;
wire aux_node_235;

// Internal logic
assign aux_and_1 = (aux_node_35 & aux_node_69 & aux_node_103 & aux_node_137 & aux_node_171 & aux_node_204);
assign aux_and_2 = (aux_node_51 & aux_node_70 & aux_node_104 & aux_node_138 & aux_node_172 & aux_node_205);
assign aux_and_3 = (aux_node_36 & aux_node_85 & aux_node_105 & aux_node_139 & aux_node_173 & aux_node_206);
assign aux_and_4 = (aux_node_52 & aux_node_86 & aux_node_106 & aux_node_140 & aux_node_174 & aux_node_207);
assign aux_and_5 = (aux_node_37 & aux_node_71 & aux_node_119 & aux_node_141 & aux_node_175 & aux_node_208);
assign aux_and_6 = (aux_node_53 & aux_node_72 & aux_node_120 & aux_node_142 & aux_node_176 & aux_node_209);
assign aux_and_7 = (aux_node_38 & aux_node_87 & aux_node_121 & aux_node_143 & aux_node_177 & aux_node_210);
assign aux_and_8 = (aux_node_54 & aux_node_88 & aux_node_122 & aux_node_144 & aux_node_178 & aux_node_211);
assign aux_and_9 = (aux_node_39 & aux_node_73 & aux_node_107 & aux_node_153 & aux_node_179 & aux_node_212);
assign aux_and_10 = (aux_node_55 & aux_node_74 & aux_node_108 & aux_node_154 & aux_node_180 & aux_node_213);
assign aux_and_11 = (aux_node_40 & aux_node_89 & aux_node_109 & aux_node_155 & aux_node_181 & aux_node_214);
assign aux_and_12 = (aux_node_56 & aux_node_90 & aux_node_110 & aux_node_156 & aux_node_182 & aux_node_215);
assign aux_and_13 = (aux_node_41 & aux_node_75 & aux_node_123 & aux_node_157 & aux_node_183 & aux_node_216);
assign aux_and_14 = (aux_node_57 & aux_node_76 & aux_node_124 & aux_node_158 & aux_node_184 & aux_node_217);
assign aux_and_15 = (aux_node_42 & aux_node_91 & aux_node_125 & aux_node_159 & aux_node_185 & aux_node_218);
assign aux_and_16 = (aux_node_58 & aux_node_92 & aux_node_126 & aux_node_160 & aux_node_186 & aux_node_219);
assign aux_and_17 = (aux_node_43 & aux_node_77 & aux_node_111 & aux_node_145 & aux_node_187 & aux_node_220);
assign aux_and_18 = (aux_node_59 & aux_node_78 & aux_node_112 & aux_node_146 & aux_node_188 & aux_node_221);
assign aux_and_19 = (aux_node_44 & aux_node_93 & aux_node_113 & aux_node_147 & aux_node_189 & aux_node_222);
assign aux_and_20 = (aux_node_60 & aux_node_94 & aux_node_114 & aux_node_148 & aux_node_190 & aux_node_223);
assign aux_and_21 = (aux_node_45 & aux_node_79 & aux_node_127 & aux_node_149 & aux_node_191 & aux_node_224);
assign aux_and_22 = (aux_node_61 & aux_node_80 & aux_node_128 & aux_node_150 & aux_node_192 & aux_node_225);
assign aux_and_23 = (aux_node_46 & aux_node_95 & aux_node_129 & aux_node_151 & aux_node_193 & aux_node_226);
assign aux_and_24 = (aux_node_62 & aux_node_96 & aux_node_130 & aux_node_152 & aux_node_194 & aux_node_227);
assign aux_and_25 = (aux_node_47 & aux_node_81 & aux_node_115 & aux_node_161 & aux_node_195 & aux_node_228);
assign aux_and_26 = (aux_node_63 & aux_node_82 & aux_node_116 & aux_node_162 & aux_node_196 & aux_node_229);
assign aux_and_27 = (aux_node_48 & aux_node_97 & aux_node_117 & aux_node_163 & aux_node_197 & aux_node_230);
assign aux_and_28 = (aux_node_64 & aux_node_98 & aux_node_118 & aux_node_164 & aux_node_198 & aux_node_231);
assign aux_and_29 = (aux_node_49 & aux_node_83 & aux_node_131 & aux_node_165 & aux_node_199 & aux_node_232);
assign aux_and_30 = (aux_node_65 & aux_node_84 & aux_node_132 & aux_node_166 & aux_node_200 & aux_node_233);
assign aux_and_31 = (aux_node_50 & aux_node_99 & aux_node_133 & aux_node_167 & aux_node_201 & aux_node_234);
assign aux_and_32 = (aux_node_66 & aux_node_100 & aux_node_134 & aux_node_168 & aux_node_202 & aux_node_235);
assign aux_node_33 = addr0;
assign aux_not_34 = ~aux_node_33;
assign aux_node_35 = aux_not_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_33;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_node_62;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = addr1;
assign aux_not_68 = ~aux_node_67;
assign aux_node_69 = aux_not_68;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = aux_node_70;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = aux_node_72;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = aux_node_77;
assign aux_node_79 = aux_node_78;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = aux_node_80;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = aux_node_82;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = aux_node_67;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = aux_node_86;
assign aux_node_88 = aux_node_87;
assign aux_node_89 = aux_node_88;
assign aux_node_90 = aux_node_89;
assign aux_node_91 = aux_node_90;
assign aux_node_92 = aux_node_91;
assign aux_node_93 = aux_node_92;
assign aux_node_94 = aux_node_93;
assign aux_node_95 = aux_node_94;
assign aux_node_96 = aux_node_95;
assign aux_node_97 = aux_node_96;
assign aux_node_98 = aux_node_97;
assign aux_node_99 = aux_node_98;
assign aux_node_100 = aux_node_99;
assign aux_node_101 = addr2;
assign aux_not_102 = ~aux_node_101;
assign aux_node_103 = aux_not_102;
assign aux_node_104 = aux_node_103;
assign aux_node_105 = aux_node_104;
assign aux_node_106 = aux_node_105;
assign aux_node_107 = aux_node_106;
assign aux_node_108 = aux_node_107;
assign aux_node_109 = aux_node_108;
assign aux_node_110 = aux_node_109;
assign aux_node_111 = aux_node_110;
assign aux_node_112 = aux_node_111;
assign aux_node_113 = aux_node_112;
assign aux_node_114 = aux_node_113;
assign aux_node_115 = aux_node_114;
assign aux_node_116 = aux_node_115;
assign aux_node_117 = aux_node_116;
assign aux_node_118 = aux_node_117;
assign aux_node_119 = aux_node_101;
assign aux_node_120 = aux_node_119;
assign aux_node_121 = aux_node_120;
assign aux_node_122 = aux_node_121;
assign aux_node_123 = aux_node_122;
assign aux_node_124 = aux_node_123;
assign aux_node_125 = aux_node_124;
assign aux_node_126 = aux_node_125;
assign aux_node_127 = aux_node_126;
assign aux_node_128 = aux_node_127;
assign aux_node_129 = aux_node_128;
assign aux_node_130 = aux_node_129;
assign aux_node_131 = aux_node_130;
assign aux_node_132 = aux_node_131;
assign aux_node_133 = aux_node_132;
assign aux_node_134 = aux_node_133;
assign aux_node_135 = addr3;
assign aux_not_136 = ~aux_node_135;
assign aux_node_137 = aux_not_136;
assign aux_node_138 = aux_node_137;
assign aux_node_139 = aux_node_138;
assign aux_node_140 = aux_node_139;
assign aux_node_141 = aux_node_140;
assign aux_node_142 = aux_node_141;
assign aux_node_143 = aux_node_142;
assign aux_node_144 = aux_node_143;
assign aux_node_145 = aux_node_144;
assign aux_node_146 = aux_node_145;
assign aux_node_147 = aux_node_146;
assign aux_node_148 = aux_node_147;
assign aux_node_149 = aux_node_148;
assign aux_node_150 = aux_node_149;
assign aux_node_151 = aux_node_150;
assign aux_node_152 = aux_node_151;
assign aux_node_153 = aux_node_135;
assign aux_node_154 = aux_node_153;
assign aux_node_155 = aux_node_154;
assign aux_node_156 = aux_node_155;
assign aux_node_157 = aux_node_156;
assign aux_node_158 = aux_node_157;
assign aux_node_159 = aux_node_158;
assign aux_node_160 = aux_node_159;
assign aux_node_161 = aux_node_160;
assign aux_node_162 = aux_node_161;
assign aux_node_163 = aux_node_162;
assign aux_node_164 = aux_node_163;
assign aux_node_165 = aux_node_164;
assign aux_node_166 = aux_node_165;
assign aux_node_167 = aux_node_166;
assign aux_node_168 = aux_node_167;
assign aux_node_169 = addr4;
assign aux_not_170 = ~aux_node_169;
assign aux_node_171 = aux_not_170;
assign aux_node_172 = aux_node_171;
assign aux_node_173 = aux_node_172;
assign aux_node_174 = aux_node_173;
assign aux_node_175 = aux_node_174;
assign aux_node_176 = aux_node_175;
assign aux_node_177 = aux_node_176;
assign aux_node_178 = aux_node_177;
assign aux_node_179 = aux_node_178;
assign aux_node_180 = aux_node_179;
assign aux_node_181 = aux_node_180;
assign aux_node_182 = aux_node_181;
assign aux_node_183 = aux_node_182;
assign aux_node_184 = aux_node_183;
assign aux_node_185 = aux_node_184;
assign aux_node_186 = aux_node_185;
assign aux_node_187 = aux_node_169;
assign aux_node_188 = aux_node_187;
assign aux_node_189 = aux_node_188;
assign aux_node_190 = aux_node_189;
assign aux_node_191 = aux_node_190;
assign aux_node_192 = aux_node_191;
assign aux_node_193 = aux_node_192;
assign aux_node_194 = aux_node_193;
assign aux_node_195 = aux_node_194;
assign aux_node_196 = aux_node_195;
assign aux_node_197 = aux_node_196;
assign aux_node_198 = aux_node_197;
assign aux_node_199 = aux_node_198;
assign aux_node_200 = aux_node_199;
assign aux_node_201 = aux_node_200;
assign aux_node_202 = aux_node_201;
assign aux_node_203 = enable;
assign aux_node_204 = aux_node_203;
assign aux_node_205 = aux_node_204;
assign aux_node_206 = aux_node_205;
assign aux_node_207 = aux_node_206;
assign aux_node_208 = aux_node_207;
assign aux_node_209 = aux_node_208;
assign aux_node_210 = aux_node_209;
assign aux_node_211 = aux_node_210;
assign aux_node_212 = aux_node_211;
assign aux_node_213 = aux_node_212;
assign aux_node_214 = aux_node_213;
assign aux_node_215 = aux_node_214;
assign aux_node_216 = aux_node_215;
assign aux_node_217 = aux_node_216;
assign aux_node_218 = aux_node_217;
assign aux_node_219 = aux_node_218;
assign aux_node_220 = aux_node_219;
assign aux_node_221 = aux_node_220;
assign aux_node_222 = aux_node_221;
assign aux_node_223 = aux_node_222;
assign aux_node_224 = aux_node_223;
assign aux_node_225 = aux_node_224;
assign aux_node_226 = aux_node_225;
assign aux_node_227 = aux_node_226;
assign aux_node_228 = aux_node_227;
assign aux_node_229 = aux_node_228;
assign aux_node_230 = aux_node_229;
assign aux_node_231 = aux_node_230;
assign aux_node_232 = aux_node_231;
assign aux_node_233 = aux_node_232;
assign aux_node_234 = aux_node_233;
assign aux_node_235 = aux_node_234;

assign out0 = aux_and_1;
assign out1 = aux_and_2;
assign out2 = aux_and_3;
assign out3 = aux_and_4;
assign out4 = aux_and_5;
assign out5 = aux_and_6;
assign out6 = aux_and_7;
assign out7 = aux_and_8;
assign out8 = aux_and_9;
assign out9 = aux_and_10;
assign out10 = aux_and_11;
assign out11 = aux_and_12;
assign out12 = aux_and_13;
assign out13 = aux_and_14;
assign out14 = aux_and_15;
assign out15 = aux_and_16;
assign out16 = aux_and_17;
assign out17 = aux_and_18;
assign out18 = aux_and_19;
assign out19 = aux_and_20;
assign out20 = aux_and_21;
assign out21 = aux_and_22;
assign out22 = aux_and_23;
assign out23 = aux_and_24;
assign out24 = aux_and_25;
assign out25 = aux_and_26;
assign out26 = aux_and_27;
assign out27 = aux_and_28;
assign out28 = aux_and_29;
assign out29 = aux_and_30;
assign out30 = aux_and_31;
assign out31 = aux_and_32;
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

// Module for WORD 0 (generated from level4_register_4bit.panda)
module level4_register_4bit (
    input data0,
    input data1,
    input data2,
    input data3,
    input clock,
    input writeenable,
    input reset,
    output q0,
    output q1,
    output q2,
    output q3
);

// IC instance: Q OR DATA (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_1_out0;
wire w_level4_bus_mux_4bit_inst_1_out1;
wire w_level4_bus_mux_4bit_inst_1_out2;
wire w_level4_bus_mux_4bit_inst_1_out3;
reg aux_d_flip_flop_2_0_q = 1'b0;
reg aux_d_flip_flop_2_1_q = 1'b1;
reg aux_d_flip_flop_3_0_q = 1'b0;
reg aux_d_flip_flop_3_1_q = 1'b1;
reg aux_d_flip_flop_4_0_q = 1'b0;
reg aux_d_flip_flop_4_1_q = 1'b1;
reg aux_d_flip_flop_5_0_q = 1'b0;
reg aux_d_flip_flop_5_1_q = 1'b1;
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
wire aux_not_43;
wire aux_node_44;
wire aux_node_45;
wire aux_node_46;
wire aux_node_47;
wire aux_node_48;
wire aux_node_49;
wire aux_node_50;
wire aux_node_51;
wire aux_node_52;

// Internal logic
level4_bus_mux_4bit level4_bus_mux_4bit_inst_1 (
    .in00(aux_node_13),
    .in01(aux_node_21),
    .in02(aux_node_29),
    .in03(aux_node_37),
    .in10(aux_node_9),
    .in11(aux_node_15),
    .in12(aux_node_23),
    .in13(aux_node_31),
    .sel(aux_node_7),
    .out0(w_level4_bus_mux_4bit_inst_1_out0),
    .out1(w_level4_bus_mux_4bit_inst_1_out1),
    .out2(w_level4_bus_mux_4bit_inst_1_out2),
    .out3(w_level4_bus_mux_4bit_inst_1_out3)
);
    //D FlipFlop
    always @(posedge aux_node_42 or negedge aux_node_52)
    begin
        if (~aux_node_52)
        begin
            aux_d_flip_flop_2_0_q <= 1'b0;
            aux_d_flip_flop_2_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_2_0_q <= w_level4_bus_mux_4bit_inst_1_out0;
            aux_d_flip_flop_2_1_q <= ~w_level4_bus_mux_4bit_inst_1_out0;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_41 or negedge aux_node_50)
    begin
        if (~aux_node_50)
        begin
            aux_d_flip_flop_3_0_q <= 1'b0;
            aux_d_flip_flop_3_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_3_0_q <= aux_node_17;
            aux_d_flip_flop_3_1_q <= ~aux_node_17;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_40 or negedge aux_node_48)
    begin
        if (~aux_node_48)
        begin
            aux_d_flip_flop_4_0_q <= 1'b0;
            aux_d_flip_flop_4_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_4_0_q <= aux_node_25;
            aux_d_flip_flop_4_1_q <= ~aux_node_25;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_39 or negedge aux_node_46)
    begin
        if (~aux_node_46)
        begin
            aux_d_flip_flop_5_0_q <= 1'b0;
            aux_d_flip_flop_5_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_5_0_q <= aux_node_33;
            aux_d_flip_flop_5_1_q <= ~aux_node_33;
        end
    end
    //End of D FlipFlop
assign aux_node_6 = writeenable;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = data0;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = aux_d_flip_flop_2_0_q;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = data1;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = w_level4_bus_mux_4bit_inst_1_out1;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_d_flip_flop_3_0_q;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = data2;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = w_level4_bus_mux_4bit_inst_1_out2;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_d_flip_flop_4_0_q;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = data3;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = w_level4_bus_mux_4bit_inst_1_out3;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_d_flip_flop_5_0_q;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = clock;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_not_43 = ~reset;
assign aux_node_44 = aux_not_43;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_45;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_47;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_49;
assign aux_node_52 = aux_node_51;

assign q0 = aux_node_10;
assign q1 = aux_node_18;
assign q2 = aux_node_26;
assign q3 = aux_node_34;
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

// Module for BITS 0-3 (generated from level5_register_file_4x4.panda)
module level5_register_file_4x4 (
    input writeaddr0,
    input writeaddr1,
    input readaddr10,
    input readaddr11,
    input readaddr20,
    input readaddr21,
    input datain0,
    input datain1,
    input datain2,
    input datain3,
    input writeenable,
    input clock,
    output readdata10,
    output readdata11,
    output readdata12,
    output readdata13,
    output readdata20,
    output readdata21,
    output readdata22,
    output readdata23
);

// IC instance: WORD 0 (level4_register_4bit)
wire w_level4_register_4bit_inst_1_q0;
wire w_level4_register_4bit_inst_1_q1;
wire w_level4_register_4bit_inst_1_q2;
wire w_level4_register_4bit_inst_1_q3;
// IC instance: WORD 1 (level4_register_4bit)
wire w_level4_register_4bit_inst_2_q0;
wire w_level4_register_4bit_inst_2_q1;
wire w_level4_register_4bit_inst_2_q2;
wire w_level4_register_4bit_inst_2_q3;
// IC instance: WORD 2 (level4_register_4bit)
wire w_level4_register_4bit_inst_3_q0;
wire w_level4_register_4bit_inst_3_q1;
wire w_level4_register_4bit_inst_3_q2;
wire w_level4_register_4bit_inst_3_q3;
// IC instance: WORD 3 (level4_register_4bit)
wire w_level4_register_4bit_inst_4_q0;
wire w_level4_register_4bit_inst_4_q1;
wire w_level4_register_4bit_inst_4_q2;
wire w_level4_register_4bit_inst_4_q3;
// IC instance: WHICH WORD (level2_decoder_2to4)
wire w_level2_decoder_2to4_inst_5_out0;
wire w_level2_decoder_2to4_inst_5_out1;
wire w_level2_decoder_2to4_inst_5_out2;
wire w_level2_decoder_2to4_inst_5_out3;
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
// IC instance: READ 1 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_53_out0;
wire w_level4_bus_mux_4bit_inst_53_out1;
wire w_level4_bus_mux_4bit_inst_53_out2;
wire w_level4_bus_mux_4bit_inst_53_out3;
// IC instance: READ 1 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_54_out0;
wire w_level4_bus_mux_4bit_inst_54_out1;
wire w_level4_bus_mux_4bit_inst_54_out2;
wire w_level4_bus_mux_4bit_inst_54_out3;
// IC instance: READ 1 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_55_out0;
wire w_level4_bus_mux_4bit_inst_55_out1;
wire w_level4_bus_mux_4bit_inst_55_out2;
wire w_level4_bus_mux_4bit_inst_55_out3;
wire aux_node_56;
wire aux_node_57;
wire aux_node_58;
wire aux_node_59;
wire aux_node_60;
// IC instance: READ 2 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_61_out0;
wire w_level4_bus_mux_4bit_inst_61_out1;
wire w_level4_bus_mux_4bit_inst_61_out2;
wire w_level4_bus_mux_4bit_inst_61_out3;
// IC instance: READ 2 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_62_out0;
wire w_level4_bus_mux_4bit_inst_62_out1;
wire w_level4_bus_mux_4bit_inst_62_out2;
wire w_level4_bus_mux_4bit_inst_62_out3;
// IC instance: READ 2 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_63_out0;
wire w_level4_bus_mux_4bit_inst_63_out1;
wire w_level4_bus_mux_4bit_inst_63_out2;
wire w_level4_bus_mux_4bit_inst_63_out3;
wire aux_node_64;
wire aux_node_65;
wire aux_node_66;
wire aux_node_67;
wire aux_node_68;

// Internal logic
level4_register_4bit level4_register_4bit_inst_1 (
    .data0(aux_node_32),
    .data1(aux_node_37),
    .data2(aux_node_42),
    .data3(aux_node_47),
    .clock(aux_node_52),
    .writeenable(aux_node_15),
    .reset(1'b0),
    .q0(w_level4_register_4bit_inst_1_q0),
    .q1(w_level4_register_4bit_inst_1_q1),
    .q2(w_level4_register_4bit_inst_1_q2),
    .q3(w_level4_register_4bit_inst_1_q3)
);
level4_register_4bit level4_register_4bit_inst_2 (
    .data0(aux_node_31),
    .data1(aux_node_36),
    .data2(aux_node_41),
    .data3(aux_node_46),
    .clock(aux_node_51),
    .writeenable(aux_node_19),
    .reset(1'b0),
    .q0(w_level4_register_4bit_inst_2_q0),
    .q1(w_level4_register_4bit_inst_2_q1),
    .q2(w_level4_register_4bit_inst_2_q2),
    .q3(w_level4_register_4bit_inst_2_q3)
);
level4_register_4bit level4_register_4bit_inst_3 (
    .data0(aux_node_30),
    .data1(aux_node_35),
    .data2(aux_node_40),
    .data3(aux_node_45),
    .clock(aux_node_50),
    .writeenable(aux_node_23),
    .reset(1'b0),
    .q0(w_level4_register_4bit_inst_3_q0),
    .q1(w_level4_register_4bit_inst_3_q1),
    .q2(w_level4_register_4bit_inst_3_q2),
    .q3(w_level4_register_4bit_inst_3_q3)
);
level4_register_4bit level4_register_4bit_inst_4 (
    .data0(aux_node_29),
    .data1(aux_node_34),
    .data2(aux_node_39),
    .data3(aux_node_44),
    .clock(aux_node_49),
    .writeenable(aux_node_27),
    .reset(1'b0),
    .q0(w_level4_register_4bit_inst_4_q0),
    .q1(w_level4_register_4bit_inst_4_q1),
    .q2(w_level4_register_4bit_inst_4_q2),
    .q3(w_level4_register_4bit_inst_4_q3)
);
level2_decoder_2to4 level2_decoder_2to4_inst_5 (
    .addr0(aux_node_7),
    .addr1(aux_node_9),
    .enable(aux_node_11),
    .out0(w_level2_decoder_2to4_inst_5_out0),
    .out1(w_level2_decoder_2to4_inst_5_out1),
    .out2(w_level2_decoder_2to4_inst_5_out2),
    .out3(w_level2_decoder_2to4_inst_5_out3)
);
assign aux_node_6 = writeaddr0;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = writeaddr1;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = writeenable;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = w_level2_decoder_2to4_inst_5_out0;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = w_level2_decoder_2to4_inst_5_out1;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = w_level2_decoder_2to4_inst_5_out2;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = w_level2_decoder_2to4_inst_5_out3;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = datain0;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = datain1;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = datain2;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = datain3;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = clock;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_51;
level4_bus_mux_4bit level4_bus_mux_4bit_inst_53 (
    .in00(w_level4_register_4bit_inst_1_q0),
    .in01(w_level4_register_4bit_inst_1_q1),
    .in02(w_level4_register_4bit_inst_1_q2),
    .in03(w_level4_register_4bit_inst_1_q3),
    .in10(w_level4_register_4bit_inst_2_q0),
    .in11(w_level4_register_4bit_inst_2_q1),
    .in12(w_level4_register_4bit_inst_2_q2),
    .in13(w_level4_register_4bit_inst_2_q3),
    .sel(aux_node_58),
    .out0(w_level4_bus_mux_4bit_inst_53_out0),
    .out1(w_level4_bus_mux_4bit_inst_53_out1),
    .out2(w_level4_bus_mux_4bit_inst_53_out2),
    .out3(w_level4_bus_mux_4bit_inst_53_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_54 (
    .in00(w_level4_register_4bit_inst_3_q0),
    .in01(w_level4_register_4bit_inst_3_q1),
    .in02(w_level4_register_4bit_inst_3_q2),
    .in03(w_level4_register_4bit_inst_3_q3),
    .in10(w_level4_register_4bit_inst_4_q0),
    .in11(w_level4_register_4bit_inst_4_q1),
    .in12(w_level4_register_4bit_inst_4_q2),
    .in13(w_level4_register_4bit_inst_4_q3),
    .sel(aux_node_57),
    .out0(w_level4_bus_mux_4bit_inst_54_out0),
    .out1(w_level4_bus_mux_4bit_inst_54_out1),
    .out2(w_level4_bus_mux_4bit_inst_54_out2),
    .out3(w_level4_bus_mux_4bit_inst_54_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_55 (
    .in00(w_level4_bus_mux_4bit_inst_53_out0),
    .in01(w_level4_bus_mux_4bit_inst_53_out1),
    .in02(w_level4_bus_mux_4bit_inst_53_out2),
    .in03(w_level4_bus_mux_4bit_inst_53_out3),
    .in10(w_level4_bus_mux_4bit_inst_54_out0),
    .in11(w_level4_bus_mux_4bit_inst_54_out1),
    .in12(w_level4_bus_mux_4bit_inst_54_out2),
    .in13(w_level4_bus_mux_4bit_inst_54_out3),
    .sel(aux_node_60),
    .out0(w_level4_bus_mux_4bit_inst_55_out0),
    .out1(w_level4_bus_mux_4bit_inst_55_out1),
    .out2(w_level4_bus_mux_4bit_inst_55_out2),
    .out3(w_level4_bus_mux_4bit_inst_55_out3)
);
assign aux_node_56 = readaddr10;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = readaddr11;
assign aux_node_60 = aux_node_59;
level4_bus_mux_4bit level4_bus_mux_4bit_inst_61 (
    .in00(w_level4_register_4bit_inst_1_q0),
    .in01(w_level4_register_4bit_inst_1_q1),
    .in02(w_level4_register_4bit_inst_1_q2),
    .in03(w_level4_register_4bit_inst_1_q3),
    .in10(w_level4_register_4bit_inst_2_q0),
    .in11(w_level4_register_4bit_inst_2_q1),
    .in12(w_level4_register_4bit_inst_2_q2),
    .in13(w_level4_register_4bit_inst_2_q3),
    .sel(aux_node_66),
    .out0(w_level4_bus_mux_4bit_inst_61_out0),
    .out1(w_level4_bus_mux_4bit_inst_61_out1),
    .out2(w_level4_bus_mux_4bit_inst_61_out2),
    .out3(w_level4_bus_mux_4bit_inst_61_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_62 (
    .in00(w_level4_register_4bit_inst_3_q0),
    .in01(w_level4_register_4bit_inst_3_q1),
    .in02(w_level4_register_4bit_inst_3_q2),
    .in03(w_level4_register_4bit_inst_3_q3),
    .in10(w_level4_register_4bit_inst_4_q0),
    .in11(w_level4_register_4bit_inst_4_q1),
    .in12(w_level4_register_4bit_inst_4_q2),
    .in13(w_level4_register_4bit_inst_4_q3),
    .sel(aux_node_65),
    .out0(w_level4_bus_mux_4bit_inst_62_out0),
    .out1(w_level4_bus_mux_4bit_inst_62_out1),
    .out2(w_level4_bus_mux_4bit_inst_62_out2),
    .out3(w_level4_bus_mux_4bit_inst_62_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_63 (
    .in00(w_level4_bus_mux_4bit_inst_61_out0),
    .in01(w_level4_bus_mux_4bit_inst_61_out1),
    .in02(w_level4_bus_mux_4bit_inst_61_out2),
    .in03(w_level4_bus_mux_4bit_inst_61_out3),
    .in10(w_level4_bus_mux_4bit_inst_62_out0),
    .in11(w_level4_bus_mux_4bit_inst_62_out1),
    .in12(w_level4_bus_mux_4bit_inst_62_out2),
    .in13(w_level4_bus_mux_4bit_inst_62_out3),
    .sel(aux_node_68),
    .out0(w_level4_bus_mux_4bit_inst_63_out0),
    .out1(w_level4_bus_mux_4bit_inst_63_out1),
    .out2(w_level4_bus_mux_4bit_inst_63_out2),
    .out3(w_level4_bus_mux_4bit_inst_63_out3)
);
assign aux_node_64 = readaddr20;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = readaddr21;
assign aux_node_68 = aux_node_67;

assign readdata10 = w_level4_bus_mux_4bit_inst_55_out0;
assign readdata11 = w_level4_bus_mux_4bit_inst_55_out1;
assign readdata12 = w_level4_bus_mux_4bit_inst_55_out2;
assign readdata13 = w_level4_bus_mux_4bit_inst_55_out3;
assign readdata20 = w_level4_bus_mux_4bit_inst_63_out0;
assign readdata21 = w_level4_bus_mux_4bit_inst_63_out1;
assign readdata22 = w_level4_bus_mux_4bit_inst_63_out2;
assign readdata23 = w_level4_bus_mux_4bit_inst_63_out3;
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

// Module for 0 TO 7 (generated from level6_register_file_8x8.panda)
module level6_register_file_8x8 (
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

// IC instance: BITS 0-3 (level5_register_file_4x4)
wire w_level5_register_file_4x4_inst_1_readdata10;
wire w_level5_register_file_4x4_inst_1_readdata11;
wire w_level5_register_file_4x4_inst_1_readdata12;
wire w_level5_register_file_4x4_inst_1_readdata13;
wire w_level5_register_file_4x4_inst_1_readdata20;
wire w_level5_register_file_4x4_inst_1_readdata21;
wire w_level5_register_file_4x4_inst_1_readdata22;
wire w_level5_register_file_4x4_inst_1_readdata23;
// IC instance: BITS 4-7 (level5_register_file_4x4)
wire w_level5_register_file_4x4_inst_2_readdata10;
wire w_level5_register_file_4x4_inst_2_readdata11;
wire w_level5_register_file_4x4_inst_2_readdata12;
wire w_level5_register_file_4x4_inst_2_readdata13;
wire w_level5_register_file_4x4_inst_2_readdata20;
wire w_level5_register_file_4x4_inst_2_readdata21;
wire w_level5_register_file_4x4_inst_2_readdata22;
wire w_level5_register_file_4x4_inst_2_readdata23;
// IC instance: BITS 0-3 (level5_register_file_4x4)
wire w_level5_register_file_4x4_inst_3_readdata10;
wire w_level5_register_file_4x4_inst_3_readdata11;
wire w_level5_register_file_4x4_inst_3_readdata12;
wire w_level5_register_file_4x4_inst_3_readdata13;
wire w_level5_register_file_4x4_inst_3_readdata20;
wire w_level5_register_file_4x4_inst_3_readdata21;
wire w_level5_register_file_4x4_inst_3_readdata22;
wire w_level5_register_file_4x4_inst_3_readdata23;
// IC instance: BITS 4-7 (level5_register_file_4x4)
wire w_level5_register_file_4x4_inst_4_readdata10;
wire w_level5_register_file_4x4_inst_4_readdata11;
wire w_level5_register_file_4x4_inst_4_readdata12;
wire w_level5_register_file_4x4_inst_4_readdata13;
wire w_level5_register_file_4x4_inst_4_readdata20;
wire w_level5_register_file_4x4_inst_4_readdata21;
wire w_level5_register_file_4x4_inst_4_readdata22;
wire w_level5_register_file_4x4_inst_4_readdata23;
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
wire aux_and_64;
wire aux_and_65;
wire aux_node_66;
wire aux_not_67;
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
// IC instance: READ 1 (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_79_out0;
wire w_level4_bus_mux_8bit_inst_79_out1;
wire w_level4_bus_mux_8bit_inst_79_out2;
wire w_level4_bus_mux_8bit_inst_79_out3;
wire w_level4_bus_mux_8bit_inst_79_out4;
wire w_level4_bus_mux_8bit_inst_79_out5;
wire w_level4_bus_mux_8bit_inst_79_out6;
wire w_level4_bus_mux_8bit_inst_79_out7;
wire aux_node_80;
wire aux_node_81;
// IC instance: READ 2 (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_82_out0;
wire w_level4_bus_mux_8bit_inst_82_out1;
wire w_level4_bus_mux_8bit_inst_82_out2;
wire w_level4_bus_mux_8bit_inst_82_out3;
wire w_level4_bus_mux_8bit_inst_82_out4;
wire w_level4_bus_mux_8bit_inst_82_out5;
wire w_level4_bus_mux_8bit_inst_82_out6;
wire w_level4_bus_mux_8bit_inst_82_out7;
wire aux_node_83;
wire aux_node_84;

// Internal logic
level5_register_file_4x4 level5_register_file_4x4_inst_1 (
    .writeaddr0(aux_node_9),
    .writeaddr1(aux_node_14),
    .readaddr10(aux_node_19),
    .readaddr11(aux_node_24),
    .readaddr20(aux_node_29),
    .readaddr21(aux_node_34),
    .datain0(aux_node_37),
    .datain1(aux_node_40),
    .datain2(aux_node_43),
    .datain3(aux_node_46),
    .writeenable(aux_node_75),
    .clock(aux_node_63),
    .readdata10(w_level5_register_file_4x4_inst_1_readdata10),
    .readdata11(w_level5_register_file_4x4_inst_1_readdata11),
    .readdata12(w_level5_register_file_4x4_inst_1_readdata12),
    .readdata13(w_level5_register_file_4x4_inst_1_readdata13),
    .readdata20(w_level5_register_file_4x4_inst_1_readdata20),
    .readdata21(w_level5_register_file_4x4_inst_1_readdata21),
    .readdata22(w_level5_register_file_4x4_inst_1_readdata22),
    .readdata23(w_level5_register_file_4x4_inst_1_readdata23)
);
level5_register_file_4x4 level5_register_file_4x4_inst_2 (
    .writeaddr0(aux_node_8),
    .writeaddr1(aux_node_13),
    .readaddr10(aux_node_18),
    .readaddr11(aux_node_23),
    .readaddr20(aux_node_28),
    .readaddr21(aux_node_33),
    .datain0(aux_node_49),
    .datain1(aux_node_52),
    .datain2(aux_node_55),
    .datain3(aux_node_58),
    .writeenable(aux_node_74),
    .clock(aux_node_62),
    .readdata10(w_level5_register_file_4x4_inst_2_readdata10),
    .readdata11(w_level5_register_file_4x4_inst_2_readdata11),
    .readdata12(w_level5_register_file_4x4_inst_2_readdata12),
    .readdata13(w_level5_register_file_4x4_inst_2_readdata13),
    .readdata20(w_level5_register_file_4x4_inst_2_readdata20),
    .readdata21(w_level5_register_file_4x4_inst_2_readdata21),
    .readdata22(w_level5_register_file_4x4_inst_2_readdata22),
    .readdata23(w_level5_register_file_4x4_inst_2_readdata23)
);
level5_register_file_4x4 level5_register_file_4x4_inst_3 (
    .writeaddr0(aux_node_7),
    .writeaddr1(aux_node_12),
    .readaddr10(aux_node_17),
    .readaddr11(aux_node_22),
    .readaddr20(aux_node_27),
    .readaddr21(aux_node_32),
    .datain0(aux_node_36),
    .datain1(aux_node_39),
    .datain2(aux_node_42),
    .datain3(aux_node_45),
    .writeenable(aux_node_78),
    .clock(aux_node_61),
    .readdata10(w_level5_register_file_4x4_inst_3_readdata10),
    .readdata11(w_level5_register_file_4x4_inst_3_readdata11),
    .readdata12(w_level5_register_file_4x4_inst_3_readdata12),
    .readdata13(w_level5_register_file_4x4_inst_3_readdata13),
    .readdata20(w_level5_register_file_4x4_inst_3_readdata20),
    .readdata21(w_level5_register_file_4x4_inst_3_readdata21),
    .readdata22(w_level5_register_file_4x4_inst_3_readdata22),
    .readdata23(w_level5_register_file_4x4_inst_3_readdata23)
);
level5_register_file_4x4 level5_register_file_4x4_inst_4 (
    .writeaddr0(aux_node_6),
    .writeaddr1(aux_node_11),
    .readaddr10(aux_node_16),
    .readaddr11(aux_node_21),
    .readaddr20(aux_node_26),
    .readaddr21(aux_node_31),
    .datain0(aux_node_48),
    .datain1(aux_node_51),
    .datain2(aux_node_54),
    .datain3(aux_node_57),
    .writeenable(aux_node_77),
    .clock(aux_node_60),
    .readdata10(w_level5_register_file_4x4_inst_4_readdata10),
    .readdata11(w_level5_register_file_4x4_inst_4_readdata11),
    .readdata12(w_level5_register_file_4x4_inst_4_readdata12),
    .readdata13(w_level5_register_file_4x4_inst_4_readdata13),
    .readdata20(w_level5_register_file_4x4_inst_4_readdata20),
    .readdata21(w_level5_register_file_4x4_inst_4_readdata21),
    .readdata22(w_level5_register_file_4x4_inst_4_readdata22),
    .readdata23(w_level5_register_file_4x4_inst_4_readdata23)
);
assign aux_node_5 = writeaddr0;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = writeaddr1;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = readaddr10;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = readaddr11;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = readaddr20;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = readaddr21;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = datain0;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = datain1;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = datain2;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = datain3;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = datain4;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = datain5;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = datain6;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = datain7;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = clock;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_node_62;
assign aux_and_64 = (aux_node_68 & aux_node_72);
assign aux_and_65 = (aux_node_69 & aux_node_71);
assign aux_node_66 = writeaddr2;
assign aux_not_67 = ~aux_node_66;
assign aux_node_68 = aux_not_67;
assign aux_node_69 = aux_node_66;
assign aux_node_70 = writeenable;
assign aux_node_71 = aux_node_70;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = aux_and_64;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_and_65;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = aux_node_77;
level4_bus_mux_8bit level4_bus_mux_8bit_inst_79 (
    .in00(w_level5_register_file_4x4_inst_1_readdata10),
    .in01(w_level5_register_file_4x4_inst_1_readdata11),
    .in02(w_level5_register_file_4x4_inst_1_readdata12),
    .in03(w_level5_register_file_4x4_inst_1_readdata13),
    .in04(w_level5_register_file_4x4_inst_2_readdata10),
    .in05(w_level5_register_file_4x4_inst_2_readdata11),
    .in06(w_level5_register_file_4x4_inst_2_readdata12),
    .in07(w_level5_register_file_4x4_inst_2_readdata13),
    .in10(w_level5_register_file_4x4_inst_3_readdata10),
    .in11(w_level5_register_file_4x4_inst_3_readdata11),
    .in12(w_level5_register_file_4x4_inst_3_readdata12),
    .in13(w_level5_register_file_4x4_inst_3_readdata13),
    .in14(w_level5_register_file_4x4_inst_4_readdata10),
    .in15(w_level5_register_file_4x4_inst_4_readdata11),
    .in16(w_level5_register_file_4x4_inst_4_readdata12),
    .in17(w_level5_register_file_4x4_inst_4_readdata13),
    .sel(aux_node_81),
    .out0(w_level4_bus_mux_8bit_inst_79_out0),
    .out1(w_level4_bus_mux_8bit_inst_79_out1),
    .out2(w_level4_bus_mux_8bit_inst_79_out2),
    .out3(w_level4_bus_mux_8bit_inst_79_out3),
    .out4(w_level4_bus_mux_8bit_inst_79_out4),
    .out5(w_level4_bus_mux_8bit_inst_79_out5),
    .out6(w_level4_bus_mux_8bit_inst_79_out6),
    .out7(w_level4_bus_mux_8bit_inst_79_out7)
);
assign aux_node_80 = readaddr12;
assign aux_node_81 = aux_node_80;
level4_bus_mux_8bit level4_bus_mux_8bit_inst_82 (
    .in00(w_level5_register_file_4x4_inst_1_readdata20),
    .in01(w_level5_register_file_4x4_inst_1_readdata21),
    .in02(w_level5_register_file_4x4_inst_1_readdata22),
    .in03(w_level5_register_file_4x4_inst_1_readdata23),
    .in04(w_level5_register_file_4x4_inst_2_readdata20),
    .in05(w_level5_register_file_4x4_inst_2_readdata21),
    .in06(w_level5_register_file_4x4_inst_2_readdata22),
    .in07(w_level5_register_file_4x4_inst_2_readdata23),
    .in10(w_level5_register_file_4x4_inst_3_readdata20),
    .in11(w_level5_register_file_4x4_inst_3_readdata21),
    .in12(w_level5_register_file_4x4_inst_3_readdata22),
    .in13(w_level5_register_file_4x4_inst_3_readdata23),
    .in14(w_level5_register_file_4x4_inst_4_readdata20),
    .in15(w_level5_register_file_4x4_inst_4_readdata21),
    .in16(w_level5_register_file_4x4_inst_4_readdata22),
    .in17(w_level5_register_file_4x4_inst_4_readdata23),
    .sel(aux_node_84),
    .out0(w_level4_bus_mux_8bit_inst_82_out0),
    .out1(w_level4_bus_mux_8bit_inst_82_out1),
    .out2(w_level4_bus_mux_8bit_inst_82_out2),
    .out3(w_level4_bus_mux_8bit_inst_82_out3),
    .out4(w_level4_bus_mux_8bit_inst_82_out4),
    .out5(w_level4_bus_mux_8bit_inst_82_out5),
    .out6(w_level4_bus_mux_8bit_inst_82_out6),
    .out7(w_level4_bus_mux_8bit_inst_82_out7)
);
assign aux_node_83 = readaddr22;
assign aux_node_84 = aux_node_83;

assign readdata10 = w_level4_bus_mux_8bit_inst_79_out0;
assign readdata11 = w_level4_bus_mux_8bit_inst_79_out1;
assign readdata12 = w_level4_bus_mux_8bit_inst_79_out2;
assign readdata13 = w_level4_bus_mux_8bit_inst_79_out3;
assign readdata14 = w_level4_bus_mux_8bit_inst_79_out4;
assign readdata15 = w_level4_bus_mux_8bit_inst_79_out5;
assign readdata16 = w_level4_bus_mux_8bit_inst_79_out6;
assign readdata17 = w_level4_bus_mux_8bit_inst_79_out7;
assign readdata20 = w_level4_bus_mux_8bit_inst_82_out0;
assign readdata21 = w_level4_bus_mux_8bit_inst_82_out1;
assign readdata22 = w_level4_bus_mux_8bit_inst_82_out2;
assign readdata23 = w_level4_bus_mux_8bit_inst_82_out3;
assign readdata24 = w_level4_bus_mux_8bit_inst_82_out4;
assign readdata25 = w_level4_bus_mux_8bit_inst_82_out5;
assign readdata26 = w_level4_bus_mux_8bit_inst_82_out6;
assign readdata27 = w_level4_bus_mux_8bit_inst_82_out7;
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

// Module for ALU (generated from level7_alu_16bit.panda)
module level7_alu_16bit (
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

// Module for DECODE (generated from level8_decode_stage.panda)
module level8_decode_stage (
    input opcode0,
    input opcode1,
    input opcode2,
    input opcode3,
    input opcode4,
    output aluop0,
    output aluop1,
    output aluop2,
    output regwrite,
    output memread,
    output memwrite,
    output op0,
    output op1,
    output op2,
    output op3,
    output op4,
    output op5,
    output op6,
    output op7,
    output op8,
    output op9,
    output op10,
    output op11,
    output op12,
    output op13,
    output op14,
    output op15,
    output op16,
    output op17,
    output op18,
    output op19,
    output op20,
    output op21,
    output op22,
    output op23,
    output op24,
    output op25,
    output op26,
    output op27,
    output op28,
    output op29,
    output op30,
    output op31
);

// IC instance: OPCODE (level2_decoder_5to32)
wire w_level2_decoder_5to32_inst_1_out0;
wire w_level2_decoder_5to32_inst_1_out1;
wire w_level2_decoder_5to32_inst_1_out2;
wire w_level2_decoder_5to32_inst_1_out3;
wire w_level2_decoder_5to32_inst_1_out4;
wire w_level2_decoder_5to32_inst_1_out5;
wire w_level2_decoder_5to32_inst_1_out6;
wire w_level2_decoder_5to32_inst_1_out7;
wire w_level2_decoder_5to32_inst_1_out8;
wire w_level2_decoder_5to32_inst_1_out9;
wire w_level2_decoder_5to32_inst_1_out10;
wire w_level2_decoder_5to32_inst_1_out11;
wire w_level2_decoder_5to32_inst_1_out12;
wire w_level2_decoder_5to32_inst_1_out13;
wire w_level2_decoder_5to32_inst_1_out14;
wire w_level2_decoder_5to32_inst_1_out15;
wire w_level2_decoder_5to32_inst_1_out16;
wire w_level2_decoder_5to32_inst_1_out17;
wire w_level2_decoder_5to32_inst_1_out18;
wire w_level2_decoder_5to32_inst_1_out19;
wire w_level2_decoder_5to32_inst_1_out20;
wire w_level2_decoder_5to32_inst_1_out21;
wire w_level2_decoder_5to32_inst_1_out22;
wire w_level2_decoder_5to32_inst_1_out23;
wire w_level2_decoder_5to32_inst_1_out24;
wire w_level2_decoder_5to32_inst_1_out25;
wire w_level2_decoder_5to32_inst_1_out26;
wire w_level2_decoder_5to32_inst_1_out27;
wire w_level2_decoder_5to32_inst_1_out28;
wire w_level2_decoder_5to32_inst_1_out29;
wire w_level2_decoder_5to32_inst_1_out30;
wire w_level2_decoder_5to32_inst_1_out31;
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
wire aux_nand_12;
wire aux_and_13;
wire aux_and_14;
wire aux_node_15;
wire aux_not_16;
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
level2_decoder_5to32 level2_decoder_5to32_inst_1 (
    .addr0(aux_node_3),
    .addr1(aux_node_5),
    .addr2(aux_node_7),
    .addr3(aux_node_9),
    .addr4(aux_node_11),
    .enable(1'b1),
    .out0(w_level2_decoder_5to32_inst_1_out0),
    .out1(w_level2_decoder_5to32_inst_1_out1),
    .out2(w_level2_decoder_5to32_inst_1_out2),
    .out3(w_level2_decoder_5to32_inst_1_out3),
    .out4(w_level2_decoder_5to32_inst_1_out4),
    .out5(w_level2_decoder_5to32_inst_1_out5),
    .out6(w_level2_decoder_5to32_inst_1_out6),
    .out7(w_level2_decoder_5to32_inst_1_out7),
    .out8(w_level2_decoder_5to32_inst_1_out8),
    .out9(w_level2_decoder_5to32_inst_1_out9),
    .out10(w_level2_decoder_5to32_inst_1_out10),
    .out11(w_level2_decoder_5to32_inst_1_out11),
    .out12(w_level2_decoder_5to32_inst_1_out12),
    .out13(w_level2_decoder_5to32_inst_1_out13),
    .out14(w_level2_decoder_5to32_inst_1_out14),
    .out15(w_level2_decoder_5to32_inst_1_out15),
    .out16(w_level2_decoder_5to32_inst_1_out16),
    .out17(w_level2_decoder_5to32_inst_1_out17),
    .out18(w_level2_decoder_5to32_inst_1_out18),
    .out19(w_level2_decoder_5to32_inst_1_out19),
    .out20(w_level2_decoder_5to32_inst_1_out20),
    .out21(w_level2_decoder_5to32_inst_1_out21),
    .out22(w_level2_decoder_5to32_inst_1_out22),
    .out23(w_level2_decoder_5to32_inst_1_out23),
    .out24(w_level2_decoder_5to32_inst_1_out24),
    .out25(w_level2_decoder_5to32_inst_1_out25),
    .out26(w_level2_decoder_5to32_inst_1_out26),
    .out27(w_level2_decoder_5to32_inst_1_out27),
    .out28(w_level2_decoder_5to32_inst_1_out28),
    .out29(w_level2_decoder_5to32_inst_1_out29),
    .out30(w_level2_decoder_5to32_inst_1_out30),
    .out31(w_level2_decoder_5to32_inst_1_out31)
);
assign aux_node_2 = opcode0;
assign aux_node_3 = aux_node_2;
assign aux_node_4 = opcode1;
assign aux_node_5 = aux_node_4;
assign aux_node_6 = opcode2;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = opcode3;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = opcode4;
assign aux_node_11 = aux_node_10;
assign aux_nand_12 = ~(aux_node_18 & aux_node_21);
assign aux_and_13 = (aux_node_19 & aux_node_23);
assign aux_and_14 = (aux_node_20 & aux_node_22);
assign aux_node_15 = aux_node_8;
assign aux_not_16 = ~aux_node_15;
assign aux_node_17 = aux_node_10;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_15;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_not_16;
assign aux_node_24 = w_level2_decoder_5to32_inst_1_out0;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = w_level2_decoder_5to32_inst_1_out1;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = w_level2_decoder_5to32_inst_1_out2;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = w_level2_decoder_5to32_inst_1_out3;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = w_level2_decoder_5to32_inst_1_out4;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = w_level2_decoder_5to32_inst_1_out5;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = w_level2_decoder_5to32_inst_1_out6;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = w_level2_decoder_5to32_inst_1_out7;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = w_level2_decoder_5to32_inst_1_out8;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = w_level2_decoder_5to32_inst_1_out9;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = w_level2_decoder_5to32_inst_1_out10;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = w_level2_decoder_5to32_inst_1_out11;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = w_level2_decoder_5to32_inst_1_out12;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = w_level2_decoder_5to32_inst_1_out13;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = w_level2_decoder_5to32_inst_1_out14;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = w_level2_decoder_5to32_inst_1_out15;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = w_level2_decoder_5to32_inst_1_out16;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = w_level2_decoder_5to32_inst_1_out17;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = w_level2_decoder_5to32_inst_1_out18;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = w_level2_decoder_5to32_inst_1_out19;
assign aux_node_63 = aux_node_62;
assign aux_node_64 = w_level2_decoder_5to32_inst_1_out20;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = w_level2_decoder_5to32_inst_1_out21;
assign aux_node_67 = aux_node_66;
assign aux_node_68 = w_level2_decoder_5to32_inst_1_out22;
assign aux_node_69 = aux_node_68;
assign aux_node_70 = w_level2_decoder_5to32_inst_1_out23;
assign aux_node_71 = aux_node_70;
assign aux_node_72 = w_level2_decoder_5to32_inst_1_out24;
assign aux_node_73 = aux_node_72;
assign aux_node_74 = w_level2_decoder_5to32_inst_1_out25;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = w_level2_decoder_5to32_inst_1_out26;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = w_level2_decoder_5to32_inst_1_out27;
assign aux_node_79 = aux_node_78;
assign aux_node_80 = w_level2_decoder_5to32_inst_1_out28;
assign aux_node_81 = aux_node_80;
assign aux_node_82 = w_level2_decoder_5to32_inst_1_out29;
assign aux_node_83 = aux_node_82;
assign aux_node_84 = w_level2_decoder_5to32_inst_1_out30;
assign aux_node_85 = aux_node_84;
assign aux_node_86 = w_level2_decoder_5to32_inst_1_out31;
assign aux_node_87 = aux_node_86;

assign aluop0 = aux_node_2;
assign aluop1 = aux_node_4;
assign aluop2 = aux_node_6;
assign regwrite = aux_nand_12;
assign memread = aux_and_13;
assign memwrite = aux_and_14;
assign op0 = aux_node_25;
assign op1 = aux_node_27;
assign op2 = aux_node_29;
assign op3 = aux_node_31;
assign op4 = aux_node_33;
assign op5 = aux_node_35;
assign op6 = aux_node_37;
assign op7 = aux_node_39;
assign op8 = aux_node_41;
assign op9 = aux_node_43;
assign op10 = aux_node_45;
assign op11 = aux_node_47;
assign op12 = aux_node_49;
assign op13 = aux_node_51;
assign op14 = aux_node_53;
assign op15 = aux_node_55;
assign op16 = aux_node_57;
assign op17 = aux_node_59;
assign op18 = aux_node_61;
assign op19 = aux_node_63;
assign op20 = aux_node_65;
assign op21 = aux_node_67;
assign op22 = aux_node_69;
assign op23 = aux_node_71;
assign op24 = aux_node_73;
assign op25 = aux_node_75;
assign op26 = aux_node_77;
assign op27 = aux_node_79;
assign op28 = aux_node_81;
assign op29 = aux_node_83;
assign op30 = aux_node_85;
assign op31 = aux_node_87;
endmodule

// Module for REGISTERS (generated from level9_register_file_32x16.panda)
module level9_register_file_32x16 (
    input writeaddr0,
    input writeaddr1,
    input writeaddr2,
    input writeaddr3,
    input writeaddr4,
    input readaddr10,
    input readaddr11,
    input readaddr12,
    input readaddr13,
    input readaddr14,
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
    output readdata18,
    output readdata19,
    output readdata110,
    output readdata111,
    output readdata112,
    output readdata113,
    output readdata114,
    output readdata115
);

// IC instance: 0 TO 7 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_1_readdata10;
wire w_level6_register_file_8x8_inst_1_readdata11;
wire w_level6_register_file_8x8_inst_1_readdata12;
wire w_level6_register_file_8x8_inst_1_readdata13;
wire w_level6_register_file_8x8_inst_1_readdata14;
wire w_level6_register_file_8x8_inst_1_readdata15;
wire w_level6_register_file_8x8_inst_1_readdata16;
wire w_level6_register_file_8x8_inst_1_readdata17;
wire w_level6_register_file_8x8_inst_1_readdata20;
wire w_level6_register_file_8x8_inst_1_readdata21;
wire w_level6_register_file_8x8_inst_1_readdata22;
wire w_level6_register_file_8x8_inst_1_readdata23;
wire w_level6_register_file_8x8_inst_1_readdata24;
wire w_level6_register_file_8x8_inst_1_readdata25;
wire w_level6_register_file_8x8_inst_1_readdata26;
wire w_level6_register_file_8x8_inst_1_readdata27;
// IC instance: 8 TO 15 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_2_readdata10;
wire w_level6_register_file_8x8_inst_2_readdata11;
wire w_level6_register_file_8x8_inst_2_readdata12;
wire w_level6_register_file_8x8_inst_2_readdata13;
wire w_level6_register_file_8x8_inst_2_readdata14;
wire w_level6_register_file_8x8_inst_2_readdata15;
wire w_level6_register_file_8x8_inst_2_readdata16;
wire w_level6_register_file_8x8_inst_2_readdata17;
wire w_level6_register_file_8x8_inst_2_readdata20;
wire w_level6_register_file_8x8_inst_2_readdata21;
wire w_level6_register_file_8x8_inst_2_readdata22;
wire w_level6_register_file_8x8_inst_2_readdata23;
wire w_level6_register_file_8x8_inst_2_readdata24;
wire w_level6_register_file_8x8_inst_2_readdata25;
wire w_level6_register_file_8x8_inst_2_readdata26;
wire w_level6_register_file_8x8_inst_2_readdata27;
// IC instance: 16 TO 23 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_3_readdata10;
wire w_level6_register_file_8x8_inst_3_readdata11;
wire w_level6_register_file_8x8_inst_3_readdata12;
wire w_level6_register_file_8x8_inst_3_readdata13;
wire w_level6_register_file_8x8_inst_3_readdata14;
wire w_level6_register_file_8x8_inst_3_readdata15;
wire w_level6_register_file_8x8_inst_3_readdata16;
wire w_level6_register_file_8x8_inst_3_readdata17;
wire w_level6_register_file_8x8_inst_3_readdata20;
wire w_level6_register_file_8x8_inst_3_readdata21;
wire w_level6_register_file_8x8_inst_3_readdata22;
wire w_level6_register_file_8x8_inst_3_readdata23;
wire w_level6_register_file_8x8_inst_3_readdata24;
wire w_level6_register_file_8x8_inst_3_readdata25;
wire w_level6_register_file_8x8_inst_3_readdata26;
wire w_level6_register_file_8x8_inst_3_readdata27;
// IC instance: 24 TO 31 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_4_readdata10;
wire w_level6_register_file_8x8_inst_4_readdata11;
wire w_level6_register_file_8x8_inst_4_readdata12;
wire w_level6_register_file_8x8_inst_4_readdata13;
wire w_level6_register_file_8x8_inst_4_readdata14;
wire w_level6_register_file_8x8_inst_4_readdata15;
wire w_level6_register_file_8x8_inst_4_readdata16;
wire w_level6_register_file_8x8_inst_4_readdata17;
wire w_level6_register_file_8x8_inst_4_readdata20;
wire w_level6_register_file_8x8_inst_4_readdata21;
wire w_level6_register_file_8x8_inst_4_readdata22;
wire w_level6_register_file_8x8_inst_4_readdata23;
wire w_level6_register_file_8x8_inst_4_readdata24;
wire w_level6_register_file_8x8_inst_4_readdata25;
wire w_level6_register_file_8x8_inst_4_readdata26;
wire w_level6_register_file_8x8_inst_4_readdata27;
// IC instance: 0 TO 7 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_5_readdata10;
wire w_level6_register_file_8x8_inst_5_readdata11;
wire w_level6_register_file_8x8_inst_5_readdata12;
wire w_level6_register_file_8x8_inst_5_readdata13;
wire w_level6_register_file_8x8_inst_5_readdata14;
wire w_level6_register_file_8x8_inst_5_readdata15;
wire w_level6_register_file_8x8_inst_5_readdata16;
wire w_level6_register_file_8x8_inst_5_readdata17;
wire w_level6_register_file_8x8_inst_5_readdata20;
wire w_level6_register_file_8x8_inst_5_readdata21;
wire w_level6_register_file_8x8_inst_5_readdata22;
wire w_level6_register_file_8x8_inst_5_readdata23;
wire w_level6_register_file_8x8_inst_5_readdata24;
wire w_level6_register_file_8x8_inst_5_readdata25;
wire w_level6_register_file_8x8_inst_5_readdata26;
wire w_level6_register_file_8x8_inst_5_readdata27;
// IC instance: 8 TO 15 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_6_readdata10;
wire w_level6_register_file_8x8_inst_6_readdata11;
wire w_level6_register_file_8x8_inst_6_readdata12;
wire w_level6_register_file_8x8_inst_6_readdata13;
wire w_level6_register_file_8x8_inst_6_readdata14;
wire w_level6_register_file_8x8_inst_6_readdata15;
wire w_level6_register_file_8x8_inst_6_readdata16;
wire w_level6_register_file_8x8_inst_6_readdata17;
wire w_level6_register_file_8x8_inst_6_readdata20;
wire w_level6_register_file_8x8_inst_6_readdata21;
wire w_level6_register_file_8x8_inst_6_readdata22;
wire w_level6_register_file_8x8_inst_6_readdata23;
wire w_level6_register_file_8x8_inst_6_readdata24;
wire w_level6_register_file_8x8_inst_6_readdata25;
wire w_level6_register_file_8x8_inst_6_readdata26;
wire w_level6_register_file_8x8_inst_6_readdata27;
// IC instance: 16 TO 23 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_7_readdata10;
wire w_level6_register_file_8x8_inst_7_readdata11;
wire w_level6_register_file_8x8_inst_7_readdata12;
wire w_level6_register_file_8x8_inst_7_readdata13;
wire w_level6_register_file_8x8_inst_7_readdata14;
wire w_level6_register_file_8x8_inst_7_readdata15;
wire w_level6_register_file_8x8_inst_7_readdata16;
wire w_level6_register_file_8x8_inst_7_readdata17;
wire w_level6_register_file_8x8_inst_7_readdata20;
wire w_level6_register_file_8x8_inst_7_readdata21;
wire w_level6_register_file_8x8_inst_7_readdata22;
wire w_level6_register_file_8x8_inst_7_readdata23;
wire w_level6_register_file_8x8_inst_7_readdata24;
wire w_level6_register_file_8x8_inst_7_readdata25;
wire w_level6_register_file_8x8_inst_7_readdata26;
wire w_level6_register_file_8x8_inst_7_readdata27;
// IC instance: 24 TO 31 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_8_readdata10;
wire w_level6_register_file_8x8_inst_8_readdata11;
wire w_level6_register_file_8x8_inst_8_readdata12;
wire w_level6_register_file_8x8_inst_8_readdata13;
wire w_level6_register_file_8x8_inst_8_readdata14;
wire w_level6_register_file_8x8_inst_8_readdata15;
wire w_level6_register_file_8x8_inst_8_readdata16;
wire w_level6_register_file_8x8_inst_8_readdata17;
wire w_level6_register_file_8x8_inst_8_readdata20;
wire w_level6_register_file_8x8_inst_8_readdata21;
wire w_level6_register_file_8x8_inst_8_readdata22;
wire w_level6_register_file_8x8_inst_8_readdata23;
wire w_level6_register_file_8x8_inst_8_readdata24;
wire w_level6_register_file_8x8_inst_8_readdata25;
wire w_level6_register_file_8x8_inst_8_readdata26;
wire w_level6_register_file_8x8_inst_8_readdata27;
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
// IC instance: WRITE WHICH (level2_decoder_2to4)
wire w_level2_decoder_2to4_inst_152_out0;
wire w_level2_decoder_2to4_inst_152_out1;
wire w_level2_decoder_2to4_inst_152_out2;
wire w_level2_decoder_2to4_inst_152_out3;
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
reg aux_mux_171 = 1'b0;
reg aux_mux_172 = 1'b0;
reg aux_mux_173 = 1'b0;
reg aux_mux_174 = 1'b0;
reg aux_mux_175 = 1'b0;
reg aux_mux_176 = 1'b0;
reg aux_mux_177 = 1'b0;
reg aux_mux_178 = 1'b0;
reg aux_mux_179 = 1'b0;
reg aux_mux_180 = 1'b0;
reg aux_mux_181 = 1'b0;
reg aux_mux_182 = 1'b0;
reg aux_mux_183 = 1'b0;
reg aux_mux_184 = 1'b0;
reg aux_mux_185 = 1'b0;
reg aux_mux_186 = 1'b0;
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
wire aux_node_226;
wire aux_node_227;
wire aux_node_228;
wire aux_node_229;
wire aux_node_230;
wire aux_node_231;
wire aux_node_232;
wire aux_node_233;
wire aux_node_234;
wire aux_node_235;
wire aux_node_236;
wire aux_node_237;
wire aux_node_238;
wire aux_node_239;
wire aux_node_240;
wire aux_node_241;
wire aux_node_242;
wire aux_node_243;
wire aux_node_244;
wire aux_node_245;
wire aux_node_246;
wire aux_node_247;
wire aux_node_248;
wire aux_node_249;
wire aux_node_250;
wire aux_node_251;
wire aux_node_252;

// Internal logic
level6_register_file_8x8 level6_register_file_8x8_inst_1 (
    .writeaddr0(aux_node_17),
    .writeaddr1(aux_node_26),
    .writeaddr2(aux_node_35),
    .readaddr10(aux_node_44),
    .readaddr11(aux_node_53),
    .readaddr12(aux_node_62),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_67),
    .datain1(aux_node_72),
    .datain2(aux_node_77),
    .datain3(aux_node_82),
    .datain4(aux_node_87),
    .datain5(aux_node_92),
    .datain6(aux_node_97),
    .datain7(aux_node_102),
    .writeenable(aux_node_161),
    .clock(aux_node_151),
    .readdata10(w_level6_register_file_8x8_inst_1_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_1_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_1_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_1_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_1_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_1_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_1_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_1_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_1_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_1_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_1_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_1_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_1_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_1_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_1_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_1_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_2 (
    .writeaddr0(aux_node_16),
    .writeaddr1(aux_node_25),
    .writeaddr2(aux_node_34),
    .readaddr10(aux_node_43),
    .readaddr11(aux_node_52),
    .readaddr12(aux_node_61),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_66),
    .datain1(aux_node_71),
    .datain2(aux_node_76),
    .datain3(aux_node_81),
    .datain4(aux_node_86),
    .datain5(aux_node_91),
    .datain6(aux_node_96),
    .datain7(aux_node_101),
    .writeenable(aux_node_164),
    .clock(aux_node_150),
    .readdata10(w_level6_register_file_8x8_inst_2_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_2_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_2_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_2_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_2_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_2_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_2_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_2_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_2_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_2_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_2_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_2_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_2_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_2_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_2_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_2_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_3 (
    .writeaddr0(aux_node_15),
    .writeaddr1(aux_node_24),
    .writeaddr2(aux_node_33),
    .readaddr10(aux_node_42),
    .readaddr11(aux_node_51),
    .readaddr12(aux_node_60),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_65),
    .datain1(aux_node_70),
    .datain2(aux_node_75),
    .datain3(aux_node_80),
    .datain4(aux_node_85),
    .datain5(aux_node_90),
    .datain6(aux_node_95),
    .datain7(aux_node_100),
    .writeenable(aux_node_167),
    .clock(aux_node_149),
    .readdata10(w_level6_register_file_8x8_inst_3_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_3_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_3_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_3_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_3_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_3_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_3_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_3_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_3_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_3_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_3_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_3_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_3_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_3_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_3_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_3_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_4 (
    .writeaddr0(aux_node_14),
    .writeaddr1(aux_node_23),
    .writeaddr2(aux_node_32),
    .readaddr10(aux_node_41),
    .readaddr11(aux_node_50),
    .readaddr12(aux_node_59),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_64),
    .datain1(aux_node_69),
    .datain2(aux_node_74),
    .datain3(aux_node_79),
    .datain4(aux_node_84),
    .datain5(aux_node_89),
    .datain6(aux_node_94),
    .datain7(aux_node_99),
    .writeenable(aux_node_170),
    .clock(aux_node_148),
    .readdata10(w_level6_register_file_8x8_inst_4_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_4_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_4_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_4_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_4_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_4_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_4_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_4_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_4_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_4_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_4_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_4_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_4_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_4_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_4_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_4_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_5 (
    .writeaddr0(aux_node_13),
    .writeaddr1(aux_node_22),
    .writeaddr2(aux_node_31),
    .readaddr10(aux_node_40),
    .readaddr11(aux_node_49),
    .readaddr12(aux_node_58),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_107),
    .datain1(aux_node_112),
    .datain2(aux_node_117),
    .datain3(aux_node_122),
    .datain4(aux_node_127),
    .datain5(aux_node_132),
    .datain6(aux_node_137),
    .datain7(aux_node_142),
    .writeenable(aux_node_160),
    .clock(aux_node_147),
    .readdata10(w_level6_register_file_8x8_inst_5_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_5_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_5_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_5_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_5_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_5_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_5_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_5_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_5_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_5_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_5_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_5_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_5_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_5_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_5_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_5_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_6 (
    .writeaddr0(aux_node_12),
    .writeaddr1(aux_node_21),
    .writeaddr2(aux_node_30),
    .readaddr10(aux_node_39),
    .readaddr11(aux_node_48),
    .readaddr12(aux_node_57),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_106),
    .datain1(aux_node_111),
    .datain2(aux_node_116),
    .datain3(aux_node_121),
    .datain4(aux_node_126),
    .datain5(aux_node_131),
    .datain6(aux_node_136),
    .datain7(aux_node_141),
    .writeenable(aux_node_163),
    .clock(aux_node_146),
    .readdata10(w_level6_register_file_8x8_inst_6_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_6_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_6_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_6_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_6_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_6_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_6_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_6_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_6_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_6_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_6_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_6_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_6_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_6_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_6_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_6_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_7 (
    .writeaddr0(aux_node_11),
    .writeaddr1(aux_node_20),
    .writeaddr2(aux_node_29),
    .readaddr10(aux_node_38),
    .readaddr11(aux_node_47),
    .readaddr12(aux_node_56),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_105),
    .datain1(aux_node_110),
    .datain2(aux_node_115),
    .datain3(aux_node_120),
    .datain4(aux_node_125),
    .datain5(aux_node_130),
    .datain6(aux_node_135),
    .datain7(aux_node_140),
    .writeenable(aux_node_166),
    .clock(aux_node_145),
    .readdata10(w_level6_register_file_8x8_inst_7_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_7_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_7_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_7_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_7_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_7_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_7_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_7_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_7_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_7_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_7_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_7_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_7_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_7_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_7_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_7_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_8 (
    .writeaddr0(aux_node_10),
    .writeaddr1(aux_node_19),
    .writeaddr2(aux_node_28),
    .readaddr10(aux_node_37),
    .readaddr11(aux_node_46),
    .readaddr12(aux_node_55),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_104),
    .datain1(aux_node_109),
    .datain2(aux_node_114),
    .datain3(aux_node_119),
    .datain4(aux_node_124),
    .datain5(aux_node_129),
    .datain6(aux_node_134),
    .datain7(aux_node_139),
    .writeenable(aux_node_169),
    .clock(aux_node_144),
    .readdata10(w_level6_register_file_8x8_inst_8_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_8_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_8_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_8_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_8_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_8_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_8_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_8_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_8_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_8_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_8_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_8_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_8_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_8_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_8_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_8_readdata27)
);
assign aux_node_9 = writeaddr0;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = writeaddr1;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = writeaddr2;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = readaddr10;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = readaddr11;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = readaddr12;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = datain0;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = aux_node_66;
assign aux_node_68 = datain1;
assign aux_node_69 = aux_node_68;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = aux_node_70;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = datain2;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = datain3;
assign aux_node_79 = aux_node_78;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = aux_node_80;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = datain4;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = aux_node_84;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = aux_node_86;
assign aux_node_88 = datain5;
assign aux_node_89 = aux_node_88;
assign aux_node_90 = aux_node_89;
assign aux_node_91 = aux_node_90;
assign aux_node_92 = aux_node_91;
assign aux_node_93 = datain6;
assign aux_node_94 = aux_node_93;
assign aux_node_95 = aux_node_94;
assign aux_node_96 = aux_node_95;
assign aux_node_97 = aux_node_96;
assign aux_node_98 = datain7;
assign aux_node_99 = aux_node_98;
assign aux_node_100 = aux_node_99;
assign aux_node_101 = aux_node_100;
assign aux_node_102 = aux_node_101;
assign aux_node_103 = datain8;
assign aux_node_104 = aux_node_103;
assign aux_node_105 = aux_node_104;
assign aux_node_106 = aux_node_105;
assign aux_node_107 = aux_node_106;
assign aux_node_108 = datain9;
assign aux_node_109 = aux_node_108;
assign aux_node_110 = aux_node_109;
assign aux_node_111 = aux_node_110;
assign aux_node_112 = aux_node_111;
assign aux_node_113 = datain10;
assign aux_node_114 = aux_node_113;
assign aux_node_115 = aux_node_114;
assign aux_node_116 = aux_node_115;
assign aux_node_117 = aux_node_116;
assign aux_node_118 = datain11;
assign aux_node_119 = aux_node_118;
assign aux_node_120 = aux_node_119;
assign aux_node_121 = aux_node_120;
assign aux_node_122 = aux_node_121;
assign aux_node_123 = datain12;
assign aux_node_124 = aux_node_123;
assign aux_node_125 = aux_node_124;
assign aux_node_126 = aux_node_125;
assign aux_node_127 = aux_node_126;
assign aux_node_128 = datain13;
assign aux_node_129 = aux_node_128;
assign aux_node_130 = aux_node_129;
assign aux_node_131 = aux_node_130;
assign aux_node_132 = aux_node_131;
assign aux_node_133 = datain14;
assign aux_node_134 = aux_node_133;
assign aux_node_135 = aux_node_134;
assign aux_node_136 = aux_node_135;
assign aux_node_137 = aux_node_136;
assign aux_node_138 = datain15;
assign aux_node_139 = aux_node_138;
assign aux_node_140 = aux_node_139;
assign aux_node_141 = aux_node_140;
assign aux_node_142 = aux_node_141;
assign aux_node_143 = clock;
assign aux_node_144 = aux_node_143;
assign aux_node_145 = aux_node_144;
assign aux_node_146 = aux_node_145;
assign aux_node_147 = aux_node_146;
assign aux_node_148 = aux_node_147;
assign aux_node_149 = aux_node_148;
assign aux_node_150 = aux_node_149;
assign aux_node_151 = aux_node_150;
level2_decoder_2to4 level2_decoder_2to4_inst_152 (
    .addr0(aux_node_154),
    .addr1(aux_node_156),
    .enable(aux_node_158),
    .out0(w_level2_decoder_2to4_inst_152_out0),
    .out1(w_level2_decoder_2to4_inst_152_out1),
    .out2(w_level2_decoder_2to4_inst_152_out2),
    .out3(w_level2_decoder_2to4_inst_152_out3)
);
assign aux_node_153 = writeaddr3;
assign aux_node_154 = aux_node_153;
assign aux_node_155 = writeaddr4;
assign aux_node_156 = aux_node_155;
assign aux_node_157 = writeenable;
assign aux_node_158 = aux_node_157;
assign aux_node_159 = w_level2_decoder_2to4_inst_152_out0;
assign aux_node_160 = aux_node_159;
assign aux_node_161 = aux_node_160;
assign aux_node_162 = w_level2_decoder_2to4_inst_152_out1;
assign aux_node_163 = aux_node_162;
assign aux_node_164 = aux_node_163;
assign aux_node_165 = w_level2_decoder_2to4_inst_152_out2;
assign aux_node_166 = aux_node_165;
assign aux_node_167 = aux_node_166;
assign aux_node_168 = w_level2_decoder_2to4_inst_152_out3;
assign aux_node_169 = aux_node_168;
assign aux_node_170 = aux_node_169;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_252, aux_node_219})
            2'd0: aux_mux_171 = w_level6_register_file_8x8_inst_1_readdata10;
            2'd1: aux_mux_171 = w_level6_register_file_8x8_inst_2_readdata10;
            2'd2: aux_mux_171 = w_level6_register_file_8x8_inst_3_readdata10;
            2'd3: aux_mux_171 = w_level6_register_file_8x8_inst_4_readdata10;
            default: aux_mux_171 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_250, aux_node_217})
            2'd0: aux_mux_172 = w_level6_register_file_8x8_inst_1_readdata11;
            2'd1: aux_mux_172 = w_level6_register_file_8x8_inst_2_readdata11;
            2'd2: aux_mux_172 = w_level6_register_file_8x8_inst_3_readdata11;
            2'd3: aux_mux_172 = w_level6_register_file_8x8_inst_4_readdata11;
            default: aux_mux_172 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_248, aux_node_215})
            2'd0: aux_mux_173 = w_level6_register_file_8x8_inst_1_readdata12;
            2'd1: aux_mux_173 = w_level6_register_file_8x8_inst_2_readdata12;
            2'd2: aux_mux_173 = w_level6_register_file_8x8_inst_3_readdata12;
            2'd3: aux_mux_173 = w_level6_register_file_8x8_inst_4_readdata12;
            default: aux_mux_173 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_246, aux_node_213})
            2'd0: aux_mux_174 = w_level6_register_file_8x8_inst_1_readdata13;
            2'd1: aux_mux_174 = w_level6_register_file_8x8_inst_2_readdata13;
            2'd2: aux_mux_174 = w_level6_register_file_8x8_inst_3_readdata13;
            2'd3: aux_mux_174 = w_level6_register_file_8x8_inst_4_readdata13;
            default: aux_mux_174 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_244, aux_node_211})
            2'd0: aux_mux_175 = w_level6_register_file_8x8_inst_1_readdata14;
            2'd1: aux_mux_175 = w_level6_register_file_8x8_inst_2_readdata14;
            2'd2: aux_mux_175 = w_level6_register_file_8x8_inst_3_readdata14;
            2'd3: aux_mux_175 = w_level6_register_file_8x8_inst_4_readdata14;
            default: aux_mux_175 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_242, aux_node_209})
            2'd0: aux_mux_176 = w_level6_register_file_8x8_inst_1_readdata15;
            2'd1: aux_mux_176 = w_level6_register_file_8x8_inst_2_readdata15;
            2'd2: aux_mux_176 = w_level6_register_file_8x8_inst_3_readdata15;
            2'd3: aux_mux_176 = w_level6_register_file_8x8_inst_4_readdata15;
            default: aux_mux_176 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_240, aux_node_207})
            2'd0: aux_mux_177 = w_level6_register_file_8x8_inst_1_readdata16;
            2'd1: aux_mux_177 = w_level6_register_file_8x8_inst_2_readdata16;
            2'd2: aux_mux_177 = w_level6_register_file_8x8_inst_3_readdata16;
            2'd3: aux_mux_177 = w_level6_register_file_8x8_inst_4_readdata16;
            default: aux_mux_177 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_238, aux_node_205})
            2'd0: aux_mux_178 = w_level6_register_file_8x8_inst_1_readdata17;
            2'd1: aux_mux_178 = w_level6_register_file_8x8_inst_2_readdata17;
            2'd2: aux_mux_178 = w_level6_register_file_8x8_inst_3_readdata17;
            2'd3: aux_mux_178 = w_level6_register_file_8x8_inst_4_readdata17;
            default: aux_mux_178 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_236, aux_node_203})
            2'd0: aux_mux_179 = w_level6_register_file_8x8_inst_5_readdata10;
            2'd1: aux_mux_179 = w_level6_register_file_8x8_inst_6_readdata10;
            2'd2: aux_mux_179 = w_level6_register_file_8x8_inst_7_readdata10;
            2'd3: aux_mux_179 = w_level6_register_file_8x8_inst_8_readdata10;
            default: aux_mux_179 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_234, aux_node_201})
            2'd0: aux_mux_180 = w_level6_register_file_8x8_inst_5_readdata11;
            2'd1: aux_mux_180 = w_level6_register_file_8x8_inst_6_readdata11;
            2'd2: aux_mux_180 = w_level6_register_file_8x8_inst_7_readdata11;
            2'd3: aux_mux_180 = w_level6_register_file_8x8_inst_8_readdata11;
            default: aux_mux_180 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_232, aux_node_199})
            2'd0: aux_mux_181 = w_level6_register_file_8x8_inst_5_readdata12;
            2'd1: aux_mux_181 = w_level6_register_file_8x8_inst_6_readdata12;
            2'd2: aux_mux_181 = w_level6_register_file_8x8_inst_7_readdata12;
            2'd3: aux_mux_181 = w_level6_register_file_8x8_inst_8_readdata12;
            default: aux_mux_181 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_230, aux_node_197})
            2'd0: aux_mux_182 = w_level6_register_file_8x8_inst_5_readdata13;
            2'd1: aux_mux_182 = w_level6_register_file_8x8_inst_6_readdata13;
            2'd2: aux_mux_182 = w_level6_register_file_8x8_inst_7_readdata13;
            2'd3: aux_mux_182 = w_level6_register_file_8x8_inst_8_readdata13;
            default: aux_mux_182 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_228, aux_node_195})
            2'd0: aux_mux_183 = w_level6_register_file_8x8_inst_5_readdata14;
            2'd1: aux_mux_183 = w_level6_register_file_8x8_inst_6_readdata14;
            2'd2: aux_mux_183 = w_level6_register_file_8x8_inst_7_readdata14;
            2'd3: aux_mux_183 = w_level6_register_file_8x8_inst_8_readdata14;
            default: aux_mux_183 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_226, aux_node_193})
            2'd0: aux_mux_184 = w_level6_register_file_8x8_inst_5_readdata15;
            2'd1: aux_mux_184 = w_level6_register_file_8x8_inst_6_readdata15;
            2'd2: aux_mux_184 = w_level6_register_file_8x8_inst_7_readdata15;
            2'd3: aux_mux_184 = w_level6_register_file_8x8_inst_8_readdata15;
            default: aux_mux_184 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_224, aux_node_191})
            2'd0: aux_mux_185 = w_level6_register_file_8x8_inst_5_readdata16;
            2'd1: aux_mux_185 = w_level6_register_file_8x8_inst_6_readdata16;
            2'd2: aux_mux_185 = w_level6_register_file_8x8_inst_7_readdata16;
            2'd3: aux_mux_185 = w_level6_register_file_8x8_inst_8_readdata16;
            default: aux_mux_185 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_222, aux_node_189})
            2'd0: aux_mux_186 = w_level6_register_file_8x8_inst_5_readdata17;
            2'd1: aux_mux_186 = w_level6_register_file_8x8_inst_6_readdata17;
            2'd2: aux_mux_186 = w_level6_register_file_8x8_inst_7_readdata17;
            2'd3: aux_mux_186 = w_level6_register_file_8x8_inst_8_readdata17;
            default: aux_mux_186 = 1'b0;
        endcase
    end
    //End of Multiplexer
assign aux_node_187 = readaddr13;
assign aux_node_188 = aux_node_187;
assign aux_node_189 = aux_node_188;
assign aux_node_190 = aux_node_188;
assign aux_node_191 = aux_node_190;
assign aux_node_192 = aux_node_190;
assign aux_node_193 = aux_node_192;
assign aux_node_194 = aux_node_192;
assign aux_node_195 = aux_node_194;
assign aux_node_196 = aux_node_194;
assign aux_node_197 = aux_node_196;
assign aux_node_198 = aux_node_196;
assign aux_node_199 = aux_node_198;
assign aux_node_200 = aux_node_198;
assign aux_node_201 = aux_node_200;
assign aux_node_202 = aux_node_200;
assign aux_node_203 = aux_node_202;
assign aux_node_204 = aux_node_202;
assign aux_node_205 = aux_node_204;
assign aux_node_206 = aux_node_204;
assign aux_node_207 = aux_node_206;
assign aux_node_208 = aux_node_206;
assign aux_node_209 = aux_node_208;
assign aux_node_210 = aux_node_208;
assign aux_node_211 = aux_node_210;
assign aux_node_212 = aux_node_210;
assign aux_node_213 = aux_node_212;
assign aux_node_214 = aux_node_212;
assign aux_node_215 = aux_node_214;
assign aux_node_216 = aux_node_214;
assign aux_node_217 = aux_node_216;
assign aux_node_218 = aux_node_216;
assign aux_node_219 = aux_node_218;
assign aux_node_220 = readaddr14;
assign aux_node_221 = aux_node_220;
assign aux_node_222 = aux_node_221;
assign aux_node_223 = aux_node_221;
assign aux_node_224 = aux_node_223;
assign aux_node_225 = aux_node_223;
assign aux_node_226 = aux_node_225;
assign aux_node_227 = aux_node_225;
assign aux_node_228 = aux_node_227;
assign aux_node_229 = aux_node_227;
assign aux_node_230 = aux_node_229;
assign aux_node_231 = aux_node_229;
assign aux_node_232 = aux_node_231;
assign aux_node_233 = aux_node_231;
assign aux_node_234 = aux_node_233;
assign aux_node_235 = aux_node_233;
assign aux_node_236 = aux_node_235;
assign aux_node_237 = aux_node_235;
assign aux_node_238 = aux_node_237;
assign aux_node_239 = aux_node_237;
assign aux_node_240 = aux_node_239;
assign aux_node_241 = aux_node_239;
assign aux_node_242 = aux_node_241;
assign aux_node_243 = aux_node_241;
assign aux_node_244 = aux_node_243;
assign aux_node_245 = aux_node_243;
assign aux_node_246 = aux_node_245;
assign aux_node_247 = aux_node_245;
assign aux_node_248 = aux_node_247;
assign aux_node_249 = aux_node_247;
assign aux_node_250 = aux_node_249;
assign aux_node_251 = aux_node_249;
assign aux_node_252 = aux_node_251;

assign readdata10 = aux_mux_171;
assign readdata11 = aux_mux_172;
assign readdata12 = aux_mux_173;
assign readdata13 = aux_mux_174;
assign readdata14 = aux_mux_175;
assign readdata15 = aux_mux_176;
assign readdata16 = aux_mux_177;
assign readdata17 = aux_mux_178;
assign readdata18 = aux_mux_179;
assign readdata19 = aux_mux_180;
assign readdata110 = aux_mux_181;
assign readdata111 = aux_mux_182;
assign readdata112 = aux_mux_183;
assign readdata113 = aux_mux_184;
assign readdata114 = aux_mux_185;
assign readdata115 = aux_mux_186;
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

// Module for FETCH (generated from level9_fetch_stage_16bit.panda)
module level9_fetch_stage_16bit (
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

// Module for MEMORY (generated from level9_memory_stage_16bit.panda)
module level9_memory_stage_16bit (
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

// Module for LEVEL9_CPU_16BIT_RISC (generated from level9_cpu_16bit_risc.panda)
module level9_cpu_16bit_risc_ic (
    input clock,
    input reset,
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
    input regprogaddr0,
    input regprogaddr1,
    input regprogaddr2,
    input regprogaddr3,
    input regprogaddr4,
    input regprogdata0,
    input regprogdata1,
    input regprogdata2,
    input regprogdata3,
    input regprogdata4,
    input regprogdata5,
    input regprogdata6,
    input regprogdata7,
    input regprogdata8,
    input regprogdata9,
    input regprogdata10,
    input regprogdata11,
    input regprogdata12,
    input regprogdata13,
    input regprogdata14,
    input regprogdata15,
    input regprogwrite,
    output pc0,
    output pc1,
    output pc2,
    output pc3,
    output pc4,
    output pc5,
    output pc6,
    output pc7,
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
    output sign
);

// IC instance: FETCH (level9_fetch_stage_16bit)
wire w_level9_fetch_stage_16bit_inst_1_pc0;
wire w_level9_fetch_stage_16bit_inst_1_pc1;
wire w_level9_fetch_stage_16bit_inst_1_pc2;
wire w_level9_fetch_stage_16bit_inst_1_pc3;
wire w_level9_fetch_stage_16bit_inst_1_pc4;
wire w_level9_fetch_stage_16bit_inst_1_pc5;
wire w_level9_fetch_stage_16bit_inst_1_pc6;
wire w_level9_fetch_stage_16bit_inst_1_pc7;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr0;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr1;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr2;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr3;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr4;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr5;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr6;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr7;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr8;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr9;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr10;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr11;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr12;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr13;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr14;
wire w_level9_fetch_stage_16bit_inst_1_rawinstr15;
wire w_level9_fetch_stage_16bit_inst_1_instruction0;
wire w_level9_fetch_stage_16bit_inst_1_instruction1;
wire w_level9_fetch_stage_16bit_inst_1_instruction2;
wire w_level9_fetch_stage_16bit_inst_1_instruction3;
wire w_level9_fetch_stage_16bit_inst_1_instruction4;
wire w_level9_fetch_stage_16bit_inst_1_instruction5;
wire w_level9_fetch_stage_16bit_inst_1_instruction6;
wire w_level9_fetch_stage_16bit_inst_1_instruction7;
wire w_level9_fetch_stage_16bit_inst_1_instruction8;
wire w_level9_fetch_stage_16bit_inst_1_instruction9;
wire w_level9_fetch_stage_16bit_inst_1_instruction10;
wire w_level9_fetch_stage_16bit_inst_1_instruction11;
wire w_level9_fetch_stage_16bit_inst_1_instruction12;
wire w_level9_fetch_stage_16bit_inst_1_instruction13;
wire w_level9_fetch_stage_16bit_inst_1_instruction14;
wire w_level9_fetch_stage_16bit_inst_1_instruction15;
wire w_level9_fetch_stage_16bit_inst_1_opcode0;
wire w_level9_fetch_stage_16bit_inst_1_opcode1;
wire w_level9_fetch_stage_16bit_inst_1_opcode2;
wire w_level9_fetch_stage_16bit_inst_1_opcode3;
wire w_level9_fetch_stage_16bit_inst_1_opcode4;
wire w_level9_fetch_stage_16bit_inst_1_destreg0;
wire w_level9_fetch_stage_16bit_inst_1_destreg1;
wire w_level9_fetch_stage_16bit_inst_1_destreg2;
wire w_level9_fetch_stage_16bit_inst_1_destreg3;
wire w_level9_fetch_stage_16bit_inst_1_destreg4;
wire w_level9_fetch_stage_16bit_inst_1_srcbits0;
wire w_level9_fetch_stage_16bit_inst_1_srcbits1;
wire w_level9_fetch_stage_16bit_inst_1_srcbits2;
wire w_level9_fetch_stage_16bit_inst_1_srcbits3;
wire w_level9_fetch_stage_16bit_inst_1_srcbits4;
wire w_level9_fetch_stage_16bit_inst_1_srcbits5;
// IC instance: DECODE (level8_decode_stage)
wire w_level8_decode_stage_inst_2_aluop0;
wire w_level8_decode_stage_inst_2_aluop1;
wire w_level8_decode_stage_inst_2_aluop2;
wire w_level8_decode_stage_inst_2_regwrite;
wire w_level8_decode_stage_inst_2_memread;
wire w_level8_decode_stage_inst_2_memwrite;
wire w_level8_decode_stage_inst_2_op0;
wire w_level8_decode_stage_inst_2_op1;
wire w_level8_decode_stage_inst_2_op2;
wire w_level8_decode_stage_inst_2_op3;
wire w_level8_decode_stage_inst_2_op4;
wire w_level8_decode_stage_inst_2_op5;
wire w_level8_decode_stage_inst_2_op6;
wire w_level8_decode_stage_inst_2_op7;
wire w_level8_decode_stage_inst_2_op8;
wire w_level8_decode_stage_inst_2_op9;
wire w_level8_decode_stage_inst_2_op10;
wire w_level8_decode_stage_inst_2_op11;
wire w_level8_decode_stage_inst_2_op12;
wire w_level8_decode_stage_inst_2_op13;
wire w_level8_decode_stage_inst_2_op14;
wire w_level8_decode_stage_inst_2_op15;
wire w_level8_decode_stage_inst_2_op16;
wire w_level8_decode_stage_inst_2_op17;
wire w_level8_decode_stage_inst_2_op18;
wire w_level8_decode_stage_inst_2_op19;
wire w_level8_decode_stage_inst_2_op20;
wire w_level8_decode_stage_inst_2_op21;
wire w_level8_decode_stage_inst_2_op22;
wire w_level8_decode_stage_inst_2_op23;
wire w_level8_decode_stage_inst_2_op24;
wire w_level8_decode_stage_inst_2_op25;
wire w_level8_decode_stage_inst_2_op26;
wire w_level8_decode_stage_inst_2_op27;
wire w_level8_decode_stage_inst_2_op28;
wire w_level8_decode_stage_inst_2_op29;
wire w_level8_decode_stage_inst_2_op30;
wire w_level8_decode_stage_inst_2_op31;
// IC instance: WRITE ADDRESS (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_3_out0;
wire w_level4_bus_mux_8bit_inst_3_out1;
wire w_level4_bus_mux_8bit_inst_3_out2;
wire w_level4_bus_mux_8bit_inst_3_out3;
wire w_level4_bus_mux_8bit_inst_3_out4;
wire w_level4_bus_mux_8bit_inst_3_out5;
wire w_level4_bus_mux_8bit_inst_3_out6;
wire w_level4_bus_mux_8bit_inst_3_out7;
// IC instance: WRITE DATA 0 TO 7 (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_4_out0;
wire w_level4_bus_mux_8bit_inst_4_out1;
wire w_level4_bus_mux_8bit_inst_4_out2;
wire w_level4_bus_mux_8bit_inst_4_out3;
wire w_level4_bus_mux_8bit_inst_4_out4;
wire w_level4_bus_mux_8bit_inst_4_out5;
wire w_level4_bus_mux_8bit_inst_4_out6;
wire w_level4_bus_mux_8bit_inst_4_out7;
// IC instance: WRITE DATA 8 TO 15 (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_5_out0;
wire w_level4_bus_mux_8bit_inst_5_out1;
wire w_level4_bus_mux_8bit_inst_5_out2;
wire w_level4_bus_mux_8bit_inst_5_out3;
wire w_level4_bus_mux_8bit_inst_5_out4;
wire w_level4_bus_mux_8bit_inst_5_out5;
wire w_level4_bus_mux_8bit_inst_5_out6;
wire w_level4_bus_mux_8bit_inst_5_out7;
// IC instance: REGISTERS (level9_register_file_32x16)
wire w_level9_register_file_32x16_inst_6_readdata10;
wire w_level9_register_file_32x16_inst_6_readdata11;
wire w_level9_register_file_32x16_inst_6_readdata12;
wire w_level9_register_file_32x16_inst_6_readdata13;
wire w_level9_register_file_32x16_inst_6_readdata14;
wire w_level9_register_file_32x16_inst_6_readdata15;
wire w_level9_register_file_32x16_inst_6_readdata16;
wire w_level9_register_file_32x16_inst_6_readdata17;
wire w_level9_register_file_32x16_inst_6_readdata18;
wire w_level9_register_file_32x16_inst_6_readdata19;
wire w_level9_register_file_32x16_inst_6_readdata110;
wire w_level9_register_file_32x16_inst_6_readdata111;
wire w_level9_register_file_32x16_inst_6_readdata112;
wire w_level9_register_file_32x16_inst_6_readdata113;
wire w_level9_register_file_32x16_inst_6_readdata114;
wire w_level9_register_file_32x16_inst_6_readdata115;
// IC instance: ALU (level7_alu_16bit)
wire w_level7_alu_16bit_inst_7_result0;
wire w_level7_alu_16bit_inst_7_result1;
wire w_level7_alu_16bit_inst_7_result2;
wire w_level7_alu_16bit_inst_7_result3;
wire w_level7_alu_16bit_inst_7_result4;
wire w_level7_alu_16bit_inst_7_result5;
wire w_level7_alu_16bit_inst_7_result6;
wire w_level7_alu_16bit_inst_7_result7;
wire w_level7_alu_16bit_inst_7_result8;
wire w_level7_alu_16bit_inst_7_result9;
wire w_level7_alu_16bit_inst_7_result10;
wire w_level7_alu_16bit_inst_7_result11;
wire w_level7_alu_16bit_inst_7_result12;
wire w_level7_alu_16bit_inst_7_result13;
wire w_level7_alu_16bit_inst_7_result14;
wire w_level7_alu_16bit_inst_7_result15;
wire w_level7_alu_16bit_inst_7_zero;
wire w_level7_alu_16bit_inst_7_sign;
wire w_level7_alu_16bit_inst_7_carryout;
wire w_level7_alu_16bit_inst_7_subcarryout;
// IC instance: MEMORY (level9_memory_stage_16bit)
wire w_level9_memory_stage_16bit_inst_8_dataout0;
wire w_level9_memory_stage_16bit_inst_8_dataout1;
wire w_level9_memory_stage_16bit_inst_8_dataout2;
wire w_level9_memory_stage_16bit_inst_8_dataout3;
wire w_level9_memory_stage_16bit_inst_8_dataout4;
wire w_level9_memory_stage_16bit_inst_8_dataout5;
wire w_level9_memory_stage_16bit_inst_8_dataout6;
wire w_level9_memory_stage_16bit_inst_8_dataout7;
wire w_level9_memory_stage_16bit_inst_8_dataout8;
wire w_level9_memory_stage_16bit_inst_8_dataout9;
wire w_level9_memory_stage_16bit_inst_8_dataout10;
wire w_level9_memory_stage_16bit_inst_8_dataout11;
wire w_level9_memory_stage_16bit_inst_8_dataout12;
wire w_level9_memory_stage_16bit_inst_8_dataout13;
wire w_level9_memory_stage_16bit_inst_8_dataout14;
wire w_level9_memory_stage_16bit_inst_8_dataout15;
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
wire aux_node_226;
wire aux_node_227;
wire aux_node_228;
wire aux_node_229;
wire aux_node_230;
wire aux_node_231;
wire aux_node_232;
wire aux_node_233;
wire aux_node_234;
wire aux_node_235;
wire aux_node_236;
wire aux_node_237;
wire aux_node_238;
wire aux_node_239;
wire aux_node_240;
wire aux_node_241;
wire aux_node_242;
wire aux_node_243;
wire aux_node_244;
wire aux_node_245;
wire aux_node_246;
wire aux_node_247;
wire aux_node_248;
wire aux_node_249;
wire aux_node_250;
wire aux_node_251;
wire aux_node_252;
wire aux_node_253;
wire aux_node_254;
wire aux_node_255;
wire aux_node_256;
wire aux_node_257;
wire aux_node_258;
wire aux_node_259;
wire aux_node_260;
wire aux_node_261;
wire aux_node_262;
wire aux_node_263;
wire aux_node_264;
wire aux_node_265;
wire aux_node_266;
wire aux_node_267;
wire aux_node_268;
wire aux_node_269;
wire aux_node_270;
wire aux_node_271;
wire aux_node_272;
wire aux_node_273;
wire aux_node_274;
wire aux_node_275;
wire aux_node_276;
wire aux_node_277;
wire aux_node_278;
wire aux_node_279;
wire aux_node_280;
wire aux_node_281;
wire aux_node_282;
wire aux_node_283;
wire aux_node_284;
wire aux_node_285;
wire aux_node_286;
wire aux_node_287;
wire aux_node_288;
wire aux_node_289;
wire aux_node_290;
wire aux_node_291;
wire aux_node_292;
wire aux_node_293;
wire aux_node_294;
wire aux_node_295;
wire aux_node_296;
wire aux_node_297;
wire aux_node_298;
wire aux_node_299;
wire aux_node_300;
wire aux_node_301;
wire aux_node_302;
wire aux_node_303;
wire aux_node_304;
wire aux_node_305;
wire aux_node_306;
wire aux_node_307;
wire aux_node_308;
wire aux_node_309;
wire aux_node_310;
wire aux_node_311;
wire aux_node_312;
wire aux_node_313;
wire aux_node_314;
wire aux_node_315;
wire aux_node_316;
wire aux_node_317;
wire aux_node_318;
wire aux_node_319;
wire aux_node_320;
wire aux_node_321;
wire aux_node_322;
wire aux_node_323;
wire aux_node_324;
wire aux_node_325;
wire aux_node_326;
wire aux_node_327;
wire aux_node_328;
wire aux_node_329;
wire aux_node_330;
wire aux_node_331;
wire aux_node_332;
wire aux_node_333;
wire aux_node_334;
wire aux_node_335;
wire aux_node_336;
wire aux_node_337;
wire aux_node_338;
wire aux_node_339;
wire aux_node_340;
wire aux_node_341;
wire aux_node_342;
wire aux_node_343;
wire aux_node_344;
wire aux_node_345;
wire aux_node_346;
wire aux_node_347;
wire aux_node_348;
wire aux_node_349;
wire aux_node_350;
wire aux_node_351;
wire aux_node_352;
wire aux_node_353;
wire aux_node_354;
wire aux_node_355;
wire aux_node_356;
wire aux_node_357;
wire aux_node_358;
wire aux_node_359;
wire aux_node_360;
wire aux_node_361;
wire aux_node_362;
wire aux_node_363;
wire aux_node_364;
wire aux_node_365;
wire aux_and_366;
wire aux_node_367;
wire aux_node_368;
wire aux_node_369;
wire aux_node_370;
wire aux_and_371;
wire aux_node_372;
wire aux_node_373;
wire aux_or_374;
wire aux_node_375;
wire aux_node_376;
wire aux_node_377;
wire aux_node_378;
wire aux_node_379;
wire aux_node_380;
wire aux_node_381;
wire aux_node_382;
wire aux_node_383;
wire aux_node_384;
wire aux_node_385;
wire aux_node_386;
wire aux_node_387;
wire aux_node_388;
wire aux_node_389;
wire aux_node_390;
wire aux_node_391;
wire aux_node_392;
wire aux_node_393;
wire aux_node_394;
wire aux_node_395;
wire aux_node_396;
wire aux_node_397;
wire aux_node_398;
wire aux_node_399;
wire aux_node_400;
wire aux_node_401;
wire aux_node_402;
wire aux_node_403;
wire aux_node_404;
wire aux_nor_405;
wire aux_node_406;
wire aux_node_407;
wire aux_node_408;
wire aux_node_409;
wire aux_node_410;
wire aux_node_411;
wire aux_node_412;
wire aux_node_413;
wire aux_node_414;
wire aux_node_415;
wire aux_node_416;
wire aux_node_417;
wire aux_node_418;
wire aux_node_419;

// Internal logic
level9_fetch_stage_16bit level9_fetch_stage_16bit_inst_1 (
    .clock(aux_node_345),
    .reset(aux_node_349),
    .pcloadvalue0(1'b0),
    .pcloadvalue1(1'b0),
    .pcloadvalue2(1'b0),
    .pcloadvalue3(1'b0),
    .pcloadvalue4(1'b0),
    .pcloadvalue5(1'b0),
    .pcloadvalue6(1'b0),
    .pcloadvalue7(1'b0),
    .pcload(1'b0),
    .pcinc(aux_node_419),
    .instrload(1'b0),
    .progaddr0(aux_node_295),
    .progaddr1(aux_node_297),
    .progaddr2(aux_node_299),
    .progaddr3(aux_node_301),
    .progaddr4(aux_node_303),
    .progaddr5(aux_node_305),
    .progaddr6(aux_node_307),
    .progaddr7(aux_node_309),
    .progdata0(aux_node_311),
    .progdata1(aux_node_313),
    .progdata2(aux_node_315),
    .progdata3(aux_node_317),
    .progdata4(aux_node_319),
    .progdata5(aux_node_321),
    .progdata6(aux_node_323),
    .progdata7(aux_node_325),
    .progdata8(aux_node_327),
    .progdata9(aux_node_329),
    .progdata10(aux_node_331),
    .progdata11(aux_node_333),
    .progdata12(aux_node_335),
    .progdata13(aux_node_337),
    .progdata14(aux_node_339),
    .progdata15(aux_node_341),
    .progwrite(aux_node_343),
    .pc0(w_level9_fetch_stage_16bit_inst_1_pc0),
    .pc1(w_level9_fetch_stage_16bit_inst_1_pc1),
    .pc2(w_level9_fetch_stage_16bit_inst_1_pc2),
    .pc3(w_level9_fetch_stage_16bit_inst_1_pc3),
    .pc4(w_level9_fetch_stage_16bit_inst_1_pc4),
    .pc5(w_level9_fetch_stage_16bit_inst_1_pc5),
    .pc6(w_level9_fetch_stage_16bit_inst_1_pc6),
    .pc7(w_level9_fetch_stage_16bit_inst_1_pc7),
    .rawinstr0(w_level9_fetch_stage_16bit_inst_1_rawinstr0),
    .rawinstr1(w_level9_fetch_stage_16bit_inst_1_rawinstr1),
    .rawinstr2(w_level9_fetch_stage_16bit_inst_1_rawinstr2),
    .rawinstr3(w_level9_fetch_stage_16bit_inst_1_rawinstr3),
    .rawinstr4(w_level9_fetch_stage_16bit_inst_1_rawinstr4),
    .rawinstr5(w_level9_fetch_stage_16bit_inst_1_rawinstr5),
    .rawinstr6(w_level9_fetch_stage_16bit_inst_1_rawinstr6),
    .rawinstr7(w_level9_fetch_stage_16bit_inst_1_rawinstr7),
    .rawinstr8(w_level9_fetch_stage_16bit_inst_1_rawinstr8),
    .rawinstr9(w_level9_fetch_stage_16bit_inst_1_rawinstr9),
    .rawinstr10(w_level9_fetch_stage_16bit_inst_1_rawinstr10),
    .rawinstr11(w_level9_fetch_stage_16bit_inst_1_rawinstr11),
    .rawinstr12(w_level9_fetch_stage_16bit_inst_1_rawinstr12),
    .rawinstr13(w_level9_fetch_stage_16bit_inst_1_rawinstr13),
    .rawinstr14(w_level9_fetch_stage_16bit_inst_1_rawinstr14),
    .rawinstr15(w_level9_fetch_stage_16bit_inst_1_rawinstr15),
    .instruction0(w_level9_fetch_stage_16bit_inst_1_instruction0),
    .instruction1(w_level9_fetch_stage_16bit_inst_1_instruction1),
    .instruction2(w_level9_fetch_stage_16bit_inst_1_instruction2),
    .instruction3(w_level9_fetch_stage_16bit_inst_1_instruction3),
    .instruction4(w_level9_fetch_stage_16bit_inst_1_instruction4),
    .instruction5(w_level9_fetch_stage_16bit_inst_1_instruction5),
    .instruction6(w_level9_fetch_stage_16bit_inst_1_instruction6),
    .instruction7(w_level9_fetch_stage_16bit_inst_1_instruction7),
    .instruction8(w_level9_fetch_stage_16bit_inst_1_instruction8),
    .instruction9(w_level9_fetch_stage_16bit_inst_1_instruction9),
    .instruction10(w_level9_fetch_stage_16bit_inst_1_instruction10),
    .instruction11(w_level9_fetch_stage_16bit_inst_1_instruction11),
    .instruction12(w_level9_fetch_stage_16bit_inst_1_instruction12),
    .instruction13(w_level9_fetch_stage_16bit_inst_1_instruction13),
    .instruction14(w_level9_fetch_stage_16bit_inst_1_instruction14),
    .instruction15(w_level9_fetch_stage_16bit_inst_1_instruction15),
    .opcode0(w_level9_fetch_stage_16bit_inst_1_opcode0),
    .opcode1(w_level9_fetch_stage_16bit_inst_1_opcode1),
    .opcode2(w_level9_fetch_stage_16bit_inst_1_opcode2),
    .opcode3(w_level9_fetch_stage_16bit_inst_1_opcode3),
    .opcode4(w_level9_fetch_stage_16bit_inst_1_opcode4),
    .destreg0(w_level9_fetch_stage_16bit_inst_1_destreg0),
    .destreg1(w_level9_fetch_stage_16bit_inst_1_destreg1),
    .destreg2(w_level9_fetch_stage_16bit_inst_1_destreg2),
    .destreg3(w_level9_fetch_stage_16bit_inst_1_destreg3),
    .destreg4(w_level9_fetch_stage_16bit_inst_1_destreg4),
    .srcbits0(w_level9_fetch_stage_16bit_inst_1_srcbits0),
    .srcbits1(w_level9_fetch_stage_16bit_inst_1_srcbits1),
    .srcbits2(w_level9_fetch_stage_16bit_inst_1_srcbits2),
    .srcbits3(w_level9_fetch_stage_16bit_inst_1_srcbits3),
    .srcbits4(w_level9_fetch_stage_16bit_inst_1_srcbits4),
    .srcbits5(w_level9_fetch_stage_16bit_inst_1_srcbits5)
);
level8_decode_stage level8_decode_stage_inst_2 (
    .opcode0(aux_node_95),
    .opcode1(aux_node_100),
    .opcode2(aux_node_105),
    .opcode3(aux_node_110),
    .opcode4(aux_node_115),
    .aluop0(w_level8_decode_stage_inst_2_aluop0),
    .aluop1(w_level8_decode_stage_inst_2_aluop1),
    .aluop2(w_level8_decode_stage_inst_2_aluop2),
    .regwrite(w_level8_decode_stage_inst_2_regwrite),
    .memread(w_level8_decode_stage_inst_2_memread),
    .memwrite(w_level8_decode_stage_inst_2_memwrite),
    .op0(w_level8_decode_stage_inst_2_op0),
    .op1(w_level8_decode_stage_inst_2_op1),
    .op2(w_level8_decode_stage_inst_2_op2),
    .op3(w_level8_decode_stage_inst_2_op3),
    .op4(w_level8_decode_stage_inst_2_op4),
    .op5(w_level8_decode_stage_inst_2_op5),
    .op6(w_level8_decode_stage_inst_2_op6),
    .op7(w_level8_decode_stage_inst_2_op7),
    .op8(w_level8_decode_stage_inst_2_op8),
    .op9(w_level8_decode_stage_inst_2_op9),
    .op10(w_level8_decode_stage_inst_2_op10),
    .op11(w_level8_decode_stage_inst_2_op11),
    .op12(w_level8_decode_stage_inst_2_op12),
    .op13(w_level8_decode_stage_inst_2_op13),
    .op14(w_level8_decode_stage_inst_2_op14),
    .op15(w_level8_decode_stage_inst_2_op15),
    .op16(w_level8_decode_stage_inst_2_op16),
    .op17(w_level8_decode_stage_inst_2_op17),
    .op18(w_level8_decode_stage_inst_2_op18),
    .op19(w_level8_decode_stage_inst_2_op19),
    .op20(w_level8_decode_stage_inst_2_op20),
    .op21(w_level8_decode_stage_inst_2_op21),
    .op22(w_level8_decode_stage_inst_2_op22),
    .op23(w_level8_decode_stage_inst_2_op23),
    .op24(w_level8_decode_stage_inst_2_op24),
    .op25(w_level8_decode_stage_inst_2_op25),
    .op26(w_level8_decode_stage_inst_2_op26),
    .op27(w_level8_decode_stage_inst_2_op27),
    .op28(w_level8_decode_stage_inst_2_op28),
    .op29(w_level8_decode_stage_inst_2_op29),
    .op30(w_level8_decode_stage_inst_2_op30),
    .op31(w_level8_decode_stage_inst_2_op31)
);
level4_bus_mux_8bit level4_bus_mux_8bit_inst_3 (
    .in00(aux_node_64),
    .in01(aux_node_70),
    .in02(aux_node_76),
    .in03(aux_node_82),
    .in04(aux_node_88),
    .in05(1'b0),
    .in06(1'b0),
    .in07(1'b0),
    .in10(aux_node_380),
    .in11(aux_node_384),
    .in12(aux_node_388),
    .in13(aux_node_392),
    .in14(aux_node_396),
    .in15(1'b0),
    .in16(1'b0),
    .in17(1'b0),
    .sel(aux_node_400),
    .out0(w_level4_bus_mux_8bit_inst_3_out0),
    .out1(w_level4_bus_mux_8bit_inst_3_out1),
    .out2(w_level4_bus_mux_8bit_inst_3_out2),
    .out3(w_level4_bus_mux_8bit_inst_3_out3),
    .out4(w_level4_bus_mux_8bit_inst_3_out4),
    .out5(w_level4_bus_mux_8bit_inst_3_out5),
    .out6(w_level4_bus_mux_8bit_inst_3_out6),
    .out7(w_level4_bus_mux_8bit_inst_3_out7)
);
level4_bus_mux_8bit level4_bus_mux_8bit_inst_4 (
    .in00(aux_node_123),
    .in01(aux_node_133),
    .in02(aux_node_143),
    .in03(aux_node_153),
    .in04(aux_node_163),
    .in05(aux_node_173),
    .in06(aux_node_183),
    .in07(aux_node_193),
    .in10(aux_node_125),
    .in11(aux_node_135),
    .in12(aux_node_145),
    .in13(aux_node_155),
    .in14(aux_node_165),
    .in15(aux_node_175),
    .in16(aux_node_185),
    .in17(aux_node_195),
    .sel(aux_node_404),
    .out0(w_level4_bus_mux_8bit_inst_4_out0),
    .out1(w_level4_bus_mux_8bit_inst_4_out1),
    .out2(w_level4_bus_mux_8bit_inst_4_out2),
    .out3(w_level4_bus_mux_8bit_inst_4_out3),
    .out4(w_level4_bus_mux_8bit_inst_4_out4),
    .out5(w_level4_bus_mux_8bit_inst_4_out5),
    .out6(w_level4_bus_mux_8bit_inst_4_out6),
    .out7(w_level4_bus_mux_8bit_inst_4_out7)
);
level4_bus_mux_8bit level4_bus_mux_8bit_inst_5 (
    .in00(aux_node_203),
    .in01(aux_node_215),
    .in02(aux_node_227),
    .in03(aux_node_239),
    .in04(aux_node_251),
    .in05(aux_node_263),
    .in06(aux_node_275),
    .in07(aux_node_287),
    .in10(aux_node_205),
    .in11(aux_node_217),
    .in12(aux_node_229),
    .in13(aux_node_241),
    .in14(aux_node_253),
    .in15(aux_node_265),
    .in16(aux_node_277),
    .in17(aux_node_289),
    .sel(aux_node_403),
    .out0(w_level4_bus_mux_8bit_inst_5_out0),
    .out1(w_level4_bus_mux_8bit_inst_5_out1),
    .out2(w_level4_bus_mux_8bit_inst_5_out2),
    .out3(w_level4_bus_mux_8bit_inst_5_out3),
    .out4(w_level4_bus_mux_8bit_inst_5_out4),
    .out5(w_level4_bus_mux_8bit_inst_5_out5),
    .out6(w_level4_bus_mux_8bit_inst_5_out6),
    .out7(w_level4_bus_mux_8bit_inst_5_out7)
);
level9_register_file_32x16 level9_register_file_32x16_inst_6 (
    .writeaddr0(aux_node_382),
    .writeaddr1(aux_node_386),
    .writeaddr2(aux_node_390),
    .writeaddr3(aux_node_394),
    .writeaddr4(aux_node_398),
    .readaddr10(aux_node_66),
    .readaddr11(aux_node_72),
    .readaddr12(aux_node_78),
    .readaddr13(aux_node_84),
    .readaddr14(aux_node_90),
    .datain0(w_level4_bus_mux_8bit_inst_4_out0),
    .datain1(w_level4_bus_mux_8bit_inst_4_out1),
    .datain2(w_level4_bus_mux_8bit_inst_4_out2),
    .datain3(w_level4_bus_mux_8bit_inst_4_out3),
    .datain4(w_level4_bus_mux_8bit_inst_4_out4),
    .datain5(w_level4_bus_mux_8bit_inst_4_out5),
    .datain6(w_level4_bus_mux_8bit_inst_4_out6),
    .datain7(w_level4_bus_mux_8bit_inst_4_out7),
    .datain8(aux_node_207),
    .datain9(aux_node_219),
    .datain10(aux_node_231),
    .datain11(aux_node_243),
    .datain12(aux_node_255),
    .datain13(aux_node_267),
    .datain14(aux_node_279),
    .datain15(aux_node_291),
    .writeenable(aux_node_378),
    .clock(aux_node_347),
    .readdata10(w_level9_register_file_32x16_inst_6_readdata10),
    .readdata11(w_level9_register_file_32x16_inst_6_readdata11),
    .readdata12(w_level9_register_file_32x16_inst_6_readdata12),
    .readdata13(w_level9_register_file_32x16_inst_6_readdata13),
    .readdata14(w_level9_register_file_32x16_inst_6_readdata14),
    .readdata15(w_level9_register_file_32x16_inst_6_readdata15),
    .readdata16(w_level9_register_file_32x16_inst_6_readdata16),
    .readdata17(w_level9_register_file_32x16_inst_6_readdata17),
    .readdata18(w_level9_register_file_32x16_inst_6_readdata18),
    .readdata19(w_level9_register_file_32x16_inst_6_readdata19),
    .readdata110(w_level9_register_file_32x16_inst_6_readdata110),
    .readdata111(w_level9_register_file_32x16_inst_6_readdata111),
    .readdata112(w_level9_register_file_32x16_inst_6_readdata112),
    .readdata113(w_level9_register_file_32x16_inst_6_readdata113),
    .readdata114(w_level9_register_file_32x16_inst_6_readdata114),
    .readdata115(w_level9_register_file_32x16_inst_6_readdata115)
);
level7_alu_16bit level7_alu_16bit_inst_7 (
    .a0(aux_node_116),
    .a1(aux_node_126),
    .a2(aux_node_136),
    .a3(aux_node_146),
    .a4(aux_node_156),
    .a5(aux_node_166),
    .a6(aux_node_176),
    .a7(aux_node_186),
    .a8(aux_node_196),
    .a9(aux_node_208),
    .a10(aux_node_220),
    .a11(aux_node_232),
    .a12(aux_node_244),
    .a13(aux_node_256),
    .a14(aux_node_268),
    .a15(aux_node_280),
    .b0(aux_node_30),
    .b1(aux_node_36),
    .b2(aux_node_42),
    .b3(aux_node_48),
    .b4(aux_node_54),
    .b5(aux_node_60),
    .b6(1'b0),
    .b7(1'b0),
    .b8(1'b0),
    .b9(1'b0),
    .b10(1'b0),
    .b11(1'b0),
    .b12(1'b0),
    .b13(1'b0),
    .b14(1'b0),
    .b15(1'b0),
    .aluop0(aux_node_359),
    .aluop1(aux_node_361),
    .aluop2(aux_node_363),
    .result0(w_level7_alu_16bit_inst_7_result0),
    .result1(w_level7_alu_16bit_inst_7_result1),
    .result2(w_level7_alu_16bit_inst_7_result2),
    .result3(w_level7_alu_16bit_inst_7_result3),
    .result4(w_level7_alu_16bit_inst_7_result4),
    .result5(w_level7_alu_16bit_inst_7_result5),
    .result6(w_level7_alu_16bit_inst_7_result6),
    .result7(w_level7_alu_16bit_inst_7_result7),
    .result8(w_level7_alu_16bit_inst_7_result8),
    .result9(w_level7_alu_16bit_inst_7_result9),
    .result10(w_level7_alu_16bit_inst_7_result10),
    .result11(w_level7_alu_16bit_inst_7_result11),
    .result12(w_level7_alu_16bit_inst_7_result12),
    .result13(w_level7_alu_16bit_inst_7_result13),
    .result14(w_level7_alu_16bit_inst_7_result14),
    .result15(w_level7_alu_16bit_inst_7_result15),
    .zero(w_level7_alu_16bit_inst_7_zero),
    .sign(w_level7_alu_16bit_inst_7_sign),
    .carryout(w_level7_alu_16bit_inst_7_carryout),
    .subcarryout(w_level7_alu_16bit_inst_7_subcarryout)
);
level9_memory_stage_16bit level9_memory_stage_16bit_inst_8 (
    .clock(aux_node_353),
    .reset(aux_node_357),
    .address0(aux_node_27),
    .address1(aux_node_33),
    .address2(aux_node_39),
    .address3(aux_node_45),
    .address4(aux_node_51),
    .address5(aux_node_57),
    .address6(1'b0),
    .address7(1'b0),
    .datain0(aux_node_117),
    .datain1(aux_node_127),
    .datain2(aux_node_137),
    .datain3(aux_node_147),
    .datain4(aux_node_157),
    .datain5(aux_node_167),
    .datain6(aux_node_177),
    .datain7(aux_node_187),
    .datain8(aux_node_197),
    .datain9(aux_node_209),
    .datain10(aux_node_221),
    .datain11(aux_node_233),
    .datain12(aux_node_245),
    .datain13(aux_node_257),
    .datain14(aux_node_269),
    .datain15(aux_node_281),
    .result0(aux_node_119),
    .result1(aux_node_129),
    .result2(aux_node_139),
    .result3(aux_node_149),
    .result4(aux_node_159),
    .result5(aux_node_169),
    .result6(aux_node_179),
    .result7(aux_node_189),
    .result8(aux_node_199),
    .result9(aux_node_211),
    .result10(aux_node_223),
    .result11(aux_node_235),
    .result12(aux_node_247),
    .result13(aux_node_259),
    .result14(aux_node_271),
    .result15(aux_node_283),
    .memread(aux_node_365),
    .memwrite(aux_node_370),
    .dataout0(w_level9_memory_stage_16bit_inst_8_dataout0),
    .dataout1(w_level9_memory_stage_16bit_inst_8_dataout1),
    .dataout2(w_level9_memory_stage_16bit_inst_8_dataout2),
    .dataout3(w_level9_memory_stage_16bit_inst_8_dataout3),
    .dataout4(w_level9_memory_stage_16bit_inst_8_dataout4),
    .dataout5(w_level9_memory_stage_16bit_inst_8_dataout5),
    .dataout6(w_level9_memory_stage_16bit_inst_8_dataout6),
    .dataout7(w_level9_memory_stage_16bit_inst_8_dataout7),
    .dataout8(w_level9_memory_stage_16bit_inst_8_dataout8),
    .dataout9(w_level9_memory_stage_16bit_inst_8_dataout9),
    .dataout10(w_level9_memory_stage_16bit_inst_8_dataout10),
    .dataout11(w_level9_memory_stage_16bit_inst_8_dataout11),
    .dataout12(w_level9_memory_stage_16bit_inst_8_dataout12),
    .dataout13(w_level9_memory_stage_16bit_inst_8_dataout13),
    .dataout14(w_level9_memory_stage_16bit_inst_8_dataout14),
    .dataout15(w_level9_memory_stage_16bit_inst_8_dataout15)
);
assign aux_node_9 = w_level9_fetch_stage_16bit_inst_1_pc0;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = w_level9_fetch_stage_16bit_inst_1_pc1;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = w_level9_fetch_stage_16bit_inst_1_pc2;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = w_level9_fetch_stage_16bit_inst_1_pc3;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = w_level9_fetch_stage_16bit_inst_1_pc4;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = w_level9_fetch_stage_16bit_inst_1_pc5;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = w_level9_fetch_stage_16bit_inst_1_pc6;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = w_level9_fetch_stage_16bit_inst_1_pc7;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = w_level9_fetch_stage_16bit_inst_1_rawinstr0;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_25;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = w_level9_fetch_stage_16bit_inst_1_rawinstr1;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_31;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = w_level9_fetch_stage_16bit_inst_1_rawinstr2;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = aux_node_37;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = w_level9_fetch_stage_16bit_inst_1_rawinstr3;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = aux_node_43;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = w_level9_fetch_stage_16bit_inst_1_rawinstr4;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_49;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = w_level9_fetch_stage_16bit_inst_1_rawinstr5;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = aux_node_55;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = w_level9_fetch_stage_16bit_inst_1_rawinstr6;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_node_61;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = aux_node_63;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = w_level9_fetch_stage_16bit_inst_1_rawinstr7;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = aux_node_67;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = aux_node_69;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = w_level9_fetch_stage_16bit_inst_1_rawinstr8;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_73;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_node_75;
assign aux_node_78 = aux_node_77;
assign aux_node_79 = w_level9_fetch_stage_16bit_inst_1_rawinstr9;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = aux_node_79;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = aux_node_81;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = w_level9_fetch_stage_16bit_inst_1_rawinstr10;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = aux_node_85;
assign aux_node_88 = aux_node_87;
assign aux_node_89 = aux_node_87;
assign aux_node_90 = aux_node_89;
assign aux_node_91 = w_level9_fetch_stage_16bit_inst_1_rawinstr11;
assign aux_node_92 = aux_node_91;
assign aux_node_93 = aux_node_92;
assign aux_node_94 = aux_node_91;
assign aux_node_95 = aux_node_94;
assign aux_node_96 = w_level9_fetch_stage_16bit_inst_1_rawinstr12;
assign aux_node_97 = aux_node_96;
assign aux_node_98 = aux_node_97;
assign aux_node_99 = aux_node_96;
assign aux_node_100 = aux_node_99;
assign aux_node_101 = w_level9_fetch_stage_16bit_inst_1_rawinstr13;
assign aux_node_102 = aux_node_101;
assign aux_node_103 = aux_node_102;
assign aux_node_104 = aux_node_101;
assign aux_node_105 = aux_node_104;
assign aux_node_106 = w_level9_fetch_stage_16bit_inst_1_rawinstr14;
assign aux_node_107 = aux_node_106;
assign aux_node_108 = aux_node_107;
assign aux_node_109 = aux_node_106;
assign aux_node_110 = aux_node_109;
assign aux_node_111 = w_level9_fetch_stage_16bit_inst_1_rawinstr15;
assign aux_node_112 = aux_node_111;
assign aux_node_113 = aux_node_112;
assign aux_node_114 = aux_node_111;
assign aux_node_115 = aux_node_114;
assign aux_node_116 = w_level9_register_file_32x16_inst_6_readdata10;
assign aux_node_117 = aux_node_116;
assign aux_node_118 = w_level7_alu_16bit_inst_7_result0;
assign aux_node_119 = aux_node_118;
assign aux_node_120 = w_level9_memory_stage_16bit_inst_8_dataout0;
assign aux_node_121 = aux_node_120;
assign aux_node_122 = aux_node_121;
assign aux_node_123 = aux_node_122;
assign aux_node_124 = regprogdata0;
assign aux_node_125 = aux_node_124;
assign aux_node_126 = w_level9_register_file_32x16_inst_6_readdata11;
assign aux_node_127 = aux_node_126;
assign aux_node_128 = w_level7_alu_16bit_inst_7_result1;
assign aux_node_129 = aux_node_128;
assign aux_node_130 = w_level9_memory_stage_16bit_inst_8_dataout1;
assign aux_node_131 = aux_node_130;
assign aux_node_132 = aux_node_131;
assign aux_node_133 = aux_node_132;
assign aux_node_134 = regprogdata1;
assign aux_node_135 = aux_node_134;
assign aux_node_136 = w_level9_register_file_32x16_inst_6_readdata12;
assign aux_node_137 = aux_node_136;
assign aux_node_138 = w_level7_alu_16bit_inst_7_result2;
assign aux_node_139 = aux_node_138;
assign aux_node_140 = w_level9_memory_stage_16bit_inst_8_dataout2;
assign aux_node_141 = aux_node_140;
assign aux_node_142 = aux_node_141;
assign aux_node_143 = aux_node_142;
assign aux_node_144 = regprogdata2;
assign aux_node_145 = aux_node_144;
assign aux_node_146 = w_level9_register_file_32x16_inst_6_readdata13;
assign aux_node_147 = aux_node_146;
assign aux_node_148 = w_level7_alu_16bit_inst_7_result3;
assign aux_node_149 = aux_node_148;
assign aux_node_150 = w_level9_memory_stage_16bit_inst_8_dataout3;
assign aux_node_151 = aux_node_150;
assign aux_node_152 = aux_node_151;
assign aux_node_153 = aux_node_152;
assign aux_node_154 = regprogdata3;
assign aux_node_155 = aux_node_154;
assign aux_node_156 = w_level9_register_file_32x16_inst_6_readdata14;
assign aux_node_157 = aux_node_156;
assign aux_node_158 = w_level7_alu_16bit_inst_7_result4;
assign aux_node_159 = aux_node_158;
assign aux_node_160 = w_level9_memory_stage_16bit_inst_8_dataout4;
assign aux_node_161 = aux_node_160;
assign aux_node_162 = aux_node_161;
assign aux_node_163 = aux_node_162;
assign aux_node_164 = regprogdata4;
assign aux_node_165 = aux_node_164;
assign aux_node_166 = w_level9_register_file_32x16_inst_6_readdata15;
assign aux_node_167 = aux_node_166;
assign aux_node_168 = w_level7_alu_16bit_inst_7_result5;
assign aux_node_169 = aux_node_168;
assign aux_node_170 = w_level9_memory_stage_16bit_inst_8_dataout5;
assign aux_node_171 = aux_node_170;
assign aux_node_172 = aux_node_171;
assign aux_node_173 = aux_node_172;
assign aux_node_174 = regprogdata5;
assign aux_node_175 = aux_node_174;
assign aux_node_176 = w_level9_register_file_32x16_inst_6_readdata16;
assign aux_node_177 = aux_node_176;
assign aux_node_178 = w_level7_alu_16bit_inst_7_result6;
assign aux_node_179 = aux_node_178;
assign aux_node_180 = w_level9_memory_stage_16bit_inst_8_dataout6;
assign aux_node_181 = aux_node_180;
assign aux_node_182 = aux_node_181;
assign aux_node_183 = aux_node_182;
assign aux_node_184 = regprogdata6;
assign aux_node_185 = aux_node_184;
assign aux_node_186 = w_level9_register_file_32x16_inst_6_readdata17;
assign aux_node_187 = aux_node_186;
assign aux_node_188 = w_level7_alu_16bit_inst_7_result7;
assign aux_node_189 = aux_node_188;
assign aux_node_190 = w_level9_memory_stage_16bit_inst_8_dataout7;
assign aux_node_191 = aux_node_190;
assign aux_node_192 = aux_node_191;
assign aux_node_193 = aux_node_192;
assign aux_node_194 = regprogdata7;
assign aux_node_195 = aux_node_194;
assign aux_node_196 = w_level9_register_file_32x16_inst_6_readdata18;
assign aux_node_197 = aux_node_196;
assign aux_node_198 = w_level7_alu_16bit_inst_7_result8;
assign aux_node_199 = aux_node_198;
assign aux_node_200 = w_level9_memory_stage_16bit_inst_8_dataout8;
assign aux_node_201 = aux_node_200;
assign aux_node_202 = aux_node_201;
assign aux_node_203 = aux_node_202;
assign aux_node_204 = regprogdata8;
assign aux_node_205 = aux_node_204;
assign aux_node_206 = w_level4_bus_mux_8bit_inst_5_out0;
assign aux_node_207 = aux_node_206;
assign aux_node_208 = w_level9_register_file_32x16_inst_6_readdata19;
assign aux_node_209 = aux_node_208;
assign aux_node_210 = w_level7_alu_16bit_inst_7_result9;
assign aux_node_211 = aux_node_210;
assign aux_node_212 = w_level9_memory_stage_16bit_inst_8_dataout9;
assign aux_node_213 = aux_node_212;
assign aux_node_214 = aux_node_213;
assign aux_node_215 = aux_node_214;
assign aux_node_216 = regprogdata9;
assign aux_node_217 = aux_node_216;
assign aux_node_218 = w_level4_bus_mux_8bit_inst_5_out1;
assign aux_node_219 = aux_node_218;
assign aux_node_220 = w_level9_register_file_32x16_inst_6_readdata110;
assign aux_node_221 = aux_node_220;
assign aux_node_222 = w_level7_alu_16bit_inst_7_result10;
assign aux_node_223 = aux_node_222;
assign aux_node_224 = w_level9_memory_stage_16bit_inst_8_dataout10;
assign aux_node_225 = aux_node_224;
assign aux_node_226 = aux_node_225;
assign aux_node_227 = aux_node_226;
assign aux_node_228 = regprogdata10;
assign aux_node_229 = aux_node_228;
assign aux_node_230 = w_level4_bus_mux_8bit_inst_5_out2;
assign aux_node_231 = aux_node_230;
assign aux_node_232 = w_level9_register_file_32x16_inst_6_readdata111;
assign aux_node_233 = aux_node_232;
assign aux_node_234 = w_level7_alu_16bit_inst_7_result11;
assign aux_node_235 = aux_node_234;
assign aux_node_236 = w_level9_memory_stage_16bit_inst_8_dataout11;
assign aux_node_237 = aux_node_236;
assign aux_node_238 = aux_node_237;
assign aux_node_239 = aux_node_238;
assign aux_node_240 = regprogdata11;
assign aux_node_241 = aux_node_240;
assign aux_node_242 = w_level4_bus_mux_8bit_inst_5_out3;
assign aux_node_243 = aux_node_242;
assign aux_node_244 = w_level9_register_file_32x16_inst_6_readdata112;
assign aux_node_245 = aux_node_244;
assign aux_node_246 = w_level7_alu_16bit_inst_7_result12;
assign aux_node_247 = aux_node_246;
assign aux_node_248 = w_level9_memory_stage_16bit_inst_8_dataout12;
assign aux_node_249 = aux_node_248;
assign aux_node_250 = aux_node_249;
assign aux_node_251 = aux_node_250;
assign aux_node_252 = regprogdata12;
assign aux_node_253 = aux_node_252;
assign aux_node_254 = w_level4_bus_mux_8bit_inst_5_out4;
assign aux_node_255 = aux_node_254;
assign aux_node_256 = w_level9_register_file_32x16_inst_6_readdata113;
assign aux_node_257 = aux_node_256;
assign aux_node_258 = w_level7_alu_16bit_inst_7_result13;
assign aux_node_259 = aux_node_258;
assign aux_node_260 = w_level9_memory_stage_16bit_inst_8_dataout13;
assign aux_node_261 = aux_node_260;
assign aux_node_262 = aux_node_261;
assign aux_node_263 = aux_node_262;
assign aux_node_264 = regprogdata13;
assign aux_node_265 = aux_node_264;
assign aux_node_266 = w_level4_bus_mux_8bit_inst_5_out5;
assign aux_node_267 = aux_node_266;
assign aux_node_268 = w_level9_register_file_32x16_inst_6_readdata114;
assign aux_node_269 = aux_node_268;
assign aux_node_270 = w_level7_alu_16bit_inst_7_result14;
assign aux_node_271 = aux_node_270;
assign aux_node_272 = w_level9_memory_stage_16bit_inst_8_dataout14;
assign aux_node_273 = aux_node_272;
assign aux_node_274 = aux_node_273;
assign aux_node_275 = aux_node_274;
assign aux_node_276 = regprogdata14;
assign aux_node_277 = aux_node_276;
assign aux_node_278 = w_level4_bus_mux_8bit_inst_5_out6;
assign aux_node_279 = aux_node_278;
assign aux_node_280 = w_level9_register_file_32x16_inst_6_readdata115;
assign aux_node_281 = aux_node_280;
assign aux_node_282 = w_level7_alu_16bit_inst_7_result15;
assign aux_node_283 = aux_node_282;
assign aux_node_284 = w_level9_memory_stage_16bit_inst_8_dataout15;
assign aux_node_285 = aux_node_284;
assign aux_node_286 = aux_node_285;
assign aux_node_287 = aux_node_286;
assign aux_node_288 = regprogdata15;
assign aux_node_289 = aux_node_288;
assign aux_node_290 = w_level4_bus_mux_8bit_inst_5_out7;
assign aux_node_291 = aux_node_290;
assign aux_node_292 = w_level7_alu_16bit_inst_7_sign;
assign aux_node_293 = aux_node_292;
assign aux_node_294 = progaddr0;
assign aux_node_295 = aux_node_294;
assign aux_node_296 = progaddr1;
assign aux_node_297 = aux_node_296;
assign aux_node_298 = progaddr2;
assign aux_node_299 = aux_node_298;
assign aux_node_300 = progaddr3;
assign aux_node_301 = aux_node_300;
assign aux_node_302 = progaddr4;
assign aux_node_303 = aux_node_302;
assign aux_node_304 = progaddr5;
assign aux_node_305 = aux_node_304;
assign aux_node_306 = progaddr6;
assign aux_node_307 = aux_node_306;
assign aux_node_308 = progaddr7;
assign aux_node_309 = aux_node_308;
assign aux_node_310 = progdata0;
assign aux_node_311 = aux_node_310;
assign aux_node_312 = progdata1;
assign aux_node_313 = aux_node_312;
assign aux_node_314 = progdata2;
assign aux_node_315 = aux_node_314;
assign aux_node_316 = progdata3;
assign aux_node_317 = aux_node_316;
assign aux_node_318 = progdata4;
assign aux_node_319 = aux_node_318;
assign aux_node_320 = progdata5;
assign aux_node_321 = aux_node_320;
assign aux_node_322 = progdata6;
assign aux_node_323 = aux_node_322;
assign aux_node_324 = progdata7;
assign aux_node_325 = aux_node_324;
assign aux_node_326 = progdata8;
assign aux_node_327 = aux_node_326;
assign aux_node_328 = progdata9;
assign aux_node_329 = aux_node_328;
assign aux_node_330 = progdata10;
assign aux_node_331 = aux_node_330;
assign aux_node_332 = progdata11;
assign aux_node_333 = aux_node_332;
assign aux_node_334 = progdata12;
assign aux_node_335 = aux_node_334;
assign aux_node_336 = progdata13;
assign aux_node_337 = aux_node_336;
assign aux_node_338 = progdata14;
assign aux_node_339 = aux_node_338;
assign aux_node_340 = progdata15;
assign aux_node_341 = aux_node_340;
assign aux_node_342 = progwrite;
assign aux_node_343 = aux_node_342;
assign aux_node_344 = clock;
assign aux_node_345 = aux_node_344;
assign aux_node_346 = aux_node_344;
assign aux_node_347 = aux_node_346;
assign aux_node_348 = reset;
assign aux_node_349 = aux_node_348;
assign aux_node_350 = aux_node_346;
assign aux_node_351 = aux_node_350;
assign aux_node_352 = aux_node_351;
assign aux_node_353 = aux_node_352;
assign aux_node_354 = aux_node_348;
assign aux_node_355 = aux_node_354;
assign aux_node_356 = aux_node_355;
assign aux_node_357 = aux_node_356;
assign aux_node_358 = w_level8_decode_stage_inst_2_aluop0;
assign aux_node_359 = aux_node_358;
assign aux_node_360 = w_level8_decode_stage_inst_2_aluop1;
assign aux_node_361 = aux_node_360;
assign aux_node_362 = w_level8_decode_stage_inst_2_aluop2;
assign aux_node_363 = aux_node_362;
assign aux_node_364 = w_level8_decode_stage_inst_2_memread;
assign aux_node_365 = aux_node_364;
assign aux_and_366 = (aux_node_368 & aux_node_415);
assign aux_node_367 = w_level8_decode_stage_inst_2_memwrite;
assign aux_node_368 = aux_node_367;
assign aux_node_369 = aux_and_366;
assign aux_node_370 = aux_node_369;
assign aux_and_371 = (aux_node_373 & aux_node_417);
assign aux_node_372 = w_level8_decode_stage_inst_2_regwrite;
assign aux_node_373 = aux_node_372;
assign aux_or_374 = (aux_node_376 | aux_node_402);
assign aux_node_375 = aux_and_371;
assign aux_node_376 = aux_node_375;
assign aux_node_377 = aux_or_374;
assign aux_node_378 = aux_node_377;
assign aux_node_379 = regprogaddr0;
assign aux_node_380 = aux_node_379;
assign aux_node_381 = w_level4_bus_mux_8bit_inst_3_out0;
assign aux_node_382 = aux_node_381;
assign aux_node_383 = regprogaddr1;
assign aux_node_384 = aux_node_383;
assign aux_node_385 = w_level4_bus_mux_8bit_inst_3_out1;
assign aux_node_386 = aux_node_385;
assign aux_node_387 = regprogaddr2;
assign aux_node_388 = aux_node_387;
assign aux_node_389 = w_level4_bus_mux_8bit_inst_3_out2;
assign aux_node_390 = aux_node_389;
assign aux_node_391 = regprogaddr3;
assign aux_node_392 = aux_node_391;
assign aux_node_393 = w_level4_bus_mux_8bit_inst_3_out3;
assign aux_node_394 = aux_node_393;
assign aux_node_395 = regprogaddr4;
assign aux_node_396 = aux_node_395;
assign aux_node_397 = w_level4_bus_mux_8bit_inst_3_out4;
assign aux_node_398 = aux_node_397;
assign aux_node_399 = regprogwrite;
assign aux_node_400 = aux_node_399;
assign aux_node_401 = aux_node_399;
assign aux_node_402 = aux_node_401;
assign aux_node_403 = aux_node_402;
assign aux_node_404 = aux_node_403;
assign aux_nor_405 = ~(aux_node_407 | aux_node_409 | aux_node_411);
assign aux_node_406 = aux_node_354;
assign aux_node_407 = aux_node_406;
assign aux_node_408 = aux_node_342;
assign aux_node_409 = aux_node_408;
assign aux_node_410 = aux_node_401;
assign aux_node_411 = aux_node_410;
assign aux_node_412 = aux_nor_405;
assign aux_node_413 = aux_node_412;
assign aux_node_414 = aux_node_413;
assign aux_node_415 = aux_node_414;
assign aux_node_416 = aux_node_414;
assign aux_node_417 = aux_node_416;
assign aux_node_418 = aux_node_416;
assign aux_node_419 = aux_node_418;

assign pc0 = aux_node_10;
assign pc1 = aux_node_12;
assign pc2 = aux_node_14;
assign pc3 = aux_node_16;
assign pc4 = aux_node_18;
assign pc5 = aux_node_20;
assign pc6 = aux_node_22;
assign pc7 = aux_node_24;
assign instruction0 = aux_node_26;
assign instruction1 = aux_node_32;
assign instruction2 = aux_node_38;
assign instruction3 = aux_node_44;
assign instruction4 = aux_node_50;
assign instruction5 = aux_node_56;
assign instruction6 = aux_node_62;
assign instruction7 = aux_node_68;
assign instruction8 = aux_node_74;
assign instruction9 = aux_node_80;
assign instruction10 = aux_node_86;
assign instruction11 = aux_node_93;
assign instruction12 = aux_node_98;
assign instruction13 = aux_node_103;
assign instruction14 = aux_node_108;
assign instruction15 = aux_node_113;
assign opcode0 = aux_node_92;
assign opcode1 = aux_node_97;
assign opcode2 = aux_node_102;
assign opcode3 = aux_node_107;
assign opcode4 = aux_node_112;
assign result0 = aux_node_121;
assign result1 = aux_node_131;
assign result2 = aux_node_141;
assign result3 = aux_node_151;
assign result4 = aux_node_161;
assign result5 = aux_node_171;
assign result6 = aux_node_181;
assign result7 = aux_node_191;
assign result8 = aux_node_201;
assign result9 = aux_node_213;
assign result10 = aux_node_225;
assign result11 = aux_node_237;
assign result12 = aux_node_249;
assign result13 = aux_node_261;
assign result14 = aux_node_273;
assign result15 = aux_node_285;
assign zero = w_level7_alu_16bit_inst_7_zero;
assign sign = aux_node_293;
endmodule

module level9_cpu_16bit_risc (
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
input input_switch45,
input input_switch46,
input input_switch47,
input input_switch48,
input input_switch49,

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
output led47_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL9_CPU_16BIT_RISC (level9_cpu_16bit_risc_ic)
wire w_level9_cpu_16bit_risc_ic_inst_1_pc0;
wire w_level9_cpu_16bit_risc_ic_inst_1_pc1;
wire w_level9_cpu_16bit_risc_ic_inst_1_pc2;
wire w_level9_cpu_16bit_risc_ic_inst_1_pc3;
wire w_level9_cpu_16bit_risc_ic_inst_1_pc4;
wire w_level9_cpu_16bit_risc_ic_inst_1_pc5;
wire w_level9_cpu_16bit_risc_ic_inst_1_pc6;
wire w_level9_cpu_16bit_risc_ic_inst_1_pc7;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction0;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction1;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction2;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction3;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction4;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction5;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction6;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction7;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction8;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction9;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction10;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction11;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction12;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction13;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction14;
wire w_level9_cpu_16bit_risc_ic_inst_1_instruction15;
wire w_level9_cpu_16bit_risc_ic_inst_1_opcode0;
wire w_level9_cpu_16bit_risc_ic_inst_1_opcode1;
wire w_level9_cpu_16bit_risc_ic_inst_1_opcode2;
wire w_level9_cpu_16bit_risc_ic_inst_1_opcode3;
wire w_level9_cpu_16bit_risc_ic_inst_1_opcode4;
wire w_level9_cpu_16bit_risc_ic_inst_1_result0;
wire w_level9_cpu_16bit_risc_ic_inst_1_result1;
wire w_level9_cpu_16bit_risc_ic_inst_1_result2;
wire w_level9_cpu_16bit_risc_ic_inst_1_result3;
wire w_level9_cpu_16bit_risc_ic_inst_1_result4;
wire w_level9_cpu_16bit_risc_ic_inst_1_result5;
wire w_level9_cpu_16bit_risc_ic_inst_1_result6;
wire w_level9_cpu_16bit_risc_ic_inst_1_result7;
wire w_level9_cpu_16bit_risc_ic_inst_1_result8;
wire w_level9_cpu_16bit_risc_ic_inst_1_result9;
wire w_level9_cpu_16bit_risc_ic_inst_1_result10;
wire w_level9_cpu_16bit_risc_ic_inst_1_result11;
wire w_level9_cpu_16bit_risc_ic_inst_1_result12;
wire w_level9_cpu_16bit_risc_ic_inst_1_result13;
wire w_level9_cpu_16bit_risc_ic_inst_1_result14;
wire w_level9_cpu_16bit_risc_ic_inst_1_result15;
wire w_level9_cpu_16bit_risc_ic_inst_1_zero;
wire w_level9_cpu_16bit_risc_ic_inst_1_sign;


// Assigning aux variables. //
level9_cpu_16bit_risc_ic level9_cpu_16bit_risc_ic_inst_1 (
    .clock(input_switch1),
    .reset(input_switch2),
    .progaddr0(input_switch3),
    .progaddr1(input_switch4),
    .progaddr2(input_switch5),
    .progaddr3(input_switch6),
    .progaddr4(input_switch7),
    .progaddr5(input_switch8),
    .progaddr6(input_switch9),
    .progaddr7(input_switch10),
    .progdata0(input_switch11),
    .progdata1(input_switch12),
    .progdata2(input_switch13),
    .progdata3(input_switch14),
    .progdata4(input_switch15),
    .progdata5(input_switch16),
    .progdata6(input_switch17),
    .progdata7(input_switch18),
    .progdata8(input_switch19),
    .progdata9(input_switch20),
    .progdata10(input_switch21),
    .progdata11(input_switch22),
    .progdata12(input_switch23),
    .progdata13(input_switch24),
    .progdata14(input_switch25),
    .progdata15(input_switch26),
    .progwrite(input_switch27),
    .regprogaddr0(input_switch28),
    .regprogaddr1(input_switch29),
    .regprogaddr2(input_switch30),
    .regprogaddr3(input_switch31),
    .regprogaddr4(input_switch32),
    .regprogdata0(input_switch33),
    .regprogdata1(input_switch34),
    .regprogdata2(input_switch35),
    .regprogdata3(input_switch36),
    .regprogdata4(input_switch37),
    .regprogdata5(input_switch38),
    .regprogdata6(input_switch39),
    .regprogdata7(input_switch40),
    .regprogdata8(input_switch41),
    .regprogdata9(input_switch42),
    .regprogdata10(input_switch43),
    .regprogdata11(input_switch44),
    .regprogdata12(input_switch45),
    .regprogdata13(input_switch46),
    .regprogdata14(input_switch47),
    .regprogdata15(input_switch48),
    .regprogwrite(input_switch49),
    .pc0(w_level9_cpu_16bit_risc_ic_inst_1_pc0),
    .pc1(w_level9_cpu_16bit_risc_ic_inst_1_pc1),
    .pc2(w_level9_cpu_16bit_risc_ic_inst_1_pc2),
    .pc3(w_level9_cpu_16bit_risc_ic_inst_1_pc3),
    .pc4(w_level9_cpu_16bit_risc_ic_inst_1_pc4),
    .pc5(w_level9_cpu_16bit_risc_ic_inst_1_pc5),
    .pc6(w_level9_cpu_16bit_risc_ic_inst_1_pc6),
    .pc7(w_level9_cpu_16bit_risc_ic_inst_1_pc7),
    .instruction0(w_level9_cpu_16bit_risc_ic_inst_1_instruction0),
    .instruction1(w_level9_cpu_16bit_risc_ic_inst_1_instruction1),
    .instruction2(w_level9_cpu_16bit_risc_ic_inst_1_instruction2),
    .instruction3(w_level9_cpu_16bit_risc_ic_inst_1_instruction3),
    .instruction4(w_level9_cpu_16bit_risc_ic_inst_1_instruction4),
    .instruction5(w_level9_cpu_16bit_risc_ic_inst_1_instruction5),
    .instruction6(w_level9_cpu_16bit_risc_ic_inst_1_instruction6),
    .instruction7(w_level9_cpu_16bit_risc_ic_inst_1_instruction7),
    .instruction8(w_level9_cpu_16bit_risc_ic_inst_1_instruction8),
    .instruction9(w_level9_cpu_16bit_risc_ic_inst_1_instruction9),
    .instruction10(w_level9_cpu_16bit_risc_ic_inst_1_instruction10),
    .instruction11(w_level9_cpu_16bit_risc_ic_inst_1_instruction11),
    .instruction12(w_level9_cpu_16bit_risc_ic_inst_1_instruction12),
    .instruction13(w_level9_cpu_16bit_risc_ic_inst_1_instruction13),
    .instruction14(w_level9_cpu_16bit_risc_ic_inst_1_instruction14),
    .instruction15(w_level9_cpu_16bit_risc_ic_inst_1_instruction15),
    .opcode0(w_level9_cpu_16bit_risc_ic_inst_1_opcode0),
    .opcode1(w_level9_cpu_16bit_risc_ic_inst_1_opcode1),
    .opcode2(w_level9_cpu_16bit_risc_ic_inst_1_opcode2),
    .opcode3(w_level9_cpu_16bit_risc_ic_inst_1_opcode3),
    .opcode4(w_level9_cpu_16bit_risc_ic_inst_1_opcode4),
    .result0(w_level9_cpu_16bit_risc_ic_inst_1_result0),
    .result1(w_level9_cpu_16bit_risc_ic_inst_1_result1),
    .result2(w_level9_cpu_16bit_risc_ic_inst_1_result2),
    .result3(w_level9_cpu_16bit_risc_ic_inst_1_result3),
    .result4(w_level9_cpu_16bit_risc_ic_inst_1_result4),
    .result5(w_level9_cpu_16bit_risc_ic_inst_1_result5),
    .result6(w_level9_cpu_16bit_risc_ic_inst_1_result6),
    .result7(w_level9_cpu_16bit_risc_ic_inst_1_result7),
    .result8(w_level9_cpu_16bit_risc_ic_inst_1_result8),
    .result9(w_level9_cpu_16bit_risc_ic_inst_1_result9),
    .result10(w_level9_cpu_16bit_risc_ic_inst_1_result10),
    .result11(w_level9_cpu_16bit_risc_ic_inst_1_result11),
    .result12(w_level9_cpu_16bit_risc_ic_inst_1_result12),
    .result13(w_level9_cpu_16bit_risc_ic_inst_1_result13),
    .result14(w_level9_cpu_16bit_risc_ic_inst_1_result14),
    .result15(w_level9_cpu_16bit_risc_ic_inst_1_result15),
    .zero(w_level9_cpu_16bit_risc_ic_inst_1_zero),
    .sign(w_level9_cpu_16bit_risc_ic_inst_1_sign)
);

// Writing output data. //
assign led1_1 = w_level9_cpu_16bit_risc_ic_inst_1_pc0;
assign led2_1 = w_level9_cpu_16bit_risc_ic_inst_1_pc1;
assign led3_1 = w_level9_cpu_16bit_risc_ic_inst_1_pc2;
assign led4_1 = w_level9_cpu_16bit_risc_ic_inst_1_pc3;
assign led5_1 = w_level9_cpu_16bit_risc_ic_inst_1_pc4;
assign led6_1 = w_level9_cpu_16bit_risc_ic_inst_1_pc5;
assign led7_1 = w_level9_cpu_16bit_risc_ic_inst_1_pc6;
assign led8_1 = w_level9_cpu_16bit_risc_ic_inst_1_pc7;
assign led9_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction0;
assign led10_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction1;
assign led11_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction2;
assign led12_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction3;
assign led13_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction4;
assign led14_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction5;
assign led15_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction6;
assign led16_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction7;
assign led17_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction8;
assign led18_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction9;
assign led19_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction10;
assign led20_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction11;
assign led21_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction12;
assign led22_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction13;
assign led23_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction14;
assign led24_1 = w_level9_cpu_16bit_risc_ic_inst_1_instruction15;
assign led25_1 = w_level9_cpu_16bit_risc_ic_inst_1_opcode0;
assign led26_1 = w_level9_cpu_16bit_risc_ic_inst_1_opcode1;
assign led27_1 = w_level9_cpu_16bit_risc_ic_inst_1_opcode2;
assign led28_1 = w_level9_cpu_16bit_risc_ic_inst_1_opcode3;
assign led29_1 = w_level9_cpu_16bit_risc_ic_inst_1_opcode4;
assign led30_1 = w_level9_cpu_16bit_risc_ic_inst_1_result0;
assign led31_1 = w_level9_cpu_16bit_risc_ic_inst_1_result1;
assign led32_1 = w_level9_cpu_16bit_risc_ic_inst_1_result2;
assign led33_1 = w_level9_cpu_16bit_risc_ic_inst_1_result3;
assign led34_1 = w_level9_cpu_16bit_risc_ic_inst_1_result4;
assign led35_1 = w_level9_cpu_16bit_risc_ic_inst_1_result5;
assign led36_1 = w_level9_cpu_16bit_risc_ic_inst_1_result6;
assign led37_1 = w_level9_cpu_16bit_risc_ic_inst_1_result7;
assign led38_1 = w_level9_cpu_16bit_risc_ic_inst_1_result8;
assign led39_1 = w_level9_cpu_16bit_risc_ic_inst_1_result9;
assign led40_1 = w_level9_cpu_16bit_risc_ic_inst_1_result10;
assign led41_1 = w_level9_cpu_16bit_risc_ic_inst_1_result11;
assign led42_1 = w_level9_cpu_16bit_risc_ic_inst_1_result12;
assign led43_1 = w_level9_cpu_16bit_risc_ic_inst_1_result13;
assign led44_1 = w_level9_cpu_16bit_risc_ic_inst_1_result14;
assign led45_1 = w_level9_cpu_16bit_risc_ic_inst_1_result15;
assign led46_1 = w_level9_cpu_16bit_risc_ic_inst_1_zero;
assign led47_1 = w_level9_cpu_16bit_risc_ic_inst_1_sign;
endmodule
