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

// Module for load_mux0 (generated from level2_mux_2to1.panda)
module level2_mux_2to1 (
    input data0,
    input data1,
    input sel0,
    input enable,
    output out
);

reg aux_mux_1 = 1'b0;
wire aux_and_2;

// Internal logic
    //Multiplexer
    always @(*)
    begin
        case({sel0})
            1'd0: aux_mux_1 = data0;
            1'd1: aux_mux_1 = data1;
            default: aux_mux_1 = 1'b0;
        endcase
    end
    //End of Multiplexer
assign aux_and_2 = (aux_mux_1 & enable);

assign out = aux_and_2;
endmodule

// Module for LEVEL4_BINARY_COUNTER_4BIT (generated from level4_binary_counter_4bit.panda)
module level4_binary_counter_4bit_ic (
    input clock,
    input countenable,
    input load,
    input reset,
    input data0,
    input data1,
    input data2,
    input data3,
    output q0,
    output q1,
    output q2,
    output q3
);

wire aux_not_2;
wire aux_xor_3;
// IC instance: load_mux0 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_4_out;
// IC instance: FF0 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_5_q;
wire w_level1_d_flip_flop_inst_5_q_bar;
wire aux_xor_6;
// IC instance: load_mux1 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_7_out;
// IC instance: FF1 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_8_q;
wire w_level1_d_flip_flop_inst_8_q_bar;
wire aux_and_9;
wire aux_xor_10;
// IC instance: load_mux2 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_11_out;
// IC instance: FF2 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_12_q;
wire w_level1_d_flip_flop_inst_12_q_bar;
wire aux_and_13;
wire aux_xor_14;
// IC instance: load_mux3 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_15_out;
// IC instance: FF3 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_16_q;
wire w_level1_d_flip_flop_inst_16_q_bar;
wire aux_and_17;

// Internal logic
assign aux_not_2 = ~reset;
assign aux_xor_3 = (w_level1_d_flip_flop_inst_5_q ^ countenable);
level2_mux_2to1 level2_mux_2to1_inst_4 (
    .data0(aux_xor_3),
    .data1(data0),
    .sel0(load),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_4_out)
);
level1_d_flip_flop level1_d_flip_flop_inst_5 (
    .d(w_level2_mux_2to1_inst_4_out),
    .clock(clock),
    .preset(1'b1),
    .clear(aux_not_2),
    .q(w_level1_d_flip_flop_inst_5_q),
    .q_bar(w_level1_d_flip_flop_inst_5_q_bar)
);
assign aux_xor_6 = (w_level1_d_flip_flop_inst_8_q ^ aux_and_9);
level2_mux_2to1 level2_mux_2to1_inst_7 (
    .data0(aux_xor_6),
    .data1(data1),
    .sel0(load),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_7_out)
);
level1_d_flip_flop level1_d_flip_flop_inst_8 (
    .d(w_level2_mux_2to1_inst_7_out),
    .clock(clock),
    .preset(1'b1),
    .clear(aux_not_2),
    .q(w_level1_d_flip_flop_inst_8_q),
    .q_bar(w_level1_d_flip_flop_inst_8_q_bar)
);
assign aux_and_9 = (countenable & w_level1_d_flip_flop_inst_5_q);
assign aux_xor_10 = (w_level1_d_flip_flop_inst_12_q ^ aux_and_13);
level2_mux_2to1 level2_mux_2to1_inst_11 (
    .data0(aux_xor_10),
    .data1(data2),
    .sel0(load),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_11_out)
);
level1_d_flip_flop level1_d_flip_flop_inst_12 (
    .d(w_level2_mux_2to1_inst_11_out),
    .clock(clock),
    .preset(1'b1),
    .clear(aux_not_2),
    .q(w_level1_d_flip_flop_inst_12_q),
    .q_bar(w_level1_d_flip_flop_inst_12_q_bar)
);
assign aux_and_13 = (aux_and_9 & w_level1_d_flip_flop_inst_8_q);
assign aux_xor_14 = (w_level1_d_flip_flop_inst_16_q ^ aux_and_17);
level2_mux_2to1 level2_mux_2to1_inst_15 (
    .data0(aux_xor_14),
    .data1(data3),
    .sel0(load),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_15_out)
);
level1_d_flip_flop level1_d_flip_flop_inst_16 (
    .d(w_level2_mux_2to1_inst_15_out),
    .clock(clock),
    .preset(1'b1),
    .clear(aux_not_2),
    .q(w_level1_d_flip_flop_inst_16_q),
    .q_bar(w_level1_d_flip_flop_inst_16_q_bar)
);
assign aux_and_17 = (aux_and_13 & w_level1_d_flip_flop_inst_12_q);

assign q0 = w_level1_d_flip_flop_inst_5_q;
assign q1 = w_level1_d_flip_flop_inst_8_q;
assign q2 = w_level1_d_flip_flop_inst_12_q;
assign q3 = w_level1_d_flip_flop_inst_16_q;
endmodule

module level4_binary_counter_4bit (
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
output led1_1,
output led2_1,
output led3_1,
output led4_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL4_BINARY_COUNTER_4BIT (level4_binary_counter_4bit_ic)
wire w_level4_binary_counter_4bit_ic_inst_1_q0;
wire w_level4_binary_counter_4bit_ic_inst_1_q1;
wire w_level4_binary_counter_4bit_ic_inst_1_q2;
wire w_level4_binary_counter_4bit_ic_inst_1_q3;


// Assigning aux variables. //
level4_binary_counter_4bit_ic level4_binary_counter_4bit_ic_inst_1 (
    .clock(input_switch1),
    .countenable(input_switch2),
    .load(input_switch3),
    .reset(input_switch4),
    .data0(input_switch5),
    .data1(input_switch6),
    .data2(input_switch7),
    .data3(input_switch8),
    .q0(w_level4_binary_counter_4bit_ic_inst_1_q0),
    .q1(w_level4_binary_counter_4bit_ic_inst_1_q1),
    .q2(w_level4_binary_counter_4bit_ic_inst_1_q2),
    .q3(w_level4_binary_counter_4bit_ic_inst_1_q3)
);

// Writing output data. //
assign led1_1 = w_level4_binary_counter_4bit_ic_inst_1_q0;
assign led2_1 = w_level4_binary_counter_4bit_ic_inst_1_q1;
assign led3_1 = w_level4_binary_counter_4bit_ic_inst_1_q2;
assign led4_1 = w_level4_binary_counter_4bit_ic_inst_1_q3;
endmodule
