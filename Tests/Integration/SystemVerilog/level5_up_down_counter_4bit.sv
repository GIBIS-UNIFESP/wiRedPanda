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

// Module for LEVEL5_UP_DOWN_COUNTER_4BIT (generated from level5_up_down_counter_4bit.panda)
module level5_up_down_counter_4bit_ic (
    input clock,
    input direction,
    input enable,
    input reset,
    output q0,
    output q1,
    output q2,
    output q3
);

wire aux_xnor_1;
wire aux_xnor_2;
wire aux_xnor_3;
wire aux_and_4;
wire aux_and_5;
wire aux_and_6;
wire aux_xor_7;
wire aux_xor_8;
wire aux_xor_9;
wire aux_xor_10;
wire aux_not_11;
// IC instance: FF0 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_13_q;
wire w_level1_d_flip_flop_inst_13_q_bar;
// IC instance: FF1 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_14_q;
wire w_level1_d_flip_flop_inst_14_q_bar;
// IC instance: FF2 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_15_q;
wire w_level1_d_flip_flop_inst_15_q_bar;
// IC instance: FF3 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_16_q;
wire w_level1_d_flip_flop_inst_16_q_bar;

// Internal logic
assign aux_xnor_1 = ~(w_level1_d_flip_flop_inst_13_q ^ direction);
assign aux_xnor_2 = ~(w_level1_d_flip_flop_inst_14_q ^ direction);
assign aux_xnor_3 = ~(w_level1_d_flip_flop_inst_15_q ^ direction);
assign aux_and_4 = (enable & aux_xnor_1);
assign aux_and_5 = (aux_and_4 & aux_xnor_2);
assign aux_and_6 = (aux_and_5 & aux_xnor_3);
assign aux_xor_7 = (w_level1_d_flip_flop_inst_13_q ^ enable);
assign aux_xor_8 = (w_level1_d_flip_flop_inst_14_q ^ aux_and_4);
assign aux_xor_9 = (w_level1_d_flip_flop_inst_15_q ^ aux_and_5);
assign aux_xor_10 = (w_level1_d_flip_flop_inst_16_q ^ aux_and_6);
assign aux_not_11 = ~reset;
level1_d_flip_flop level1_d_flip_flop_inst_13 (
    .d(aux_xor_7),
    .clock(clock),
    .preset(1'b1),
    .clear(aux_not_11),
    .q(w_level1_d_flip_flop_inst_13_q),
    .q_bar(w_level1_d_flip_flop_inst_13_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_14 (
    .d(aux_xor_8),
    .clock(clock),
    .preset(1'b1),
    .clear(aux_not_11),
    .q(w_level1_d_flip_flop_inst_14_q),
    .q_bar(w_level1_d_flip_flop_inst_14_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_15 (
    .d(aux_xor_9),
    .clock(clock),
    .preset(1'b1),
    .clear(aux_not_11),
    .q(w_level1_d_flip_flop_inst_15_q),
    .q_bar(w_level1_d_flip_flop_inst_15_q_bar)
);
level1_d_flip_flop level1_d_flip_flop_inst_16 (
    .d(aux_xor_10),
    .clock(clock),
    .preset(1'b1),
    .clear(aux_not_11),
    .q(w_level1_d_flip_flop_inst_16_q),
    .q_bar(w_level1_d_flip_flop_inst_16_q_bar)
);

assign q0 = w_level1_d_flip_flop_inst_13_q;
assign q1 = w_level1_d_flip_flop_inst_14_q;
assign q2 = w_level1_d_flip_flop_inst_15_q;
assign q3 = w_level1_d_flip_flop_inst_16_q;
endmodule

module level5_up_down_counter_4bit (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL5_UP_DOWN_COUNTER_4BIT (level5_up_down_counter_4bit_ic)
wire w_level5_up_down_counter_4bit_ic_inst_1_q0;
wire w_level5_up_down_counter_4bit_ic_inst_1_q1;
wire w_level5_up_down_counter_4bit_ic_inst_1_q2;
wire w_level5_up_down_counter_4bit_ic_inst_1_q3;


// Assigning aux variables. //
level5_up_down_counter_4bit_ic level5_up_down_counter_4bit_ic_inst_1 (
    .clock(input_switch1),
    .direction(input_switch2),
    .enable(input_switch3),
    .reset(input_switch4),
    .q0(w_level5_up_down_counter_4bit_ic_inst_1_q0),
    .q1(w_level5_up_down_counter_4bit_ic_inst_1_q1),
    .q2(w_level5_up_down_counter_4bit_ic_inst_1_q2),
    .q3(w_level5_up_down_counter_4bit_ic_inst_1_q3)
);

// Writing output data. //
assign led1_1 = w_level5_up_down_counter_4bit_ic_inst_1_q0;
assign led2_1 = w_level5_up_down_counter_4bit_ic_inst_1_q1;
assign led3_1 = w_level5_up_down_counter_4bit_ic_inst_1_q2;
assign led4_1 = w_level5_up_down_counter_4bit_ic_inst_1_q3;
endmodule
