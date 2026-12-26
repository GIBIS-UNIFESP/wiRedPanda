// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL1_D_LATCH (generated from level1_d_latch.panda)
module level1_d_latch_ic (
    input d,
    input enable,
    output q,
    output q_bar
);

/* verilator lint_off UNOPTFLAT */ // intentional latch feedback
wire aux_not_1;
wire aux_and_2;
wire aux_and_3;
wire aux_node_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_node_8;
reg aux_nor_9 = 1'b0;
reg aux_nor_10 = 1'b0;

// Internal logic
assign aux_not_1 = ~aux_node_4;
assign aux_and_2 = (aux_not_1 & aux_node_7);
assign aux_and_3 = (aux_node_8 & aux_node_5);
assign aux_node_4 = d;
assign aux_node_5 = aux_node_4;
assign aux_node_6 = enable;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = aux_node_6;
always @(*) aux_nor_9 = ~(aux_and_2 | aux_nor_10);
always @(*) aux_nor_10 = ~(aux_nor_9 | aux_and_3);

assign q = aux_nor_9;
assign q_bar = aux_nor_10;
/* verilator lint_on UNOPTFLAT */
endmodule

module level1_d_latch (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,

/* ========= Outputs ========== */
output led1_1,
output led2_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL1_D_LATCH (level1_d_latch_ic)
wire w_level1_d_latch_ic_inst_1_q;
wire w_level1_d_latch_ic_inst_1_q_bar;


// Assigning aux variables. //
level1_d_latch_ic level1_d_latch_ic_inst_1 (
    .d(input_switch1),
    .enable(input_switch2),
    .q(w_level1_d_latch_ic_inst_1_q),
    .q_bar(w_level1_d_latch_ic_inst_1_q_bar)
);

// Writing output data. //
assign led1_1 = w_level1_d_latch_ic_inst_1_q;
assign led2_1 = w_level1_d_latch_ic_inst_1_q_bar;
endmodule
