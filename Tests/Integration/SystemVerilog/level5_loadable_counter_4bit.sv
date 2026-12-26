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

// Module for LEVEL5_LOADABLE_COUNTER_4BIT (generated from level5_loadable_counter_4bit.panda)
module level5_loadable_counter_4bit_ic (
    input clock,
    input load,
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
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_2_out;
wire aux_node_3;
wire aux_node_4;
// IC instance: BIT 0 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_5_q;
wire w_level1_d_flip_flop_inst_5_q_bar;
wire aux_node_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
wire aux_node_10;
wire aux_xor_11;
wire aux_node_12;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_13_out;
wire aux_node_14;
wire aux_node_15;
// IC instance: BIT 1 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_16_q;
wire w_level1_d_flip_flop_inst_16_q_bar;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_node_20;
wire aux_and_21;
wire aux_node_22;
wire aux_xor_23;
wire aux_node_24;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_25_out;
wire aux_node_26;
wire aux_node_27;
// IC instance: BIT 2 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_28_q;
wire w_level1_d_flip_flop_inst_28_q_bar;
wire aux_node_29;
wire aux_node_30;
wire aux_node_31;
wire aux_node_32;
wire aux_and_33;
wire aux_node_34;
wire aux_xor_35;
wire aux_node_36;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_37_out;
wire aux_node_38;
wire aux_node_39;
// IC instance: BIT 3 (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_40_q;
wire w_level1_d_flip_flop_inst_40_q_bar;
wire aux_node_41;
wire aux_node_42;
wire aux_node_43;
wire aux_node_44;
wire aux_node_45;
wire aux_node_46;
wire aux_node_47;
wire aux_node_48;
wire aux_node_49;
wire aux_node_50;
wire aux_node_51;
wire aux_node_52;
wire aux_node_53;
wire aux_node_54;

// Internal logic
assign aux_not_1 = ~aux_node_9;
level2_mux_2to1 level2_mux_2to1_inst_2 (
    .data0(aux_not_1),
    .data1(aux_node_4),
    .sel0(aux_node_54),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_2_out)
);
assign aux_node_3 = data0;
assign aux_node_4 = aux_node_3;
level1_d_flip_flop level1_d_flip_flop_inst_5 (
    .d(w_level2_mux_2to1_inst_2_out),
    .clock(aux_node_49),
    .preset(1'b1),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_5_q),
    .q_bar(w_level1_d_flip_flop_inst_5_q_bar)
);
assign aux_node_6 = w_level1_d_flip_flop_inst_5_q;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = aux_node_8;
assign aux_xor_11 = (aux_node_20 ^ aux_node_12);
assign aux_node_12 = aux_node_10;
level2_mux_2to1 level2_mux_2to1_inst_13 (
    .data0(aux_xor_11),
    .data1(aux_node_15),
    .sel0(aux_node_53),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_13_out)
);
assign aux_node_14 = data1;
assign aux_node_15 = aux_node_14;
level1_d_flip_flop level1_d_flip_flop_inst_16 (
    .d(w_level2_mux_2to1_inst_13_out),
    .clock(aux_node_48),
    .preset(1'b1),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_16_q),
    .q_bar(w_level1_d_flip_flop_inst_16_q_bar)
);
assign aux_node_17 = w_level1_d_flip_flop_inst_16_q;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_and_21 = (aux_node_22 & aux_node_12);
assign aux_node_22 = aux_node_19;
assign aux_xor_23 = (aux_node_32 ^ aux_node_24);
assign aux_node_24 = aux_and_21;
level2_mux_2to1 level2_mux_2to1_inst_25 (
    .data0(aux_xor_23),
    .data1(aux_node_27),
    .sel0(aux_node_52),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_25_out)
);
assign aux_node_26 = data2;
assign aux_node_27 = aux_node_26;
level1_d_flip_flop level1_d_flip_flop_inst_28 (
    .d(w_level2_mux_2to1_inst_25_out),
    .clock(aux_node_47),
    .preset(1'b1),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_28_q),
    .q_bar(w_level1_d_flip_flop_inst_28_q_bar)
);
assign aux_node_29 = w_level1_d_flip_flop_inst_28_q;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_and_33 = (aux_node_34 & aux_node_24);
assign aux_node_34 = aux_node_31;
assign aux_xor_35 = (aux_node_44 ^ aux_node_36);
assign aux_node_36 = aux_and_33;
level2_mux_2to1 level2_mux_2to1_inst_37 (
    .data0(aux_xor_35),
    .data1(aux_node_39),
    .sel0(aux_node_51),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_37_out)
);
assign aux_node_38 = data3;
assign aux_node_39 = aux_node_38;
level1_d_flip_flop level1_d_flip_flop_inst_40 (
    .d(w_level2_mux_2to1_inst_37_out),
    .clock(aux_node_46),
    .preset(1'b1),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_40_q),
    .q_bar(w_level1_d_flip_flop_inst_40_q_bar)
);
assign aux_node_41 = w_level1_d_flip_flop_inst_40_q;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = clock;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = load;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = aux_node_53;

assign q0 = aux_node_6;
assign q1 = aux_node_17;
assign q2 = aux_node_29;
assign q3 = aux_node_41;
endmodule

module level5_loadable_counter_4bit (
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
output led4_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL5_LOADABLE_COUNTER_4BIT (level5_loadable_counter_4bit_ic)
wire w_level5_loadable_counter_4bit_ic_inst_1_q0;
wire w_level5_loadable_counter_4bit_ic_inst_1_q1;
wire w_level5_loadable_counter_4bit_ic_inst_1_q2;
wire w_level5_loadable_counter_4bit_ic_inst_1_q3;


// Assigning aux variables. //
level5_loadable_counter_4bit_ic level5_loadable_counter_4bit_ic_inst_1 (
    .clock(input_switch1),
    .load(input_switch2),
    .data0(input_switch3),
    .data1(input_switch4),
    .data2(input_switch5),
    .data3(input_switch6),
    .q0(w_level5_loadable_counter_4bit_ic_inst_1_q0),
    .q1(w_level5_loadable_counter_4bit_ic_inst_1_q1),
    .q2(w_level5_loadable_counter_4bit_ic_inst_1_q2),
    .q3(w_level5_loadable_counter_4bit_ic_inst_1_q3)
);

// Writing output data. //
assign led1_1 = w_level5_loadable_counter_4bit_ic_inst_1_q0;
assign led2_1 = w_level5_loadable_counter_4bit_ic_inst_1_q1;
assign led3_1 = w_level5_loadable_counter_4bit_ic_inst_1_q2;
assign led4_1 = w_level5_loadable_counter_4bit_ic_inst_1_q3;
endmodule
