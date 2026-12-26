// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL1_D_FLIP_FLOP (generated from level1_d_flip_flop.panda)
module level1_d_flip_flop_ic (
    input d,
    input clock,
    input preset,
    input clear,
    output q,
    output q_bar
);

/* verilator lint_off UNOPTFLAT */ // intentional latch feedback
wire aux_not_1;
wire aux_not_2;
wire aux_not_3;
wire aux_not_4;
wire aux_and_5;
wire aux_and_6;
wire aux_or_7;
wire aux_or_8;
reg aux_nor_9 = 1'b0;
reg aux_nor_10 = 1'b0;
wire aux_node_11;
wire aux_node_12;
wire aux_and_13;
wire aux_and_14;
wire aux_or_15;
wire aux_or_16;
reg aux_nor_17 = 1'b0;
reg aux_nor_18 = 1'b0;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;
wire aux_node_22;
wire aux_node_23;
wire aux_node_24;
wire aux_node_25;
wire aux_node_26;
wire aux_node_27;
wire aux_node_28;
wire aux_node_29;
wire aux_node_30;
wire aux_node_31;
wire aux_node_32;
wire aux_node_33;
wire aux_node_34;

// Internal logic
assign aux_not_1 = ~aux_node_19;
assign aux_not_2 = ~preset;
assign aux_not_3 = ~clear;
assign aux_not_4 = ~aux_node_12;
assign aux_and_5 = (aux_node_11 & aux_node_21);
assign aux_and_6 = (aux_node_22 & aux_not_4);
assign aux_or_7 = (aux_and_5 | aux_node_28);
assign aux_or_8 = (aux_and_6 | aux_node_32);
always @(*) aux_nor_9 = ~(aux_or_7 | aux_nor_10);
always @(*) aux_nor_10 = ~(aux_nor_9 | aux_or_8);
assign aux_node_11 = d;
assign aux_node_12 = aux_node_11;
assign aux_and_13 = (aux_nor_9 & aux_node_26);
assign aux_and_14 = (aux_nor_10 & aux_node_25);
assign aux_or_15 = (aux_and_14 | aux_node_30);
assign aux_or_16 = (aux_and_13 | aux_node_34);
always @(*) aux_nor_17 = ~(aux_or_16 | aux_nor_18);
always @(*) aux_nor_18 = ~(aux_nor_17 | aux_or_15);
assign aux_node_19 = clock;
assign aux_node_20 = aux_not_1;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_20;
assign aux_node_23 = aux_node_19;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_not_2;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_27;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_not_3;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_31;
assign aux_node_34 = aux_node_33;

assign q = aux_nor_17;
assign q_bar = aux_nor_18;
/* verilator lint_on UNOPTFLAT */
endmodule

module level1_d_flip_flop (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,

/* ========= Outputs ========== */
output led1_1,
output led2_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL1_D_FLIP_FLOP (level1_d_flip_flop_ic)
wire w_level1_d_flip_flop_ic_inst_1_q;
wire w_level1_d_flip_flop_ic_inst_1_q_bar;


// Assigning aux variables. //
level1_d_flip_flop_ic level1_d_flip_flop_ic_inst_1 (
    .d(input_switch1),
    .clock(input_switch2),
    .preset(input_switch3),
    .clear(input_switch4),
    .q(w_level1_d_flip_flop_ic_inst_1_q),
    .q_bar(w_level1_d_flip_flop_ic_inst_1_q_bar)
);

// Writing output data. //
assign led1_1 = w_level1_d_flip_flop_ic_inst_1_q;
assign led2_1 = w_level1_d_flip_flop_ic_inst_1_q_bar;
endmodule
