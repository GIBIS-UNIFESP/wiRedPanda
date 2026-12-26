// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for FA0 (generated from level2_full_adder_1bit.panda)
module level2_full_adder_1bit (
    input a,
    input b,
    input carryin,
    output sum,
    output carryout
);

wire aux_xor_1;
wire aux_and_2;
wire aux_xor_3;
wire aux_and_4;
wire aux_or_5;

// Internal logic
assign aux_xor_1 = (a ^ b);
assign aux_and_2 = (a & b);
assign aux_xor_3 = (aux_xor_1 ^ carryin);
assign aux_and_4 = (aux_xor_1 & carryin);
assign aux_or_5 = (aux_and_2 | aux_and_4);

assign sum = aux_xor_3;
assign carryout = aux_or_5;
endmodule

// Module for OpMux0 (generated from level2_mux_8to1.panda)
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

// Module for Adder (generated from level4_ripple_adder_4bit.panda)
module level4_ripple_adder_4bit (
    input a0,
    input a1,
    input a2,
    input a3,
    input b0,
    input b1,
    input b2,
    input b3,
    input carryin,
    output sum0,
    output sum1,
    output sum2,
    output sum3,
    output carryout
);

// IC instance: FA0 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_1_sum;
wire w_level2_full_adder_1bit_inst_1_carryout;
// IC instance: FA1 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_2_sum;
wire w_level2_full_adder_1bit_inst_2_carryout;
// IC instance: FA2 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_3_sum;
wire w_level2_full_adder_1bit_inst_3_carryout;
// IC instance: FA3 (level2_full_adder_1bit)
wire w_level2_full_adder_1bit_inst_4_sum;
wire w_level2_full_adder_1bit_inst_4_carryout;

