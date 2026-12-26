// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for FA0 (generated from level2_full_adder_1bit.panda)
module level2_full_adder_1bit (
    input a,
    input b,
    input carryin,
    output sum,
    output carryout
);

wire aux_xor_1;
wire aux_and_2;
wire aux_xor_3;
wire aux_and_4;
wire aux_or_5;

// Internal logic
assign aux_xor_1 = (a ^ b);
assign aux_and_2 = (a & b);
assign aux_xor_3 = (aux_xor_1 ^ carryin);
assign aux_and_4 = (aux_xor_1 & carryin);
assign aux_or_5 = (aux_and_2 | aux_and_4);

assign sum = aux_xor_3;
assign carryout = aux_or_5;
endmodule

// Module for Adder (generated from level4_ripple_adder_4bit.panda)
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

// IC instance: FA0 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_1_sum;
wire w_level2_full_adder_1bit_inst_1_carryout;
// IC instance: FA1 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_2_sum;
wire w_level2_full_adder_1bit_inst_2_carryout;
// IC instance: FA2 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_3_sum;
wire w_level2_full_adder_1bit_inst_3_carryout;
// IC instance: FA3 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_4_sum;
wire w_level2_full_adder_1bit_inst_4_carryout;

// Internal logic
level2_full_adder_1bit level2_full_adder_1bit_inst_1 (
    .a(a0),
    .b(b0),
    .carryin(carryin),
    .sum(w_level2_full_adder_1bit_inst_1_sum),
    .carryout(w_level2_full_adder_1bit_inst_1_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_2 (
    .a(a1),
    .b(b1),
    .carryin(w_level2_full_adder_1bit_inst_1_carryout),
    .sum(w_level2_full_adder_1bit_inst_2_sum),
    .carryout(w_level2_full_adder_1bit_inst_2_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_3 (
    .a(a2),
    .b(b2),
    .carryin(w_level2_full_adder_1bit_inst_2_carryout),
    .sum(w_level2_full_adder_1bit_inst_3_sum),
    .carryout(w_level2_full_adder_1bit_inst_3_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_4 (
    .a(a3),
    .b(b3),
    .carryin(w_level2_full_adder_1bit_inst_3_carryout),
    .sum(w_level2_full_adder_1bit_inst_4_sum),
    .carryout(w_level2_full_adder_1bit_inst_4_carryout)
);

assign sum0 = w_level2_full_adder_1bit_inst_1_sum;
assign sum1 = w_level2_full_adder_1bit_inst_2_sum;
assign sum2 = w_level2_full_adder_1bit_inst_3_sum;
assign sum3 = w_level2_full_adder_1bit_inst_4_sum;
assign carryout = w_level2_full_adder_1bit_inst_4_carryout;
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

// IC instance: Adder (level4_ripple_adder_4bit)
wire w_level4_ripple_adder_4bit_inst_1_sum0;
wire w_level4_ripple_adder_4bit_inst_1_sum1;
wire w_level4_ripple_adder_4bit_inst_1_sum2;
wire w_level4_ripple_adder_4bit_inst_1_sum3;
wire w_level4_ripple_adder_4bit_inst_1_carryout;
// IC instance: Subtractor (level4_ripple_adder_4bit)
wire w_level4_ripple_adder_4bit_inst_2_sum0;
wire w_level4_ripple_adder_4bit_inst_2_sum1;
wire w_level4_ripple_adder_4bit_inst_2_sum2;
wire w_level4_ripple_adder_4bit_inst_2_sum3;
wire w_level4_ripple_adder_4bit_inst_2_carryout;
wire aux_not_3;
wire aux_and_4;
wire aux_or_5;
wire aux_not_6;
wire aux_and_7;
wire aux_or_8;
wire aux_not_9;
wire aux_and_10;
wire aux_or_11;
wire aux_not_12;
wire aux_and_13;
wire aux_or_14;

// Internal logic
level4_ripple_adder_4bit level4_ripple_adder_4bit_inst_1 (
    .a0(a0),
    .a1(a1),
    .a2(a2),
    .a3(a3),
    .b0(b0),
    .b1(b1),
    .b2(b2),
    .b3(b3),
    .carryin(carryin),
    .sum0(w_level4_ripple_adder_4bit_inst_1_sum0),
    .sum1(w_level4_ripple_adder_4bit_inst_1_sum1),
    .sum2(w_level4_ripple_adder_4bit_inst_1_sum2),
    .sum3(w_level4_ripple_adder_4bit_inst_1_sum3),
    .carryout(w_level4_ripple_adder_4bit_inst_1_carryout)
);
level4_ripple_adder_4bit level4_ripple_adder_4bit_inst_2 (
    .a0(a0),
    .a1(a1),
    .a2(a2),
    .a3(a3),
    .b0(aux_not_3),
    .b1(aux_not_6),
    .b2(aux_not_9),
    .b3(aux_not_12),
    .carryin(subcarryin),
    .sum0(w_level4_ripple_adder_4bit_inst_2_sum0),
    .sum1(w_level4_ripple_adder_4bit_inst_2_sum1),
    .sum2(w_level4_ripple_adder_4bit_inst_2_sum2),
    .sum3(w_level4_ripple_adder_4bit_inst_2_sum3),
    .carryout(w_level4_ripple_adder_4bit_inst_2_carryout)
);
assign aux_not_3 = ~b0;
assign aux_and_4 = (a0 & b0);
assign aux_or_5 = (a0 | b0);
assign aux_not_6 = ~b1;
assign aux_and_7 = (a1 & b1);
assign aux_or_8 = (a1 | b1);
assign aux_not_9 = ~b2;
assign aux_and_10 = (a2 & b2);
assign aux_or_11 = (a2 | b2);
assign aux_not_12 = ~b3;
assign aux_and_13 = (a3 & b3);
assign aux_or_14 = (a3 | b3);

assign resultadd0 = w_level4_ripple_adder_4bit_inst_1_sum0;
assign resultadd1 = w_level4_ripple_adder_4bit_inst_1_sum1;
assign resultadd2 = w_level4_ripple_adder_4bit_inst_1_sum2;
assign resultadd3 = w_level4_ripple_adder_4bit_inst_1_sum3;
assign resultsub0 = w_level4_ripple_adder_4bit_inst_2_sum0;
assign resultsub1 = w_level4_ripple_adder_4bit_inst_2_sum1;
assign resultsub2 = w_level4_ripple_adder_4bit_inst_2_sum2;
assign resultsub3 = w_level4_ripple_adder_4bit_inst_2_sum3;
assign resultand0 = aux_and_4;
assign resultand1 = aux_and_7;
assign resultand2 = aux_and_10;
assign resultand3 = aux_and_13;
assign resultor0 = aux_or_5;
assign resultor1 = aux_or_8;
assign resultor2 = aux_or_11;
assign resultor3 = aux_or_14;
assign carryout = w_level4_ripple_adder_4bit_inst_1_carryout;
assign subcarryout = w_level4_ripple_adder_4bit_inst_2_carryout;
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
