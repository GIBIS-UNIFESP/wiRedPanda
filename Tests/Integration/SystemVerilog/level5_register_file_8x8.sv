// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for WHICH WORD (generated from level2_decoder_2to4.panda)
module level2_decoder_2to4 (
    input addr0,
    input addr1,
    input enable,
    output out0,
    output out1,
    output out2,
    output out3
);

wire aux_and_1;
wire aux_and_2;
wire aux_and_3;
wire aux_and_4;
wire aux_node_5;
wire aux_not_6;
wire aux_node_7;
wire aux_node_8;
wire aux_node_9;
wire aux_node_10;
wire aux_node_11;
wire aux_not_12;
wire aux_node_13;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_node_20;
wire aux_node_21;

// Internal logic
assign aux_and_1 = (aux_node_7 & aux_node_13 & aux_node_18);
assign aux_and_2 = (aux_node_9 & aux_node_14 & aux_node_19);
assign aux_and_3 = (aux_node_8 & aux_node_15 & aux_node_20);
assign aux_and_4 = (aux_node_10 & aux_node_16 & aux_node_21);
assign aux_node_5 = addr0;
assign aux_not_6 = ~aux_node_5;
assign aux_node_7 = aux_not_6;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = aux_node_5;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = addr1;
assign aux_not_12 = ~aux_node_11;
assign aux_node_13 = aux_not_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_11;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = enable;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;

assign out0 = aux_and_1;
assign out1 = aux_and_2;
assign out2 = aux_and_3;
assign out3 = aux_and_4;
endmodule

// Module for BIT 0 (generated from level2_mux_2to1.panda)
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

// Module for Q OR DATA (generated from level4_bus_mux_4bit.panda)
module level4_bus_mux_4bit (
    input in00,
    input in01,
    input in02,
    input in03,
    input in10,
    input in11,
    input in12,
    input in13,
    input sel,
    output out0,
    output out1,
    output out2,
    output out3
);

// IC instance: BIT 0 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_1_out;
// IC instance: BIT 1 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_2_out;
// IC instance: BIT 2 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_3_out;
// IC instance: BIT 3 (level2_mux_2to1)
wire w_level2_mux_2to1_inst_4_out;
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

