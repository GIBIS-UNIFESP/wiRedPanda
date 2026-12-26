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

// Module for LEVEL5_REGISTER_FILE_4X4 (generated from level5_register_file_4x4.panda)
module level5_register_file_4x4_ic (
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

module level5_register_file_4x4 (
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

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1,
output led5_1,
output led6_1,
output led7_1,
output led8_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL5_REGISTER_FILE_4X4 (level5_register_file_4x4_ic)
wire w_level5_register_file_4x4_ic_inst_1_readdata10;
wire w_level5_register_file_4x4_ic_inst_1_readdata11;
wire w_level5_register_file_4x4_ic_inst_1_readdata12;
wire w_level5_register_file_4x4_ic_inst_1_readdata13;
wire w_level5_register_file_4x4_ic_inst_1_readdata20;
wire w_level5_register_file_4x4_ic_inst_1_readdata21;
wire w_level5_register_file_4x4_ic_inst_1_readdata22;
wire w_level5_register_file_4x4_ic_inst_1_readdata23;


// Assigning aux variables. //
level5_register_file_4x4_ic level5_register_file_4x4_ic_inst_1 (
    .writeaddr0(input_switch1),
    .writeaddr1(input_switch2),
    .readaddr10(input_switch3),
    .readaddr11(input_switch4),
    .readaddr20(input_switch5),
    .readaddr21(input_switch6),
    .datain0(input_switch7),
    .datain1(input_switch8),
    .datain2(input_switch9),
    .datain3(input_switch10),
    .writeenable(input_switch11),
    .clock(input_switch12),
    .readdata10(w_level5_register_file_4x4_ic_inst_1_readdata10),
    .readdata11(w_level5_register_file_4x4_ic_inst_1_readdata11),
    .readdata12(w_level5_register_file_4x4_ic_inst_1_readdata12),
    .readdata13(w_level5_register_file_4x4_ic_inst_1_readdata13),
    .readdata20(w_level5_register_file_4x4_ic_inst_1_readdata20),
    .readdata21(w_level5_register_file_4x4_ic_inst_1_readdata21),
    .readdata22(w_level5_register_file_4x4_ic_inst_1_readdata22),
    .readdata23(w_level5_register_file_4x4_ic_inst_1_readdata23)
);

// Writing output data. //
assign led1_1 = w_level5_register_file_4x4_ic_inst_1_readdata10;
assign led2_1 = w_level5_register_file_4x4_ic_inst_1_readdata11;
assign led3_1 = w_level5_register_file_4x4_ic_inst_1_readdata12;
assign led4_1 = w_level5_register_file_4x4_ic_inst_1_readdata13;
assign led5_1 = w_level5_register_file_4x4_ic_inst_1_readdata20;
assign led6_1 = w_level5_register_file_4x4_ic_inst_1_readdata21;
assign led7_1 = w_level5_register_file_4x4_ic_inst_1_readdata22;
assign led8_1 = w_level5_register_file_4x4_ic_inst_1_readdata23;
endmodule
