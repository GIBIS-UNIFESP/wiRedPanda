// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for Decoder (generated from level2_decoder_5to32.panda)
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

wire aux_not_1;
wire aux_not_2;
wire aux_not_3;
wire aux_not_4;
wire aux_not_5;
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
wire aux_and_33;
wire aux_and_34;
wire aux_and_35;
wire aux_and_36;
wire aux_and_37;

// Internal logic
assign aux_not_1 = ~addr0;
assign aux_not_2 = ~addr1;
assign aux_not_3 = ~addr2;
assign aux_not_4 = ~addr3;
assign aux_not_5 = ~addr4;
assign aux_and_6 = (aux_not_1 & aux_not_2 & aux_not_3 & aux_not_4 & aux_not_5 & enable);
assign aux_and_7 = (addr0 & aux_not_2 & aux_not_3 & aux_not_4 & aux_not_5 & enable);
assign aux_and_8 = (aux_not_1 & addr1 & aux_not_3 & aux_not_4 & aux_not_5 & enable);
assign aux_and_9 = (addr0 & addr1 & aux_not_3 & aux_not_4 & aux_not_5 & enable);
assign aux_and_10 = (aux_not_1 & aux_not_2 & addr2 & aux_not_4 & aux_not_5 & enable);
assign aux_and_11 = (addr0 & aux_not_2 & addr2 & aux_not_4 & aux_not_5 & enable);
assign aux_and_12 = (aux_not_1 & addr1 & addr2 & aux_not_4 & aux_not_5 & enable);
assign aux_and_13 = (addr0 & addr1 & addr2 & aux_not_4 & aux_not_5 & enable);
assign aux_and_14 = (aux_not_1 & aux_not_2 & aux_not_3 & addr3 & aux_not_5 & enable);
assign aux_and_15 = (addr0 & aux_not_2 & aux_not_3 & addr3 & aux_not_5 & enable);
assign aux_and_16 = (aux_not_1 & addr1 & aux_not_3 & addr3 & aux_not_5 & enable);
assign aux_and_17 = (addr0 & addr1 & aux_not_3 & addr3 & aux_not_5 & enable);
assign aux_and_18 = (aux_not_1 & aux_not_2 & addr2 & addr3 & aux_not_5 & enable);
assign aux_and_19 = (addr0 & aux_not_2 & addr2 & addr3 & aux_not_5 & enable);
assign aux_and_20 = (aux_not_1 & addr1 & addr2 & addr3 & aux_not_5 & enable);
assign aux_and_21 = (addr0 & addr1 & addr2 & addr3 & aux_not_5 & enable);
assign aux_and_22 = (aux_not_1 & aux_not_2 & aux_not_3 & aux_not_4 & addr4 & enable);
assign aux_and_23 = (addr0 & aux_not_2 & aux_not_3 & aux_not_4 & addr4 & enable);
assign aux_and_24 = (aux_not_1 & addr1 & aux_not_3 & aux_not_4 & addr4 & enable);
assign aux_and_25 = (addr0 & addr1 & aux_not_3 & aux_not_4 & addr4 & enable);
assign aux_and_26 = (aux_not_1 & aux_not_2 & addr2 & aux_not_4 & addr4 & enable);
assign aux_and_27 = (addr0 & aux_not_2 & addr2 & aux_not_4 & addr4 & enable);
assign aux_and_28 = (aux_not_1 & addr1 & addr2 & aux_not_4 & addr4 & enable);
assign aux_and_29 = (addr0 & addr1 & addr2 & aux_not_4 & addr4 & enable);
assign aux_and_30 = (aux_not_1 & aux_not_2 & aux_not_3 & addr3 & addr4 & enable);
assign aux_and_31 = (addr0 & aux_not_2 & aux_not_3 & addr3 & addr4 & enable);
assign aux_and_32 = (aux_not_1 & addr1 & aux_not_3 & addr3 & addr4 & enable);
assign aux_and_33 = (addr0 & addr1 & aux_not_3 & addr3 & addr4 & enable);
assign aux_and_34 = (aux_not_1 & aux_not_2 & addr2 & addr3 & addr4 & enable);
assign aux_and_35 = (addr0 & aux_not_2 & addr2 & addr3 & addr4 & enable);
assign aux_and_36 = (aux_not_1 & addr1 & addr2 & addr3 & addr4 & enable);
assign aux_and_37 = (addr0 & addr1 & addr2 & addr3 & addr4 & enable);

