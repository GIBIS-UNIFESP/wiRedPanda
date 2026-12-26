// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL2_DECODER_2TO4 (generated from level2_decoder_2to4.panda)
module level2_decoder_2to4_ic (
    input addr0,
    input addr1,
    input enable,
    output out0,
    output out1,
    output out2,
    output out3
);

wire aux_and_1;
wire aux_and_2;
wire aux_and_3;
wire aux_and_4;
wire aux_node_5;
wire aux_not_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_not_12;
wire aux_node_13;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;

// Internal logic
assign aux_and_1 = (aux_node_7 & aux_node_13 & aux_node_18);
assign aux_and_2 = (aux_node_9 & aux_node_14 & aux_node_19);
assign aux_and_3 = (aux_node_8 & aux_node_15 & aux_node_20);
assign aux_and_4 = (aux_node_10 & aux_node_16 & aux_node_21);
assign aux_node_5 = addr0;
assign aux_not_6 = ~aux_node_5;
assign aux_node_7 = aux_not_6;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = aux_node_5;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = addr1;
assign aux_not_12 = ~aux_node_11;
assign aux_node_13 = aux_not_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_11;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = enable;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;

assign out0 = aux_and_1;
assign out1 = aux_and_2;
assign out2 = aux_and_3;
assign out3 = aux_and_4;
endmodule

module level2_decoder_2to4 (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL2_DECODER_2TO4 (level2_decoder_2to4_ic)
wire w_level2_decoder_2to4_ic_inst_1_out0;
wire w_level2_decoder_2to4_ic_inst_1_out1;
wire w_level2_decoder_2to4_ic_inst_1_out2;
wire w_level2_decoder_2to4_ic_inst_1_out3;


// Assigning aux variables. //
level2_decoder_2to4_ic level2_decoder_2to4_ic_inst_1 (
    .addr0(input_switch1),
    .addr1(input_switch2),
    .enable(input_switch3),
    .out0(w_level2_decoder_2to4_ic_inst_1_out0),
    .out1(w_level2_decoder_2to4_ic_inst_1_out1),
    .out2(w_level2_decoder_2to4_ic_inst_1_out2),
    .out3(w_level2_decoder_2to4_ic_inst_1_out3)
);

// Writing output data. //
assign led1_1 = w_level2_decoder_2to4_ic_inst_1_out0;
assign led2_1 = w_level2_decoder_2to4_ic_inst_1_out1;
assign led3_1 = w_level2_decoder_2to4_ic_inst_1_out2;
assign led4_1 = w_level2_decoder_2to4_ic_inst_1_out3;
endmodule
