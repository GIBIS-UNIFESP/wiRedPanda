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

// Module for 0 TO 7 (generated from level6_register_file_8x8.panda)
module level6_register_file_8x8 (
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

// Module for LEVEL9_REGISTER_FILE_32X16 (generated from level9_register_file_32x16.panda)
module level9_register_file_32x16_ic (
    input writeaddr0,
    input writeaddr1,
    input writeaddr2,
    input writeaddr3,
    input writeaddr4,
    input readaddr10,
    input readaddr11,
    input readaddr12,
    input readaddr13,
    input readaddr14,
    input datain0,
    input datain1,
    input datain2,
    input datain3,
    input datain4,
    input datain5,
    input datain6,
    input datain7,
    input datain8,
    input datain9,
    input datain10,
    input datain11,
    input datain12,
    input datain13,
    input datain14,
    input datain15,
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
    output readdata18,
    output readdata19,
    output readdata110,
    output readdata111,
    output readdata112,
    output readdata113,
    output readdata114,
    output readdata115
);

// IC instance: 0 TO 7 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_1_readdata10;
wire w_level6_register_file_8x8_inst_1_readdata11;
wire w_level6_register_file_8x8_inst_1_readdata12;
wire w_level6_register_file_8x8_inst_1_readdata13;
wire w_level6_register_file_8x8_inst_1_readdata14;
wire w_level6_register_file_8x8_inst_1_readdata15;
wire w_level6_register_file_8x8_inst_1_readdata16;
wire w_level6_register_file_8x8_inst_1_readdata17;
wire w_level6_register_file_8x8_inst_1_readdata20;
wire w_level6_register_file_8x8_inst_1_readdata21;
wire w_level6_register_file_8x8_inst_1_readdata22;
wire w_level6_register_file_8x8_inst_1_readdata23;
wire w_level6_register_file_8x8_inst_1_readdata24;
wire w_level6_register_file_8x8_inst_1_readdata25;
wire w_level6_register_file_8x8_inst_1_readdata26;
wire w_level6_register_file_8x8_inst_1_readdata27;
// IC instance: 8 TO 15 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_2_readdata10;
wire w_level6_register_file_8x8_inst_2_readdata11;
wire w_level6_register_file_8x8_inst_2_readdata12;
wire w_level6_register_file_8x8_inst_2_readdata13;
wire w_level6_register_file_8x8_inst_2_readdata14;
wire w_level6_register_file_8x8_inst_2_readdata15;
wire w_level6_register_file_8x8_inst_2_readdata16;
wire w_level6_register_file_8x8_inst_2_readdata17;
wire w_level6_register_file_8x8_inst_2_readdata20;
wire w_level6_register_file_8x8_inst_2_readdata21;
wire w_level6_register_file_8x8_inst_2_readdata22;
wire w_level6_register_file_8x8_inst_2_readdata23;
wire w_level6_register_file_8x8_inst_2_readdata24;
wire w_level6_register_file_8x8_inst_2_readdata25;
wire w_level6_register_file_8x8_inst_2_readdata26;
wire w_level6_register_file_8x8_inst_2_readdata27;
// IC instance: 16 TO 23 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_3_readdata10;
wire w_level6_register_file_8x8_inst_3_readdata11;
wire w_level6_register_file_8x8_inst_3_readdata12;
wire w_level6_register_file_8x8_inst_3_readdata13;
wire w_level6_register_file_8x8_inst_3_readdata14;
wire w_level6_register_file_8x8_inst_3_readdata15;
wire w_level6_register_file_8x8_inst_3_readdata16;
wire w_level6_register_file_8x8_inst_3_readdata17;
wire w_level6_register_file_8x8_inst_3_readdata20;
wire w_level6_register_file_8x8_inst_3_readdata21;
wire w_level6_register_file_8x8_inst_3_readdata22;
wire w_level6_register_file_8x8_inst_3_readdata23;
wire w_level6_register_file_8x8_inst_3_readdata24;
wire w_level6_register_file_8x8_inst_3_readdata25;
wire w_level6_register_file_8x8_inst_3_readdata26;
wire w_level6_register_file_8x8_inst_3_readdata27;
// IC instance: 24 TO 31 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_4_readdata10;
wire w_level6_register_file_8x8_inst_4_readdata11;
wire w_level6_register_file_8x8_inst_4_readdata12;
wire w_level6_register_file_8x8_inst_4_readdata13;
wire w_level6_register_file_8x8_inst_4_readdata14;
wire w_level6_register_file_8x8_inst_4_readdata15;
wire w_level6_register_file_8x8_inst_4_readdata16;
wire w_level6_register_file_8x8_inst_4_readdata17;
wire w_level6_register_file_8x8_inst_4_readdata20;
wire w_level6_register_file_8x8_inst_4_readdata21;
wire w_level6_register_file_8x8_inst_4_readdata22;
wire w_level6_register_file_8x8_inst_4_readdata23;
wire w_level6_register_file_8x8_inst_4_readdata24;
wire w_level6_register_file_8x8_inst_4_readdata25;
wire w_level6_register_file_8x8_inst_4_readdata26;
wire w_level6_register_file_8x8_inst_4_readdata27;
// IC instance: 0 TO 7 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_5_readdata10;
wire w_level6_register_file_8x8_inst_5_readdata11;
wire w_level6_register_file_8x8_inst_5_readdata12;
wire w_level6_register_file_8x8_inst_5_readdata13;
wire w_level6_register_file_8x8_inst_5_readdata14;
wire w_level6_register_file_8x8_inst_5_readdata15;
wire w_level6_register_file_8x8_inst_5_readdata16;
wire w_level6_register_file_8x8_inst_5_readdata17;
wire w_level6_register_file_8x8_inst_5_readdata20;
wire w_level6_register_file_8x8_inst_5_readdata21;
wire w_level6_register_file_8x8_inst_5_readdata22;
wire w_level6_register_file_8x8_inst_5_readdata23;
wire w_level6_register_file_8x8_inst_5_readdata24;
wire w_level6_register_file_8x8_inst_5_readdata25;
wire w_level6_register_file_8x8_inst_5_readdata26;
wire w_level6_register_file_8x8_inst_5_readdata27;
// IC instance: 8 TO 15 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_6_readdata10;
wire w_level6_register_file_8x8_inst_6_readdata11;
wire w_level6_register_file_8x8_inst_6_readdata12;
wire w_level6_register_file_8x8_inst_6_readdata13;
wire w_level6_register_file_8x8_inst_6_readdata14;
wire w_level6_register_file_8x8_inst_6_readdata15;
wire w_level6_register_file_8x8_inst_6_readdata16;
wire w_level6_register_file_8x8_inst_6_readdata17;
wire w_level6_register_file_8x8_inst_6_readdata20;
wire w_level6_register_file_8x8_inst_6_readdata21;
wire w_level6_register_file_8x8_inst_6_readdata22;
wire w_level6_register_file_8x8_inst_6_readdata23;
wire w_level6_register_file_8x8_inst_6_readdata24;
wire w_level6_register_file_8x8_inst_6_readdata25;
wire w_level6_register_file_8x8_inst_6_readdata26;
wire w_level6_register_file_8x8_inst_6_readdata27;
// IC instance: 16 TO 23 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_7_readdata10;
wire w_level6_register_file_8x8_inst_7_readdata11;
wire w_level6_register_file_8x8_inst_7_readdata12;
wire w_level6_register_file_8x8_inst_7_readdata13;
wire w_level6_register_file_8x8_inst_7_readdata14;
wire w_level6_register_file_8x8_inst_7_readdata15;
wire w_level6_register_file_8x8_inst_7_readdata16;
wire w_level6_register_file_8x8_inst_7_readdata17;
wire w_level6_register_file_8x8_inst_7_readdata20;
wire w_level6_register_file_8x8_inst_7_readdata21;
wire w_level6_register_file_8x8_inst_7_readdata22;
wire w_level6_register_file_8x8_inst_7_readdata23;
wire w_level6_register_file_8x8_inst_7_readdata24;
wire w_level6_register_file_8x8_inst_7_readdata25;
wire w_level6_register_file_8x8_inst_7_readdata26;
wire w_level6_register_file_8x8_inst_7_readdata27;
// IC instance: 24 TO 31 (level6_register_file_8x8)
wire w_level6_register_file_8x8_inst_8_readdata10;
wire w_level6_register_file_8x8_inst_8_readdata11;
wire w_level6_register_file_8x8_inst_8_readdata12;
wire w_level6_register_file_8x8_inst_8_readdata13;
wire w_level6_register_file_8x8_inst_8_readdata14;
wire w_level6_register_file_8x8_inst_8_readdata15;
wire w_level6_register_file_8x8_inst_8_readdata16;
wire w_level6_register_file_8x8_inst_8_readdata17;
wire w_level6_register_file_8x8_inst_8_readdata20;
wire w_level6_register_file_8x8_inst_8_readdata21;
wire w_level6_register_file_8x8_inst_8_readdata22;
wire w_level6_register_file_8x8_inst_8_readdata23;
wire w_level6_register_file_8x8_inst_8_readdata24;
wire w_level6_register_file_8x8_inst_8_readdata25;
wire w_level6_register_file_8x8_inst_8_readdata26;
wire w_level6_register_file_8x8_inst_8_readdata27;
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
wire aux_node_64;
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
wire aux_node_79;
wire aux_node_80;
wire aux_node_81;
wire aux_node_82;
wire aux_node_83;
wire aux_node_84;
wire aux_node_85;
wire aux_node_86;
wire aux_node_87;
wire aux_node_88;
wire aux_node_89;
wire aux_node_90;
wire aux_node_91;
wire aux_node_92;
wire aux_node_93;
wire aux_node_94;
wire aux_node_95;
wire aux_node_96;
wire aux_node_97;
wire aux_node_98;
wire aux_node_99;
wire aux_node_100;
wire aux_node_101;
wire aux_node_102;
wire aux_node_103;
wire aux_node_104;
wire aux_node_105;
wire aux_node_106;
wire aux_node_107;
wire aux_node_108;
wire aux_node_109;
wire aux_node_110;
wire aux_node_111;
wire aux_node_112;
wire aux_node_113;
wire aux_node_114;
wire aux_node_115;
wire aux_node_116;
wire aux_node_117;
wire aux_node_118;
wire aux_node_119;
wire aux_node_120;
wire aux_node_121;
wire aux_node_122;
wire aux_node_123;
wire aux_node_124;
wire aux_node_125;
wire aux_node_126;
wire aux_node_127;
wire aux_node_128;
wire aux_node_129;
wire aux_node_130;
wire aux_node_131;
wire aux_node_132;
wire aux_node_133;
wire aux_node_134;
wire aux_node_135;
wire aux_node_136;
wire aux_node_137;
wire aux_node_138;
wire aux_node_139;
wire aux_node_140;
wire aux_node_141;
wire aux_node_142;
wire aux_node_143;
wire aux_node_144;
wire aux_node_145;
wire aux_node_146;
wire aux_node_147;
wire aux_node_148;
wire aux_node_149;
wire aux_node_150;
wire aux_node_151;
// IC instance: WRITE WHICH (level2_decoder_2to4)
wire w_level2_decoder_2to4_inst_152_out0;
wire w_level2_decoder_2to4_inst_152_out1;
wire w_level2_decoder_2to4_inst_152_out2;
wire w_level2_decoder_2to4_inst_152_out3;
wire aux_node_153;
wire aux_node_154;
wire aux_node_155;
wire aux_node_156;
wire aux_node_157;
wire aux_node_158;
wire aux_node_159;
wire aux_node_160;
wire aux_node_161;
wire aux_node_162;
wire aux_node_163;
wire aux_node_164;
wire aux_node_165;
wire aux_node_166;
wire aux_node_167;
wire aux_node_168;
wire aux_node_169;
wire aux_node_170;
reg aux_mux_171 = 1'b0;
reg aux_mux_172 = 1'b0;
reg aux_mux_173 = 1'b0;
reg aux_mux_174 = 1'b0;
reg aux_mux_175 = 1'b0;
reg aux_mux_176 = 1'b0;
reg aux_mux_177 = 1'b0;
reg aux_mux_178 = 1'b0;
reg aux_mux_179 = 1'b0;
reg aux_mux_180 = 1'b0;
reg aux_mux_181 = 1'b0;
reg aux_mux_182 = 1'b0;
reg aux_mux_183 = 1'b0;
reg aux_mux_184 = 1'b0;
reg aux_mux_185 = 1'b0;
reg aux_mux_186 = 1'b0;
wire aux_node_187;
wire aux_node_188;
wire aux_node_189;
wire aux_node_190;
wire aux_node_191;
wire aux_node_192;
wire aux_node_193;
wire aux_node_194;
wire aux_node_195;
wire aux_node_196;
wire aux_node_197;
wire aux_node_198;
wire aux_node_199;
wire aux_node_200;
wire aux_node_201;
wire aux_node_202;
wire aux_node_203;
wire aux_node_204;
wire aux_node_205;
wire aux_node_206;
wire aux_node_207;
wire aux_node_208;
wire aux_node_209;
wire aux_node_210;
wire aux_node_211;
wire aux_node_212;
wire aux_node_213;
wire aux_node_214;
wire aux_node_215;
wire aux_node_216;
wire aux_node_217;
wire aux_node_218;
wire aux_node_219;
wire aux_node_220;
wire aux_node_221;
wire aux_node_222;
wire aux_node_223;
wire aux_node_224;
wire aux_node_225;
wire aux_node_226;
wire aux_node_227;
wire aux_node_228;
wire aux_node_229;
wire aux_node_230;
wire aux_node_231;
wire aux_node_232;
wire aux_node_233;
wire aux_node_234;
wire aux_node_235;
wire aux_node_236;
wire aux_node_237;
wire aux_node_238;
wire aux_node_239;
wire aux_node_240;
wire aux_node_241;
wire aux_node_242;
wire aux_node_243;
wire aux_node_244;
wire aux_node_245;
wire aux_node_246;
wire aux_node_247;
wire aux_node_248;
wire aux_node_249;
wire aux_node_250;
wire aux_node_251;
wire aux_node_252;

// Internal logic
level6_register_file_8x8 level6_register_file_8x8_inst_1 (
    .writeaddr0(aux_node_17),
    .writeaddr1(aux_node_26),
    .writeaddr2(aux_node_35),
    .readaddr10(aux_node_44),
    .readaddr11(aux_node_53),
    .readaddr12(aux_node_62),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_67),
    .datain1(aux_node_72),
    .datain2(aux_node_77),
    .datain3(aux_node_82),
    .datain4(aux_node_87),
    .datain5(aux_node_92),
    .datain6(aux_node_97),
    .datain7(aux_node_102),
    .writeenable(aux_node_161),
    .clock(aux_node_151),
    .readdata10(w_level6_register_file_8x8_inst_1_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_1_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_1_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_1_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_1_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_1_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_1_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_1_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_1_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_1_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_1_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_1_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_1_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_1_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_1_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_1_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_2 (
    .writeaddr0(aux_node_16),
    .writeaddr1(aux_node_25),
    .writeaddr2(aux_node_34),
    .readaddr10(aux_node_43),
    .readaddr11(aux_node_52),
    .readaddr12(aux_node_61),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_66),
    .datain1(aux_node_71),
    .datain2(aux_node_76),
    .datain3(aux_node_81),
    .datain4(aux_node_86),
    .datain5(aux_node_91),
    .datain6(aux_node_96),
    .datain7(aux_node_101),
    .writeenable(aux_node_164),
    .clock(aux_node_150),
    .readdata10(w_level6_register_file_8x8_inst_2_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_2_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_2_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_2_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_2_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_2_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_2_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_2_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_2_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_2_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_2_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_2_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_2_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_2_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_2_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_2_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_3 (
    .writeaddr0(aux_node_15),
    .writeaddr1(aux_node_24),
    .writeaddr2(aux_node_33),
    .readaddr10(aux_node_42),
    .readaddr11(aux_node_51),
    .readaddr12(aux_node_60),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_65),
    .datain1(aux_node_70),
    .datain2(aux_node_75),
    .datain3(aux_node_80),
    .datain4(aux_node_85),
    .datain5(aux_node_90),
    .datain6(aux_node_95),
    .datain7(aux_node_100),
    .writeenable(aux_node_167),
    .clock(aux_node_149),
    .readdata10(w_level6_register_file_8x8_inst_3_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_3_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_3_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_3_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_3_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_3_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_3_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_3_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_3_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_3_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_3_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_3_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_3_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_3_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_3_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_3_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_4 (
    .writeaddr0(aux_node_14),
    .writeaddr1(aux_node_23),
    .writeaddr2(aux_node_32),
    .readaddr10(aux_node_41),
    .readaddr11(aux_node_50),
    .readaddr12(aux_node_59),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_64),
    .datain1(aux_node_69),
    .datain2(aux_node_74),
    .datain3(aux_node_79),
    .datain4(aux_node_84),
    .datain5(aux_node_89),
    .datain6(aux_node_94),
    .datain7(aux_node_99),
    .writeenable(aux_node_170),
    .clock(aux_node_148),
    .readdata10(w_level6_register_file_8x8_inst_4_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_4_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_4_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_4_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_4_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_4_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_4_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_4_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_4_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_4_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_4_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_4_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_4_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_4_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_4_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_4_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_5 (
    .writeaddr0(aux_node_13),
    .writeaddr1(aux_node_22),
    .writeaddr2(aux_node_31),
    .readaddr10(aux_node_40),
    .readaddr11(aux_node_49),
    .readaddr12(aux_node_58),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_107),
    .datain1(aux_node_112),
    .datain2(aux_node_117),
    .datain3(aux_node_122),
    .datain4(aux_node_127),
    .datain5(aux_node_132),
    .datain6(aux_node_137),
    .datain7(aux_node_142),
    .writeenable(aux_node_160),
    .clock(aux_node_147),
    .readdata10(w_level6_register_file_8x8_inst_5_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_5_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_5_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_5_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_5_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_5_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_5_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_5_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_5_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_5_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_5_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_5_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_5_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_5_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_5_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_5_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_6 (
    .writeaddr0(aux_node_12),
    .writeaddr1(aux_node_21),
    .writeaddr2(aux_node_30),
    .readaddr10(aux_node_39),
    .readaddr11(aux_node_48),
    .readaddr12(aux_node_57),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_106),
    .datain1(aux_node_111),
    .datain2(aux_node_116),
    .datain3(aux_node_121),
    .datain4(aux_node_126),
    .datain5(aux_node_131),
    .datain6(aux_node_136),
    .datain7(aux_node_141),
    .writeenable(aux_node_163),
    .clock(aux_node_146),
    .readdata10(w_level6_register_file_8x8_inst_6_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_6_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_6_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_6_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_6_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_6_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_6_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_6_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_6_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_6_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_6_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_6_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_6_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_6_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_6_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_6_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_7 (
    .writeaddr0(aux_node_11),
    .writeaddr1(aux_node_20),
    .writeaddr2(aux_node_29),
    .readaddr10(aux_node_38),
    .readaddr11(aux_node_47),
    .readaddr12(aux_node_56),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_105),
    .datain1(aux_node_110),
    .datain2(aux_node_115),
    .datain3(aux_node_120),
    .datain4(aux_node_125),
    .datain5(aux_node_130),
    .datain6(aux_node_135),
    .datain7(aux_node_140),
    .writeenable(aux_node_166),
    .clock(aux_node_145),
    .readdata10(w_level6_register_file_8x8_inst_7_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_7_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_7_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_7_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_7_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_7_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_7_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_7_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_7_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_7_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_7_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_7_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_7_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_7_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_7_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_7_readdata27)
);
level6_register_file_8x8 level6_register_file_8x8_inst_8 (
    .writeaddr0(aux_node_10),
    .writeaddr1(aux_node_19),
    .writeaddr2(aux_node_28),
    .readaddr10(aux_node_37),
    .readaddr11(aux_node_46),
    .readaddr12(aux_node_55),
    .readaddr20(1'b0),
    .readaddr21(1'b0),
    .readaddr22(1'b0),
    .datain0(aux_node_104),
    .datain1(aux_node_109),
    .datain2(aux_node_114),
    .datain3(aux_node_119),
    .datain4(aux_node_124),
    .datain5(aux_node_129),
    .datain6(aux_node_134),
    .datain7(aux_node_139),
    .writeenable(aux_node_169),
    .clock(aux_node_144),
    .readdata10(w_level6_register_file_8x8_inst_8_readdata10),
    .readdata11(w_level6_register_file_8x8_inst_8_readdata11),
    .readdata12(w_level6_register_file_8x8_inst_8_readdata12),
    .readdata13(w_level6_register_file_8x8_inst_8_readdata13),
    .readdata14(w_level6_register_file_8x8_inst_8_readdata14),
    .readdata15(w_level6_register_file_8x8_inst_8_readdata15),
    .readdata16(w_level6_register_file_8x8_inst_8_readdata16),
    .readdata17(w_level6_register_file_8x8_inst_8_readdata17),
    .readdata20(w_level6_register_file_8x8_inst_8_readdata20),
    .readdata21(w_level6_register_file_8x8_inst_8_readdata21),
    .readdata22(w_level6_register_file_8x8_inst_8_readdata22),
    .readdata23(w_level6_register_file_8x8_inst_8_readdata23),
    .readdata24(w_level6_register_file_8x8_inst_8_readdata24),
    .readdata25(w_level6_register_file_8x8_inst_8_readdata25),
    .readdata26(w_level6_register_file_8x8_inst_8_readdata26),
    .readdata27(w_level6_register_file_8x8_inst_8_readdata27)
);
assign aux_node_9 = writeaddr0;
assign aux_node_10 = aux_node_9;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = writeaddr1;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = writeaddr2;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = readaddr10;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = readaddr11;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = readaddr12;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = aux_node_61;
assign aux_node_63 = datain0;
assign aux_node_64 = aux_node_63;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = aux_node_66;
assign aux_node_68 = datain1;
assign aux_node_69 = aux_node_68;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = aux_node_70;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = datain2;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_node_75;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = datain3;
assign aux_node_79 = aux_node_78;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = aux_node_80;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = datain4;
assign aux_node_84 = aux_node_83;
assign aux_node_85 = aux_node_84;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = aux_node_86;
assign aux_node_88 = datain5;
assign aux_node_89 = aux_node_88;
assign aux_node_90 = aux_node_89;
assign aux_node_91 = aux_node_90;
assign aux_node_92 = aux_node_91;
assign aux_node_93 = datain6;
assign aux_node_94 = aux_node_93;
assign aux_node_95 = aux_node_94;
assign aux_node_96 = aux_node_95;
assign aux_node_97 = aux_node_96;
assign aux_node_98 = datain7;
assign aux_node_99 = aux_node_98;
assign aux_node_100 = aux_node_99;
assign aux_node_101 = aux_node_100;
assign aux_node_102 = aux_node_101;
assign aux_node_103 = datain8;
assign aux_node_104 = aux_node_103;
assign aux_node_105 = aux_node_104;
assign aux_node_106 = aux_node_105;
assign aux_node_107 = aux_node_106;
assign aux_node_108 = datain9;
assign aux_node_109 = aux_node_108;
assign aux_node_110 = aux_node_109;
assign aux_node_111 = aux_node_110;
assign aux_node_112 = aux_node_111;
assign aux_node_113 = datain10;
assign aux_node_114 = aux_node_113;
assign aux_node_115 = aux_node_114;
assign aux_node_116 = aux_node_115;
assign aux_node_117 = aux_node_116;
assign aux_node_118 = datain11;
assign aux_node_119 = aux_node_118;
assign aux_node_120 = aux_node_119;
assign aux_node_121 = aux_node_120;
assign aux_node_122 = aux_node_121;
assign aux_node_123 = datain12;
assign aux_node_124 = aux_node_123;
assign aux_node_125 = aux_node_124;
assign aux_node_126 = aux_node_125;
assign aux_node_127 = aux_node_126;
assign aux_node_128 = datain13;
assign aux_node_129 = aux_node_128;
assign aux_node_130 = aux_node_129;
assign aux_node_131 = aux_node_130;
assign aux_node_132 = aux_node_131;
assign aux_node_133 = datain14;
assign aux_node_134 = aux_node_133;
assign aux_node_135 = aux_node_134;
assign aux_node_136 = aux_node_135;
assign aux_node_137 = aux_node_136;
assign aux_node_138 = datain15;
assign aux_node_139 = aux_node_138;
assign aux_node_140 = aux_node_139;
assign aux_node_141 = aux_node_140;
assign aux_node_142 = aux_node_141;
assign aux_node_143 = clock;
assign aux_node_144 = aux_node_143;
assign aux_node_145 = aux_node_144;
assign aux_node_146 = aux_node_145;
assign aux_node_147 = aux_node_146;
assign aux_node_148 = aux_node_147;
assign aux_node_149 = aux_node_148;
assign aux_node_150 = aux_node_149;
assign aux_node_151 = aux_node_150;
level2_decoder_2to4 level2_decoder_2to4_inst_152 (
    .addr0(aux_node_154),
    .addr1(aux_node_156),
    .enable(aux_node_158),
    .out0(w_level2_decoder_2to4_inst_152_out0),
    .out1(w_level2_decoder_2to4_inst_152_out1),
    .out2(w_level2_decoder_2to4_inst_152_out2),
    .out3(w_level2_decoder_2to4_inst_152_out3)
);
assign aux_node_153 = writeaddr3;
assign aux_node_154 = aux_node_153;
assign aux_node_155 = writeaddr4;
assign aux_node_156 = aux_node_155;
assign aux_node_157 = writeenable;
assign aux_node_158 = aux_node_157;
assign aux_node_159 = w_level2_decoder_2to4_inst_152_out0;
assign aux_node_160 = aux_node_159;
assign aux_node_161 = aux_node_160;
assign aux_node_162 = w_level2_decoder_2to4_inst_152_out1;
assign aux_node_163 = aux_node_162;
assign aux_node_164 = aux_node_163;
assign aux_node_165 = w_level2_decoder_2to4_inst_152_out2;
assign aux_node_166 = aux_node_165;
assign aux_node_167 = aux_node_166;
assign aux_node_168 = w_level2_decoder_2to4_inst_152_out3;
assign aux_node_169 = aux_node_168;
assign aux_node_170 = aux_node_169;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_252, aux_node_219})
            2'd0: aux_mux_171 = w_level6_register_file_8x8_inst_1_readdata10;
            2'd1: aux_mux_171 = w_level6_register_file_8x8_inst_2_readdata10;
            2'd2: aux_mux_171 = w_level6_register_file_8x8_inst_3_readdata10;
            2'd3: aux_mux_171 = w_level6_register_file_8x8_inst_4_readdata10;
            default: aux_mux_171 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_250, aux_node_217})
            2'd0: aux_mux_172 = w_level6_register_file_8x8_inst_1_readdata11;
            2'd1: aux_mux_172 = w_level6_register_file_8x8_inst_2_readdata11;
            2'd2: aux_mux_172 = w_level6_register_file_8x8_inst_3_readdata11;
            2'd3: aux_mux_172 = w_level6_register_file_8x8_inst_4_readdata11;
            default: aux_mux_172 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_248, aux_node_215})
            2'd0: aux_mux_173 = w_level6_register_file_8x8_inst_1_readdata12;
            2'd1: aux_mux_173 = w_level6_register_file_8x8_inst_2_readdata12;
            2'd2: aux_mux_173 = w_level6_register_file_8x8_inst_3_readdata12;
            2'd3: aux_mux_173 = w_level6_register_file_8x8_inst_4_readdata12;
            default: aux_mux_173 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_246, aux_node_213})
            2'd0: aux_mux_174 = w_level6_register_file_8x8_inst_1_readdata13;
            2'd1: aux_mux_174 = w_level6_register_file_8x8_inst_2_readdata13;
            2'd2: aux_mux_174 = w_level6_register_file_8x8_inst_3_readdata13;
            2'd3: aux_mux_174 = w_level6_register_file_8x8_inst_4_readdata13;
            default: aux_mux_174 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_244, aux_node_211})
            2'd0: aux_mux_175 = w_level6_register_file_8x8_inst_1_readdata14;
            2'd1: aux_mux_175 = w_level6_register_file_8x8_inst_2_readdata14;
            2'd2: aux_mux_175 = w_level6_register_file_8x8_inst_3_readdata14;
            2'd3: aux_mux_175 = w_level6_register_file_8x8_inst_4_readdata14;
            default: aux_mux_175 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_242, aux_node_209})
            2'd0: aux_mux_176 = w_level6_register_file_8x8_inst_1_readdata15;
            2'd1: aux_mux_176 = w_level6_register_file_8x8_inst_2_readdata15;
            2'd2: aux_mux_176 = w_level6_register_file_8x8_inst_3_readdata15;
            2'd3: aux_mux_176 = w_level6_register_file_8x8_inst_4_readdata15;
            default: aux_mux_176 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_240, aux_node_207})
            2'd0: aux_mux_177 = w_level6_register_file_8x8_inst_1_readdata16;
            2'd1: aux_mux_177 = w_level6_register_file_8x8_inst_2_readdata16;
            2'd2: aux_mux_177 = w_level6_register_file_8x8_inst_3_readdata16;
            2'd3: aux_mux_177 = w_level6_register_file_8x8_inst_4_readdata16;
            default: aux_mux_177 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_238, aux_node_205})
            2'd0: aux_mux_178 = w_level6_register_file_8x8_inst_1_readdata17;
            2'd1: aux_mux_178 = w_level6_register_file_8x8_inst_2_readdata17;
            2'd2: aux_mux_178 = w_level6_register_file_8x8_inst_3_readdata17;
            2'd3: aux_mux_178 = w_level6_register_file_8x8_inst_4_readdata17;
            default: aux_mux_178 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_236, aux_node_203})
            2'd0: aux_mux_179 = w_level6_register_file_8x8_inst_5_readdata10;
            2'd1: aux_mux_179 = w_level6_register_file_8x8_inst_6_readdata10;
            2'd2: aux_mux_179 = w_level6_register_file_8x8_inst_7_readdata10;
            2'd3: aux_mux_179 = w_level6_register_file_8x8_inst_8_readdata10;
            default: aux_mux_179 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_234, aux_node_201})
            2'd0: aux_mux_180 = w_level6_register_file_8x8_inst_5_readdata11;
            2'd1: aux_mux_180 = w_level6_register_file_8x8_inst_6_readdata11;
            2'd2: aux_mux_180 = w_level6_register_file_8x8_inst_7_readdata11;
            2'd3: aux_mux_180 = w_level6_register_file_8x8_inst_8_readdata11;
            default: aux_mux_180 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_232, aux_node_199})
            2'd0: aux_mux_181 = w_level6_register_file_8x8_inst_5_readdata12;
            2'd1: aux_mux_181 = w_level6_register_file_8x8_inst_6_readdata12;
            2'd2: aux_mux_181 = w_level6_register_file_8x8_inst_7_readdata12;
            2'd3: aux_mux_181 = w_level6_register_file_8x8_inst_8_readdata12;
            default: aux_mux_181 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_230, aux_node_197})
            2'd0: aux_mux_182 = w_level6_register_file_8x8_inst_5_readdata13;
            2'd1: aux_mux_182 = w_level6_register_file_8x8_inst_6_readdata13;
            2'd2: aux_mux_182 = w_level6_register_file_8x8_inst_7_readdata13;
            2'd3: aux_mux_182 = w_level6_register_file_8x8_inst_8_readdata13;
            default: aux_mux_182 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_228, aux_node_195})
            2'd0: aux_mux_183 = w_level6_register_file_8x8_inst_5_readdata14;
            2'd1: aux_mux_183 = w_level6_register_file_8x8_inst_6_readdata14;
            2'd2: aux_mux_183 = w_level6_register_file_8x8_inst_7_readdata14;
            2'd3: aux_mux_183 = w_level6_register_file_8x8_inst_8_readdata14;
            default: aux_mux_183 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_226, aux_node_193})
            2'd0: aux_mux_184 = w_level6_register_file_8x8_inst_5_readdata15;
            2'd1: aux_mux_184 = w_level6_register_file_8x8_inst_6_readdata15;
            2'd2: aux_mux_184 = w_level6_register_file_8x8_inst_7_readdata15;
            2'd3: aux_mux_184 = w_level6_register_file_8x8_inst_8_readdata15;
            default: aux_mux_184 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_224, aux_node_191})
            2'd0: aux_mux_185 = w_level6_register_file_8x8_inst_5_readdata16;
            2'd1: aux_mux_185 = w_level6_register_file_8x8_inst_6_readdata16;
            2'd2: aux_mux_185 = w_level6_register_file_8x8_inst_7_readdata16;
            2'd3: aux_mux_185 = w_level6_register_file_8x8_inst_8_readdata16;
            default: aux_mux_185 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({aux_node_222, aux_node_189})
            2'd0: aux_mux_186 = w_level6_register_file_8x8_inst_5_readdata17;
            2'd1: aux_mux_186 = w_level6_register_file_8x8_inst_6_readdata17;
            2'd2: aux_mux_186 = w_level6_register_file_8x8_inst_7_readdata17;
            2'd3: aux_mux_186 = w_level6_register_file_8x8_inst_8_readdata17;
            default: aux_mux_186 = 1'b0;
        endcase
    end
    //End of Multiplexer