assign out0 = aux_and_6;
assign out1 = aux_and_7;
assign out2 = aux_and_8;
assign out3 = aux_and_9;
assign out4 = aux_and_10;
assign out5 = aux_and_11;
assign out6 = aux_and_12;
assign out7 = aux_and_13;
assign out8 = aux_and_14;
assign out9 = aux_and_15;
assign out10 = aux_and_16;
assign out11 = aux_and_17;
assign out12 = aux_and_18;
assign out13 = aux_and_19;
assign out14 = aux_and_20;
assign out15 = aux_and_21;
assign out16 = aux_and_22;
assign out17 = aux_and_23;
assign out18 = aux_and_24;
assign out19 = aux_and_25;
assign out20 = aux_and_26;
assign out21 = aux_and_27;
assign out22 = aux_and_28;
assign out23 = aux_and_29;
assign out24 = aux_and_30;
assign out25 = aux_and_31;
assign out26 = aux_and_32;
assign out27 = aux_and_33;
assign out28 = aux_and_34;
assign out29 = aux_and_35;
assign out30 = aux_and_36;
assign out31 = aux_and_37;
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

// IC instance: Decoder (level2_decoder_5to32)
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
wire aux_not_2;
wire aux_and_3;
wire aux_and_4;
wire aux_not_5;

// Internal logic
level2_decoder_5to32 level2_decoder_5to32_inst_1 (
    .addr0(opcode0),
    .addr1(opcode1),
    .addr2(opcode2),
    .addr3(opcode3),
    .addr4(opcode4),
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
assign aux_not_2 = ~opcode3;
assign aux_and_3 = (opcode4 & aux_not_2);
assign aux_and_4 = (opcode4 & opcode3);
assign aux_not_5 = ~aux_and_4;

assign aluop0 = opcode0;
assign aluop1 = opcode1;
assign aluop2 = opcode2;
assign regwrite = aux_not_5;
assign memread = aux_and_3;
assign memwrite = aux_and_4;
assign op0 = w_level2_decoder_5to32_inst_1_out0;
assign op1 = w_level2_decoder_5to32_inst_1_out1;
assign op2 = w_level2_decoder_5to32_inst_1_out2;
assign op3 = w_level2_decoder_5to32_inst_1_out3;
assign op4 = w_level2_decoder_5to32_inst_1_out4;
assign op5 = w_level2_decoder_5to32_inst_1_out5;
assign op6 = w_level2_decoder_5to32_inst_1_out6;
assign op7 = w_level2_decoder_5to32_inst_1_out7;
assign op8 = w_level2_decoder_5to32_inst_1_out8;
assign op9 = w_level2_decoder_5to32_inst_1_out9;
assign op10 = w_level2_decoder_5to32_inst_1_out10;
assign op11 = w_level2_decoder_5to32_inst_1_out11;
assign op12 = w_level2_decoder_5to32_inst_1_out12;
assign op13 = w_level2_decoder_5to32_inst_1_out13;
assign op14 = w_level2_decoder_5to32_inst_1_out14;
assign op15 = w_level2_decoder_5to32_inst_1_out15;
assign op16 = w_level2_decoder_5to32_inst_1_out16;
assign op17 = w_level2_decoder_5to32_inst_1_out17;
assign op18 = w_level2_decoder_5to32_inst_1_out18;
assign op19 = w_level2_decoder_5to32_inst_1_out19;
assign op20 = w_level2_decoder_5to32_inst_1_out20;
assign op21 = w_level2_decoder_5to32_inst_1_out21;
assign op22 = w_level2_decoder_5to32_inst_1_out22;
assign op23 = w_level2_decoder_5to32_inst_1_out23;
assign op24 = w_level2_decoder_5to32_inst_1_out24;
assign op25 = w_level2_decoder_5to32_inst_1_out25;
assign op26 = w_level2_decoder_5to32_inst_1_out26;
assign op27 = w_level2_decoder_5to32_inst_1_out27;
assign op28 = w_level2_decoder_5to32_inst_1_out28;
assign op29 = w_level2_decoder_5to32_inst_1_out29;
assign op30 = w_level2_decoder_5to32_inst_1_out30;
assign op31 = w_level2_decoder_5to32_inst_1_out31;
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
