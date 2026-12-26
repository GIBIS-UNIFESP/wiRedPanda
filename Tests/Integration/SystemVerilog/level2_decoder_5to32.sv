// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL2_DECODER_5TO32 (generated from level2_decoder_5to32.panda)
module level2_decoder_5to32_ic (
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

module level2_decoder_5to32 (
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
output led32_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL2_DECODER_5TO32 (level2_decoder_5to32_ic)
wire w_level2_decoder_5to32_ic_inst_1_out0;
wire w_level2_decoder_5to32_ic_inst_1_out1;
wire w_level2_decoder_5to32_ic_inst_1_out2;
wire w_level2_decoder_5to32_ic_inst_1_out3;
wire w_level2_decoder_5to32_ic_inst_1_out4;
wire w_level2_decoder_5to32_ic_inst_1_out5;
wire w_level2_decoder_5to32_ic_inst_1_out6;
wire w_level2_decoder_5to32_ic_inst_1_out7;
wire w_level2_decoder_5to32_ic_inst_1_out8;
wire w_level2_decoder_5to32_ic_inst_1_out9;
wire w_level2_decoder_5to32_ic_inst_1_out10;
wire w_level2_decoder_5to32_ic_inst_1_out11;
wire w_level2_decoder_5to32_ic_inst_1_out12;
wire w_level2_decoder_5to32_ic_inst_1_out13;
wire w_level2_decoder_5to32_ic_inst_1_out14;
wire w_level2_decoder_5to32_ic_inst_1_out15;
wire w_level2_decoder_5to32_ic_inst_1_out16;
wire w_level2_decoder_5to32_ic_inst_1_out17;
wire w_level2_decoder_5to32_ic_inst_1_out18;
wire w_level2_decoder_5to32_ic_inst_1_out19;
wire w_level2_decoder_5to32_ic_inst_1_out20;
wire w_level2_decoder_5to32_ic_inst_1_out21;
wire w_level2_decoder_5to32_ic_inst_1_out22;
wire w_level2_decoder_5to32_ic_inst_1_out23;
wire w_level2_decoder_5to32_ic_inst_1_out24;
wire w_level2_decoder_5to32_ic_inst_1_out25;
wire w_level2_decoder_5to32_ic_inst_1_out26;
wire w_level2_decoder_5to32_ic_inst_1_out27;
wire w_level2_decoder_5to32_ic_inst_1_out28;
wire w_level2_decoder_5to32_ic_inst_1_out29;
wire w_level2_decoder_5to32_ic_inst_1_out30;
wire w_level2_decoder_5to32_ic_inst_1_out31;


// Assigning aux variables. //
level2_decoder_5to32_ic level2_decoder_5to32_ic_inst_1 (
    .addr0(input_switch1),
    .addr1(input_switch2),
    .addr2(input_switch3),
    .addr3(input_switch4),
    .addr4(input_switch5),
    .enable(input_switch6),
    .out0(w_level2_decoder_5to32_ic_inst_1_out0),
    .out1(w_level2_decoder_5to32_ic_inst_1_out1),
    .out2(w_level2_decoder_5to32_ic_inst_1_out2),
    .out3(w_level2_decoder_5to32_ic_inst_1_out3),
    .out4(w_level2_decoder_5to32_ic_inst_1_out4),
    .out5(w_level2_decoder_5to32_ic_inst_1_out5),
    .out6(w_level2_decoder_5to32_ic_inst_1_out6),
    .out7(w_level2_decoder_5to32_ic_inst_1_out7),
    .out8(w_level2_decoder_5to32_ic_inst_1_out8),
    .out9(w_level2_decoder_5to32_ic_inst_1_out9),
    .out10(w_level2_decoder_5to32_ic_inst_1_out10),
    .out11(w_level2_decoder_5to32_ic_inst_1_out11),
    .out12(w_level2_decoder_5to32_ic_inst_1_out12),
    .out13(w_level2_decoder_5to32_ic_inst_1_out13),
    .out14(w_level2_decoder_5to32_ic_inst_1_out14),
    .out15(w_level2_decoder_5to32_ic_inst_1_out15),
    .out16(w_level2_decoder_5to32_ic_inst_1_out16),
    .out17(w_level2_decoder_5to32_ic_inst_1_out17),
    .out18(w_level2_decoder_5to32_ic_inst_1_out18),
    .out19(w_level2_decoder_5to32_ic_inst_1_out19),
    .out20(w_level2_decoder_5to32_ic_inst_1_out20),
    .out21(w_level2_decoder_5to32_ic_inst_1_out21),
    .out22(w_level2_decoder_5to32_ic_inst_1_out22),
    .out23(w_level2_decoder_5to32_ic_inst_1_out23),
    .out24(w_level2_decoder_5to32_ic_inst_1_out24),
    .out25(w_level2_decoder_5to32_ic_inst_1_out25),
    .out26(w_level2_decoder_5to32_ic_inst_1_out26),
    .out27(w_level2_decoder_5to32_ic_inst_1_out27),
    .out28(w_level2_decoder_5to32_ic_inst_1_out28),
    .out29(w_level2_decoder_5to32_ic_inst_1_out29),
    .out30(w_level2_decoder_5to32_ic_inst_1_out30),
    .out31(w_level2_decoder_5to32_ic_inst_1_out31)
);

// Writing output data. //
assign led1_1 = w_level2_decoder_5to32_ic_inst_1_out0;
assign led2_1 = w_level2_decoder_5to32_ic_inst_1_out1;
assign led3_1 = w_level2_decoder_5to32_ic_inst_1_out2;
assign led4_1 = w_level2_decoder_5to32_ic_inst_1_out3;
assign led5_1 = w_level2_decoder_5to32_ic_inst_1_out4;
assign led6_1 = w_level2_decoder_5to32_ic_inst_1_out5;
assign led7_1 = w_level2_decoder_5to32_ic_inst_1_out6;
assign led8_1 = w_level2_decoder_5to32_ic_inst_1_out7;
assign led9_1 = w_level2_decoder_5to32_ic_inst_1_out8;
assign led10_1 = w_level2_decoder_5to32_ic_inst_1_out9;
assign led11_1 = w_level2_decoder_5to32_ic_inst_1_out10;
assign led12_1 = w_level2_decoder_5to32_ic_inst_1_out11;
assign led13_1 = w_level2_decoder_5to32_ic_inst_1_out12;
assign led14_1 = w_level2_decoder_5to32_ic_inst_1_out13;
assign led15_1 = w_level2_decoder_5to32_ic_inst_1_out14;
assign led16_1 = w_level2_decoder_5to32_ic_inst_1_out15;
assign led17_1 = w_level2_decoder_5to32_ic_inst_1_out16;
assign led18_1 = w_level2_decoder_5to32_ic_inst_1_out17;
assign led19_1 = w_level2_decoder_5to32_ic_inst_1_out18;
assign led20_1 = w_level2_decoder_5to32_ic_inst_1_out19;
assign led21_1 = w_level2_decoder_5to32_ic_inst_1_out20;
assign led22_1 = w_level2_decoder_5to32_ic_inst_1_out21;
assign led23_1 = w_level2_decoder_5to32_ic_inst_1_out22;
assign led24_1 = w_level2_decoder_5to32_ic_inst_1_out23;
assign led25_1 = w_level2_decoder_5to32_ic_inst_1_out24;
assign led26_1 = w_level2_decoder_5to32_ic_inst_1_out25;
assign led27_1 = w_level2_decoder_5to32_ic_inst_1_out26;
assign led28_1 = w_level2_decoder_5to32_ic_inst_1_out27;
assign led29_1 = w_level2_decoder_5to32_ic_inst_1_out28;
assign led30_1 = w_level2_decoder_5to32_ic_inst_1_out29;
assign led31_1 = w_level2_decoder_5to32_ic_inst_1_out30;
assign led32_1 = w_level2_decoder_5to32_ic_inst_1_out31;
endmodule
