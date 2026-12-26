// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL2_FULL_ADDER_1BIT (generated from level2_full_adder_1bit.panda)
module level2_full_adder_1bit_ic (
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

module level2_full_adder_1bit (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,

/* ========= Outputs ========== */
output led1_1,
output led2_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL2_FULL_ADDER_1BIT (level2_full_adder_1bit_ic)
wire w_level2_full_adder_1bit_ic_inst_1_sum;
wire w_level2_full_adder_1bit_ic_inst_1_carryout;


// Assigning aux variables. //
level2_full_adder_1bit_ic level2_full_adder_1bit_ic_inst_1 (
    .a(input_switch1),
    .b(input_switch2),
    .carryin(input_switch3),
    .sum(w_level2_full_adder_1bit_ic_inst_1_sum),
    .carryout(w_level2_full_adder_1bit_ic_inst_1_carryout)
);

// Writing output data. //
assign led1_1 = w_level2_full_adder_1bit_ic_inst_1_sum;
assign led2_1 = w_level2_full_adder_1bit_ic_inst_1_carryout;
endmodule