// Internal logic
level2_mux_2to1 level2_mux_2to1_inst_1 (
    .data0(in00),
    .data1(aux_node_6),
    .sel0(aux_node_17),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_1_out)
);
level2_mux_2to1 level2_mux_2to1_inst_2 (
    .data0(in01),
    .data1(aux_node_8),
    .sel0(aux_node_16),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_2_out)
);
level2_mux_2to1 level2_mux_2to1_inst_3 (
    .data0(in02),
    .data1(aux_node_10),
    .sel0(aux_node_15),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_3_out)
);
level2_mux_2to1 level2_mux_2to1_inst_4 (
    .data0(in03),
    .data1(aux_node_12),
    .sel0(aux_node_14),
    .enable(1'b1),
    .out(w_level2_mux_2to1_inst_4_out)
);
assign aux_node_5 = in10;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = in11;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = in12;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = in13;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = sel;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;

assign out0 = w_level2_mux_2to1_inst_1_out;
assign out1 = w_level2_mux_2to1_inst_2_out;
assign out2 = w_level2_mux_2to1_inst_3_out;
assign out3 = w_level2_mux_2to1_inst_4_out;
endmodule

// Module for READ 1 (generated from level4_bus_mux_8bit.panda)
module level4_bus_mux_8bit (
    input in00,
    input in01,
    input in02,
    input in03,
    input in04,
    input in05,
    input in06,
    input in07,
    input in10,
    input in11,
    input in12,
    input in13,
    input in14,
    input in15,
    input in16,
    input in17,
    input sel,
    output out0,
    output out1,
    output out2,
    output out3,
    output out4,
    output out5,
    output out6,
    output out7
);

// IC instance: BITS 0 TO 3 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_1_out0;
wire w_level4_bus_mux_4bit_inst_1_out1;
wire w_level4_bus_mux_4bit_inst_1_out2;
wire w_level4_bus_mux_4bit_inst_1_out3;
// IC instance: BITS 4 TO 7 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_2_out0;
wire w_level4_bus_mux_4bit_inst_2_out1;
wire w_level4_bus_mux_4bit_inst_2_out2;
wire w_level4_bus_mux_4bit_inst_2_out3;
wire aux_node_3;
wire aux_node_4;
wire aux_node_5;

// Internal logic
level4_bus_mux_4bit level4_bus_mux_4bit_inst_1 (
    .in00(in00),
    .in01(in01),
    .in02(in02),
    .in03(in03),
    .in10(in10),
    .in11(in11),
    .in12(in12),
    .in13(in13),
    .sel(aux_node_5),
    .out0(w_level4_bus_mux_4bit_inst_1_out0),
    .out1(w_level4_bus_mux_4bit_inst_1_out1),
    .out2(w_level4_bus_mux_4bit_inst_1_out2),
    .out3(w_level4_bus_mux_4bit_inst_1_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_2 (
    .in00(in04),
    .in01(in05),
    .in02(in06),
    .in03(in07),
    .in10(in14),
    .in11(in15),
    .in12(in16),
    .in13(in17),
    .sel(aux_node_4),
    .out0(w_level4_bus_mux_4bit_inst_2_out0),
    .out1(w_level4_bus_mux_4bit_inst_2_out1),
    .out2(w_level4_bus_mux_4bit_inst_2_out2),
    .out3(w_level4_bus_mux_4bit_inst_2_out3)
);
assign aux_node_3 = sel;
assign aux_node_4 = aux_node_3;
assign aux_node_5 = aux_node_4;

assign out0 = w_level4_bus_mux_4bit_inst_1_out0;
assign out1 = w_level4_bus_mux_4bit_inst_1_out1;
assign out2 = w_level4_bus_mux_4bit_inst_1_out2;
assign out3 = w_level4_bus_mux_4bit_inst_1_out3;
assign out4 = w_level4_bus_mux_4bit_inst_2_out0;
assign out5 = w_level4_bus_mux_4bit_inst_2_out1;
assign out6 = w_level4_bus_mux_4bit_inst_2_out2;
assign out7 = w_level4_bus_mux_4bit_inst_2_out3;
endmodule

// Module for WORD 0 (generated from level4_register_4bit.panda)
module level4_register_4bit (
    input data0,
    input data1,
    input data2,
    input data3,
    input clock,
    input writeenable,
    input reset,
    output q0,
    output q1,
    output q2,
    output q3
);

// IC instance: Q OR DATA (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_1_out0;
wire w_level4_bus_mux_4bit_inst_1_out1;
wire w_level4_bus_mux_4bit_inst_1_out2;
wire w_level4_bus_mux_4bit_inst_1_out3;
reg aux_d_flip_flop_2_0_q = 1'b0;
reg aux_d_flip_flop_2_1_q = 1'b1;
reg aux_d_flip_flop_3_0_q = 1'b0;
reg aux_d_flip_flop_3_1_q = 1'b1;
reg aux_d_flip_flop_4_0_q = 1'b0;
reg aux_d_flip_flop_4_1_q = 1'b1;
reg aux_d_flip_flop_5_0_q = 1'b0;
reg aux_d_flip_flop_5_1_q = 1'b1;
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
wire aux_node_35;
wire aux_node_36;
wire aux_node_37;
wire aux_node_38;
wire aux_node_39;
wire aux_node_40;
wire aux_node_41;
wire aux_node_42;
wire aux_not_43;
wire aux_node_44;
wire aux_node_45;
wire aux_node_46;
wire aux_node_47;
wire aux_node_48;
wire aux_node_49;
wire aux_node_50;
wire aux_node_51;
wire aux_node_52;

// Internal logic
level4_bus_mux_4bit level4_bus_mux_4bit_inst_1 (
    .in00(aux_node_13),
    .in01(aux_node_21),
    .in02(aux_node_29),
    .in03(aux_node_37),
    .in10(aux_node_9),
    .in11(aux_node_15),
    .in12(aux_node_23),
    .in13(aux_node_31),
    .sel(aux_node_7),
    .out0(w_level4_bus_mux_4bit_inst_1_out0),
    .out1(w_level4_bus_mux_4bit_inst_1_out1),
    .out2(w_level4_bus_mux_4bit_inst_1_out2),
    .out3(w_level4_bus_mux_4bit_inst_1_out3)
);
    //D FlipFlop
    always @(posedge aux_node_42 or negedge aux_node_52)
    begin
        if (~aux_node_52)
        begin
            aux_d_flip_flop_2_0_q <= 1'b0;
            aux_d_flip_flop_2_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_2_0_q <= w_level4_bus_mux_4bit_inst_1_out0;
            aux_d_flip_flop_2_1_q <= ~w_level4_bus_mux_4bit_inst_1_out0;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_41 or negedge aux_node_50)
    begin
        if (~aux_node_50)
        begin
            aux_d_flip_flop_3_0_q <= 1'b0;
            aux_d_flip_flop_3_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_3_0_q <= aux_node_17;
            aux_d_flip_flop_3_1_q <= ~aux_node_17;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_40 or negedge aux_node_48)
    begin
        if (~aux_node_48)
        begin
            aux_d_flip_flop_4_0_q <= 1'b0;
            aux_d_flip_flop_4_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_4_0_q <= aux_node_25;
            aux_d_flip_flop_4_1_q <= ~aux_node_25;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge aux_node_39 or negedge aux_node_46)
    begin
        if (~aux_node_46)
        begin
            aux_d_flip_flop_5_0_q <= 1'b0;
            aux_d_flip_flop_5_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_5_0_q <= aux_node_33;
            aux_d_flip_flop_5_1_q <= ~aux_node_33;
        end
    end
    //End of D FlipFlop
assign aux_node_6 = writeenable;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = data0;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = aux_d_flip_flop_2_0_q;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = data1;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = w_level4_bus_mux_4bit_inst_1_out1;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_d_flip_flop_3_0_q;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = data2;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = w_level4_bus_mux_4bit_inst_1_out2;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_d_flip_flop_4_0_q;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = data3;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = w_level4_bus_mux_4bit_inst_1_out3;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_d_flip_flop_5_0_q;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = clock;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_not_43 = ~reset;
assign aux_node_44 = aux_not_43;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_45;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_47;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_49;
assign aux_node_52 = aux_node_51;

assign q0 = aux_node_10;
assign q1 = aux_node_18;
assign q2 = aux_node_26;
assign q3 = aux_node_34;
endmodule

// Module for BITS 0-3 (generated from level5_register_file_4x4.panda)
module level5_register_file_4x4 (
    input writeaddr0,
    input writeaddr1,
    input readaddr10,
    input readaddr11,
    input readaddr20,
    input readaddr21,
    input datain0,
    input datain1,
    input datain2,
    input datain3,
    input writeenable,
    input clock,
    output readdata10,
    output readdata11,
    output readdata12,
    output readdata13,
    output readdata20,
    output readdata21,
    output readdata22,
    output readdata23
);

