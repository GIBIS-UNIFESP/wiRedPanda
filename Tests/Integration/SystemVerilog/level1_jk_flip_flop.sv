// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL1_JK_FLIP_FLOP (generated from level1_jk_flip_flop.panda)
module level1_jk_flip_flop_ic (
    input j,
    input k,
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
reg aux_and_4 = 1'b0;
reg aux_and_5 = 1'b0;
reg aux_and_6 = 1'b0;
reg aux_and_7 = 1'b0;
reg aux_or_8 = 1'b0;
reg aux_or_9 = 1'b0;
reg aux_nor_10 = 1'b0;
reg aux_nor_11 = 1'b0;
reg aux_and_12 = 1'b0;
reg aux_and_13 = 1'b0;
reg aux_or_14 = 1'b0;
reg aux_or_15 = 1'b0;
reg aux_nor_16 = 1'b0;
reg aux_nor_17 = 1'b0;
reg aux_node_18 = 1'b0;
reg aux_node_19 = 1'b0;
reg aux_node_20 = 1'b0;
reg aux_node_21 = 1'b0;
reg aux_node_22 = 1'b0;
reg aux_node_23 = 1'b0;
reg aux_node_24 = 1'b0;
reg aux_node_25 = 1'b0;
wire aux_node_26;
wire aux_node_27;
wire aux_node_28;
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
wire aux_node_39;

// Internal logic
assign aux_not_1 = ~aux_node_26;
assign aux_not_2 = ~preset;
assign aux_not_3 = ~clear;
always @(*) aux_and_4 = (aux_node_21 & j);
always @(*) aux_and_5 = (k & aux_node_25);
always @(*) aux_and_6 = (aux_and_4 & aux_node_28);
always @(*) aux_and_7 = (aux_and_5 & aux_node_27);
always @(*) aux_or_8 = (aux_and_6 | aux_node_33);
always @(*) aux_or_9 = (aux_and_7 | aux_node_37);
always @(*) aux_nor_10 = ~(aux_or_8 | aux_nor_11);
always @(*) aux_nor_11 = ~(aux_nor_10 | aux_or_9);
always @(*) aux_and_12 = (aux_nor_10 & aux_node_31);
always @(*) aux_and_13 = (aux_nor_11 & aux_node_30);
always @(*) aux_or_14 = (aux_and_12 | aux_node_39);
always @(*) aux_or_15 = (aux_and_13 | aux_node_35);
always @(*) aux_nor_16 = ~(aux_or_14 | aux_nor_17);
always @(*) aux_nor_17 = ~(aux_nor_16 | aux_or_15);
always @(*) aux_node_18 = aux_nor_17;
always @(*) aux_node_19 = aux_node_18;
always @(*) aux_node_20 = aux_node_19;
always @(*) aux_node_21 = aux_node_20;
always @(*) aux_node_22 = aux_nor_16;
always @(*) aux_node_23 = aux_node_22;
always @(*) aux_node_24 = aux_node_23;
always @(*) aux_node_25 = aux_node_24;
assign aux_node_26 = clock;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_not_1;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_not_2;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_node_32;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_not_3;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_36;
assign aux_node_39 = aux_node_38;

assign q = aux_node_22;
assign q_bar = aux_node_18;
/* verilator lint_on UNOPTFLAT */
endmodule

module level1_jk_flip_flop (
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
// IC instance: LEVEL1_JK_FLIP_FLOP (level1_jk_flip_flop_ic)
wire w_level1_jk_flip_flop_ic_inst_1_q;
wire w_level1_jk_flip_flop_ic_inst_1_q_bar;


// Assigning aux variables. //
level1_jk_flip_flop_ic level1_jk_flip_flop_ic_inst_1 (
    .j(input_switch1),
    .k(input_switch2),
    .clock(input_switch3),
    .preset(input_switch4),
    .clear(input_switch5),
    .q(w_level1_jk_flip_flop_ic_inst_1_q),
    .q_bar(w_level1_jk_flip_flop_ic_inst_1_q_bar)
);

// Writing output data. //
assign led1_1 = w_level1_jk_flip_flop_ic_inst_1_q;
assign led2_1 = w_level1_jk_flip_flop_ic_inst_1_q_bar;
endmodule
