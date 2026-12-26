// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for WHICH ONE (generated from level2_decoder_4to16.panda)
module level2_decoder_4to16 (
    input addr0,
    input addr1,
    input addr2,
    input addr3,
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
    output out15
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
wire aux_node_17;
wire aux_not_18;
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
wire aux_not_36;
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
wire aux_not_54;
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
wire aux_not_72;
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

// Internal logic
assign aux_and_1 = (aux_node_19 & aux_node_37 & aux_node_55 & aux_node_73 & aux_node_90);
assign aux_and_2 = (aux_node_27 & aux_node_38 & aux_node_56 & aux_node_74 & aux_node_91);
assign aux_and_3 = (aux_node_20 & aux_node_45 & aux_node_57 & aux_node_75 & aux_node_92);
assign aux_and_4 = (aux_node_28 & aux_node_46 & aux_node_58 & aux_node_76 & aux_node_93);
assign aux_and_5 = (aux_node_21 & aux_node_39 & aux_node_63 & aux_node_77 & aux_node_94);
assign aux_and_6 = (aux_node_29 & aux_node_40 & aux_node_64 & aux_node_78 & aux_node_95);
assign aux_and_7 = (aux_node_22 & aux_node_47 & aux_node_65 & aux_node_79 & aux_node_96);
assign aux_and_8 = (aux_node_30 & aux_node_48 & aux_node_66 & aux_node_80 & aux_node_97);
assign aux_and_9 = (aux_node_23 & aux_node_41 & aux_node_59 & aux_node_81 & aux_node_98);
assign aux_and_10 = (aux_node_31 & aux_node_42 & aux_node_60 & aux_node_82 & aux_node_99);
assign aux_and_11 = (aux_node_24 & aux_node_49 & aux_node_61 & aux_node_83 & aux_node_100);
assign aux_and_12 = (aux_node_32 & aux_node_50 & aux_node_62 & aux_node_84 & aux_node_101);
assign aux_and_13 = (aux_node_25 & aux_node_43 & aux_node_67 & aux_node_85 & aux_node_102);
assign aux_and_14 = (aux_node_33 & aux_node_44 & aux_node_68 & aux_node_86 & aux_node_103);
assign aux_and_15 = (aux_node_26 & aux_node_51 & aux_node_69 & aux_node_87 & aux_node_104);
assign aux_and_16 = (aux_node_34 & aux_node_52 & aux_node_70 & aux_node_88 & aux_node_105);
assign aux_node_17 = addr0;
assign aux_not_18 = ~aux_node_17;
assign aux_node_19 = aux_not_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_17;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = addr1;
assign aux_not_36 = ~aux_node_35;
assign aux_node_37 = aux_not_36;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = aux_node_35;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = addr2;
assign aux_not_54 = ~aux_node_53;
assign aux_node_55 = aux_not_54;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_node_53;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = aux_node_66;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = aux_node_68;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = addr3;
assign aux_not_72 = ~aux_node_71;
assign aux_node_73 = aux_not_72;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = aux_node_77;
assign aux_node_79 = aux_node_78;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = aux_node_71;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = aux_node_82;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = aux_node_84;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = aux_node_86;
assign aux_node_88 = aux_node_87;
assign aux_node_89 = enable;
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
assign aux_node_101 = aux_node_100;
assign aux_node_102 = aux_node_101;
assign aux_node_103 = aux_node_102;
assign aux_node_104 = aux_node_103;
assign aux_node_105 = aux_node_104;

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
endmodule

// Module for LEVEL5_INSTRUCTION_DECODER_4BIT (generated from level5_instruction_decoder_4bit.panda)
module level5_instruction_decoder_4bit_ic (
    input instruction0,
    input instruction1,
    input instruction2,
    input instruction3,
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
    output op15
);

// IC instance: WHICH ONE (level2_decoder_4to16)
wire w_level2_decoder_4to16_inst_1_out0;
wire w_level2_decoder_4to16_inst_1_out1;
wire w_level2_decoder_4to16_inst_1_out2;
wire w_level2_decoder_4to16_inst_1_out3;
wire w_level2_decoder_4to16_inst_1_out4;
wire w_level2_decoder_4to16_inst_1_out5;
wire w_level2_decoder_4to16_inst_1_out6;
wire w_level2_decoder_4to16_inst_1_out7;
wire w_level2_decoder_4to16_inst_1_out8;
wire w_level2_decoder_4to16_inst_1_out9;
wire w_level2_decoder_4to16_inst_1_out10;
wire w_level2_decoder_4to16_inst_1_out11;
wire w_level2_decoder_4to16_inst_1_out12;
wire w_level2_decoder_4to16_inst_1_out13;
wire w_level2_decoder_4to16_inst_1_out14;
wire w_level2_decoder_4to16_inst_1_out15;

// Internal logic
level2_decoder_4to16 level2_decoder_4to16_inst_1 (
    .addr0(instruction0),
    .addr1(instruction1),
    .addr2(instruction2),
    .addr3(instruction3),
    .enable(1'b1),
    .out0(w_level2_decoder_4to16_inst_1_out0),
    .out1(w_level2_decoder_4to16_inst_1_out1),
    .out2(w_level2_decoder_4to16_inst_1_out2),
    .out3(w_level2_decoder_4to16_inst_1_out3),
    .out4(w_level2_decoder_4to16_inst_1_out4),
    .out5(w_level2_decoder_4to16_inst_1_out5),
    .out6(w_level2_decoder_4to16_inst_1_out6),
    .out7(w_level2_decoder_4to16_inst_1_out7),
    .out8(w_level2_decoder_4to16_inst_1_out8),
    .out9(w_level2_decoder_4to16_inst_1_out9),
    .out10(w_level2_decoder_4to16_inst_1_out10),
    .out11(w_level2_decoder_4to16_inst_1_out11),
    .out12(w_level2_decoder_4to16_inst_1_out12),
    .out13(w_level2_decoder_4to16_inst_1_out13),
    .out14(w_level2_decoder_4to16_inst_1_out14),
    .out15(w_level2_decoder_4to16_inst_1_out15)
);

assign op0 = w_level2_decoder_4to16_inst_1_out0;
assign op1 = w_level2_decoder_4to16_inst_1_out1;
assign op2 = w_level2_decoder_4to16_inst_1_out2;
assign op3 = w_level2_decoder_4to16_inst_1_out3;
assign op4 = w_level2_decoder_4to16_inst_1_out4;
assign op5 = w_level2_decoder_4to16_inst_1_out5;
assign op6 = w_level2_decoder_4to16_inst_1_out6;
assign op7 = w_level2_decoder_4to16_inst_1_out7;
assign op8 = w_level2_decoder_4to16_inst_1_out8;
assign op9 = w_level2_decoder_4to16_inst_1_out9;
assign op10 = w_level2_decoder_4to16_inst_1_out10;
assign op11 = w_level2_decoder_4to16_inst_1_out11;
assign op12 = w_level2_decoder_4to16_inst_1_out12;
assign op13 = w_level2_decoder_4to16_inst_1_out13;
assign op14 = w_level2_decoder_4to16_inst_1_out14;
assign op15 = w_level2_decoder_4to16_inst_1_out15;
endmodule

module level5_instruction_decoder_4bit (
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
// IC instance: LEVEL5_INSTRUCTION_DECODER_4BIT (level5_instruction_decoder_4bit_ic)
wire w_level5_instruction_decoder_4bit_ic_inst_1_op0;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op1;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op2;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op3;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op4;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op5;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op6;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op7;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op8;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op9;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op10;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op11;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op12;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op13;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op14;
wire w_level5_instruction_decoder_4bit_ic_inst_1_op15;


// Assigning aux variables. //
level5_instruction_decoder_4bit_ic level5_instruction_decoder_4bit_ic_inst_1 (
    .instruction0(input_switch1),
    .instruction1(input_switch2),
    .instruction2(input_switch3),
    .instruction3(input_switch4),
    .op0(w_level5_instruction_decoder_4bit_ic_inst_1_op0),
    .op1(w_level5_instruction_decoder_4bit_ic_inst_1_op1),
    .op2(w_level5_instruction_decoder_4bit_ic_inst_1_op2),
    .op3(w_level5_instruction_decoder_4bit_ic_inst_1_op3),
    .op4(w_level5_instruction_decoder_4bit_ic_inst_1_op4),
    .op5(w_level5_instruction_decoder_4bit_ic_inst_1_op5),
    .op6(w_level5_instruction_decoder_4bit_ic_inst_1_op6),
    .op7(w_level5_instruction_decoder_4bit_ic_inst_1_op7),
    .op8(w_level5_instruction_decoder_4bit_ic_inst_1_op8),
    .op9(w_level5_instruction_decoder_4bit_ic_inst_1_op9),
    .op10(w_level5_instruction_decoder_4bit_ic_inst_1_op10),
    .op11(w_level5_instruction_decoder_4bit_ic_inst_1_op11),
    .op12(w_level5_instruction_decoder_4bit_ic_inst_1_op12),
    .op13(w_level5_instruction_decoder_4bit_ic_inst_1_op13),
    .op14(w_level5_instruction_decoder_4bit_ic_inst_1_op14),
    .op15(w_level5_instruction_decoder_4bit_ic_inst_1_op15)
);

// Writing output data. //
assign led1_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op0;
assign led2_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op1;
assign led3_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op2;
assign led4_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op3;
assign led5_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op4;
assign led6_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op5;
assign led7_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op6;
assign led8_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op7;
assign led9_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op8;
assign led10_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op9;
assign led11_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op10;
assign led12_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op11;
assign led13_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op12;
assign led14_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op13;
assign led15_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op14;
assign led16_1 = w_level5_instruction_decoder_4bit_ic_inst_1_op15;
endmodule