// IC instance: WORD 0 (level4_register_4bit)
wire w_level4_register_4bit_inst_1_q0;
wire w_level4_register_4bit_inst_1_q1;
wire w_level4_register_4bit_inst_1_q2;
wire w_level4_register_4bit_inst_1_q3;
// IC instance: WORD 1 (level4_register_4bit)
wire w_level4_register_4bit_inst_2_q0;
wire w_level4_register_4bit_inst_2_q1;
wire w_level4_register_4bit_inst_2_q2;
wire w_level4_register_4bit_inst_2_q3;
// IC instance: WORD 2 (level4_register_4bit)
wire w_level4_register_4bit_inst_3_q0;
wire w_level4_register_4bit_inst_3_q1;
wire w_level4_register_4bit_inst_3_q2;
wire w_level4_register_4bit_inst_3_q3;
// IC instance: WORD 3 (level4_register_4bit)
wire w_level4_register_4bit_inst_4_q0;
wire w_level4_register_4bit_inst_4_q1;
wire w_level4_register_4bit_inst_4_q2;
wire w_level4_register_4bit_inst_4_q3;
// IC instance: WHICH WORD (level2_decoder_2to4)
wire w_level2_decoder_2to4_inst_5_out0;
wire w_level2_decoder_2to4_inst_5_out1;
wire w_level2_decoder_2to4_inst_5_out2;
wire w_level2_decoder_2to4_inst_5_out3;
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
wire aux_node_35;
wire aux_node_36;
wire aux_node_37;
wire aux_node_38;
wire aux_node_39;
wire aux_node_40;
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
// IC instance: READ 1 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_53_out0;
wire w_level4_bus_mux_4bit_inst_53_out1;
wire w_level4_bus_mux_4bit_inst_53_out2;
wire w_level4_bus_mux_4bit_inst_53_out3;
// IC instance: READ 1 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_54_out0;
wire w_level4_bus_mux_4bit_inst_54_out1;
wire w_level4_bus_mux_4bit_inst_54_out2;
wire w_level4_bus_mux_4bit_inst_54_out3;
// IC instance: READ 1 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_55_out0;
wire w_level4_bus_mux_4bit_inst_55_out1;
wire w_level4_bus_mux_4bit_inst_55_out2;
wire w_level4_bus_mux_4bit_inst_55_out3;
wire aux_node_56;
wire aux_node_57;
wire aux_node_58;
wire aux_node_59;
wire aux_node_60;
// IC instance: READ 2 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_61_out0;
wire w_level4_bus_mux_4bit_inst_61_out1;
wire w_level4_bus_mux_4bit_inst_61_out2;
wire w_level4_bus_mux_4bit_inst_61_out3;
// IC instance: READ 2 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_62_out0;
wire w_level4_bus_mux_4bit_inst_62_out1;
wire w_level4_bus_mux_4bit_inst_62_out2;
wire w_level4_bus_mux_4bit_inst_62_out3;
// IC instance: READ 2 (level4_bus_mux_4bit)
wire w_level4_bus_mux_4bit_inst_63_out0;
wire w_level4_bus_mux_4bit_inst_63_out1;
wire w_level4_bus_mux_4bit_inst_63_out2;
wire w_level4_bus_mux_4bit_inst_63_out3;
wire aux_node_64;
wire aux_node_65;
wire aux_node_66;
wire aux_node_67;
wire aux_node_68;

