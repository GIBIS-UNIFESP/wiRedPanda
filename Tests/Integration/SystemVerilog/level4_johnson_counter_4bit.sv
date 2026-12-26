// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for FF (generated from level1_d_flip_flop.panda)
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

// Module for HOLD (generated from level2_mux_2to1.panda)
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

// Module for LEVEL4_JOHNSON_COUNTER_4BIT (generated from level4_johnson_counter_4bit.panda)
module level4_johnson_counter_4bit_ic (
    input clock,
    input countenable,
    input load,
    input init,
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
// IC instance: HOLD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_2_out;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_3_out;
// IC instance: FF (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_4_q;
wire w_level1_d_flip_flop_inst_4_q_bar;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
// IC instance: HOLD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_20_out;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_21_out;
// IC instance: FF (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_22_q;
wire w_level1_d_flip_flop_inst_22_q_bar;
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
wire aux_node_35;
wire aux_node_36;
wire aux_node_37;
// IC instance: HOLD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_38_out;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_39_out;
// IC instance: FF (level1_d_flip_flop)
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
wire aux_node_55;
// IC instance: HOLD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_56_out;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_57_out;
// IC instance: FF (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_58_q;
wire w_level1_d_flip_flop_inst_58_q_bar;
wire aux_node_59;
wire aux_node_60;
wire aux_node_61;
wire aux_node_62;
wire aux_node_63;
wire aux_node_64;
wire aux_node_65;
wire aux_node_66;
wire aux_node_67;
wire aux_node_68;
wire aux_node_69;
wire aux_node_70;
wire aux_node_71;
wire aux_node_72;
wire aux_not_73;
wire aux_node_74;
wire aux_node_75;
wire aux_node_76;
wire aux_or_77;
wire aux_and_78;
wire aux_node_79;
wire aux_node_80;
wire aux_node_81;
wire aux_node_82;
wire aux_node_83;
wire aux_node_84;
wire aux_node_85;

// Internal logic
assign aux_not_1 = ~init;
level2_mux_2to1 level2_mux_2to1_inst_2 (
    .data0(aux_node_19),
    .data1(aux_node_76),
    .sel0(aux_node_6),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_2_out)
);
level2_mux_2to1 level2_mux_2to1_inst_3 (
    .data0(w_level2_mux_2to1_inst_2_out),
    .data1(aux_node_8),
    .sel0(aux_node_10),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_3_out)
);
level1_d_flip_flop level1_d_flip_flop_inst_4 (
    .d(w_level2_mux_2to1_inst_3_out),
    .clock(aux_node_12),
    .preset(aux_node_14),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_4_q),
    .q_bar(w_level1_d_flip_flop_inst_4_q_bar)
);
assign aux_node_5 = countenable;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = data0;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = load;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = clock;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_not_1;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = w_level1_d_flip_flop_inst_4_q;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_18;
level2_mux_2to1 level2_mux_2to1_inst_20 (
    .data0(aux_node_37),
    .data1(aux_node_16),
    .sel0(aux_node_24),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_20_out)
);
level2_mux_2to1 level2_mux_2to1_inst_21 (
    .data0(w_level2_mux_2to1_inst_20_out),
    .data1(aux_node_26),
    .sel0(aux_node_28),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_21_out)
);
level1_d_flip_flop level1_d_flip_flop_inst_22 (
    .d(w_level2_mux_2to1_inst_21_out),
    .clock(aux_node_30),
    .preset(1'b1),
    .clear(aux_node_32),
    .q(w_level1_d_flip_flop_inst_22_q),
    .q_bar(w_level1_d_flip_flop_inst_22_q_bar)
);
assign aux_node_23 = aux_node_5;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = data1;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_9;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_11;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_13;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = w_level1_d_flip_flop_inst_22_q;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
level2_mux_2to1 level2_mux_2to1_inst_38 (
    .data0(aux_node_55),
    .data1(aux_and_78),
    .sel0(aux_node_42),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_38_out)
);
level2_mux_2to1 level2_mux_2to1_inst_39 (
    .data0(w_level2_mux_2to1_inst_38_out),
    .data1(aux_node_44),
    .sel0(aux_node_46),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_39_out)
);
level1_d_flip_flop level1_d_flip_flop_inst_40 (
    .d(w_level2_mux_2to1_inst_39_out),
    .clock(aux_node_48),
    .preset(1'b1),
    .clear(aux_node_50),
    .q(w_level1_d_flip_flop_inst_40_q),
    .q_bar(w_level1_d_flip_flop_inst_40_q_bar)
);
assign aux_node_41 = aux_node_23;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = data2;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = aux_node_27;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_29;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_31;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = w_level1_d_flip_flop_inst_40_q;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = aux_node_54;
level2_mux_2to1 level2_mux_2to1_inst_56 (
    .data0(aux_node_72),
    .data1(aux_node_52),
    .sel0(aux_node_60),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_56_out)
);
level2_mux_2to1 level2_mux_2to1_inst_57 (
    .data0(w_level2_mux_2to1_inst_56_out),
    .data1(aux_node_62),
    .sel0(aux_node_64),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_57_out)
);
level1_d_flip_flop level1_d_flip_flop_inst_58 (
    .d(w_level2_mux_2to1_inst_57_out),
    .clock(aux_node_66),
    .preset(1'b1),
    .clear(aux_node_68),
    .q(w_level1_d_flip_flop_inst_58_q),
    .q_bar(w_level1_d_flip_flop_inst_58_q_bar)
);
assign aux_node_59 = aux_node_41;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = data3;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_node_45;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = aux_node_47;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = aux_node_49;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = w_level1_d_flip_flop_inst_58_q;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = aux_node_70;
assign aux_node_72 = aux_node_71;
assign aux_not_73 = ~aux_node_74;
assign aux_node_74 = aux_node_70;
assign aux_node_75 = aux_not_73;
assign aux_node_76 = aux_node_75;
assign aux_or_77 = (aux_node_80 | aux_node_83);
assign aux_and_78 = (aux_node_34 & aux_node_85);
assign aux_node_79 = aux_node_54;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = aux_node_17;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = aux_node_82;
assign aux_node_84 = aux_or_77;
assign aux_node_85 = aux_node_84;

assign q0 = aux_node_15;
assign q1 = aux_node_33;
assign q2 = aux_node_51;
assign q3 = aux_node_69;
endmodule

module level4_johnson_counter_4bit (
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
// IC instance: LEVEL4_JOHNSON_COUNTER_4BIT (level4_johnson_counter_4bit_ic)
wire w_level4_johnson_counter_4bit_ic_inst_1_q0;
wire w_level4_johnson_counter_4bit_ic_inst_1_q1;
wire w_level4_johnson_counter_4bit_ic_inst_1_q2;
wire w_level4_johnson_counter_4bit_ic_inst_1_q3;


// Assigning aux variables. //
level4_johnson_counter_4bit_ic level4_johnson_counter_4bit_ic_inst_1 (
    .clock(input_switch1),
    .countenable(input_switch2),
    .load(input_switch3),
    .init(input_switch4),
    .data0(input_switch5),
    .data1(input_switch6),
    .data2(input_switch7),
    .data3(input_switch8),
    .q0(w_level4_johnson_counter_4bit_ic_inst_1_q0),
    .q1(w_level4_johnson_counter_4bit_ic_inst_1_q1),
    .q2(w_level4_johnson_counter_4bit_ic_inst_1_q2),
    .q3(w_level4_johnson_counter_4bit_ic_inst_1_q3)
);

// Writing output data. //
assign led1_1 = w_level4_johnson_counter_4bit_ic_inst_1_q0;
assign led2_1 = w_level4_johnson_counter_4bit_ic_inst_1_q1;
assign led3_1 = w_level4_johnson_counter_4bit_ic_inst_1_q2;
assign led4_1 = w_level4_johnson_counter_4bit_ic_inst_1_q3;
endmodule
