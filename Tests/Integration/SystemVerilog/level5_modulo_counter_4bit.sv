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

// Module for Comparator (generated from level3_comparator_4bit.panda)
module level3_comparator_4bit (
    input a0,
    input a1,
    input a2,
    input a3,
    input b0,
    input b1,
    input b2,
    input b3,
    input greaterin,
    input equalin,
    input lessin,
    output greater,
    output equal,
    output less
);

wire aux_not_1;
wire aux_not_2;
wire aux_not_3;
wire aux_not_4;
wire aux_not_5;
wire aux_not_6;
wire aux_not_7;
wire aux_not_8;
wire aux_xnor_9;
wire aux_and_10;
wire aux_and_11;
wire aux_xnor_12;
wire aux_and_13;
wire aux_and_14;
wire aux_xnor_15;
wire aux_and_16;
wire aux_and_17;
wire aux_xnor_18;
wire aux_and_19;
wire aux_and_20;
wire aux_and_21;
wire aux_and_22;
wire aux_or_23;
wire aux_and_24;
wire aux_or_25;
wire aux_and_26;
wire aux_or_27;
wire aux_and_28;
wire aux_or_29;
wire aux_and_30;
wire aux_or_31;
wire aux_and_32;
wire aux_or_33;
wire aux_and_34;
wire aux_or_35;
wire aux_and_36;
wire aux_and_37;
wire aux_or_38;

// Internal logic
assign aux_not_1 = ~a0;
assign aux_not_2 = ~b0;
assign aux_not_3 = ~a1;
assign aux_not_4 = ~b1;
assign aux_not_5 = ~a2;
assign aux_not_6 = ~b2;
assign aux_not_7 = ~a3;
assign aux_not_8 = ~b3;
assign aux_xnor_9 = ~(a0 ^ b0);
assign aux_and_10 = (a0 & aux_not_2);
assign aux_and_11 = (aux_not_1 & b0);
assign aux_xnor_12 = ~(a1 ^ b1);
assign aux_and_13 = (a1 & aux_not_4);
assign aux_and_14 = (aux_not_3 & b1);
assign aux_xnor_15 = ~(a2 ^ b2);
assign aux_and_16 = (a2 & aux_not_6);
assign aux_and_17 = (aux_not_5 & b2);
assign aux_xnor_18 = ~(a3 ^ b3);
assign aux_and_19 = (a3 & aux_not_8);
assign aux_and_20 = (aux_not_7 & b3);
assign aux_and_21 = (aux_xnor_9 & aux_xnor_12 & aux_xnor_15 & aux_xnor_18);
assign aux_and_22 = (aux_xnor_12 & aux_and_10);
assign aux_or_23 = (aux_and_13 | aux_and_22);
assign aux_and_24 = (aux_xnor_12 & aux_and_11);
assign aux_or_25 = (aux_and_14 | aux_and_24);
assign aux_and_26 = (aux_xnor_15 & aux_or_23);
assign aux_or_27 = (aux_and_16 | aux_and_26);
assign aux_and_28 = (aux_xnor_15 & aux_or_25);
assign aux_or_29 = (aux_and_17 | aux_and_28);
assign aux_and_30 = (aux_xnor_18 & aux_or_27);
assign aux_or_31 = (aux_and_19 | aux_and_30);
assign aux_and_32 = (aux_xnor_18 & aux_or_29);
assign aux_or_33 = (aux_and_20 | aux_and_32);
assign aux_and_34 = (aux_and_21 & greaterin);
assign aux_or_35 = (aux_or_31 | aux_and_34);
assign aux_and_36 = (aux_and_21 & equalin);
assign aux_and_37 = (aux_and_21 & lessin);
assign aux_or_38 = (aux_or_33 | aux_and_37);

assign greater = aux_or_35;
assign equal = aux_and_36;
assign less = aux_or_38;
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

// IC instance: FF0 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_1_q;
wire w_level1_d_flip_flop_inst_1_q_bar;
// IC instance: FF1 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_2_q;
wire w_level1_d_flip_flop_inst_2_q_bar;
// IC instance: FF2 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_3_q;
wire w_level1_d_flip_flop_inst_3_q_bar;
// IC instance: FF3 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_4_q;
wire w_level1_d_flip_flop_inst_4_q_bar;
wire aux_not_6;
wire aux_and_7;
wire aux_and_8;
wire aux_xor_9;
wire aux_xor_10;
wire aux_xor_11;
wire aux_not_12;
wire aux_or_13;
wire aux_or_14;
wire aux_xnor_15;
wire aux_xnor_16;
wire aux_xnor_17;
// IC instance: Comparator (level3_comparator_4bit)
wire w_level3_comparator_4bit_inst_18_greater;
wire w_level3_comparator_4bit_inst_18_equal;
wire w_level3_comparator_4bit_inst_18_less;
wire aux_not_21;
wire aux_and_22;
wire aux_and_23;
wire aux_and_24;
wire aux_and_25;
wire aux_not_26;

