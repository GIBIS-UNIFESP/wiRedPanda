// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for FF0 (generated from level1_d_flip_flop.panda)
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
wire aux_or_4;
wire aux_or_5;
wire aux_or_6;
wire aux_or_7;
wire aux_not_8;
wire aux_and_9;
wire aux_and_10;
reg aux_nor_11 = 1'b0;
reg aux_nor_12 = 1'b0;
wire aux_and_13;
wire aux_and_14;
reg aux_nor_15 = 1'b0;
reg aux_nor_16 = 1'b0;

// Internal logic
assign aux_not_1 = ~clock;
assign aux_not_2 = ~preset;
assign aux_not_3 = ~clear;
assign aux_or_4 = (aux_and_14 | aux_not_3);
assign aux_or_5 = (aux_and_13 | aux_not_2);
assign aux_or_6 = (aux_and_10 | aux_not_3);
assign aux_or_7 = (aux_and_9 | aux_not_2);
assign aux_not_8 = ~d;
assign aux_and_9 = (d & aux_not_1);
assign aux_and_10 = (aux_not_8 & aux_not_1);
always @(*) aux_nor_11 = ~(aux_or_6 | aux_nor_12);
always @(*) aux_nor_12 = ~(aux_or_7 | aux_nor_11);
assign aux_and_13 = (aux_nor_11 & clock);
assign aux_and_14 = (aux_nor_12 & clock);
always @(*) aux_nor_15 = ~(aux_or_4 | aux_nor_16);
always @(*) aux_nor_16 = ~(aux_or_5 | aux_nor_15);

assign q = aux_nor_15;
assign q_bar = aux_nor_16;
/* verilator lint_on UNOPTFLAT */
endmodule

