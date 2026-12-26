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

// Module for LEVEL4_RIPPLE_ALU_4BIT (generated from level4_ripple_alu_4bit.panda)
module level4_ripple_alu_4bit_ic (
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

module level4_ripple_alu_4bit (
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
output led18_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL4_RIPPLE_ALU_4BIT (level4_ripple_alu_4bit_ic)
wire w_level4_ripple_alu_4bit_ic_inst_1_resultadd0;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultadd1;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultadd2;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultadd3;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultsub0;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultsub1;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultsub2;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultsub3;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultand0;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultand1;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultand2;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultand3;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultor0;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultor1;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultor2;
wire w_level4_ripple_alu_4bit_ic_inst_1_resultor3;
wire w_level4_ripple_alu_4bit_ic_inst_1_carryout;
wire w_level4_ripple_alu_4bit_ic_inst_1_subcarryout;


// Assigning aux variables. //
level4_ripple_alu_4bit_ic level4_ripple_alu_4bit_ic_inst_1 (
    .a0(input_switch1),
    .a1(input_switch2),
    .a2(input_switch3),
    .a3(input_switch4),
    .b0(input_switch5),
    .b1(input_switch6),
    .b2(input_switch7),
    .b3(input_switch8),
    .carryin(input_switch9),
    .subcarryin(input_switch10),
    .resultadd0(w_level4_ripple_alu_4bit_ic_inst_1_resultadd0),
    .resultadd1(w_level4_ripple_alu_4bit_ic_inst_1_resultadd1),
    .resultadd2(w_level4_ripple_alu_4bit_ic_inst_1_resultadd2),
    .resultadd3(w_level4_ripple_alu_4bit_ic_inst_1_resultadd3),
    .resultsub0(w_level4_ripple_alu_4bit_ic_inst_1_resultsub0),
    .resultsub1(w_level4_ripple_alu_4bit_ic_inst_1_resultsub1),
    .resultsub2(w_level4_ripple_alu_4bit_ic_inst_1_resultsub2),
    .resultsub3(w_level4_ripple_alu_4bit_ic_inst_1_resultsub3),
    .resultand0(w_level4_ripple_alu_4bit_ic_inst_1_resultand0),
    .resultand1(w_level4_ripple_alu_4bit_ic_inst_1_resultand1),
    .resultand2(w_level4_ripple_alu_4bit_ic_inst_1_resultand2),
    .resultand3(w_level4_ripple_alu_4bit_ic_inst_1_resultand3),
    .resultor0(w_level4_ripple_alu_4bit_ic_inst_1_resultor0),
    .resultor1(w_level4_ripple_alu_4bit_ic_inst_1_resultor1),
    .resultor2(w_level4_ripple_alu_4bit_ic_inst_1_resultor2),
    .resultor3(w_level4_ripple_alu_4bit_ic_inst_1_resultor3),
    .carryout(w_level4_ripple_alu_4bit_ic_inst_1_carryout),
    .subcarryout(w_level4_ripple_alu_4bit_ic_inst_1_subcarryout)
);

// Writing output data. //
assign led1_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultadd0;
assign led2_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultadd1;
assign led3_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultadd2;
assign led4_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultadd3;
assign led5_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultsub0;
assign led6_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultsub1;
assign led7_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultsub2;
assign led8_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultsub3;
assign led9_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultand0;
assign led10_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultand1;
assign led11_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultand2;
assign led12_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultand3;
assign led13_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultor0;
assign led14_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultor1;
assign led15_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultor2;
assign led16_1 = w_level4_ripple_alu_4bit_ic_inst_1_resultor3;
assign led17_1 = w_level4_ripple_alu_4bit_ic_inst_1_carryout;
assign led18_1 = w_level4_ripple_alu_4bit_ic_inst_1_subcarryout;
endmodule