assign aux_node_187 = readaddr13;
assign aux_node_188 = aux_node_187;
assign aux_node_189 = aux_node_188;
assign aux_node_190 = aux_node_188;
assign aux_node_191 = aux_node_190;
assign aux_node_192 = aux_node_190;
assign aux_node_193 = aux_node_192;
assign aux_node_194 = aux_node_192;
assign aux_node_195 = aux_node_194;
assign aux_node_196 = aux_node_194;
assign aux_node_197 = aux_node_196;
assign aux_node_198 = aux_node_196;
assign aux_node_199 = aux_node_198;
assign aux_node_200 = aux_node_198;
assign aux_node_201 = aux_node_200;
assign aux_node_202 = aux_node_200;
assign aux_node_203 = aux_node_202;
assign aux_node_204 = aux_node_202;
assign aux_node_205 = aux_node_204;
assign aux_node_206 = aux_node_204;
assign aux_node_207 = aux_node_206;
assign aux_node_208 = aux_node_206;
assign aux_node_209 = aux_node_208;
assign aux_node_210 = aux_node_208;
assign aux_node_211 = aux_node_210;
assign aux_node_212 = aux_node_210;
assign aux_node_213 = aux_node_212;
assign aux_node_214 = aux_node_212;
assign aux_node_215 = aux_node_214;
assign aux_node_216 = aux_node_214;
assign aux_node_217 = aux_node_216;
assign aux_node_218 = aux_node_216;
assign aux_node_219 = aux_node_218;
assign aux_node_220 = readaddr14;
assign aux_node_221 = aux_node_220;
assign aux_node_222 = aux_node_221;
assign aux_node_223 = aux_node_221;
assign aux_node_224 = aux_node_223;
assign aux_node_225 = aux_node_223;
assign aux_node_226 = aux_node_225;
assign aux_node_227 = aux_node_225;
assign aux_node_228 = aux_node_227;
assign aux_node_229 = aux_node_227;
assign aux_node_230 = aux_node_229;
assign aux_node_231 = aux_node_229;
assign aux_node_232 = aux_node_231;
assign aux_node_233 = aux_node_231;
assign aux_node_234 = aux_node_233;
assign aux_node_235 = aux_node_233;
assign aux_node_236 = aux_node_235;
assign aux_node_237 = aux_node_235;
assign aux_node_238 = aux_node_237;
assign aux_node_239 = aux_node_237;
assign aux_node_240 = aux_node_239;
assign aux_node_241 = aux_node_239;
assign aux_node_242 = aux_node_241;
assign aux_node_243 = aux_node_241;
assign aux_node_244 = aux_node_243;
assign aux_node_245 = aux_node_243;
assign aux_node_246 = aux_node_245;
assign aux_node_247 = aux_node_245;
assign aux_node_248 = aux_node_247;
assign aux_node_249 = aux_node_247;
assign aux_node_250 = aux_node_249;
assign aux_node_251 = aux_node_249;
assign aux_node_252 = aux_node_251;

