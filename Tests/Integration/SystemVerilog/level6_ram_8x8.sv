// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for WriteDecoder (generated from level2_decoder_3to8.panda)
module level2_decoder_3to8 (
    input addr0,
    input addr1,
    input addr2,
    input enable,
    output out0,
    output out1,
    output out2,
    output out3,
    output out4,
    output out5,
    output out6,
    output out7
);

wire aux_not_1;
wire aux_not_2;
wire aux_not_3;
wire aux_and_4;
wire aux_and_5;
wire aux_and_6;
wire aux_and_7;
wire aux_and_8;
wire aux_and_9;
wire aux_and_10;
wire aux_and_11;

// Internal logic
assign aux_not_1 = ~addr0;
assign aux_not_2 = ~addr1;
assign aux_not_3 = ~addr2;
assign aux_and_4 = (aux_not_1 & aux_not_2 & aux_not_3 & enable);
assign aux_and_5 = (addr0 & aux_not_2 & aux_not_3 & enable);
assign aux_and_6 = (aux_not_1 & addr1 & aux_not_3 & enable);
assign aux_and_7 = (addr0 & addr1 & aux_not_3 & enable);
assign aux_and_8 = (aux_not_1 & aux_not_2 & addr2 & enable);
assign aux_and_9 = (addr0 & aux_not_2 & addr2 & enable);
assign aux_and_10 = (aux_not_1 & addr1 & addr2 & enable);
assign aux_and_11 = (addr0 & addr1 & addr2 & enable);

assign out0 = aux_and_4;
assign out1 = aux_and_5;
assign out2 = aux_and_6;
assign out3 = aux_and_7;
assign out4 = aux_and_8;
assign out5 = aux_and_9;
assign out6 = aux_and_10;
assign out7 = aux_and_11;
endmodule

// Module for ReadMux (generated from level2_mux_8to1.panda)
module level2_mux_8to1 (
    input data0,
    input data1,
    input data2,
    input data3,
    input data4,
    input data5,
    input data6,
    input data7,
    input sel0,
    input sel1,
    input sel2,
    input enable,
    output out
);

reg aux_mux_1 = 1'b0;
wire aux_and_2;

// Internal logic
    //Multiplexer
    always @(*)
    begin
        case({sel2, sel1, sel0})
            3'd0: aux_mux_1 = data0;
            3'd1: aux_mux_1 = data1;
            3'd2: aux_mux_1 = data2;
            3'd3: aux_mux_1 = data3;
            3'd4: aux_mux_1 = data4;
            3'd5: aux_mux_1 = data5;
            3'd6: aux_mux_1 = data6;
            3'd7: aux_mux_1 = data7;
            default: aux_mux_1 = 1'b0;
        endcase
    end
    //End of Multiplexer
assign aux_and_2 = (aux_mux_1 & enable);

assign out = aux_and_2;
endmodule

// Module for Bit0 (generated from level4_ram_8x1.panda)
module level4_ram_8x1 (
    input address0,
    input address1,
    input address2,
    input datain,
    input writeenable,
    input clock,
    input reset,
    output dataout
);

// IC instance: WriteDecoder (level2_decoder_3to8)
wire w_level2_decoder_3to8_inst_1_out0;
wire w_level2_decoder_3to8_inst_1_out1;
wire w_level2_decoder_3to8_inst_1_out2;
wire w_level2_decoder_3to8_inst_1_out3;
wire w_level2_decoder_3to8_inst_1_out4;
wire w_level2_decoder_3to8_inst_1_out5;
wire w_level2_decoder_3to8_inst_1_out6;
wire w_level2_decoder_3to8_inst_1_out7;
wire aux_not_2;
reg aux_mux_3 = 1'b0;
reg aux_mux_4 = 1'b0;
reg aux_mux_5 = 1'b0;
reg aux_mux_6 = 1'b0;
reg aux_mux_7 = 1'b0;
reg aux_mux_8 = 1'b0;
reg aux_mux_9 = 1'b0;
reg aux_mux_10 = 1'b0;
reg aux_d_flip_flop_11_0_q = 1'b0;
reg aux_d_flip_flop_11_1_q = 1'b1;
reg aux_d_flip_flop_12_0_q = 1'b0;
reg aux_d_flip_flop_12_1_q = 1'b1;
reg aux_d_flip_flop_13_0_q = 1'b0;
reg aux_d_flip_flop_13_1_q = 1'b1;
reg aux_d_flip_flop_14_0_q = 1'b0;
reg aux_d_flip_flop_14_1_q = 1'b1;
reg aux_d_flip_flop_15_0_q = 1'b0;
reg aux_d_flip_flop_15_1_q = 1'b1;
reg aux_d_flip_flop_16_0_q = 1'b0;
reg aux_d_flip_flop_16_1_q = 1'b1;
reg aux_d_flip_flop_17_0_q = 1'b0;
reg aux_d_flip_flop_17_1_q = 1'b1;
reg aux_d_flip_flop_18_0_q = 1'b0;
reg aux_d_flip_flop_18_1_q = 1'b1;
// IC instance: ReadMux (level2_mux_8to1)
wire w_level2_mux_8to1_inst_19_out;

