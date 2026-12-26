// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL2_PARITY_GENERATOR (generated from level2_parity_generator.panda)
module level2_parity_generator_ic (
    input data0,
    input data1,
    input data2,
    input data3,
    input cascadein,
    output cascadeout,
    output parity
);

wire aux_xor_1;
wire aux_xor_2;
wire aux_xor_3;
wire aux_xor_4;
wire aux_node_5;
wire aux_node_6;
wire aux_not_7;
wire aux_node_8;
wire aux_node_9;

// Internal logic
assign aux_xor_1 = (data0 ^ data1);
assign aux_xor_2 = (data2 ^ data3);
assign aux_xor_3 = (aux_xor_1 ^ aux_xor_2);
assign aux_xor_4 = (aux_xor_3 ^ aux_node_6);
assign aux_node_5 = cascadein;
assign aux_node_6 = aux_node_5;
assign aux_not_7 = ~aux_node_8;
assign aux_node_8 = aux_xor_4;
assign aux_node_9 = aux_node_8;

assign cascadeout = aux_node_9;
assign parity = aux_not_7;
endmodule

module level2_parity_generator (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,

/* ========= Outputs ========== */
output led1_1,
output led2_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL2_PARITY_GENERATOR (level2_parity_generator_ic)
wire w_level2_parity_generator_ic_inst_1_cascadeout;
wire w_level2_parity_generator_ic_inst_1_parity;


// Assigning aux variables. //
level2_parity_generator_ic level2_parity_generator_ic_inst_1 (
    .data0(input_switch1),
    .data1(input_switch2),
    .data2(input_switch3),
    .data3(input_switch4),
    .cascadein(input_switch5),
    .cascadeout(w_level2_parity_generator_ic_inst_1_cascadeout),
    .parity(w_level2_parity_generator_ic_inst_1_parity)
);

// Writing output data. //
assign led1_1 = w_level2_parity_generator_ic_inst_1_cascadeout;
assign led2_1 = w_level2_parity_generator_ic_inst_1_parity;
endmodule
