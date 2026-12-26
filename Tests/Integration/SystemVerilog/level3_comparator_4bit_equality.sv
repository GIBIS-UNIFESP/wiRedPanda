// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL3_COMPARATOR_4BIT_EQUALITY (generated from level3_comparator_4bit_equality.panda)
module level3_comparator_4bit_equality_ic (
    input a0,
    input a1,
    input a2,
    input a3,
    input b0,
    input b1,
    input b2,
    input b3,
    output equal
);

wire aux_and_1;
wire aux_xnor_2;
wire aux_node_3;
wire aux_node_4;
wire aux_xnor_5;
wire aux_node_6;
wire aux_node_7;
wire aux_xnor_8;
wire aux_node_9;
wire aux_node_10;
wire aux_xnor_11;
wire aux_node_12;
wire aux_node_13;

// Internal logic
assign aux_and_1 = (aux_xnor_2 & aux_xnor_5 & aux_xnor_8 & aux_xnor_11);
assign aux_xnor_2 = ~(a0 ^ aux_node_4);
assign aux_node_3 = b0;
assign aux_node_4 = aux_node_3;
assign aux_xnor_5 = ~(a1 ^ aux_node_7);
assign aux_node_6 = b1;
assign aux_node_7 = aux_node_6;
assign aux_xnor_8 = ~(a2 ^ aux_node_10);
assign aux_node_9 = b2;
assign aux_node_10 = aux_node_9;
assign aux_xnor_11 = ~(a3 ^ aux_node_13);
assign aux_node_12 = b3;
assign aux_node_13 = aux_node_12;

assign equal = aux_and_1;
endmodule

module level3_comparator_4bit_equality (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,
input input_switch6,
input input_switch7,
input input_switch8,

/* ========= Outputs ========== */
output led1_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL3_COMPARATOR_4BIT_EQUALITY (level3_comparator_4bit_equality_ic)
wire w_level3_comparator_4bit_equality_ic_inst_1_equal;


// Assigning aux variables. //
level3_comparator_4bit_equality_ic level3_comparator_4bit_equality_ic_inst_1 (
    .a0(input_switch1),
    .a1(input_switch2),
    .a2(input_switch3),
    .a3(input_switch4),
    .b0(input_switch5),
    .b1(input_switch6),
    .b2(input_switch7),
    .b3(input_switch8),
    .equal(w_level3_comparator_4bit_equality_ic_inst_1_equal)
);

// Writing output data. //
assign led1_1 = w_level3_comparator_4bit_equality_ic_inst_1_equal;
endmodule