// Internal logic
level2_decoder_3to8 level2_decoder_3to8_inst_1 (
    .addr0(address0),
    .addr1(address1),
    .addr2(address2),
    .enable(writeenable),
    .out0(w_level2_decoder_3to8_inst_1_out0),
    .out1(w_level2_decoder_3to8_inst_1_out1),
    .out2(w_level2_decoder_3to8_inst_1_out2),
    .out3(w_level2_decoder_3to8_inst_1_out3),
    .out4(w_level2_decoder_3to8_inst_1_out4),
    .out5(w_level2_decoder_3to8_inst_1_out5),
    .out6(w_level2_decoder_3to8_inst_1_out6),
    .out7(w_level2_decoder_3to8_inst_1_out7)
);
assign aux_not_2 = ~reset;
    //Multiplexer
    always @(*)
    begin
        case({w_level2_decoder_3to8_inst_1_out0})
            1'd0: aux_mux_3 = aux_d_flip_flop_11_0_q;
            1'd1: aux_mux_3 = datain;
            default: aux_mux_3 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({w_level2_decoder_3to8_inst_1_out1})
            1'd0: aux_mux_4 = aux_d_flip_flop_12_0_q;
            1'd1: aux_mux_4 = datain;
            default: aux_mux_4 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({w_level2_decoder_3to8_inst_1_out2})
            1'd0: aux_mux_5 = aux_d_flip_flop_13_0_q;
            1'd1: aux_mux_5 = datain;
            default: aux_mux_5 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({w_level2_decoder_3to8_inst_1_out3})
            1'd0: aux_mux_6 = aux_d_flip_flop_14_0_q;
            1'd1: aux_mux_6 = datain;
            default: aux_mux_6 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({w_level2_decoder_3to8_inst_1_out4})
            1'd0: aux_mux_7 = aux_d_flip_flop_15_0_q;
            1'd1: aux_mux_7 = datain;
            default: aux_mux_7 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({w_level2_decoder_3to8_inst_1_out5})
            1'd0: aux_mux_8 = aux_d_flip_flop_16_0_q;
            1'd1: aux_mux_8 = datain;
            default: aux_mux_8 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({w_level2_decoder_3to8_inst_1_out6})
            1'd0: aux_mux_9 = aux_d_flip_flop_17_0_q;
            1'd1: aux_mux_9 = datain;
            default: aux_mux_9 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //Multiplexer
    always @(*)
    begin
        case({w_level2_decoder_3to8_inst_1_out7})
            1'd0: aux_mux_10 = aux_d_flip_flop_18_0_q;
            1'd1: aux_mux_10 = datain;
            default: aux_mux_10 = 1'b0;
        endcase
    end
    //End of Multiplexer
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_11_0_q <= 1'b0;
            aux_d_flip_flop_11_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_11_0_q <= aux_mux_3;
            aux_d_flip_flop_11_1_q <= ~aux_mux_3;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_12_0_q <= 1'b0;
            aux_d_flip_flop_12_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_12_0_q <= aux_mux_4;
            aux_d_flip_flop_12_1_q <= ~aux_mux_4;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_13_0_q <= 1'b0;
            aux_d_flip_flop_13_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_13_0_q <= aux_mux_5;
            aux_d_flip_flop_13_1_q <= ~aux_mux_5;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_14_0_q <= 1'b0;
            aux_d_flip_flop_14_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_14_0_q <= aux_mux_6;
            aux_d_flip_flop_14_1_q <= ~aux_mux_6;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_15_0_q <= 1'b0;
            aux_d_flip_flop_15_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_15_0_q <= aux_mux_7;
            aux_d_flip_flop_15_1_q <= ~aux_mux_7;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_16_0_q <= 1'b0;
            aux_d_flip_flop_16_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_16_0_q <= aux_mux_8;
            aux_d_flip_flop_16_1_q <= ~aux_mux_8;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_17_0_q <= 1'b0;
            aux_d_flip_flop_17_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_17_0_q <= aux_mux_9;
            aux_d_flip_flop_17_1_q <= ~aux_mux_9;
        end
    end
    //End of D FlipFlop
    //D FlipFlop
    always @(posedge clock or negedge aux_not_2)
    begin
        if (~aux_not_2)
        begin
            aux_d_flip_flop_18_0_q <= 1'b0;
            aux_d_flip_flop_18_1_q <= 1'b1;
        end
        else
        begin
            aux_d_flip_flop_18_0_q <= aux_mux_10;
            aux_d_flip_flop_18_1_q <= ~aux_mux_10;
        end
    end
    //End of D FlipFlop
