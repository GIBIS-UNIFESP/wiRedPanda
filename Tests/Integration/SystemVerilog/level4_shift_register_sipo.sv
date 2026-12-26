// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for BIT 0 (generated from level1_d_flip_flop.panda)
module level1_d_flip_flop (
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

// Module for LEVEL4_SHIFT_REGISTER_SIPO (generated from level4_shift_register_sipo.panda)
module level4_shift_register_sipo_ic (
    input clock,
    input serialin,
    output q0,
    output q1,
    output q2,
    output q3
);

// IC instance: BIT 0 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_1_q;
wire w_level1_d_flip_flop_inst_1_q_bar;
wire aux_node_2;
wire aux_node_3;
wire aux_node_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
// IC instance: BIT 1 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_8_q;
wire w_level1_d_flip_flop_inst_8_q_bar;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
// IC instance: BIT 2 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_13_q;
wire w_level1_d_flip_flop_inst_13_q_bar;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;
// IC instance: BIT 3 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_18_q;
wire w_level1_d_flip_flop_inst_18_q_bar;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;
wire aux_node_22;

// Internal logic
level1_d_flip_flop level1_d_flip_flop_inst_1 (
    .d(aux_node_3),
    .clock(aux_node_5),
    .preset(1'b1),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_1_q),
    .q_bar(w_level1_d_flip_flop_inst_1_q_bar)
);
assign aux_node_2 = serialin;
assign aux_node_3 = aux_node_2;
assign aux_node_4 = clock;
assign aux_node_5 = aux_node_4;
assign aux_node_6 = w_level1_d_flip_flop_inst_1_q;
assign aux_node_7 = aux_node_6;
level1_d_flip_flop level1_d_flip_flop_inst_8 (
    .d(aux_node_6),
    .clock(aux_node_10),
    .preset(1'b1),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_8_q),
    .q_bar(w_level1_d_flip_flop_inst_8_q_bar)
);
assign aux_node_9 = aux_node_4;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = w_level1_d_flip_flop_inst_8_q;
assign aux_node_12 = aux_node_11;
level1_d_flip_flop level1_d_flip_flop_inst_13 (
    .d(aux_node_11),
    .clock(aux_node_15),
    .preset(1'b1),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_13_q),
    .q_bar(w_level1_d_flip_flop_inst_13_q_bar)
);
assign aux_node_14 = aux_node_9;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = w_level1_d_flip_flop_inst_13_q;
assign aux_node_17 = aux_node_16;
level1_d_flip_flop level1_d_flip_flop_inst_18 (
    .d(aux_node_16),
    .clock(aux_node_20),
    .preset(1'b1),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_18_q),
    .q_bar(w_level1_d_flip_flop_inst_18_q_bar)
);
assign aux_node_19 = aux_node_14;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = w_level1_d_flip_flop_inst_18_q;
assign aux_node_22 = aux_node_21;

assign q0 = aux_node_7;
assign q1 = aux_node_12;
assign q2 = aux_node_17;
assign q3 = aux_node_22;
endmodule

module level4_shift_register_sipo (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL4_SHIFT_REGISTER_SIPO (level4_shift_register_sipo_ic)
wire w_level4_shift_register_sipo_ic_inst_1_q0;
wire w_level4_shift_register_sipo_ic_inst_1_q1;
wire w_level4_shift_register_sipo_ic_inst_1_q2;
wire w_level4_shift_register_sipo_ic_inst_1_q3;


// Assigning aux variables. //
level4_shift_register_sipo_ic level4_shift_register_sipo_ic_inst_1 (
    .clock(input_switch1),
    .serialin(input_switch2),
    .q0(w_level4_shift_register_sipo_ic_inst_1_q0),
    .q1(w_level4_shift_register_sipo_ic_inst_1_q1),
    .q2(w_level4_shift_register_sipo_ic_inst_1_q2),
    .q3(w_level4_shift_register_sipo_ic_inst_1_q3)
);

// Writing output data. //
assign led1_1 = w_level4_shift_register_sipo_ic_inst_1_q0;
assign led2_1 = w_level4_shift_register_sipo_ic_inst_1_q1;
assign led3_1 = w_level4_shift_register_sipo_ic_inst_1_q2;
assign led4_1 = w_level4_shift_register_sipo_ic_inst_1_q3;
endmodule
