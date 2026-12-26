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

// Module for LOAD (generated from level2_mux_2to1.panda)
module level2_mux_2to1 (
    input data0,
    input data1,
    input sel0,
    input enable,
    output out
);

reg aux_mux_1 = 1'b0;
wire aux_and_2;
wire aux_node_3;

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
assign aux_and_2 = (aux_mux_1 & aux_node_3);
assign aux_node_3 = enable;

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

wire aux_not_1;
wire aux_node_2;
wire aux_node_3;
wire aux_xor_4;
wire aux_node_5;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_6_out;
wire aux_node_7;
wire aux_node_8;
// IC instance: BIT 0 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_9_q;
wire w_level1_d_flip_flop_inst_9_q_bar;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_and_14;
wire aux_node_15;
wire aux_xor_16;
wire aux_node_17;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_18_out;
wire aux_node_19;
wire aux_node_20;
// IC instance: BIT 1 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_21_q;
wire w_level1_d_flip_flop_inst_21_q_bar;
wire aux_node_22;
wire aux_node_23;
wire aux_node_24;
wire aux_node_25;
wire aux_and_26;
wire aux_node_27;
wire aux_xor_28;
wire aux_node_29;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_30_out;
wire aux_node_31;
wire aux_node_32;
// IC instance: BIT 2 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_33_q;
wire w_level1_d_flip_flop_inst_33_q_bar;
wire aux_node_34;
wire aux_node_35;
wire aux_node_36;
wire aux_node_37;
wire aux_and_38;
wire aux_node_39;
wire aux_xor_40;
wire aux_node_41;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_42_out;
wire aux_node_43;
wire aux_node_44;
// IC instance: BIT 3 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_45_q;
wire w_level1_d_flip_flop_inst_45_q_bar;
wire aux_node_46;
wire aux_node_47;
wire aux_node_48;
wire aux_node_49;
wire aux_node_50;
wire aux_node_51;
wire aux_node_52;
wire aux_node_53;
wire aux_node_54;
wire aux_node_55;
wire aux_node_56;
wire aux_node_57;
wire aux_node_58;
wire aux_node_59;
wire aux_node_60;
wire aux_node_61;
wire aux_node_62;
wire aux_node_63;
wire aux_node_64;

// Internal logic
assign aux_not_1 = ~reset;
assign aux_node_2 = countenable;
assign aux_node_3 = aux_node_2;
assign aux_xor_4 = (aux_node_13 ^ aux_node_5);
assign aux_node_5 = aux_node_3;
level2_mux_2to1 level2_mux_2to1_inst_6 (
    .data0(aux_xor_4),
    .data1(aux_node_8),
    .sel0(aux_node_64),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_6_out)
);
assign aux_node_7 = data0;
assign aux_node_8 = aux_node_7;
level1_d_flip_flop level1_d_flip_flop_inst_9 (
    .d(w_level2_mux_2to1_inst_6_out),
    .clock(aux_node_54),
    .preset(1'b1),
    .clear(aux_node_59),
    .q(w_level1_d_flip_flop_inst_9_q),
    .q_bar(w_level1_d_flip_flop_inst_9_q_bar)
);
assign aux_node_10 = w_level1_d_flip_flop_inst_9_q;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_and_14 = (aux_node_15 & aux_node_5);
assign aux_node_15 = aux_node_12;
assign aux_xor_16 = (aux_node_25 ^ aux_node_17);
assign aux_node_17 = aux_and_14;
level2_mux_2to1 level2_mux_2to1_inst_18 (
    .data0(aux_xor_16),
    .data1(aux_node_20),
    .sel0(aux_node_63),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_18_out)
);
assign aux_node_19 = data1;
assign aux_node_20 = aux_node_19;
level1_d_flip_flop level1_d_flip_flop_inst_21 (
    .d(w_level2_mux_2to1_inst_18_out),
    .clock(aux_node_53),
    .preset(1'b1),
    .clear(aux_node_58),
    .q(w_level1_d_flip_flop_inst_21_q),
    .q_bar(w_level1_d_flip_flop_inst_21_q_bar)
);
assign aux_node_22 = w_level1_d_flip_flop_inst_21_q;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_24;
assign aux_and_26 = (aux_node_27 & aux_node_17);
assign aux_node_27 = aux_node_24;
assign aux_xor_28 = (aux_node_37 ^ aux_node_29);
assign aux_node_29 = aux_and_26;
level2_mux_2to1 level2_mux_2to1_inst_30 (
    .data0(aux_xor_28),
    .data1(aux_node_32),
    .sel0(aux_node_62),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_30_out)
);
assign aux_node_31 = data2;
assign aux_node_32 = aux_node_31;
level1_d_flip_flop level1_d_flip_flop_inst_33 (
    .d(w_level2_mux_2to1_inst_30_out),
    .clock(aux_node_52),
    .preset(1'b1),
    .clear(aux_node_57),
    .q(w_level1_d_flip_flop_inst_33_q),
    .q_bar(w_level1_d_flip_flop_inst_33_q_bar)
);
assign aux_node_34 = w_level1_d_flip_flop_inst_33_q;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_and_38 = (aux_node_39 & aux_node_29);
assign aux_node_39 = aux_node_36;
assign aux_xor_40 = (aux_node_49 ^ aux_node_41);
assign aux_node_41 = aux_and_38;
level2_mux_2to1 level2_mux_2to1_inst_42 (
    .data0(aux_xor_40),
    .data1(aux_node_44),
    .sel0(aux_node_61),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_42_out)
);
assign aux_node_43 = data3;
assign aux_node_44 = aux_node_43;
level1_d_flip_flop level1_d_flip_flop_inst_45 (
    .d(w_level2_mux_2to1_inst_42_out),
    .clock(aux_node_51),
    .preset(1'b1),
    .clear(aux_node_56),
    .q(w_level1_d_flip_flop_inst_45_q),
    .q_bar(w_level1_d_flip_flop_inst_45_q_bar)
);
assign aux_node_46 = w_level1_d_flip_flop_inst_45_q;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = clock;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = aux_not_1;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = load;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_node_62;
assign aux_node_64 = aux_node_63;

assign q0 = aux_node_10;
assign q1 = aux_node_22;
assign q2 = aux_node_34;
assign q3 = aux_node_46;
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
