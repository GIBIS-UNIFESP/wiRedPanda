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

// Module for LEVEL4_RIPPLE_ADDER_4BIT (generated from level4_ripple_adder_4bit.panda)
module level4_ripple_adder_4bit_ic (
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

module level4_ripple_adder_4bit (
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

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1,
output led5_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL4_RIPPLE_ADDER_4BIT (level4_ripple_adder_4bit_ic)
wire w_level4_ripple_adder_4bit_ic_inst_1_sum0;
wire w_level4_ripple_adder_4bit_ic_inst_1_sum1;
wire w_level4_ripple_adder_4bit_ic_inst_1_sum2;
wire w_level4_ripple_adder_4bit_ic_inst_1_sum3;
wire w_level4_ripple_adder_4bit_ic_inst_1_carryout;


// Assigning aux variables. //
level4_ripple_adder_4bit_ic level4_ripple_adder_4bit_ic_inst_1 (
    .a0(input_switch1),
    .a1(input_switch2),
    .a2(input_switch3),
    .a3(input_switch4),
    .b0(input_switch5),
    .b1(input_switch6),
    .b2(input_switch7),
    .b3(input_switch8),
    .carryin(input_switch9),
    .sum0(w_level4_ripple_adder_4bit_ic_inst_1_sum0),
    .sum1(w_level4_ripple_adder_4bit_ic_inst_1_sum1),
    .sum2(w_level4_ripple_adder_4bit_ic_inst_1_sum2),
    .sum3(w_level4_ripple_adder_4bit_ic_inst_1_sum3),
    .carryout(w_level4_ripple_adder_4bit_ic_inst_1_carryout)
);

// Writing output data. //
assign led1_1 = w_level4_ripple_adder_4bit_ic_inst_1_sum0;
assign led2_1 = w_level4_ripple_adder_4bit_ic_inst_1_sum1;
assign led3_1 = w_level4_ripple_adder_4bit_ic_inst_1_sum2;
assign led4_1 = w_level4_ripple_adder_4bit_ic_inst_1_sum3;
assign led5_1 = w_level4_ripple_adder_4bit_ic_inst_1_carryout;
endmodule
