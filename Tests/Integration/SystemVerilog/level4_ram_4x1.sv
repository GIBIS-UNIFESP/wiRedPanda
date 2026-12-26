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

// Module for READ (generated from level2_mux_4to1.panda)
module level2_mux_4to1 (
    input data0,
    input data1,
    input data2,
    input data3,
    input sel0,
    input sel1,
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
        case({sel1, sel0})
            2'd0: aux_mux_1 = data0;
            2'd1: aux_mux_1 = data1;
            2'd2: aux_mux_1 = data2;
            2'd3: aux_mux_1 = data3;
            default: aux_mux_1 = 1'b0;
        endcase
    end
    //End of Multiplexer
assign aux_and_2 = (aux_mux_1 & aux_node_3);
assign aux_node_3 = enable;

assign out = aux_and_2;
endmodule

// Module for LEVEL4_RAM_4X1 (generated from level4_ram_4x1.panda)
module level4_ram_4x1_ic (
    input address0,
    input address1,
    input datain,
    input writeenable,
    input clock,
    input reset,
    output dataout
);

// IC instance: WHICH WORD (level2_decoder_2to4)
wire w_level2_decoder_2to4_inst_1_out0;
wire w_level2_decoder_2to4_inst_1_out1;
wire w_level2_decoder_2to4_inst_1_out2;
wire w_level2_decoder_2to4_inst_1_out3;
wire aux_node_2;
wire aux_node_3;
wire aux_node_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
// IC instance: READ (level2_mux_4to1)
wire w_level2_mux_4to1_inst_8_out;
reg aux_mux_9 = 1'b0;
reg aux_d_flip_flop_10_0_q = 1'b0;
reg aux_d_flip_flop_10_1_q = 1'b1;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
reg aux_mux_20 = 1'b0;
reg aux_d_flip_flop_21_0_q = 1'b0;
reg aux_d_flip_flop_21_1_q = 1'b1;
wire aux_node_22;
wire aux_node_23;
wire aux_node_24;
wire aux_node_25;
wire aux_node_26;
wire aux_node_27;
wire aux_node_28;
wire aux_node_29;
wire aux_node_30;
reg aux_mux_31 = 1'b0;
reg aux_d_flip_flop_32_0_q = 1'b0;
reg aux_d_flip_flop_32_1_q = 1'b1;
wire aux_node_33;
wire aux_node_34;
wire aux_node_35;
wire aux_node_36;
wire aux_node_37;
wire aux_node_38;
wire aux_node_39;
wire aux_node_40;
wire aux_node_41;
reg aux_mux_42 = 1'b0;
reg aux_d_flip_flop_43_0_q = 1'b0;
reg aux_d_flip_flop_43_1_q = 1'b1;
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
wire aux_not_63;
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

// Internal logic
level2_decoder_2to4 level2_decoder_2to4_inst_1 (
    .addr0(aux_node_3),
    .addr1(aux_node_5),
    .enable(aux_node_7),
    .out0(w_level2_decoder_2to4_inst_1_out0),
    .out1(w_level2_decoder_2to4_inst_1_out1),
    .out2(w_level2_decoder_2to4_inst_1_out2),
    .out3(w_level2_decoder_2to4_inst_1_out3)
);
assign aux_node_2 = address0;
assign aux_node_3 = aux_node_2;
assign aux_node_4 = address1;
assign aux_node_5 = aux_node_4;
assign aux_node_6 = writeenable;
assign aux_node_7 = aux_node_6;
level2_mux_4to1 level2_mux_4to1_inst_8 (
    .data0(aux_node_19),
    .data1(aux_node_30),
    .data2(aux_node_41),
    .data3(aux_node_52),
    .sel0(aux_node_74),
    .sel1(aux_node_76),
    .enable(1'b1),
    .out(w_level2_mux_4to1_inst_8_out)
);
    //Multiplexer
    always @(*)
    begin
        case({aux_node_13})
            1'd0: aux_mux_9 = aux_node_17;
            1'd1: aux_mux_9 = aux_node_57;
            default: aux_mux_9 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_62 or negedge aux_node_72)
    begin
        if (~aux_node_72)
        begin
            aux_d_flip_flop_10_0_q <= 1'b0;
            aux_d_flip_flop_10_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_10_0_q <= aux_mux_9;
            aux_d_flip_flop_10_1_q <= ~aux_mux_9;
        end
    end
    //End of D FlipFlop
assign aux_node_11 = w_level2_decoder_2to4_inst_1_out0;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_d_flip_flop_10_0_q;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_node_14;
assign aux_node_19 = aux_node_18;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_24})
            1'd0: aux_mux_20 = aux_node_28;
            1'd1: aux_mux_20 = aux_node_56;
            default: aux_mux_20 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_61 or negedge aux_node_70)
    begin
        if (~aux_node_70)
        begin
            aux_d_flip_flop_21_0_q <= 1'b0;
            aux_d_flip_flop_21_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_21_0_q <= aux_mux_20;
            aux_d_flip_flop_21_1_q <= ~aux_mux_20;
        end
    end
    //End of D FlipFlop
