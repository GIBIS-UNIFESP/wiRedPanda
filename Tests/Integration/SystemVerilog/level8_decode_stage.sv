// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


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

// Module for LEVEL8_DECODE_STAGE (generated from level8_decode_stage.panda)
module level8_decode_stage_ic (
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

module level8_decode_stage (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,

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
output led38_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL8_DECODE_STAGE (level8_decode_stage_ic)
wire w_level8_decode_stage_ic_inst_1_aluop0;
wire w_level8_decode_stage_ic_inst_1_aluop1;
wire w_level8_decode_stage_ic_inst_1_aluop2;
wire w_level8_decode_stage_ic_inst_1_regwrite;
wire w_level8_decode_stage_ic_inst_1_memread;
wire w_level8_decode_stage_ic_inst_1_memwrite;
wire w_level8_decode_stage_ic_inst_1_op0;
wire w_level8_decode_stage_ic_inst_1_op1;
wire w_level8_decode_stage_ic_inst_1_op2;
wire w_level8_decode_stage_ic_inst_1_op3;
wire w_level8_decode_stage_ic_inst_1_op4;
wire w_level8_decode_stage_ic_inst_1_op5;
wire w_level8_decode_stage_ic_inst_1_op6;
wire w_level8_decode_stage_ic_inst_1_op7;
wire w_level8_decode_stage_ic_inst_1_op8;
wire w_level8_decode_stage_ic_inst_1_op9;
wire w_level8_decode_stage_ic_inst_1_op10;
wire w_level8_decode_stage_ic_inst_1_op11;
wire w_level8_decode_stage_ic_inst_1_op12;
wire w_level8_decode_stage_ic_inst_1_op13;
wire w_level8_decode_stage_ic_inst_1_op14;
wire w_level8_decode_stage_ic_inst_1_op15;
wire w_level8_decode_stage_ic_inst_1_op16;
wire w_level8_decode_stage_ic_inst_1_op17;
wire w_level8_decode_stage_ic_inst_1_op18;
wire w_level8_decode_stage_ic_inst_1_op19;
wire w_level8_decode_stage_ic_inst_1_op20;
wire w_level8_decode_stage_ic_inst_1_op21;
wire w_level8_decode_stage_ic_inst_1_op22;
wire w_level8_decode_stage_ic_inst_1_op23;
wire w_level8_decode_stage_ic_inst_1_op24;
wire w_level8_decode_stage_ic_inst_1_op25;
wire w_level8_decode_stage_ic_inst_1_op26;
wire w_level8_decode_stage_ic_inst_1_op27;
wire w_level8_decode_stage_ic_inst_1_op28;
wire w_level8_decode_stage_ic_inst_1_op29;
wire w_level8_decode_stage_ic_inst_1_op30;
wire w_level8_decode_stage_ic_inst_1_op31;


// Assigning aux variables. //
level8_decode_stage_ic level8_decode_stage_ic_inst_1 (
    .opcode0(input_switch1),
    .opcode1(input_switch2),
    .opcode2(input_switch3),
    .opcode3(input_switch4),
    .opcode4(input_switch5),
    .aluop0(w_level8_decode_stage_ic_inst_1_aluop0),
    .aluop1(w_level8_decode_stage_ic_inst_1_aluop1),
    .aluop2(w_level8_decode_stage_ic_inst_1_aluop2),
    .regwrite(w_level8_decode_stage_ic_inst_1_regwrite),
    .memread(w_level8_decode_stage_ic_inst_1_memread),
    .memwrite(w_level8_decode_stage_ic_inst_1_memwrite),
    .op0(w_level8_decode_stage_ic_inst_1_op0),
    .op1(w_level8_decode_stage_ic_inst_1_op1),
    .op2(w_level8_decode_stage_ic_inst_1_op2),
    .op3(w_level8_decode_stage_ic_inst_1_op3),
    .op4(w_level8_decode_stage_ic_inst_1_op4),
    .op5(w_level8_decode_stage_ic_inst_1_op5),
    .op6(w_level8_decode_stage_ic_inst_1_op6),
    .op7(w_level8_decode_stage_ic_inst_1_op7),
    .op8(w_level8_decode_stage_ic_inst_1_op8),
    .op9(w_level8_decode_stage_ic_inst_1_op9),
    .op10(w_level8_decode_stage_ic_inst_1_op10),
    .op11(w_level8_decode_stage_ic_inst_1_op11),
    .op12(w_level8_decode_stage_ic_inst_1_op12),
    .op13(w_level8_decode_stage_ic_inst_1_op13),
    .op14(w_level8_decode_stage_ic_inst_1_op14),
    .op15(w_level8_decode_stage_ic_inst_1_op15),
    .op16(w_level8_decode_stage_ic_inst_1_op16),
    .op17(w_level8_decode_stage_ic_inst_1_op17),
    .op18(w_level8_decode_stage_ic_inst_1_op18),
    .op19(w_level8_decode_stage_ic_inst_1_op19),
    .op20(w_level8_decode_stage_ic_inst_1_op20),
    .op21(w_level8_decode_stage_ic_inst_1_op21),
    .op22(w_level8_decode_stage_ic_inst_1_op22),
    .op23(w_level8_decode_stage_ic_inst_1_op23),
    .op24(w_level8_decode_stage_ic_inst_1_op24),
    .op25(w_level8_decode_stage_ic_inst_1_op25),
    .op26(w_level8_decode_stage_ic_inst_1_op26),
    .op27(w_level8_decode_stage_ic_inst_1_op27),
    .op28(w_level8_decode_stage_ic_inst_1_op28),
    .op29(w_level8_decode_stage_ic_inst_1_op29),
    .op30(w_level8_decode_stage_ic_inst_1_op30),
    .op31(w_level8_decode_stage_ic_inst_1_op31)
);

// Writing output data. //
assign led1_1 = w_level8_decode_stage_ic_inst_1_aluop0;
assign led2_1 = w_level8_decode_stage_ic_inst_1_aluop1;
assign led3_1 = w_level8_decode_stage_ic_inst_1_aluop2;
assign led4_1 = w_level8_decode_stage_ic_inst_1_regwrite;
assign led5_1 = w_level8_decode_stage_ic_inst_1_memread;
assign led6_1 = w_level8_decode_stage_ic_inst_1_memwrite;
assign led7_1 = w_level8_decode_stage_ic_inst_1_op0;
assign led8_1 = w_level8_decode_stage_ic_inst_1_op1;
assign led9_1 = w_level8_decode_stage_ic_inst_1_op2;
assign led10_1 = w_level8_decode_stage_ic_inst_1_op3;
assign led11_1 = w_level8_decode_stage_ic_inst_1_op4;
assign led12_1 = w_level8_decode_stage_ic_inst_1_op5;
assign led13_1 = w_level8_decode_stage_ic_inst_1_op6;
assign led14_1 = w_level8_decode_stage_ic_inst_1_op7;
assign led15_1 = w_level8_decode_stage_ic_inst_1_op8;
assign led16_1 = w_level8_decode_stage_ic_inst_1_op9;
assign led17_1 = w_level8_decode_stage_ic_inst_1_op10;
assign led18_1 = w_level8_decode_stage_ic_inst_1_op11;
assign led19_1 = w_level8_decode_stage_ic_inst_1_op12;
assign led20_1 = w_level8_decode_stage_ic_inst_1_op13;
assign led21_1 = w_level8_decode_stage_ic_inst_1_op14;
assign led22_1 = w_level8_decode_stage_ic_inst_1_op15;
assign led23_1 = w_level8_decode_stage_ic_inst_1_op16;
assign led24_1 = w_level8_decode_stage_ic_inst_1_op17;
assign led25_1 = w_level8_decode_stage_ic_inst_1_op18;
assign led26_1 = w_level8_decode_stage_ic_inst_1_op19;
assign led27_1 = w_level8_decode_stage_ic_inst_1_op20;
assign led28_1 = w_level8_decode_stage_ic_inst_1_op21;
assign led29_1 = w_level8_decode_stage_ic_inst_1_op22;
assign led30_1 = w_level8_decode_stage_ic_inst_1_op23;
assign led31_1 = w_level8_decode_stage_ic_inst_1_op24;
assign led32_1 = w_level8_decode_stage_ic_inst_1_op25;
assign led33_1 = w_level8_decode_stage_ic_inst_1_op26;
assign led34_1 = w_level8_decode_stage_ic_inst_1_op27;
assign led35_1 = w_level8_decode_stage_ic_inst_1_op28;
assign led36_1 = w_level8_decode_stage_ic_inst_1_op29;
assign led37_1 = w_level8_decode_stage_ic_inst_1_op30;
assign led38_1 = w_level8_decode_stage_ic_inst_1_op31;
endmodule
