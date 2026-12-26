// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL2_HALF_ADDER (generated from level2_half_adder.panda)
module level2_half_adder_ic (
    input a,
    input b,
    output sum,
    output carry
);

wire aux_xor_1;
wire aux_and_2;
wire aux_node_3;
wire aux_node_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;

// Internal logic
assign aux_xor_1 = (aux_node_3 ^ aux_node_6);
assign aux_and_2 = (aux_node_7 & aux_node_4);
assign aux_node_3 = a;
assign aux_node_4 = aux_node_3;
assign aux_node_5 = b;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = aux_node_5;

assign sum = aux_xor_1;
assign carry = aux_and_2;
endmodule

module level2_half_adder (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,

/* ========= Outputs ========== */
output led1_1,
output led2_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL2_HALF_ADDER (level2_half_adder_ic)
wire w_level2_half_adder_ic_inst_1_sum;
wire w_level2_half_adder_ic_inst_1_carry;


// Assigning aux variables. //
level2_half_adder_ic level2_half_adder_ic_inst_1 (
    .a(input_switch1),
    .b(input_switch2),
    .sum(w_level2_half_adder_ic_inst_1_sum),
    .carry(w_level2_half_adder_ic_inst_1_carry)
);

// Writing output data. //
assign led1_1 = w_level2_half_adder_ic_inst_1_sum;
assign led2_1 = w_level2_half_adder_ic_inst_1_carry;
endmodule
