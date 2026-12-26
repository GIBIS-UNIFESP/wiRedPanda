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

// Module for LEVEL4_RING_COUNTER_4BIT (generated from level4_ring_counter_4bit.panda)
module level4_ring_counter_4bit_ic (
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
wire aux_nor_2;
wire aux_node_3;
wire aux_node_4;
// IC instance: HOLD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_5_out;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_6_out;
// IC instance: FF (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_7_q;
wire w_level1_d_flip_flop_inst_7_q_bar;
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
wire aux_node_20;
wire aux_node_21;
wire aux_node_22;
wire aux_node_23;
// IC instance: HOLD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_24_out;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_25_out;
// IC instance: FF (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_26_q;
wire w_level1_d_flip_flop_inst_26_q_bar;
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
wire aux_node_40;
wire aux_node_41;
wire aux_node_42;
// IC instance: HOLD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_43_out;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_44_out;
// IC instance: FF (level1_d_flip_flop)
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
// IC instance: HOLD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_62_out;
// IC instance: LOAD (level2_mux_2to1)
wire w_level2_mux_2to1_inst_63_out;
// IC instance: FF (level1_d_flip_flop)
wire w_level1_d_flip_flop_inst_64_q;
wire w_level1_d_flip_flop_inst_64_q_bar;
wire aux_node_65;
wire aux_node_66;
wire aux_node_67;
wire aux_node_68;
wire aux_node_69;
wire aux_node_70;
wire aux_node_71;
wire aux_node_72;
wire aux_node_73;
wire aux_node_74;
wire aux_node_75;
wire aux_node_76;
wire aux_node_77;
wire aux_node_78;

// Internal logic
assign aux_not_1 = ~init;
assign aux_nor_2 = ~(aux_node_23 | aux_node_42 | aux_node_61);
assign aux_node_3 = aux_nor_2;
assign aux_node_4 = aux_node_3;
level2_mux_2to1 level2_mux_2to1_inst_5 (
    .data0(aux_node_22),
    .data1(aux_node_4),
    .sel0(aux_node_9),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_5_out)
);
level2_mux_2to1 level2_mux_2to1_inst_6 (
    .data0(w_level2_mux_2to1_inst_5_out),
    .data1(aux_node_11),
    .sel0(aux_node_13),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_6_out)
);
level1_d_flip_flop level1_d_flip_flop_inst_7 (
    .d(w_level2_mux_2to1_inst_6_out),
    .clock(aux_node_15),
    .preset(aux_node_17),
    .clear(1'b1),
    .q(w_level1_d_flip_flop_inst_7_q),
    .q_bar(w_level1_d_flip_flop_inst_7_q_bar)
);
assign aux_node_8 = countenable;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = data0;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = load;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = clock;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_not_1;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = w_level1_d_flip_flop_inst_7_q;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_20;
level2_mux_2to1 level2_mux_2to1_inst_24 (
    .data0(aux_node_41),
    .data1(aux_node_19),
    .sel0(aux_node_28),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_24_out)
);
level2_mux_2to1 level2_mux_2to1_inst_25 (
    .data0(w_level2_mux_2to1_inst_24_out),
    .data1(aux_node_30),
    .sel0(aux_node_32),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_25_out)
);
level1_d_flip_flop level1_d_flip_flop_inst_26 (
    .d(w_level2_mux_2to1_inst_25_out),
    .clock(aux_node_34),
    .preset(1'b1),
    .clear(aux_node_36),
    .q(w_level1_d_flip_flop_inst_26_q),
    .q_bar(w_level1_d_flip_flop_inst_26_q_bar)
);
assign aux_node_27 = aux_node_8;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = data1;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_12;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_14;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_16;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = w_level1_d_flip_flop_inst_26_q;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_39;
level2_mux_2to1 level2_mux_2to1_inst_43 (
    .data0(aux_node_60),
    .data1(aux_node_38),
    .sel0(aux_node_47),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_43_out)
);
level2_mux_2to1 level2_mux_2to1_inst_44 (
    .data0(w_level2_mux_2to1_inst_43_out),
    .data1(aux_node_49),
    .sel0(aux_node_51),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_44_out)
);
level1_d_flip_flop level1_d_flip_flop_inst_45 (
    .d(w_level2_mux_2to1_inst_44_out),
    .clock(aux_node_53),
    .preset(1'b1),
    .clear(aux_node_55),
    .q(w_level1_d_flip_flop_inst_45_q),
    .q_bar(w_level1_d_flip_flop_inst_45_q_bar)
);
assign aux_node_46 = aux_node_27;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = data2;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_31;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_33;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = aux_node_35;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = w_level1_d_flip_flop_inst_45_q;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = aux_node_58;
level2_mux_2to1 level2_mux_2to1_inst_62 (
    .data0(aux_node_78),
    .data1(aux_node_57),
    .sel0(aux_node_66),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_62_out)
);
level2_mux_2to1 level2_mux_2to1_inst_63 (
    .data0(w_level2_mux_2to1_inst_62_out),
    .data1(aux_node_68),
    .sel0(aux_node_70),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_63_out)
);
level1_d_flip_flop level1_d_flip_flop_inst_64 (
    .d(w_level2_mux_2to1_inst_63_out),
    .clock(aux_node_72),
    .preset(1'b1),
    .clear(aux_node_74),
    .q(w_level1_d_flip_flop_inst_64_q),
    .q_bar(w_level1_d_flip_flop_inst_64_q_bar)
);
assign aux_node_65 = aux_node_46;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = data3;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = aux_node_50;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = aux_node_52;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = aux_node_54;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = w_level1_d_flip_flop_inst_64_q;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = aux_node_77;

assign q0 = aux_node_18;
assign q1 = aux_node_37;
assign q2 = aux_node_56;
assign q3 = aux_node_75;
endmodule

module level4_ring_counter_4bit (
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
// IC instance: LEVEL4_RING_COUNTER_4BIT (level4_ring_counter_4bit_ic)
wire w_level4_ring_counter_4bit_ic_inst_1_q0;
wire w_level4_ring_counter_4bit_ic_inst_1_q1;
wire w_level4_ring_counter_4bit_ic_inst_1_q2;
wire w_level4_ring_counter_4bit_ic_inst_1_q3;


// Assigning aux variables. //
level4_ring_counter_4bit_ic level4_ring_counter_4bit_ic_inst_1 (
    .clock(input_switch1),
    .countenable(input_switch2),
    .load(input_switch3),
    .init(input_switch4),
    .data0(input_switch5),
    .data1(input_switch6),
    .data2(input_switch7),
    .data3(input_switch8),
    .q0(w_level4_ring_counter_4bit_ic_inst_1_q0),
    .q1(w_level4_ring_counter_4bit_ic_inst_1_q1),
    .q2(w_level4_ring_counter_4bit_ic_inst_1_q2),
    .q3(w_level4_ring_counter_4bit_ic_inst_1_q3)
);

// Writing output data. //
assign led1_1 = w_level4_ring_counter_4bit_ic_inst_1_q0;
assign led2_1 = w_level4_ring_counter_4bit_ic_inst_1_q1;
assign led3_1 = w_level4_ring_counter_4bit_ic_inst_1_q2;
assign led4_1 = w_level4_ring_counter_4bit_ic_inst_1_q3;
endmodule