assign readdata10 = aux_mux_171;
assign readdata11 = aux_mux_172;
assign readdata12 = aux_mux_173;
assign readdata13 = aux_mux_174;
assign readdata14 = aux_mux_175;
assign readdata15 = aux_mux_176;
assign readdata16 = aux_mux_177;
assign readdata17 = aux_mux_178;
assign readdata18 = aux_mux_179;
assign readdata19 = aux_mux_180;
assign readdata110 = aux_mux_181;
assign readdata111 = aux_mux_182;
assign readdata112 = aux_mux_183;
assign readdata113 = aux_mux_184;
assign readdata114 = aux_mux_185;
assign readdata115 = aux_mux_186;
endmodule

module level9_register_file_32x16 (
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
input input_switch20,
input input_switch21,
input input_switch22,
input input_switch23,
input input_switch24,
input input_switch25,
input input_switch26,
input input_switch27,
input input_switch28,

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
// IC instance: LEVEL9_REGISTER_FILE_32X16 (level9_register_file_32x16_ic)
wire w_level9_register_file_32x16_ic_inst_1_readdata10;
wire w_level9_register_file_32x16_ic_inst_1_readdata11;
wire w_level9_register_file_32x16_ic_inst_1_readdata12;
wire w_level9_register_file_32x16_ic_inst_1_readdata13;
wire w_level9_register_file_32x16_ic_inst_1_readdata14;
wire w_level9_register_file_32x16_ic_inst_1_readdata15;
wire w_level9_register_file_32x16_ic_inst_1_readdata16;
wire w_level9_register_file_32x16_ic_inst_1_readdata17;
wire w_level9_register_file_32x16_ic_inst_1_readdata18;
wire w_level9_register_file_32x16_ic_inst_1_readdata19;
wire w_level9_register_file_32x16_ic_inst_1_readdata110;
wire w_level9_register_file_32x16_ic_inst_1_readdata111;
wire w_level9_register_file_32x16_ic_inst_1_readdata112;
wire w_level9_register_file_32x16_ic_inst_1_readdata113;
wire w_level9_register_file_32x16_ic_inst_1_readdata114;
wire w_level9_register_file_32x16_ic_inst_1_readdata115;


// Assigning aux variables. //
level9_register_file_32x16_ic level9_register_file_32x16_ic_inst_1 (
    .writeaddr0(input_switch1),
    .writeaddr1(input_switch2),
    .writeaddr2(input_switch3),
    .writeaddr3(input_switch4),
    .writeaddr4(input_switch5),
    .readaddr10(input_switch6),
    .readaddr11(input_switch7),
    .readaddr12(input_switch8),
    .readaddr13(input_switch9),
    .readaddr14(input_switch10),
    .datain0(input_switch11),
    .datain1(input_switch12),
    .datain2(input_switch13),
    .datain3(input_switch14),
    .datain4(input_switch15),
    .datain5(input_switch16),
    .datain6(input_switch17),
    .datain7(input_switch18),
    .datain8(input_switch19),
    .datain9(input_switch20),
    .datain10(input_switch21),
    .datain11(input_switch22),
    .datain12(input_switch23),
    .datain13(input_switch24),
    .datain14(input_switch25),
    .datain15(input_switch26),
    .writeenable(input_switch27),
    .clock(input_switch28),
    .readdata10(w_level9_register_file_32x16_ic_inst_1_readdata10),
    .readdata11(w_level9_register_file_32x16_ic_inst_1_readdata11),
    .readdata12(w_level9_register_file_32x16_ic_inst_1_readdata12),
    .readdata13(w_level9_register_file_32x16_ic_inst_1_readdata13),
    .readdata14(w_level9_register_file_32x16_ic_inst_1_readdata14),
    .readdata15(w_level9_register_file_32x16_ic_inst_1_readdata15),
    .readdata16(w_level9_register_file_32x16_ic_inst_1_readdata16),
    .readdata17(w_level9_register_file_32x16_ic_inst_1_readdata17),
    .readdata18(w_level9_register_file_32x16_ic_inst_1_readdata18),
    .readdata19(w_level9_register_file_32x16_ic_inst_1_readdata19),
    .readdata110(w_level9_register_file_32x16_ic_inst_1_readdata110),
    .readdata111(w_level9_register_file_32x16_ic_inst_1_readdata111),
    .readdata112(w_level9_register_file_32x16_ic_inst_1_readdata112),
    .readdata113(w_level9_register_file_32x16_ic_inst_1_readdata113),
    .readdata114(w_level9_register_file_32x16_ic_inst_1_readdata114),
    .readdata115(w_level9_register_file_32x16_ic_inst_1_readdata115)
);

// Writing output data. //
assign led1_1 = w_level9_register_file_32x16_ic_inst_1_readdata10;
assign led2_1 = w_level9_register_file_32x16_ic_inst_1_readdata11;
assign led3_1 = w_level9_register_file_32x16_ic_inst_1_readdata12;
assign led4_1 = w_level9_register_file_32x16_ic_inst_1_readdata13;
assign led5_1 = w_level9_register_file_32x16_ic_inst_1_readdata14;
assign led6_1 = w_level9_register_file_32x16_ic_inst_1_readdata15;
assign led7_1 = w_level9_register_file_32x16_ic_inst_1_readdata16;
assign led8_1 = w_level9_register_file_32x16_ic_inst_1_readdata17;
assign led9_1 = w_level9_register_file_32x16_ic_inst_1_readdata18;
assign led10_1 = w_level9_register_file_32x16_ic_inst_1_readdata19;
assign led11_1 = w_level9_register_file_32x16_ic_inst_1_readdata110;
assign led12_1 = w_level9_register_file_32x16_ic_inst_1_readdata111;
assign led13_1 = w_level9_register_file_32x16_ic_inst_1_readdata112;
assign led14_1 = w_level9_register_file_32x16_ic_inst_1_readdata113;
assign led15_1 = w_level9_register_file_32x16_ic_inst_1_readdata114;
assign led16_1 = w_level9_register_file_32x16_ic_inst_1_readdata115;
endmodule