level2_mux_8to1 level2_mux_8to1_inst_19 (
    .data0(aux_d_flip_flop_11_0_q),
    .data1(aux_d_flip_flop_12_0_q),
    .data2(aux_d_flip_flop_13_0_q),
    .data3(aux_d_flip_flop_14_0_q),
    .data4(aux_d_flip_flop_15_0_q),
    .data5(aux_d_flip_flop_16_0_q),
    .data6(aux_d_flip_flop_17_0_q),
    .data7(aux_d_flip_flop_18_0_q),
    .sel0(address0),
    .sel1(address1),
    .sel2(address2),
    .enable(1'b1),
    .out(w_level2_mux_8to1_inst_19_out)
);

assign dataout = w_level2_mux_8to1_inst_19_out;
endmodule

// Module for LEVEL6_RAM_8X8 (generated from level6_ram_8x8.panda)
module level6_ram_8x8_ic (
    input address0,
    input address1,
    input address2,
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
    input reset,
    output dataout0,
    output dataout1,
    output dataout2,
    output dataout3,
    output dataout4,
    output dataout5,
    output dataout6,
    output dataout7
);

// IC instance: Bit0 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_1_dataout;
// IC instance: Bit1 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_2_dataout;
// IC instance: Bit2 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_3_dataout;
// IC instance: Bit3 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_4_dataout;
// IC instance: Bit4 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_5_dataout;
// IC instance: Bit5 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_6_dataout;
// IC instance: Bit6 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_7_dataout;
// IC instance: Bit7 (level4_ram_8x1)
wire w_level4_ram_8x1_inst_8_dataout;

// Internal logic
level4_ram_8x1 level4_ram_8x1_inst_1 (
    .address0(address0),
    .address1(address1),
    .address2(address2),
    .datain(datain0),
    .writeenable(writeenable),
    .clock(clock),
    .reset(reset),
    .dataout(w_level4_ram_8x1_inst_1_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_2 (
    .address0(address0),
    .address1(address1),
    .address2(address2),
    .datain(datain1),
    .writeenable(writeenable),
    .clock(clock),
    .reset(reset),
    .dataout(w_level4_ram_8x1_inst_2_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_3 (
    .address0(address0),
    .address1(address1),
    .address2(address2),
    .datain(datain2),
    .writeenable(writeenable),
    .clock(clock),
    .reset(reset),
    .dataout(w_level4_ram_8x1_inst_3_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_4 (
    .address0(address0),
    .address1(address1),
    .address2(address2),
    .datain(datain3),
    .writeenable(writeenable),
    .clock(clock),
    .reset(reset),
    .dataout(w_level4_ram_8x1_inst_4_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_5 (
    .address0(address0),
    .address1(address1),
    .address2(address2),
    .datain(datain4),
    .writeenable(writeenable),
    .clock(clock),
    .reset(reset),
    .dataout(w_level4_ram_8x1_inst_5_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_6 (
    .address0(address0),
    .address1(address1),
    .address2(address2),
    .datain(datain5),
    .writeenable(writeenable),
    .clock(clock),
    .reset(reset),
    .dataout(w_level4_ram_8x1_inst_6_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_7 (
    .address0(address0),
    .address1(address1),
    .address2(address2),
    .datain(datain6),
    .writeenable(writeenable),
    .clock(clock),
    .reset(reset),
    .dataout(w_level4_ram_8x1_inst_7_dataout)
);
level4_ram_8x1 level4_ram_8x1_inst_8 (
    .address0(address0),
    .address1(address1),
    .address2(address2),
    .datain(datain7),
    .writeenable(writeenable),
    .clock(clock),
    .reset(reset),
    .dataout(w_level4_ram_8x1_inst_8_dataout)
);

assign dataout0 = w_level4_ram_8x1_inst_1_dataout;
assign dataout1 = w_level4_ram_8x1_inst_2_dataout;
assign dataout2 = w_level4_ram_8x1_inst_3_dataout;
assign dataout3 = w_level4_ram_8x1_inst_4_dataout;
assign dataout4 = w_level4_ram_8x1_inst_5_dataout;
assign dataout5 = w_level4_ram_8x1_inst_6_dataout;
assign dataout6 = w_level4_ram_8x1_inst_7_dataout;
assign dataout7 = w_level4_ram_8x1_inst_8_dataout;
endmodule

module level6_ram_8x8 (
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
// IC instance: LEVEL6_RAM_8X8 (level6_ram_8x8_ic)
wire w_level6_ram_8x8_ic_inst_1_dataout0;
wire w_level6_ram_8x8_ic_inst_1_dataout1;
wire w_level6_ram_8x8_ic_inst_1_dataout2;
wire w_level6_ram_8x8_ic_inst_1_dataout3;
wire w_level6_ram_8x8_ic_inst_1_dataout4;
wire w_level6_ram_8x8_ic_inst_1_dataout5;
wire w_level6_ram_8x8_ic_inst_1_dataout6;
wire w_level6_ram_8x8_ic_inst_1_dataout7;


// Assigning aux variables. //
level6_ram_8x8_ic level6_ram_8x8_ic_inst_1 (
    .address0(input_switch1),
    .address1(input_switch2),
    .address2(input_switch3),
    .datain0(input_switch4),
    .datain1(input_switch5),
    .datain2(input_switch6),
    .datain3(input_switch7),
    .datain4(input_switch8),
    .datain5(input_switch9),
    .datain6(input_switch10),
    .datain7(input_switch11),
    .writeenable(input_switch12),
    .clock(input_switch13),
    .reset(input_switch14),
    .dataout0(w_level6_ram_8x8_ic_inst_1_dataout0),
    .dataout1(w_level6_ram_8x8_ic_inst_1_dataout1),
    .dataout2(w_level6_ram_8x8_ic_inst_1_dataout2),
    .dataout3(w_level6_ram_8x8_ic_inst_1_dataout3),
    .dataout4(w_level6_ram_8x8_ic_inst_1_dataout4),
    .dataout5(w_level6_ram_8x8_ic_inst_1_dataout5),
    .dataout6(w_level6_ram_8x8_ic_inst_1_dataout6),
    .dataout7(w_level6_ram_8x8_ic_inst_1_dataout7)
);

// Writing output data. //
assign led1_1 = w_level6_ram_8x8_ic_inst_1_dataout0;
assign led2_1 = w_level6_ram_8x8_ic_inst_1_dataout1;
assign led3_1 = w_level6_ram_8x8_ic_inst_1_dataout2;
assign led4_1 = w_level6_ram_8x8_ic_inst_1_dataout3;
assign led5_1 = w_level6_ram_8x8_ic_inst_1_dataout4;
assign led6_1 = w_level6_ram_8x8_ic_inst_1_dataout5;
assign led7_1 = w_level6_ram_8x8_ic_inst_1_dataout6;
assign led8_1 = w_level6_ram_8x8_ic_inst_1_dataout7;
endmodule