// Internal logic
level2_full_adder_1bit level2_full_adder_1bit_inst_1 (
    .a(a0),
    .b(b0),
    .carryin(carryin),
    .sum(w_level2_full_adder_1bit_inst_1_sum),
    .carryout(w_level2_full_adder_1bit_inst_1_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_2 (
    .a(a1),
    .b(b1),
    .carryin(w_level2_full_adder_1bit_inst_1_carryout),
    .sum(w_level2_full_adder_1bit_inst_2_sum),
    .carryout(w_level2_full_adder_1bit_inst_2_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_3 (
    .a(a2),
    .b(b2),
    .carryin(w_level2_full_adder_1bit_inst_2_carryout),
    .sum(w_level2_full_adder_1bit_inst_3_sum),
    .carryout(w_level2_full_adder_1bit_inst_3_carryout)
);
level2_full_adder_1bit level2_full_adder_1bit_inst_4 (
    .a(a3),
    .b(b3),
    .carryin(w_level2_full_adder_1bit_inst_3_carryout),
    .sum(w_level2_full_adder_1bit_inst_4_sum),
    .carryout(w_level2_full_adder_1bit_inst_4_carryout)
);

assign sum0 = w_level2_full_adder_1bit_inst_1_sum;
assign sum1 = w_level2_full_adder_1bit_inst_2_sum;
assign sum2 = w_level2_full_adder_1bit_inst_3_sum;
assign sum3 = w_level2_full_adder_1bit_inst_4_sum;
assign carryout = w_level2_full_adder_1bit_inst_4_carryout;
endmodule

// Module for ALU_Low (generated from level4_ripple_alu_4bit.panda)
module level4_ripple_alu_4bit (
    input a0,
    input a1,
    input a2,
    input a3,
    input b0,
    input b1,
    input b2,
    input b3,
    input carryin,
    input subcarryin,
    output resultadd0,
    output resultadd1,
    output resultadd2,
    output resultadd3,
    output resultsub0,
    output resultsub1,
    output resultsub2,
    output resultsub3,
    output resultand0,
    output resultand1,
    output resultand2,
    output resultand3,
    output resultor0,
    output resultor1,
    output resultor2,
    output resultor3,
    output carryout,
    output subcarryout
);

// IC instance: Adder (level4_ripple_adder_4bit)
wire w_level4_ripple_adder_4bit_inst_1_sum0;
wire w_level4_ripple_adder_4bit_inst_1_sum1;
wire w_level4_ripple_adder_4bit_inst_1_sum2;
wire w_level4_ripple_adder_4bit_inst_1_sum3;
wire w_level4_ripple_adder_4bit_inst_1_carryout;
// IC instance: Subtractor (level4_ripple_adder_4bit)
wire w_level4_ripple_adder_4bit_inst_2_sum0;
wire w_level4_ripple_adder_4bit_inst_2_sum1;
wire w_level4_ripple_adder_4bit_inst_2_sum2;
wire w_level4_ripple_adder_4bit_inst_2_sum3;
wire w_level4_ripple_adder_4bit_inst_2_carryout;
wire aux_not_3;
wire aux_and_4;
wire aux_or_5;
wire aux_not_6;
wire aux_and_7;
wire aux_or_8;
wire aux_not_9;
wire aux_and_10;
wire aux_or_11;
wire aux_not_12;
wire aux_and_13;
wire aux_or_14;

// Internal logic
level4_ripple_adder_4bit level4_ripple_adder_4bit_inst_1 (
    .a0(a0),
    .a1(a1),
    .a2(a2),
    .a3(a3),
    .b0(b0),
    .b1(b1),
    .b2(b2),
    .b3(b3),
    .carryin(carryin),
    .sum0(w_level4_ripple_adder_4bit_inst_1_sum0),
    .sum1(w_level4_ripple_adder_4bit_inst_1_sum1),
    .sum2(w_level4_ripple_adder_4bit_inst_1_sum2),
    .sum3(w_level4_ripple_adder_4bit_inst_1_sum3),
    .carryout(w_level4_ripple_adder_4bit_inst_1_carryout)
);
level4_ripple_adder_4bit level4_ripple_adder_4bit_inst_2 (
    .a0(a0),
    .a1(a1),
    .a2(a2),
    .a3(a3),
    .b0(aux_not_3),
    .b1(aux_not_6),
    .b2(aux_not_9),
    .b3(aux_not_12),
    .carryin(subcarryin),
    .sum0(w_level4_ripple_adder_4bit_inst_2_sum0),
    .sum1(w_level4_ripple_adder_4bit_inst_2_sum1),
    .sum2(w_level4_ripple_adder_4bit_inst_2_sum2),
    .sum3(w_level4_ripple_adder_4bit_inst_2_sum3),
    .carryout(w_level4_ripple_adder_4bit_inst_2_carryout)
);
assign aux_not_3 = ~b0;
assign aux_and_4 = (a0 & b0);
assign aux_or_5 = (a0 | b0);
assign aux_not_6 = ~b1;
assign aux_and_7 = (a1 & b1);
assign aux_or_8 = (a1 | b1);
assign aux_not_9 = ~b2;
assign aux_and_10 = (a2 & b2);
assign aux_or_11 = (a2 | b2);
assign aux_not_12 = ~b3;
assign aux_and_13 = (a3 & b3);
assign aux_or_14 = (a3 | b3);

assign resultadd0 = w_level4_ripple_adder_4bit_inst_1_sum0;
assign resultadd1 = w_level4_ripple_adder_4bit_inst_1_sum1;
assign resultadd2 = w_level4_ripple_adder_4bit_inst_1_sum2;
assign resultadd3 = w_level4_ripple_adder_4bit_inst_1_sum3;
assign resultsub0 = w_level4_ripple_adder_4bit_inst_2_sum0;
assign resultsub1 = w_level4_ripple_adder_4bit_inst_2_sum1;
assign resultsub2 = w_level4_ripple_adder_4bit_inst_2_sum2;
assign resultsub3 = w_level4_ripple_adder_4bit_inst_2_sum3;
assign resultand0 = aux_and_4;
assign resultand1 = aux_and_7;
assign resultand2 = aux_and_10;
assign resultand3 = aux_and_13;
assign resultor0 = aux_or_5;
assign resultor1 = aux_or_8;
assign resultor2 = aux_or_11;
assign resultor3 = aux_or_14;
assign carryout = w_level4_ripple_adder_4bit_inst_1_carryout;
assign subcarryout = w_level4_ripple_adder_4bit_inst_2_carryout;
endmodule

// Module for ALU_Low (generated from level6_alu_8bit.panda)
module level6_alu_8bit (
    input a0,
    input a1,
    input a2,
    input a3,
    input a4,
    input a5,
    input a6,
    input a7,
    input b0,
    input b1,
    input b2,
    input b3,
    input b4,
    input b5,
    input b6,
    input b7,
    input aluop0,
    input aluop1,
    input aluop2,
    input carryin,
    input subcarryin,
    input shrin,
    input shlin,
    output result0,
    output result1,
    output result2,
    output result3,
    output result4,
    output result5,
    output result6,
    output result7,
    output zero,
    output sign,
    output carryout,
    output subcarryout
);

// IC instance: ALU_Low (level4_ripple_alu_4bit)
wire w_level4_ripple_alu_4bit_inst_1_resultadd0;
wire w_level4_ripple_alu_4bit_inst_1_resultadd1;
wire w_level4_ripple_alu_4bit_inst_1_resultadd2;
wire w_level4_ripple_alu_4bit_inst_1_resultadd3;
wire w_level4_ripple_alu_4bit_inst_1_resultsub0;
wire w_level4_ripple_alu_4bit_inst_1_resultsub1;
wire w_level4_ripple_alu_4bit_inst_1_resultsub2;
wire w_level4_ripple_alu_4bit_inst_1_resultsub3;
wire w_level4_ripple_alu_4bit_inst_1_resultand0;
wire w_level4_ripple_alu_4bit_inst_1_resultand1;
wire w_level4_ripple_alu_4bit_inst_1_resultand2;
wire w_level4_ripple_alu_4bit_inst_1_resultand3;
wire w_level4_ripple_alu_4bit_inst_1_resultor0;
wire w_level4_ripple_alu_4bit_inst_1_resultor1;
wire w_level4_ripple_alu_4bit_inst_1_resultor2;
wire w_level4_ripple_alu_4bit_inst_1_resultor3;
wire w_level4_ripple_alu_4bit_inst_1_carryout;
wire w_level4_ripple_alu_4bit_inst_1_subcarryout;
// IC instance: ALU_High (level4_ripple_alu_4bit)
wire w_level4_ripple_alu_4bit_inst_2_resultadd0;
wire w_level4_ripple_alu_4bit_inst_2_resultadd1;
wire w_level4_ripple_alu_4bit_inst_2_resultadd2;
wire w_level4_ripple_alu_4bit_inst_2_resultadd3;
wire w_level4_ripple_alu_4bit_inst_2_resultsub0;
wire w_level4_ripple_alu_4bit_inst_2_resultsub1;
wire w_level4_ripple_alu_4bit_inst_2_resultsub2;
wire w_level4_ripple_alu_4bit_inst_2_resultsub3;
wire w_level4_ripple_alu_4bit_inst_2_resultand0;
wire w_level4_ripple_alu_4bit_inst_2_resultand1;
wire w_level4_ripple_alu_4bit_inst_2_resultand2;
wire w_level4_ripple_alu_4bit_inst_2_resultand3;
wire w_level4_ripple_alu_4bit_inst_2_resultor0;
wire w_level4_ripple_alu_4bit_inst_2_resultor1;
wire w_level4_ripple_alu_4bit_inst_2_resultor2;
wire w_level4_ripple_alu_4bit_inst_2_resultor3;
wire w_level4_ripple_alu_4bit_inst_2_carryout;
wire w_level4_ripple_alu_4bit_inst_2_subcarryout;
// IC instance: OpMux0 (level2_mux_8to1)
wire w_level2_mux_8to1_inst_3_out;
// IC instance: OpMux1 (level2_mux_8to1)
wire w_level2_mux_8to1_inst_4_out;
// IC instance: OpMux2 (level2_mux_8to1)
wire w_level2_mux_8to1_inst_5_out;
// IC instance: OpMux3 (level2_mux_8to1)
wire w_level2_mux_8to1_inst_6_out;
// IC instance: OpMux4 (level2_mux_8to1)
wire w_level2_mux_8to1_inst_7_out;
// IC instance: OpMux5 (level2_mux_8to1)
wire w_level2_mux_8to1_inst_8_out;
// IC instance: OpMux6 (level2_mux_8to1)
wire w_level2_mux_8to1_inst_9_out;
// IC instance: OpMux7 (level2_mux_8to1)
wire w_level2_mux_8to1_inst_10_out;
wire aux_nor_11;
wire aux_xor_12;
wire aux_not_13;
wire aux_xor_14;
wire aux_not_15;
wire aux_xor_16;
wire aux_not_17;
wire aux_xor_18;
wire aux_not_19;
wire aux_xor_20;
wire aux_not_21;
wire aux_xor_22;
wire aux_not_23;
wire aux_xor_24;
wire aux_not_25;
wire aux_xor_26;
wire aux_not_27;

// Internal logic
level4_ripple_alu_4bit level4_ripple_alu_4bit_inst_1 (
    .a0(a0),
    .a1(a1),
    .a2(a2),
    .a3(a3),
    .b0(b0),
    .b1(b1),
    .b2(b2),
    .b3(b3),
    .carryin(carryin),
    .subcarryin(subcarryin),
    .resultadd0(w_level4_ripple_alu_4bit_inst_1_resultadd0),
    .resultadd1(w_level4_ripple_alu_4bit_inst_1_resultadd1),
    .resultadd2(w_level4_ripple_alu_4bit_inst_1_resultadd2),
    .resultadd3(w_level4_ripple_alu_4bit_inst_1_resultadd3),
    .resultsub0(w_level4_ripple_alu_4bit_inst_1_resultsub0),
    .resultsub1(w_level4_ripple_alu_4bit_inst_1_resultsub1),
    .resultsub2(w_level4_ripple_alu_4bit_inst_1_resultsub2),
    .resultsub3(w_level4_ripple_alu_4bit_inst_1_resultsub3),
    .resultand0(w_level4_ripple_alu_4bit_inst_1_resultand0),
    .resultand1(w_level4_ripple_alu_4bit_inst_1_resultand1),
    .resultand2(w_level4_ripple_alu_4bit_inst_1_resultand2),
    .resultand3(w_level4_ripple_alu_4bit_inst_1_resultand3),
    .resultor0(w_level4_ripple_alu_4bit_inst_1_resultor0),
    .resultor1(w_level4_ripple_alu_4bit_inst_1_resultor1),
    .resultor2(w_level4_ripple_alu_4bit_inst_1_resultor2),
    .resultor3(w_level4_ripple_alu_4bit_inst_1_resultor3),
    .carryout(w_level4_ripple_alu_4bit_inst_1_carryout),
    .subcarryout(w_level4_ripple_alu_4bit_inst_1_subcarryout)
);
level4_ripple_alu_4bit level4_ripple_alu_4bit_inst_2 (
    .a0(a4),
    .a1(a5),
    .a2(a6),
    .a3(a7),
    .b0(b4),
    .b1(b5),
    .b2(b6),
    .b3(b7),
    .carryin(w_level4_ripple_alu_4bit_inst_1_carryout),
    .subcarryin(w_level4_ripple_alu_4bit_inst_1_subcarryout),
    .resultadd0(w_level4_ripple_alu_4bit_inst_2_resultadd0),
    .resultadd1(w_level4_ripple_alu_4bit_inst_2_resultadd1),
    .resultadd2(w_level4_ripple_alu_4bit_inst_2_resultadd2),
    .resultadd3(w_level4_ripple_alu_4bit_inst_2_resultadd3),
    .resultsub0(w_level4_ripple_alu_4bit_inst_2_resultsub0),
    .resultsub1(w_level4_ripple_alu_4bit_inst_2_resultsub1),
    .resultsub2(w_level4_ripple_alu_4bit_inst_2_resultsub2),
    .resultsub3(w_level4_ripple_alu_4bit_inst_2_resultsub3),
    .resultand0(w_level4_ripple_alu_4bit_inst_2_resultand0),
    .resultand1(w_level4_ripple_alu_4bit_inst_2_resultand1),
    .resultand2(w_level4_ripple_alu_4bit_inst_2_resultand2),
    .resultand3(w_level4_ripple_alu_4bit_inst_2_resultand3),
    .resultor0(w_level4_ripple_alu_4bit_inst_2_resultor0),
    .resultor1(w_level4_ripple_alu_4bit_inst_2_resultor1),
    .resultor2(w_level4_ripple_alu_4bit_inst_2_resultor2),
    .resultor3(w_level4_ripple_alu_4bit_inst_2_resultor3),
    .carryout(w_level4_ripple_alu_4bit_inst_2_carryout),
    .subcarryout(w_level4_ripple_alu_4bit_inst_2_subcarryout)
);
level2_mux_8to1 level2_mux_8to1_inst_3 (
    .data0(w_level4_ripple_alu_4bit_inst_1_resultadd0),
    .data1(w_level4_ripple_alu_4bit_inst_1_resultsub0),
    .data2(w_level4_ripple_alu_4bit_inst_1_resultand0),
    .data3(w_level4_ripple_alu_4bit_inst_1_resultor0),
    .data4(aux_xor_12),
    .data5(aux_not_13),
    .data6(shlin),
    .data7(a1),
    .sel0(aluop0),
    .sel1(aluop1),
    .sel2(aluop2),
    .enable(1'b1),
    .out(w_level2_mux_8to1_inst_3_out)
);
level2_mux_8to1 level2_mux_8to1_inst_4 (
    .data0(w_level4_ripple_alu_4bit_inst_1_resultadd1),
    .data1(w_level4_ripple_alu_4bit_inst_1_resultsub1),
    .data2(w_level4_ripple_alu_4bit_inst_1_resultand1),
    .data3(w_level4_ripple_alu_4bit_inst_1_resultor1),
    .data4(aux_xor_14),
    .data5(aux_not_15),
    .data6(a0),
    .data7(a2),
    .sel0(aluop0),
    .sel1(aluop1),
    .sel2(aluop2),
    .enable(1'b1),
    .out(w_level2_mux_8to1_inst_4_out)
);
level2_mux_8to1 level2_mux_8to1_inst_5 (
    .data0(w_level4_ripple_alu_4bit_inst_1_resultadd2),
    .data1(w_level4_ripple_alu_4bit_inst_1_resultsub2),
    .data2(w_level4_ripple_alu_4bit_inst_1_resultand2),
    .data3(w_level4_ripple_alu_4bit_inst_1_resultor2),
    .data4(aux_xor_16),
    .data5(aux_not_17),
    .data6(a1),
    .data7(a3),
    .sel0(aluop0),
    .sel1(aluop1),
    .sel2(aluop2),
    .enable(1'b1),
    .out(w_level2_mux_8to1_inst_5_out)
);
level2_mux_8to1 level2_mux_8to1_inst_6 (
    .data0(w_level4_ripple_alu_4bit_inst_1_resultadd3),
    .data1(w_level4_ripple_alu_4bit_inst_1_resultsub3),
    .data2(w_level4_ripple_alu_4bit_inst_1_resultand3),
    .data3(w_level4_ripple_alu_4bit_inst_1_resultor3),
    .data4(aux_xor_18),
    .data5(aux_not_19),
    .data6(a2),
    .data7(a4),
    .sel0(aluop0),
    .sel1(aluop1),
    .sel2(aluop2),
    .enable(1'b1),
    .out(w_level2_mux_8to1_inst_6_out)
);
level2_mux_8to1 level2_mux_8to1_inst_7 (
    .data0(w_level4_ripple_alu_4bit_inst_2_resultadd0),
    .data1(w_level4_ripple_alu_4bit_inst_2_resultsub0),
    .data2(w_level4_ripple_alu_4bit_inst_2_resultand0),
    .data3(w_level4_ripple_alu_4bit_inst_2_resultor0),
    .data4(aux_xor_20),
    .data5(aux_not_21),
    .data6(a3),
    .data7(a5),
    .sel0(aluop0),
    .sel1(aluop1),
    .sel2(aluop2),
    .enable(1'b1),
    .out(w_level2_mux_8to1_inst_7_out)
);
level2_mux_8to1 level2_mux_8to1_inst_8 (
    .data0(w_level4_ripple_alu_4bit_inst_2_resultadd1),
    .data1(w_level4_ripple_alu_4bit_inst_2_resultsub1),
    .data2(w_level4_ripple_alu_4bit_inst_2_resultand1),
    .data3(w_level4_ripple_alu_4bit_inst_2_resultor1),
    .data4(aux_xor_22),
    .data5(aux_not_23),
    .data6(a4),
    .data7(a6),
    .sel0(aluop0),
    .sel1(aluop1),
    .sel2(aluop2),
    .enable(1'b1),
    .out(w_level2_mux_8to1_inst_8_out)
);
level2_mux_8to1 level2_mux_8to1_inst_9 (
    .data0(w_level4_ripple_alu_4bit_inst_2_resultadd2),
    .data1(w_level4_ripple_alu_4bit_inst_2_resultsub2),
    .data2(w_level4_ripple_alu_4bit_inst_2_resultand2),
    .data3(w_level4_ripple_alu_4bit_inst_2_resultor2),
    .data4(aux_xor_24),
    .data5(aux_not_25),
    .data6(a5),
    .data7(a7),
    .sel0(aluop0),
    .sel1(aluop1),
    .sel2(aluop2),
    .enable(1'b1),
    .out(w_level2_mux_8to1_inst_9_out)
);
level2_mux_8to1 level2_mux_8to1_inst_10 (
    .data0(w_level4_ripple_alu_4bit_inst_2_resultadd3),
    .data1(w_level4_ripple_alu_4bit_inst_2_resultsub3),
    .data2(w_level4_ripple_alu_4bit_inst_2_resultand3),
    .data3(w_level4_ripple_alu_4bit_inst_2_resultor3),
    .data4(aux_xor_26),
    .data5(aux_not_27),
    .data6(a6),
    .data7(shrin),
    .sel0(aluop0),
    .sel1(aluop1),
    .sel2(aluop2),
    .enable(1'b1),
    .out(w_level2_mux_8to1_inst_10_out)
);
assign aux_nor_11 = ~(w_level2_mux_8to1_inst_3_out | w_level2_mux_8to1_inst_4_out | w_level2_mux_8to1_inst_5_out | w_level2_mux_8to1_inst_6_out | w_level2_mux_8to1_inst_7_out | w_level2_mux_8to1_inst_8_out | w_level2_mux_8to1_inst_9_out | w_level2_mux_8to1_inst_10_out);
assign aux_xor_12 = (a0 ^ b0);
assign aux_not_13 = ~a0;
assign aux_xor_14 = (a1 ^ b1);
assign aux_not_15 = ~a1;
assign aux_xor_16 = (a2 ^ b2);
assign aux_not_17 = ~a2;
assign aux_xor_18 = (a3 ^ b3);
assign aux_not_19 = ~a3;
assign aux_xor_20 = (a4 ^ b4);
assign aux_not_21 = ~a4;
assign aux_xor_22 = (a5 ^ b5);
assign aux_not_23 = ~a5;
assign aux_xor_24 = (a6 ^ b6);
assign aux_not_25 = ~a6;
assign aux_xor_26 = (a7 ^ b7);
assign aux_not_27 = ~a7;

assign result0 = w_level2_mux_8to1_inst_3_out;
assign result1 = w_level2_mux_8to1_inst_4_out;
assign result2 = w_level2_mux_8to1_inst_5_out;
assign result3 = w_level2_mux_8to1_inst_6_out;
assign result4 = w_level2_mux_8to1_inst_7_out;
assign result5 = w_level2_mux_8to1_inst_8_out;
assign result6 = w_level2_mux_8to1_inst_9_out;
assign result7 = w_level2_mux_8to1_inst_10_out;
assign zero = aux_nor_11;
assign sign = w_level2_mux_8to1_inst_10_out;
assign carryout = w_level4_ripple_alu_4bit_inst_2_carryout;
assign subcarryout = w_level4_ripple_alu_4bit_inst_2_subcarryout;
endmodule

// Module for LEVEL7_ALU_16BIT (generated from level7_alu_16bit.panda)
module level7_alu_16bit_ic (
    input a0,
    input a1,
    input a2,
    input a3,
    input a4,
    input a5,
    input a6,
    input a7,
    input a8,
    input a9,
    input a10,
    input a11,
    input a12,
    input a13,
    input a14,
    input a15,
    input b0,
    input b1,
    input b2,
    input b3,
    input b4,
    input b5,
    input b6,
    input b7,
    input b8,
    input b9,
    input b10,
    input b11,
    input b12,
    input b13,
    input b14,
    input b15,
    input aluop0,
    input aluop1,
    input aluop2,
    output result0,
    output result1,
    output result2,
    output result3,
    output result4,
    output result5,
    output result6,
    output result7,
    output result8,
    output result9,
    output result10,
    output result11,
    output result12,
    output result13,
    output result14,
    output result15,
    output zero,
    output sign,
    output carryout,
    output subcarryout
);

// IC instance: ALU_Low (level6_alu_8bit)
wire w_level6_alu_8bit_inst_1_result0;
wire w_level6_alu_8bit_inst_1_result1;
wire w_level6_alu_8bit_inst_1_result2;
wire w_level6_alu_8bit_inst_1_result3;
wire w_level6_alu_8bit_inst_1_result4;
wire w_level6_alu_8bit_inst_1_result5;
wire w_level6_alu_8bit_inst_1_result6;
wire w_level6_alu_8bit_inst_1_result7;
wire w_level6_alu_8bit_inst_1_zero;
wire w_level6_alu_8bit_inst_1_sign;
wire w_level6_alu_8bit_inst_1_carryout;
wire w_level6_alu_8bit_inst_1_subcarryout;
// IC instance: ALU_High (level6_alu_8bit)
wire w_level6_alu_8bit_inst_2_result0;
wire w_level6_alu_8bit_inst_2_result1;
wire w_level6_alu_8bit_inst_2_result2;
wire w_level6_alu_8bit_inst_2_result3;
wire w_level6_alu_8bit_inst_2_result4;
wire w_level6_alu_8bit_inst_2_result5;
wire w_level6_alu_8bit_inst_2_result6;
wire w_level6_alu_8bit_inst_2_result7;
wire w_level6_alu_8bit_inst_2_zero;
wire w_level6_alu_8bit_inst_2_sign;
wire w_level6_alu_8bit_inst_2_carryout;
wire w_level6_alu_8bit_inst_2_subcarryout;
wire aux_and_3;

// Internal logic
level6_alu_8bit level6_alu_8bit_inst_1 (
    .a0(a0),
    .a1(a1),
    .a2(a2),
    .a3(a3),
    .a4(a4),
    .a5(a5),
    .a6(a6),
    .a7(a7),
    .b0(b0),
    .b1(b1),
    .b2(b2),
    .b3(b3),
    .b4(b4),
    .b5(b5),
    .b6(b6),
    .b7(b7),
    .aluop0(aluop0),
    .aluop1(aluop1),
    .aluop2(aluop2),
    .carryin(1'b0),
    .subcarryin(1'b1),
    .shrin(a8),
    .shlin(1'b0),
    .result0(w_level6_alu_8bit_inst_1_result0),
    .result1(w_level6_alu_8bit_inst_1_result1),
    .result2(w_level6_alu_8bit_inst_1_result2),
    .result3(w_level6_alu_8bit_inst_1_result3),
    .result4(w_level6_alu_8bit_inst_1_result4),
    .result5(w_level6_alu_8bit_inst_1_result5),
    .result6(w_level6_alu_8bit_inst_1_result6),
    .result7(w_level6_alu_8bit_inst_1_result7),
    .zero(w_level6_alu_8bit_inst_1_zero),
    .sign(w_level6_alu_8bit_inst_1_sign),
    .carryout(w_level6_alu_8bit_inst_1_carryout),
    .subcarryout(w_level6_alu_8bit_inst_1_subcarryout)
);
level6_alu_8bit level6_alu_8bit_inst_2 (
    .a0(a8),
    .a1(a9),
    .a2(a10),
    .a3(a11),
    .a4(a12),
    .a5(a13),
    .a6(a14),
    .a7(a15),
    .b0(b8),
    .b1(b9),
    .b2(b10),
    .b3(b11),
    .b4(b12),
    .b5(b13),
    .b6(b14),
    .b7(b15),
    .aluop0(aluop0),
    .aluop1(aluop1),
    .aluop2(aluop2),
    .carryin(w_level6_alu_8bit_inst_1_carryout),
    .subcarryin(w_level6_alu_8bit_inst_1_subcarryout),
    .shrin(1'b0),
    .shlin(a7),
    .result0(w_level6_alu_8bit_inst_2_result0),
    .result1(w_level6_alu_8bit_inst_2_result1),
    .result2(w_level6_alu_8bit_inst_2_result2),
    .result3(w_level6_alu_8bit_inst_2_result3),
    .result4(w_level6_alu_8bit_inst_2_result4),
    .result5(w_level6_alu_8bit_inst_2_result5),
    .result6(w_level6_alu_8bit_inst_2_result6),
    .result7(w_level6_alu_8bit_inst_2_result7),
    .zero(w_level6_alu_8bit_inst_2_zero),
    .sign(w_level6_alu_8bit_inst_2_sign),
    .carryout(w_level6_alu_8bit_inst_2_carryout),
    .subcarryout(w_level6_alu_8bit_inst_2_subcarryout)
);
assign aux_and_3 = (w_level6_alu_8bit_inst_1_zero & w_level6_alu_8bit_inst_2_zero);

assign result0 = w_level6_alu_8bit_inst_1_result0;
assign result1 = w_level6_alu_8bit_inst_1_result1;
assign result2 = w_level6_alu_8bit_inst_1_result2;
assign result3 = w_level6_alu_8bit_inst_1_result3;
assign result4 = w_level6_alu_8bit_inst_1_result4;
assign result5 = w_level6_alu_8bit_inst_1_result5;
assign result6 = w_level6_alu_8bit_inst_1_result6;
assign result7 = w_level6_alu_8bit_inst_1_result7;
assign result8 = w_level6_alu_8bit_inst_2_result0;
assign result9 = w_level6_alu_8bit_inst_2_result1;
assign result10 = w_level6_alu_8bit_inst_2_result2;
assign result11 = w_level6_alu_8bit_inst_2_result3;
assign result12 = w_level6_alu_8bit_inst_2_result4;
assign result13 = w_level6_alu_8bit_inst_2_result5;
assign result14 = w_level6_alu_8bit_inst_2_result6;
assign result15 = w_level6_alu_8bit_inst_2_result7;
assign zero = aux_and_3;
assign sign = w_level6_alu_8bit_inst_2_sign;
assign carryout = w_level6_alu_8bit_inst_2_carryout;
assign subcarryout = w_level6_alu_8bit_inst_2_subcarryout;
endmodule

module level7_alu_16bit (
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
input input_switch29,
input input_switch30,
input input_switch31,
input input_switch32,
input input_switch33,
input input_switch34,
input input_switch35,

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
output led16_1,
output led17_1,
output led18_1,
output led19_1,
output led20_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL7_ALU_16BIT (level7_alu_16bit_ic)
wire w_level7_alu_16bit_ic_inst_1_result0;
wire w_level7_alu_16bit_ic_inst_1_result1;
wire w_level7_alu_16bit_ic_inst_1_result2;
wire w_level7_alu_16bit_ic_inst_1_result3;
wire w_level7_alu_16bit_ic_inst_1_result4;
wire w_level7_alu_16bit_ic_inst_1_result5;
wire w_level7_alu_16bit_ic_inst_1_result6;
wire w_level7_alu_16bit_ic_inst_1_result7;
wire w_level7_alu_16bit_ic_inst_1_result8;
wire w_level7_alu_16bit_ic_inst_1_result9;
wire w_level7_alu_16bit_ic_inst_1_result10;
wire w_level7_alu_16bit_ic_inst_1_result11;
wire w_level7_alu_16bit_ic_inst_1_result12;
wire w_level7_alu_16bit_ic_inst_1_result13;
wire w_level7_alu_16bit_ic_inst_1_result14;
wire w_level7_alu_16bit_ic_inst_1_result15;
wire w_level7_alu_16bit_ic_inst_1_zero;
wire w_level7_alu_16bit_ic_inst_1_sign;
wire w_level7_alu_16bit_ic_inst_1_carryout;
wire w_level7_alu_16bit_ic_inst_1_subcarryout;


// Assigning aux variables. //
level7_alu_16bit_ic level7_alu_16bit_ic_inst_1 (
    .a0(input_switch1),
    .a1(input_switch2),
    .a2(input_switch3),
    .a3(input_switch4),
    .a4(input_switch5),
    .a5(input_switch6),
    .a6(input_switch7),
    .a7(input_switch8),
    .a8(input_switch9),
    .a9(input_switch10),
    .a10(input_switch11),
    .a11(input_switch12),
    .a12(input_switch13),
    .a13(input_switch14),
    .a14(input_switch15),
    .a15(input_switch16),
    .b0(input_switch17),
    .b1(input_switch18),
    .b2(input_switch19),
    .b3(input_switch20),
    .b4(input_switch21),
    .b5(input_switch22),
    .b6(input_switch23),
    .b7(input_switch24),
    .b8(input_switch25),
    .b9(input_switch26),
    .b10(input_switch27),
    .b11(input_switch28),
    .b12(input_switch29),
    .b13(input_switch30),
    .b14(input_switch31),
    .b15(input_switch32),
    .aluop0(input_switch33),
    .aluop1(input_switch34),
    .aluop2(input_switch35),
    .result0(w_level7_alu_16bit_ic_inst_1_result0),
    .result1(w_level7_alu_16bit_ic_inst_1_result1),
    .result2(w_level7_alu_16bit_ic_inst_1_result2),
    .result3(w_level7_alu_16bit_ic_inst_1_result3),
    .result4(w_level7_alu_16bit_ic_inst_1_result4),
    .result5(w_level7_alu_16bit_ic_inst_1_result5),
    .result6(w_level7_alu_16bit_ic_inst_1_result6),
    .result7(w_level7_alu_16bit_ic_inst_1_result7),
    .result8(w_level7_alu_16bit_ic_inst_1_result8),
    .result9(w_level7_alu_16bit_ic_inst_1_result9),
    .result10(w_level7_alu_16bit_ic_inst_1_result10),
    .result11(w_level7_alu_16bit_ic_inst_1_result11),
    .result12(w_level7_alu_16bit_ic_inst_1_result12),
    .result13(w_level7_alu_16bit_ic_inst_1_result13),
    .result14(w_level7_alu_16bit_ic_inst_1_result14),
    .result15(w_level7_alu_16bit_ic_inst_1_result15),
    .zero(w_level7_alu_16bit_ic_inst_1_zero),
    .sign(w_level7_alu_16bit_ic_inst_1_sign),
    .carryout(w_level7_alu_16bit_ic_inst_1_carryout),
    .subcarryout(w_level7_alu_16bit_ic_inst_1_subcarryout)
);

// Writing output data. //
assign led1_1 = w_level7_alu_16bit_ic_inst_1_result0;
assign led2_1 = w_level7_alu_16bit_ic_inst_1_result1;
assign led3_1 = w_level7_alu_16bit_ic_inst_1_result2;
assign led4_1 = w_level7_alu_16bit_ic_inst_1_result3;
assign led5_1 = w_level7_alu_16bit_ic_inst_1_result4;
assign led6_1 = w_level7_alu_16bit_ic_inst_1_result5;
assign led7_1 = w_level7_alu_16bit_ic_inst_1_result6;
assign led8_1 = w_level7_alu_16bit_ic_inst_1_result7;
assign led9_1 = w_level7_alu_16bit_ic_inst_1_result8;
assign led10_1 = w_level7_alu_16bit_ic_inst_1_result9;
assign led11_1 = w_level7_alu_16bit_ic_inst_1_result10;
assign led12_1 = w_level7_alu_16bit_ic_inst_1_result11;
assign led13_1 = w_level7_alu_16bit_ic_inst_1_result12;
assign led14_1 = w_level7_alu_16bit_ic_inst_1_result13;
assign led15_1 = w_level7_alu_16bit_ic_inst_1_result14;
assign led16_1 = w_level7_alu_16bit_ic_inst_1_result15;
assign led17_1 = w_level7_alu_16bit_ic_inst_1_zero;
assign led18_1 = w_level7_alu_16bit_ic_inst_1_sign;
assign led19_1 = w_level7_alu_16bit_ic_inst_1_carryout;
assign led20_1 = w_level7_alu_16bit_ic_inst_1_subcarryout;
endmodule