// Internal logic
level4_register_4bit level4_register_4bit_inst_1 (
    .data0(aux_node_32),
    .data1(aux_node_37),
    .data2(aux_node_42),
    .data3(aux_node_47),
    .clock(aux_node_52),
    .writeenable(aux_node_15),
    .reset(1'b0),
    .q0(w_level4_register_4bit_inst_1_q0),
    .q1(w_level4_register_4bit_inst_1_q1),
    .q2(w_level4_register_4bit_inst_1_q2),
    .q3(w_level4_register_4bit_inst_1_q3)
);
level4_register_4bit level4_register_4bit_inst_2 (
    .data0(aux_node_31),
    .data1(aux_node_36),
    .data2(aux_node_41),
    .data3(aux_node_46),
    .clock(aux_node_51),
    .writeenable(aux_node_19),
    .reset(1'b0),
    .q0(w_level4_register_4bit_inst_2_q0),
    .q1(w_level4_register_4bit_inst_2_q1),
    .q2(w_level4_register_4bit_inst_2_q2),
    .q3(w_level4_register_4bit_inst_2_q3)
);
level4_register_4bit level4_register_4bit_inst_3 (
    .data0(aux_node_30),
    .data1(aux_node_35),
    .data2(aux_node_40),
    .data3(aux_node_45),
    .clock(aux_node_50),
    .writeenable(aux_node_23),
    .reset(1'b0),
    .q0(w_level4_register_4bit_inst_3_q0),
    .q1(w_level4_register_4bit_inst_3_q1),
    .q2(w_level4_register_4bit_inst_3_q2),
    .q3(w_level4_register_4bit_inst_3_q3)
);
level4_register_4bit level4_register_4bit_inst_4 (
    .data0(aux_node_29),
    .data1(aux_node_34),
    .data2(aux_node_39),
    .data3(aux_node_44),
    .clock(aux_node_49),
    .writeenable(aux_node_27),
    .reset(1'b0),
    .q0(w_level4_register_4bit_inst_4_q0),
    .q1(w_level4_register_4bit_inst_4_q1),
    .q2(w_level4_register_4bit_inst_4_q2),
    .q3(w_level4_register_4bit_inst_4_q3)
);
level2_decoder_2to4 level2_decoder_2to4_inst_5 (
    .addr0(aux_node_7),
    .addr1(aux_node_9),
    .enable(aux_node_11),
    .out0(w_level2_decoder_2to4_inst_5_out0),
    .out1(w_level2_decoder_2to4_inst_5_out1),
    .out2(w_level2_decoder_2to4_inst_5_out2),
    .out3(w_level2_decoder_2to4_inst_5_out3)
);
assign aux_node_6 = writeaddr0;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = writeaddr1;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = writeenable;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = w_level2_decoder_2to4_inst_5_out0;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = w_level2_decoder_2to4_inst_5_out1;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = w_level2_decoder_2to4_inst_5_out2;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = w_level2_decoder_2to4_inst_5_out3;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = datain0;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = datain1;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = datain2;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = datain3;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = clock;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_51;
level4_bus_mux_4bit level4_bus_mux_4bit_inst_53 (
    .in00(w_level4_register_4bit_inst_1_q0),
    .in01(w_level4_register_4bit_inst_1_q1),
    .in02(w_level4_register_4bit_inst_1_q2),
    .in03(w_level4_register_4bit_inst_1_q3),
    .in10(w_level4_register_4bit_inst_2_q0),
    .in11(w_level4_register_4bit_inst_2_q1),
    .in12(w_level4_register_4bit_inst_2_q2),
    .in13(w_level4_register_4bit_inst_2_q3),
    .sel(aux_node_58),
    .out0(w_level4_bus_mux_4bit_inst_53_out0),
    .out1(w_level4_bus_mux_4bit_inst_53_out1),
    .out2(w_level4_bus_mux_4bit_inst_53_out2),
    .out3(w_level4_bus_mux_4bit_inst_53_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_54 (
    .in00(w_level4_register_4bit_inst_3_q0),
    .in01(w_level4_register_4bit_inst_3_q1),
    .in02(w_level4_register_4bit_inst_3_q2),
    .in03(w_level4_register_4bit_inst_3_q3),
    .in10(w_level4_register_4bit_inst_4_q0),
    .in11(w_level4_register_4bit_inst_4_q1),
    .in12(w_level4_register_4bit_inst_4_q2),
    .in13(w_level4_register_4bit_inst_4_q3),
    .sel(aux_node_57),
    .out0(w_level4_bus_mux_4bit_inst_54_out0),
    .out1(w_level4_bus_mux_4bit_inst_54_out1),
    .out2(w_level4_bus_mux_4bit_inst_54_out2),
    .out3(w_level4_bus_mux_4bit_inst_54_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_55 (
    .in00(w_level4_bus_mux_4bit_inst_53_out0),
    .in01(w_level4_bus_mux_4bit_inst_53_out1),
    .in02(w_level4_bus_mux_4bit_inst_53_out2),
    .in03(w_level4_bus_mux_4bit_inst_53_out3),
    .in10(w_level4_bus_mux_4bit_inst_54_out0),
    .in11(w_level4_bus_mux_4bit_inst_54_out1),
    .in12(w_level4_bus_mux_4bit_inst_54_out2),
    .in13(w_level4_bus_mux_4bit_inst_54_out3),
    .sel(aux_node_60),
    .out0(w_level4_bus_mux_4bit_inst_55_out0),
    .out1(w_level4_bus_mux_4bit_inst_55_out1),
    .out2(w_level4_bus_mux_4bit_inst_55_out2),
    .out3(w_level4_bus_mux_4bit_inst_55_out3)
);
assign aux_node_56 = readaddr10;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = readaddr11;
assign aux_node_60 = aux_node_59;
level4_bus_mux_4bit level4_bus_mux_4bit_inst_61 (
    .in00(w_level4_register_4bit_inst_1_q0),
    .in01(w_level4_register_4bit_inst_1_q1),
    .in02(w_level4_register_4bit_inst_1_q2),
    .in03(w_level4_register_4bit_inst_1_q3),
    .in10(w_level4_register_4bit_inst_2_q0),
    .in11(w_level4_register_4bit_inst_2_q1),
    .in12(w_level4_register_4bit_inst_2_q2),
    .in13(w_level4_register_4bit_inst_2_q3),
    .sel(aux_node_66),
    .out0(w_level4_bus_mux_4bit_inst_61_out0),
    .out1(w_level4_bus_mux_4bit_inst_61_out1),
    .out2(w_level4_bus_mux_4bit_inst_61_out2),
    .out3(w_level4_bus_mux_4bit_inst_61_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_62 (
    .in00(w_level4_register_4bit_inst_3_q0),
    .in01(w_level4_register_4bit_inst_3_q1),
    .in02(w_level4_register_4bit_inst_3_q2),
    .in03(w_level4_register_4bit_inst_3_q3),
    .in10(w_level4_register_4bit_inst_4_q0),
    .in11(w_level4_register_4bit_inst_4_q1),
    .in12(w_level4_register_4bit_inst_4_q2),
    .in13(w_level4_register_4bit_inst_4_q3),
    .sel(aux_node_65),
    .out0(w_level4_bus_mux_4bit_inst_62_out0),
    .out1(w_level4_bus_mux_4bit_inst_62_out1),
    .out2(w_level4_bus_mux_4bit_inst_62_out2),
    .out3(w_level4_bus_mux_4bit_inst_62_out3)
);
level4_bus_mux_4bit level4_bus_mux_4bit_inst_63 (
    .in00(w_level4_bus_mux_4bit_inst_61_out0),
    .in01(w_level4_bus_mux_4bit_inst_61_out1),
    .in02(w_level4_bus_mux_4bit_inst_61_out2),
    .in03(w_level4_bus_mux_4bit_inst_61_out3),
    .in10(w_level4_bus_mux_4bit_inst_62_out0),
    .in11(w_level4_bus_mux_4bit_inst_62_out1),
    .in12(w_level4_bus_mux_4bit_inst_62_out2),
    .in13(w_level4_bus_mux_4bit_inst_62_out3),
    .sel(aux_node_68),
    .out0(w_level4_bus_mux_4bit_inst_63_out0),
    .out1(w_level4_bus_mux_4bit_inst_63_out1),
    .out2(w_level4_bus_mux_4bit_inst_63_out2),
    .out3(w_level4_bus_mux_4bit_inst_63_out3)
);
assign aux_node_64 = readaddr20;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = readaddr21;
assign aux_node_68 = aux_node_67;

assign readdata10 = w_level4_bus_mux_4bit_inst_55_out0;
assign readdata11 = w_level4_bus_mux_4bit_inst_55_out1;
assign readdata12 = w_level4_bus_mux_4bit_inst_55_out2;
assign readdata13 = w_level4_bus_mux_4bit_inst_55_out3;
assign readdata20 = w_level4_bus_mux_4bit_inst_63_out0;
assign readdata21 = w_level4_bus_mux_4bit_inst_63_out1;
assign readdata22 = w_level4_bus_mux_4bit_inst_63_out2;
assign readdata23 = w_level4_bus_mux_4bit_inst_63_out3;
endmodule

// Module for LEVEL5_REGISTER_FILE_8X8 (generated from level5_register_file_8x8.panda)
module level5_register_file_8x8_ic (
    input writeaddr0,
    input writeaddr1,
    input writeaddr2,
    input readaddr10,
    input readaddr11,
    input readaddr12,
    input readaddr20,
    input readaddr21,
    input readaddr22,
    input datain0,
    input datain1,
    input datain2,
    input datain3,
    input datain4,
    input datain5,
    input datain6,
    input datain7,
    input writeenable,
    input clock,
    output readdata10,
    output readdata11,
    output readdata12,
    output readdata13,
    output readdata14,
    output readdata15,
    output readdata16,
    output readdata17,
    output readdata20,
    output readdata21,
    output readdata22,
    output readdata23,
    output readdata24,
    output readdata25,
    output readdata26,
    output readdata27
);

// IC instance: BITS 0-3 (level5_register_file_4x4)
wire w_level5_register_file_4x4_inst_1_readdata10;
wire w_level5_register_file_4x4_inst_1_readdata11;
wire w_level5_register_file_4x4_inst_1_readdata12;
wire w_level5_register_file_4x4_inst_1_readdata13;
wire w_level5_register_file_4x4_inst_1_readdata20;
wire w_level5_register_file_4x4_inst_1_readdata21;
wire w_level5_register_file_4x4_inst_1_readdata22;
wire w_level5_register_file_4x4_inst_1_readdata23;
// IC instance: BITS 4-7 (level5_register_file_4x4)
wire w_level5_register_file_4x4_inst_2_readdata10;
wire w_level5_register_file_4x4_inst_2_readdata11;
wire w_level5_register_file_4x4_inst_2_readdata12;
wire w_level5_register_file_4x4_inst_2_readdata13;
wire w_level5_register_file_4x4_inst_2_readdata20;
wire w_level5_register_file_4x4_inst_2_readdata21;
wire w_level5_register_file_4x4_inst_2_readdata22;
wire w_level5_register_file_4x4_inst_2_readdata23;
// IC instance: BITS 0-3 (level5_register_file_4x4)
wire w_level5_register_file_4x4_inst_3_readdata10;
wire w_level5_register_file_4x4_inst_3_readdata11;
wire w_level5_register_file_4x4_inst_3_readdata12;
wire w_level5_register_file_4x4_inst_3_readdata13;
wire w_level5_register_file_4x4_inst_3_readdata20;
wire w_level5_register_file_4x4_inst_3_readdata21;
wire w_level5_register_file_4x4_inst_3_readdata22;
wire w_level5_register_file_4x4_inst_3_readdata23;
// IC instance: BITS 4-7 (level5_register_file_4x4)
wire w_level5_register_file_4x4_inst_4_readdata10;
wire w_level5_register_file_4x4_inst_4_readdata11;
wire w_level5_register_file_4x4_inst_4_readdata12;
wire w_level5_register_file_4x4_inst_4_readdata13;
wire w_level5_register_file_4x4_inst_4_readdata20;
wire w_level5_register_file_4x4_inst_4_readdata21;
wire w_level5_register_file_4x4_inst_4_readdata22;
wire w_level5_register_file_4x4_inst_4_readdata23;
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
wire aux_node_35;
wire aux_node_36;
wire aux_node_37;
wire aux_node_38;
wire aux_node_39;
wire aux_node_40;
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
wire aux_node_56;
wire aux_node_57;
wire aux_node_58;
wire aux_node_59;
wire aux_node_60;
wire aux_node_61;
wire aux_node_62;
wire aux_node_63;
wire aux_and_64;
wire aux_and_65;
wire aux_node_66;
wire aux_not_67;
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
// IC instance: READ 1 (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_79_out0;
wire w_level4_bus_mux_8bit_inst_79_out1;
wire w_level4_bus_mux_8bit_inst_79_out2;
wire w_level4_bus_mux_8bit_inst_79_out3;
wire w_level4_bus_mux_8bit_inst_79_out4;
wire w_level4_bus_mux_8bit_inst_79_out5;
wire w_level4_bus_mux_8bit_inst_79_out6;
wire w_level4_bus_mux_8bit_inst_79_out7;
wire aux_node_80;
wire aux_node_81;
// IC instance: READ 2 (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_82_out0;
wire w_level4_bus_mux_8bit_inst_82_out1;
wire w_level4_bus_mux_8bit_inst_82_out2;
wire w_level4_bus_mux_8bit_inst_82_out3;
wire w_level4_bus_mux_8bit_inst_82_out4;
wire w_level4_bus_mux_8bit_inst_82_out5;
wire w_level4_bus_mux_8bit_inst_82_out6;
wire w_level4_bus_mux_8bit_inst_82_out7;
wire aux_node_83;
wire aux_node_84;

// Internal logic
level5_register_file_4x4 level5_register_file_4x4_inst_1 (
    .writeaddr0(aux_node_9),
    .writeaddr1(aux_node_14),
    .readaddr10(aux_node_19),
    .readaddr11(aux_node_24),
    .readaddr20(aux_node_29),
    .readaddr21(aux_node_34),
    .datain0(aux_node_37),
    .datain1(aux_node_40),
    .datain2(aux_node_43),
    .datain3(aux_node_46),
    .writeenable(aux_node_75),
    .clock(aux_node_63),
    .readdata10(w_level5_register_file_4x4_inst_1_readdata10),
    .readdata11(w_level5_register_file_4x4_inst_1_readdata11),
    .readdata12(w_level5_register_file_4x4_inst_1_readdata12),
    .readdata13(w_level5_register_file_4x4_inst_1_readdata13),
    .readdata20(w_level5_register_file_4x4_inst_1_readdata20),
    .readdata21(w_level5_register_file_4x4_inst_1_readdata21),
    .readdata22(w_level5_register_file_4x4_inst_1_readdata22),
    .readdata23(w_level5_register_file_4x4_inst_1_readdata23)
);
level5_register_file_4x4 level5_register_file_4x4_inst_2 (
    .writeaddr0(aux_node_8),
    .writeaddr1(aux_node_13),
    .readaddr10(aux_node_18),
    .readaddr11(aux_node_23),
    .readaddr20(aux_node_28),
    .readaddr21(aux_node_33),
    .datain0(aux_node_49),
    .datain1(aux_node_52),
    .datain2(aux_node_55),
    .datain3(aux_node_58),
    .writeenable(aux_node_74),
    .clock(aux_node_62),
    .readdata10(w_level5_register_file_4x4_inst_2_readdata10),
    .readdata11(w_level5_register_file_4x4_inst_2_readdata11),
    .readdata12(w_level5_register_file_4x4_inst_2_readdata12),
    .readdata13(w_level5_register_file_4x4_inst_2_readdata13),
    .readdata20(w_level5_register_file_4x4_inst_2_readdata20),
    .readdata21(w_level5_register_file_4x4_inst_2_readdata21),
    .readdata22(w_level5_register_file_4x4_inst_2_readdata22),
    .readdata23(w_level5_register_file_4x4_inst_2_readdata23)
);
level5_register_file_4x4 level5_register_file_4x4_inst_3 (
    .writeaddr0(aux_node_7),
    .writeaddr1(aux_node_12),
    .readaddr10(aux_node_17),
    .readaddr11(aux_node_22),
    .readaddr20(aux_node_27),
    .readaddr21(aux_node_32),
    .datain0(aux_node_36),
    .datain1(aux_node_39),
    .datain2(aux_node_42),
    .datain3(aux_node_45),
    .writeenable(aux_node_78),
    .clock(aux_node_61),
    .readdata10(w_level5_register_file_4x4_inst_3_readdata10),
    .readdata11(w_level5_register_file_4x4_inst_3_readdata11),
    .readdata12(w_level5_register_file_4x4_inst_3_readdata12),
    .readdata13(w_level5_register_file_4x4_inst_3_readdata13),
    .readdata20(w_level5_register_file_4x4_inst_3_readdata20),
    .readdata21(w_level5_register_file_4x4_inst_3_readdata21),
    .readdata22(w_level5_register_file_4x4_inst_3_readdata22),
    .readdata23(w_level5_register_file_4x4_inst_3_readdata23)
);
level5_register_file_4x4 level5_register_file_4x4_inst_4 (
    .writeaddr0(aux_node_6),
    .writeaddr1(aux_node_11),
    .readaddr10(aux_node_16),
    .readaddr11(aux_node_21),
    .readaddr20(aux_node_26),
    .readaddr21(aux_node_31),
    .datain0(aux_node_48),
    .datain1(aux_node_51),
    .datain2(aux_node_54),
    .datain3(aux_node_57),
    .writeenable(aux_node_77),
    .clock(aux_node_60),
    .readdata10(w_level5_register_file_4x4_inst_4_readdata10),
    .readdata11(w_level5_register_file_4x4_inst_4_readdata11),
    .readdata12(w_level5_register_file_4x4_inst_4_readdata12),
    .readdata13(w_level5_register_file_4x4_inst_4_readdata13),
    .readdata20(w_level5_register_file_4x4_inst_4_readdata20),
    .readdata21(w_level5_register_file_4x4_inst_4_readdata21),
    .readdata22(w_level5_register_file_4x4_inst_4_readdata22),
    .readdata23(w_level5_register_file_4x4_inst_4_readdata23)
);
assign aux_node_5 = writeaddr0;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = aux_node_7;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = writeaddr1;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = readaddr10;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = readaddr11;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = readaddr20;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = readaddr21;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = datain0;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = datain1;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = datain2;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = datain3;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = datain4;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = datain5;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = datain6;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = datain7;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = clock;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = aux_node_62;
assign aux_and_64 = (aux_node_68 & aux_node_72);
assign aux_and_65 = (aux_node_69 & aux_node_71);
assign aux_node_66 = writeaddr2;
assign aux_not_67 = ~aux_node_66;
assign aux_node_68 = aux_not_67;
assign aux_node_69 = aux_node_66;
assign aux_node_70 = writeenable;
assign aux_node_71 = aux_node_70;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = aux_and_64;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_and_65;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = aux_node_77;
level4_bus_mux_8bit level4_bus_mux_8bit_inst_79 (
    .in00(w_level5_register_file_4x4_inst_1_readdata10),
    .in01(w_level5_register_file_4x4_inst_1_readdata11),
    .in02(w_level5_register_file_4x4_inst_1_readdata12),
    .in03(w_level5_register_file_4x4_inst_1_readdata13),
    .in04(w_level5_register_file_4x4_inst_2_readdata10),
    .in05(w_level5_register_file_4x4_inst_2_readdata11),
    .in06(w_level5_register_file_4x4_inst_2_readdata12),
    .in07(w_level5_register_file_4x4_inst_2_readdata13),
    .in10(w_level5_register_file_4x4_inst_3_readdata10),
    .in11(w_level5_register_file_4x4_inst_3_readdata11),
    .in12(w_level5_register_file_4x4_inst_3_readdata12),
    .in13(w_level5_register_file_4x4_inst_3_readdata13),
    .in14(w_level5_register_file_4x4_inst_4_readdata10),
    .in15(w_level5_register_file_4x4_inst_4_readdata11),
    .in16(w_level5_register_file_4x4_inst_4_readdata12),
    .in17(w_level5_register_file_4x4_inst_4_readdata13),
    .sel(aux_node_81),
    .out0(w_level4_bus_mux_8bit_inst_79_out0),
    .out1(w_level4_bus_mux_8bit_inst_79_out1),
    .out2(w_level4_bus_mux_8bit_inst_79_out2),
    .out3(w_level4_bus_mux_8bit_inst_79_out3),
    .out4(w_level4_bus_mux_8bit_inst_79_out4),
    .out5(w_level4_bus_mux_8bit_inst_79_out5),
    .out6(w_level4_bus_mux_8bit_inst_79_out6),
    .out7(w_level4_bus_mux_8bit_inst_79_out7)
);
assign aux_node_80 = readaddr12;
assign aux_node_81 = aux_node_80;
level4_bus_mux_8bit level4_bus_mux_8bit_inst_82 (
    .in00(w_level5_register_file_4x4_inst_1_readdata20),
    .in01(w_level5_register_file_4x4_inst_1_readdata21),
    .in02(w_level5_register_file_4x4_inst_1_readdata22),
    .in03(w_level5_register_file_4x4_inst_1_readdata23),
    .in04(w_level5_register_file_4x4_inst_2_readdata20),
    .in05(w_level5_register_file_4x4_inst_2_readdata21),
    .in06(w_level5_register_file_4x4_inst_2_readdata22),
    .in07(w_level5_register_file_4x4_inst_2_readdata23),
    .in10(w_level5_register_file_4x4_inst_3_readdata20),
    .in11(w_level5_register_file_4x4_inst_3_readdata21),
    .in12(w_level5_register_file_4x4_inst_3_readdata22),
    .in13(w_level5_register_file_4x4_inst_3_readdata23),
    .in14(w_level5_register_file_4x4_inst_4_readdata20),
    .in15(w_level5_register_file_4x4_inst_4_readdata21),
    .in16(w_level5_register_file_4x4_inst_4_readdata22),
    .in17(w_level5_register_file_4x4_inst_4_readdata23),
    .sel(aux_node_84),
    .out0(w_level4_bus_mux_8bit_inst_82_out0),
    .out1(w_level4_bus_mux_8bit_inst_82_out1),
    .out2(w_level4_bus_mux_8bit_inst_82_out2),
    .out3(w_level4_bus_mux_8bit_inst_82_out3),
    .out4(w_level4_bus_mux_8bit_inst_82_out4),
    .out5(w_level4_bus_mux_8bit_inst_82_out5),
    .out6(w_level4_bus_mux_8bit_inst_82_out6),
    .out7(w_level4_bus_mux_8bit_inst_82_out7)
);
assign aux_node_83 = readaddr22;
assign aux_node_84 = aux_node_83;

assign readdata10 = w_level4_bus_mux_8bit_inst_79_out0;
assign readdata11 = w_level4_bus_mux_8bit_inst_79_out1;
assign readdata12 = w_level4_bus_mux_8bit_inst_79_out2;
assign readdata13 = w_level4_bus_mux_8bit_inst_79_out3;
assign readdata14 = w_level4_bus_mux_8bit_inst_79_out4;
assign readdata15 = w_level4_bus_mux_8bit_inst_79_out5;
assign readdata16 = w_level4_bus_mux_8bit_inst_79_out6;
assign readdata17 = w_level4_bus_mux_8bit_inst_79_out7;
assign readdata20 = w_level4_bus_mux_8bit_inst_82_out0;
assign readdata21 = w_level4_bus_mux_8bit_inst_82_out1;
assign readdata22 = w_level4_bus_mux_8bit_inst_82_out2;
assign readdata23 = w_level4_bus_mux_8bit_inst_82_out3;
assign readdata24 = w_level4_bus_mux_8bit_inst_82_out4;
assign readdata25 = w_level4_bus_mux_8bit_inst_82_out5;
assign readdata26 = w_level4_bus_mux_8bit_inst_82_out6;
assign readdata27 = w_level4_bus_mux_8bit_inst_82_out7;
endmodule

module level5_register_file_8x8 (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,
input input_switch6,
input input_switch7,
input input_switch8,
input input_switch9,
input input_switch10,
input input_switch11,
input input_switch12,
input input_switch13,
input input_switch14,
input input_switch15,
input input_switch16,
input input_switch17,
input input_switch18,
input input_switch19,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1,
output led5_1,
output led6_1,
output led7_1,
output led8_1,
output led9_1,
output led10_1,
output led11_1,
output led12_1,
output led13_1,
output led14_1,
output led15_1,
output led16_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL5_REGISTER_FILE_8X8 (level5_register_file_8x8_ic)
wire w_level5_register_file_8x8_ic_inst_1_readdata10;
wire w_level5_register_file_8x8_ic_inst_1_readdata11;
wire w_level5_register_file_8x8_ic_inst_1_readdata12;
wire w_level5_register_file_8x8_ic_inst_1_readdata13;
wire w_level5_register_file_8x8_ic_inst_1_readdata14;
wire w_level5_register_file_8x8_ic_inst_1_readdata15;
wire w_level5_register_file_8x8_ic_inst_1_readdata16;
wire w_level5_register_file_8x8_ic_inst_1_readdata17;
wire w_level5_register_file_8x8_ic_inst_1_readdata20;
wire w_level5_register_file_8x8_ic_inst_1_readdata21;
wire w_level5_register_file_8x8_ic_inst_1_readdata22;
wire w_level5_register_file_8x8_ic_inst_1_readdata23;
wire w_level5_register_file_8x8_ic_inst_1_readdata24;
wire w_level5_register_file_8x8_ic_inst_1_readdata25;
wire w_level5_register_file_8x8_ic_inst_1_readdata26;
wire w_level5_register_file_8x8_ic_inst_1_readdata27;


// Assigning aux variables. //
level5_register_file_8x8_ic level5_register_file_8x8_ic_inst_1 (
    .writeaddr0(input_switch1),
    .writeaddr1(input_switch2),
    .writeaddr2(input_switch3),
    .readaddr10(input_switch4),
    .readaddr11(input_switch5),
    .readaddr12(input_switch6),
    .readaddr20(input_switch7),
    .readaddr21(input_switch8),
    .readaddr22(input_switch9),
    .datain0(input_switch10),
    .datain1(input_switch11),
    .datain2(input_switch12),
    .datain3(input_switch13),
    .datain4(input_switch14),
    .datain5(input_switch15),
    .datain6(input_switch16),
    .datain7(input_switch17),
    .writeenable(input_switch18),
    .clock(input_switch19),
    .readdata10(w_level5_register_file_8x8_ic_inst_1_readdata10),
    .readdata11(w_level5_register_file_8x8_ic_inst_1_readdata11),
    .readdata12(w_level5_register_file_8x8_ic_inst_1_readdata12),
    .readdata13(w_level5_register_file_8x8_ic_inst_1_readdata13),
    .readdata14(w_level5_register_file_8x8_ic_inst_1_readdata14),
    .readdata15(w_level5_register_file_8x8_ic_inst_1_readdata15),
    .readdata16(w_level5_register_file_8x8_ic_inst_1_readdata16),
    .readdata17(w_level5_register_file_8x8_ic_inst_1_readdata17),
    .readdata20(w_level5_register_file_8x8_ic_inst_1_readdata20),
    .readdata21(w_level5_register_file_8x8_ic_inst_1_readdata21),
    .readdata22(w_level5_register_file_8x8_ic_inst_1_readdata22),
    .readdata23(w_level5_register_file_8x8_ic_inst_1_readdata23),
    .readdata24(w_level5_register_file_8x8_ic_inst_1_readdata24),
    .readdata25(w_level5_register_file_8x8_ic_inst_1_readdata25),
    .readdata26(w_level5_register_file_8x8_ic_inst_1_readdata26),
    .readdata27(w_level5_register_file_8x8_ic_inst_1_readdata27)
);

// Writing output data. //
assign led1_1 = w_level5_register_file_8x8_ic_inst_1_readdata10;
assign led2_1 = w_level5_register_file_8x8_ic_inst_1_readdata11;
assign led3_1 = w_level5_register_file_8x8_ic_inst_1_readdata12;
assign led4_1 = w_level5_register_file_8x8_ic_inst_1_readdata13;
assign led5_1 = w_level5_register_file_8x8_ic_inst_1_readdata14;
assign led6_1 = w_level5_register_file_8x8_ic_inst_1_readdata15;
assign led7_1 = w_level5_register_file_8x8_ic_inst_1_readdata16;
assign led8_1 = w_level5_register_file_8x8_ic_inst_1_readdata17;
assign led9_1 = w_level5_register_file_8x8_ic_inst_1_readdata20;
assign led10_1 = w_level5_register_file_8x8_ic_inst_1_readdata21;
assign led11_1 = w_level5_register_file_8x8_ic_inst_1_readdata22;
assign led12_1 = w_level5_register_file_8x8_ic_inst_1_readdata23;
assign led13_1 = w_level5_register_file_8x8_ic_inst_1_readdata24;
assign led14_1 = w_level5_register_file_8x8_ic_inst_1_readdata25;
assign led15_1 = w_level5_register_file_8x8_ic_inst_1_readdata26;
assign led16_1 = w_level5_register_file_8x8_ic_inst_1_readdata27;
endmodule