// Internal logic
level1_d_flip_flop level1_d_flip_flop_inst_1 (
    .d(aux_and_22),
    .clock(clock),
    .preset(1'b1),
    .clear(aux_not_26),
    .q(w_level1_d_flip_flop_inst_1_q),
    .q_bar(w_level1_d_flip_flop_inst_1_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_2 (
    .d(aux_and_23),
    .clock(clock),
    .preset(1'b1),
    .clear(aux_not_26),
    .q(w_level1_d_flip_flop_inst_2_q),
    .q_bar(w_level1_d_flip_flop_inst_2_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_3 (
    .d(aux_and_24),
    .clock(clock),
    .preset(1'b1),
    .clear(aux_not_26),
    .q(w_level1_d_flip_flop_inst_3_q),
    .q_bar(w_level1_d_flip_flop_inst_3_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_4 (
    .d(aux_and_25),
    .clock(clock),
    .preset(1'b1),
    .clear(aux_not_26),
    .q(w_level1_d_flip_flop_inst_4_q),
    .q_bar(w_level1_d_flip_flop_inst_4_q_bar)
);
assign aux_not_6 = ~w_level1_d_flip_flop_inst_1_q;
assign aux_and_7 = (w_level1_d_flip_flop_inst_1_q & w_level1_d_flip_flop_inst_2_q);
assign aux_and_8 = (aux_and_7 & w_level1_d_flip_flop_inst_3_q);
assign aux_xor_9 = (w_level1_d_flip_flop_inst_2_q ^ w_level1_d_flip_flop_inst_1_q);
assign aux_xor_10 = (w_level1_d_flip_flop_inst_3_q ^ aux_and_7);
assign aux_xor_11 = (w_level1_d_flip_flop_inst_4_q ^ aux_and_8);
assign aux_not_12 = ~modulo0;
assign aux_or_13 = (modulo0 | modulo1);
assign aux_or_14 = (aux_or_13 | modulo2);
assign aux_xnor_15 = ~(modulo1 ^ modulo0);
assign aux_xnor_16 = ~(modulo2 ^ aux_or_13);
assign aux_xnor_17 = ~(modulo3 ^ aux_or_14);
level3_comparator_4bit level3_comparator_4bit_inst_18 (
    .a0(w_level1_d_flip_flop_inst_1_q),
    .a1(w_level1_d_flip_flop_inst_2_q),
    .a2(w_level1_d_flip_flop_inst_3_q),
    .a3(w_level1_d_flip_flop_inst_4_q),
    .b0(aux_not_12),
    .b1(aux_xnor_15),
    .b2(aux_xnor_16),
    .b3(aux_xnor_17),
    .greaterin(1'b0),
    .equalin(1'b1),
    .lessin(1'b0),
    .greater(w_level3_comparator_4bit_inst_18_greater),
    .equal(w_level3_comparator_4bit_inst_18_equal),
    .less(w_level3_comparator_4bit_inst_18_less)
);
assign aux_not_21 = ~w_level3_comparator_4bit_inst_18_less;
assign aux_and_22 = (aux_not_6 & w_level3_comparator_4bit_inst_18_less);
assign aux_and_23 = (aux_xor_9 & w_level3_comparator_4bit_inst_18_less);
assign aux_and_24 = (aux_xor_10 & w_level3_comparator_4bit_inst_18_less);
assign aux_and_25 = (aux_xor_11 & w_level3_comparator_4bit_inst_18_less);
assign aux_not_26 = ~reset;

assign q0 = w_level1_d_flip_flop_inst_1_q;
assign q1 = w_level1_d_flip_flop_inst_2_q;
assign q2 = w_level1_d_flip_flop_inst_3_q;
assign q3 = w_level1_d_flip_flop_inst_4_q;
assign overflow = aux_not_21;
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
output led1_1,
output led2_1,
output led3_1,
output led4_1,
output led5_1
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
assign led1_1 = w_level5_modulo_counter_4bit_ic_inst_1_q0;
assign led2_1 = w_level5_modulo_counter_4bit_ic_inst_1_q1;
assign led3_1 = w_level5_modulo_counter_4bit_ic_inst_1_q2;
assign led4_1 = w_level5_modulo_counter_4bit_ic_inst_1_q3;
assign led5_1 = w_level5_modulo_counter_4bit_ic_inst_1_overflow;
endmodule