// Module for Comparator (generated from level3_comparator_4bit_equality.panda)
module level3_comparator_4bit_equality (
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

wire aux_xnor_1;
wire aux_xnor_2;
wire aux_xnor_3;
wire aux_xnor_4;
wire aux_and_5;

// Internal logic
assign aux_xnor_1 = ~(a0 ^ b0);
assign aux_xnor_2 = ~(a1 ^ b1);
assign aux_xnor_3 = ~(a2 ^ b2);
assign aux_xnor_4 = ~(a3 ^ b3);
assign aux_and_5 = (aux_xnor_1 & aux_xnor_2 & aux_xnor_3 & aux_xnor_4);

assign equal = aux_and_5;
endmodule

// Module for LEVEL5_MODULO_COUNTER_4BIT (generated from level5_modulo_counter_4bit.panda)
module level5_modulo_counter_4bit_ic (
    input clock,
    input modulo0,
    input modulo1,
    input modulo2,
    input modulo3,
    input reset,
    output q0,
    output q1,
    output q2,
    output q3,
    output overflow
);

wire aux_not_2;
wire aux_not_3;
wire aux_not_4;
wire aux_not_5;
wire aux_and_6;
wire aux_and_7;
wire aux_not_8;
wire aux_not_9;
wire aux_not_10;
wire aux_and_11;
wire aux_and_12;
wire aux_and_13;
wire aux_and_14;
wire aux_and_15;
wire aux_and_16;
wire aux_and_17;
wire aux_and_18;
wire aux_or_19;
wire aux_or_20;
wire aux_or_21;
wire aux_or_22;
// IC instance: Comparator (level3_comparator_4bit_equality)
wire w_level3_comparator_4bit_equality_inst_23_equal;
wire aux_not_24;
wire aux_and_25;
wire aux_and_26;
wire aux_and_27;
wire aux_and_28;
wire aux_not_29;
wire aux_and_30;
wire aux_and_31;
wire aux_and_32;
wire aux_and_33;
// IC instance: FF0 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_34_q;
wire w_level1_d_flip_flop_inst_34_q_bar;
// IC instance: FF1 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_35_q;
wire w_level1_d_flip_flop_inst_35_q_bar;
// IC instance: FF2 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_36_q;
wire w_level1_d_flip_flop_inst_36_q_bar;
// IC instance: FF3 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_37_q;
wire w_level1_d_flip_flop_inst_37_q_bar;

// Internal logic
assign aux_not_2 = ~w_level1_d_flip_flop_inst_34_q;
assign aux_not_3 = ~w_level1_d_flip_flop_inst_35_q;
assign aux_not_4 = ~w_level1_d_flip_flop_inst_36_q;
assign aux_not_5 = ~w_level1_d_flip_flop_inst_37_q;
assign aux_and_6 = (w_level1_d_flip_flop_inst_34_q & w_level1_d_flip_flop_inst_35_q);
assign aux_and_7 = (aux_and_6 & w_level1_d_flip_flop_inst_36_q);
assign aux_not_8 = ~w_level1_d_flip_flop_inst_34_q;
assign aux_not_9 = ~aux_and_6;
assign aux_not_10 = ~aux_and_7;
assign aux_and_11 = (aux_not_2 & 1'b1);
assign aux_and_12 = (w_level1_d_flip_flop_inst_34_q & aux_not_8);
assign aux_and_13 = (aux_not_3 & w_level1_d_flip_flop_inst_34_q);
assign aux_and_14 = (w_level1_d_flip_flop_inst_35_q & aux_not_8);
assign aux_and_15 = (aux_not_4 & aux_and_6);
assign aux_and_16 = (w_level1_d_flip_flop_inst_36_q & aux_not_9);
assign aux_and_17 = (aux_not_5 & aux_and_7);
assign aux_and_18 = (w_level1_d_flip_flop_inst_37_q & aux_not_10);
assign aux_or_19 = (aux_and_11 | aux_and_12);
assign aux_or_20 = (aux_and_13 | aux_and_14);
assign aux_or_21 = (aux_and_15 | aux_and_16);
assign aux_or_22 = (aux_and_17 | aux_and_18);
level3_comparator_4bit_equality level3_comparator_4bit_equality_inst_23 (
    .a0(aux_or_19),
    .a1(aux_or_20),
    .a2(aux_or_21),
    .a3(aux_or_22),
    .b0(modulo0),
    .b1(modulo1),
    .b2(modulo2),
    .b3(modulo3),
    .equal(w_level3_comparator_4bit_equality_inst_23_equal)
);
assign aux_not_24 = ~w_level3_comparator_4bit_equality_inst_23_equal;
assign aux_and_25 = (aux_or_19 & aux_not_24);
assign aux_and_26 = (aux_or_20 & aux_not_24);
assign aux_and_27 = (aux_or_21 & aux_not_24);
assign aux_and_28 = (aux_or_22 & aux_not_24);
assign aux_not_29 = ~reset;
assign aux_and_30 = (aux_and_25 & aux_not_29);
assign aux_and_31 = (aux_and_26 & aux_not_29);
assign aux_and_32 = (aux_and_27 & aux_not_29);
assign aux_and_33 = (aux_and_28 & aux_not_29);
level1_d_flip_flop level1_d_flip_flop_inst_34 (
    .d(aux_and_30),
    .clock(clock),
    .preset(1'b1),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_34_q),
    .q_bar(w_level1_d_flip_flop_inst_34_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_35 (
    .d(aux_and_31),
    .clock(clock),
    .preset(1'b1),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_35_q),
    .q_bar(w_level1_d_flip_flop_inst_35_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_36 (
    .d(aux_and_32),
    .clock(clock),
    .preset(1'b1),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_36_q),
    .q_bar(w_level1_d_flip_flop_inst_36_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_37 (
    .d(aux_and_33),
    .clock(clock),
    .preset(1'b1),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_37_q),
    .q_bar(w_level1_d_flip_flop_inst_37_q_bar)
);

assign q0 = w_level1_d_flip_flop_inst_34_q;
assign q1 = w_level1_d_flip_flop_inst_35_q;
assign q2 = w_level1_d_flip_flop_inst_36_q;
assign q3 = w_level1_d_flip_flop_inst_37_q;
assign overflow = w_level3_comparator_4bit_equality_inst_23_equal;
endmodule

module level5_modulo_counter_4bit (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,
input input_switch6,

/* ========= Outputs ========== */
output led8_1,
output led9_1,
output led10_1,
output led11_1,
output led12_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL5_MODULO_COUNTER_4BIT (level5_modulo_counter_4bit_ic)
wire w_level5_modulo_counter_4bit_ic_inst_1_q0;
wire w_level5_modulo_counter_4bit_ic_inst_1_q1;
wire w_level5_modulo_counter_4bit_ic_inst_1_q2;
wire w_level5_modulo_counter_4bit_ic_inst_1_q3;
wire w_level5_modulo_counter_4bit_ic_inst_1_overflow;


// Assigning aux variables. //
level5_modulo_counter_4bit_ic level5_modulo_counter_4bit_ic_inst_1 (
    .clock(input_switch1),
    .modulo0(input_switch2),
    .modulo1(input_switch3),
    .modulo2(input_switch4),
    .modulo3(input_switch5),
    .reset(input_switch6),
    .q0(w_level5_modulo_counter_4bit_ic_inst_1_q0),
    .q1(w_level5_modulo_counter_4bit_ic_inst_1_q1),
    .q2(w_level5_modulo_counter_4bit_ic_inst_1_q2),
    .q3(w_level5_modulo_counter_4bit_ic_inst_1_q3),
    .overflow(w_level5_modulo_counter_4bit_ic_inst_1_overflow)
);

// Writing output data. //
assign led8_1 = w_level5_modulo_counter_4bit_ic_inst_1_q0;
assign led9_1 = w_level5_modulo_counter_4bit_ic_inst_1_q1;
assign led10_1 = w_level5_modulo_counter_4bit_ic_inst_1_q2;
assign led11_1 = w_level5_modulo_counter_4bit_ic_inst_1_q3;
assign led12_1 = w_level5_modulo_counter_4bit_ic_inst_1_overflow;
endmodule