assign aux_node_22 = w_level2_decoder_2to4_inst_1_out1;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_d_flip_flop_21_0_q;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = aux_node_25;
assign aux_node_30 = aux_node_29;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_35})
            1'd0: aux_mux_31 = aux_node_39;
            1'd1: aux_mux_31 = aux_node_55;
            default: aux_mux_31 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_60 or negedge aux_node_68)
    begin
        if (~aux_node_68)
        begin
            aux_d_flip_flop_32_0_q <= 1'b0;
            aux_d_flip_flop_32_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_32_0_q <= aux_mux_31;
            aux_d_flip_flop_32_1_q <= ~aux_mux_31;
        end
    end
    //End of D FlipFlop
assign aux_node_33 = w_level2_decoder_2to4_inst_1_out2;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_d_flip_flop_32_0_q;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_36;
assign aux_node_41 = aux_node_40;
    //Multiplexer
    always @(*)
    begin
        case({aux_node_46})
            1'd0: aux_mux_42 = aux_node_50;
            1'd1: aux_mux_42 = aux_node_54;
            default: aux_mux_42 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge aux_node_59 or negedge aux_node_66)
    begin
        if (~aux_node_66)
        begin
            aux_d_flip_flop_43_0_q <= 1'b0;
            aux_d_flip_flop_43_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_43_0_q <= aux_mux_42;
            aux_d_flip_flop_43_1_q <= ~aux_mux_42;
        end
    end
    //End of D FlipFlop
assign aux_node_44 = w_level2_decoder_2to4_inst_1_out3;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_d_flip_flop_43_0_q;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_node_47;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = datain;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = clock;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_59;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = aux_node_61;
assign aux_not_63 = ~reset;
assign aux_node_64 = aux_not_63;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = aux_node_65;
assign aux_node_67 = aux_node_65;
assign aux_node_68 = aux_node_67;
assign aux_node_69 = aux_node_67;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = aux_node_69;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = aux_node_2;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_4;
assign aux_node_76 = aux_node_75;

assign dataout = w_level2_mux_4to1_inst_8_out;
endmodule

module level4_ram_4x1 (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,
input input_switch6,

/* ========= Outputs ========== */
output led1_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL4_RAM_4X1 (level4_ram_4x1_ic)
wire w_level4_ram_4x1_ic_inst_1_dataout;


// Assigning aux variables. //
level4_ram_4x1_ic level4_ram_4x1_ic_inst_1 (
    .address0(input_switch1),
    .address1(input_switch2),
    .datain(input_switch3),
    .writeenable(input_switch4),
    .clock(input_switch5),
    .reset(input_switch6),
    .dataout(w_level4_ram_4x1_ic_inst_1_dataout)
);

// Writing output data. //
assign led1_1 = w_level4_ram_4x1_ic_inst_1_dataout;
endmodule
