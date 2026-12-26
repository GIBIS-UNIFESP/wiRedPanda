// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for Mux0 (generated from level2_mux_4to1.panda)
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
assign aux_and_2 = (aux_mux_1 & enable);

assign out = aux_and_2;
endmodule

// Module for ExCompare (generated from level3_comparator_4bit_equality.panda)
module level3_comparator_4bit_equality (
    input a0,
    input a1,
    input a2,
    input a3,
    input b0,
    input b1,
    input b2,
    input b3,
    output equal
);

wire aux_xnor_1;
wire aux_xnor_2;
wire aux_xnor_3;
wire aux_xnor_4;
wire aux_and_5;

// Internal logic
assign aux_xnor_1 = ~(a0 ^ b0);
assign aux_xnor_2 = ~(a1 ^ b1);
assign aux_xnor_3 = ~(a2 ^ b2);
assign aux_xnor_4 = ~(a3 ^ b3);
assign aux_and_5 = (aux_xnor_1 & aux_xnor_2 & aux_xnor_3 & aux_xnor_4);

assign equal = aux_and_5;
endmodule

// Module for LEVEL7_DATA_FORWARDING_UNIT (generated from level7_data_forwarding_unit.panda)
module level7_data_forwarding_unit_ic (
    input sourcereg0,
    input sourcereg1,
    input sourcereg2,
    input registerdata0,
    input registerdata1,
    input registerdata2,
    input registerdata3,
    input registerdata4,
    input registerdata5,
    input registerdata6,
    input registerdata7,
    input exreg0,
    input exreg1,
    input exreg2,
    input exregwrite,
    input exdata0,
    input exdata1,
    input exdata2,
    input exdata3,
    input exdata4,
    input exdata5,
    input exdata6,
    input exdata7,
    input memreg0,
    input memreg1,
    input memreg2,
    input memregwrite,
    input memdata0,
    input memdata1,
    input memdata2,
    input memdata3,
    input memdata4,
    input memdata5,
    input memdata6,
    input memdata7,
    output forwardeddata0,
    output forwardeddata1,
    output forwardeddata2,
    output forwardeddata3,
    output forwardeddata4,
    output forwardeddata5,
    output forwardeddata6,
    output forwardeddata7
);

// IC instance: ExCompare (level3_comparator_4bit_equality)
wire w_level3_comparator_4bit_equality_inst_2_equal;
wire aux_and_3;
// IC instance: MemCompare (level3_comparator_4bit_equality)
wire w_level3_comparator_4bit_equality_inst_4_equal;
wire aux_and_5;
// IC instance: Mux0 (level2_mux_4to1)
wire w_level2_mux_4to1_inst_6_out;
// IC instance: Mux1 (level2_mux_4to1)
wire w_level2_mux_4to1_inst_7_out;
// IC instance: Mux2 (level2_mux_4to1)
wire w_level2_mux_4to1_inst_8_out;
// IC instance: Mux3 (level2_mux_4to1)
wire w_level2_mux_4to1_inst_9_out;
// IC instance: Mux4 (level2_mux_4to1)
wire w_level2_mux_4to1_inst_10_out;
// IC instance: Mux5 (level2_mux_4to1)
wire w_level2_mux_4to1_inst_11_out;
// IC instance: Mux6 (level2_mux_4to1)
wire w_level2_mux_4to1_inst_12_out;
// IC instance: Mux7 (level2_mux_4to1)
wire w_level2_mux_4to1_inst_13_out;

// Internal logic
level3_comparator_4bit_equality level3_comparator_4bit_equality_inst_2 (
    .a0(sourcereg0),
    .a1(sourcereg1),
    .a2(sourcereg2),
    .a3(1'b0),
    .b0(exreg0),
    .b1(exreg1),
    .b2(exreg2),
    .b3(1'b0),
    .equal(w_level3_comparator_4bit_equality_inst_2_equal)
);
assign aux_and_3 = (w_level3_comparator_4bit_equality_inst_2_equal & exregwrite);
level3_comparator_4bit_equality level3_comparator_4bit_equality_inst_4 (
    .a0(sourcereg0),
    .a1(sourcereg1),
    .a2(sourcereg2),
    .a3(1'b0),
    .b0(memreg0),
    .b1(memreg1),
    .b2(memreg2),
    .b3(1'b0),
    .equal(w_level3_comparator_4bit_equality_inst_4_equal)
);
assign aux_and_5 = (w_level3_comparator_4bit_equality_inst_4_equal & memregwrite);
level2_mux_4to1 level2_mux_4to1_inst_6 (
    .data0(registerdata0),
    .data1(memdata0),
    .data2(exdata0),
    .data3(exdata0),
    .sel0(aux_and_5),
    .sel1(aux_and_3),
    .enable(1'b1),
    .out(w_level2_mux_4to1_inst_6_out)
);
level2_mux_4to1 level2_mux_4to1_inst_7 (
    .data0(registerdata1),
    .data1(memdata1),
    .data2(exdata1),
    .data3(exdata1),
    .sel0(aux_and_5),
    .sel1(aux_and_3),
    .enable(1'b1),
    .out(w_level2_mux_4to1_inst_7_out)
);
level2_mux_4to1 level2_mux_4to1_inst_8 (
    .data0(registerdata2),
    .data1(memdata2),
    .data2(exdata2),
    .data3(exdata2),
    .sel0(aux_and_5),
    .sel1(aux_and_3),
    .enable(1'b1),
    .out(w_level2_mux_4to1_inst_8_out)
);
level2_mux_4to1 level2_mux_4to1_inst_9 (
    .data0(registerdata3),
    .data1(memdata3),
    .data2(exdata3),
    .data3(exdata3),
    .sel0(aux_and_5),
    .sel1(aux_and_3),
    .enable(1'b1),
    .out(w_level2_mux_4to1_inst_9_out)
);
level2_mux_4to1 level2_mux_4to1_inst_10 (
    .data0(registerdata4),
    .data1(memdata4),
    .data2(exdata4),
    .data3(exdata4),
    .sel0(aux_and_5),
    .sel1(aux_and_3),
    .enable(1'b1),
    .out(w_level2_mux_4to1_inst_10_out)
);
level2_mux_4to1 level2_mux_4to1_inst_11 (
    .data0(registerdata5),
    .data1(memdata5),
    .data2(exdata5),
    .data3(exdata5),
    .sel0(aux_and_5),
    .sel1(aux_and_3),
    .enable(1'b1),
    .out(w_level2_mux_4to1_inst_11_out)
);
level2_mux_4to1 level2_mux_4to1_inst_12 (
    .data0(registerdata6),
    .data1(memdata6),
    .data2(exdata6),
    .data3(exdata6),
    .sel0(aux_and_5),
    .sel1(aux_and_3),
    .enable(1'b1),
    .out(w_level2_mux_4to1_inst_12_out)
);
level2_mux_4to1 level2_mux_4to1_inst_13 (
    .data0(registerdata7),
    .data1(memdata7),
    .data2(exdata7),
    .data3(exdata7),
    .sel0(aux_and_5),
    .sel1(aux_and_3),
    .enable(1'b1),
    .out(w_level2_mux_4to1_inst_13_out)
);

assign forwardeddata0 = w_level2_mux_4to1_inst_6_out;
assign forwardeddata1 = w_level2_mux_4to1_inst_7_out;
assign forwardeddata2 = w_level2_mux_4to1_inst_8_out;
assign forwardeddata3 = w_level2_mux_4to1_inst_9_out;
assign forwardeddata4 = w_level2_mux_4to1_inst_10_out;
assign forwardeddata5 = w_level2_mux_4to1_inst_11_out;
assign forwardeddata6 = w_level2_mux_4to1_inst_12_out;
assign forwardeddata7 = w_level2_mux_4to1_inst_13_out;
endmodule

module level7_data_forwarding_unit (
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
output led8_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL7_DATA_FORWARDING_UNIT (level7_data_forwarding_unit_ic)
wire w_level7_data_forwarding_unit_ic_inst_1_forwardeddata0;
wire w_level7_data_forwarding_unit_ic_inst_1_forwardeddata1;
wire w_level7_data_forwarding_unit_ic_inst_1_forwardeddata2;
wire w_level7_data_forwarding_unit_ic_inst_1_forwardeddata3;
wire w_level7_data_forwarding_unit_ic_inst_1_forwardeddata4;
wire w_level7_data_forwarding_unit_ic_inst_1_forwardeddata5;
wire w_level7_data_forwarding_unit_ic_inst_1_forwardeddata6;
wire w_level7_data_forwarding_unit_ic_inst_1_forwardeddata7;


// Assigning aux variables. //
level7_data_forwarding_unit_ic level7_data_forwarding_unit_ic_inst_1 (
    .sourcereg0(input_switch1),
    .sourcereg1(input_switch2),
    .sourcereg2(input_switch3),
    .registerdata0(input_switch4),
    .registerdata1(input_switch5),
    .registerdata2(input_switch6),
    .registerdata3(input_switch7),
    .registerdata4(input_switch8),
    .registerdata5(input_switch9),
    .registerdata6(input_switch10),
    .registerdata7(input_switch11),
    .exreg0(input_switch12),
    .exreg1(input_switch13),
    .exreg2(input_switch14),
    .exregwrite(input_switch15),
    .exdata0(input_switch16),
    .exdata1(input_switch17),
    .exdata2(input_switch18),
    .exdata3(input_switch19),
    .exdata4(input_switch20),
    .exdata5(input_switch21),
    .exdata6(input_switch22),
    .exdata7(input_switch23),
    .memreg0(input_switch24),
    .memreg1(input_switch25),
    .memreg2(input_switch26),
    .memregwrite(input_switch27),
    .memdata0(input_switch28),
    .memdata1(input_switch29),
    .memdata2(input_switch30),
    .memdata3(input_switch31),
    .memdata4(input_switch32),
    .memdata5(input_switch33),
    .memdata6(input_switch34),
    .memdata7(input_switch35),
    .forwardeddata0(w_level7_data_forwarding_unit_ic_inst_1_forwardeddata0),
    .forwardeddata1(w_level7_data_forwarding_unit_ic_inst_1_forwardeddata1),
    .forwardeddata2(w_level7_data_forwarding_unit_ic_inst_1_forwardeddata2),
    .forwardeddata3(w_level7_data_forwarding_unit_ic_inst_1_forwardeddata3),
    .forwardeddata4(w_level7_data_forwarding_unit_ic_inst_1_forwardeddata4),
    .forwardeddata5(w_level7_data_forwarding_unit_ic_inst_1_forwardeddata5),
    .forwardeddata6(w_level7_data_forwarding_unit_ic_inst_1_forwardeddata6),
    .forwardeddata7(w_level7_data_forwarding_unit_ic_inst_1_forwardeddata7)
);

// Writing output data. //
assign led1_1 = w_level7_data_forwarding_unit_ic_inst_1_forwardeddata0;
assign led2_1 = w_level7_data_forwarding_unit_ic_inst_1_forwardeddata1;
assign led3_1 = w_level7_data_forwarding_unit_ic_inst_1_forwardeddata2;
assign led4_1 = w_level7_data_forwarding_unit_ic_inst_1_forwardeddata3;
assign led5_1 = w_level7_data_forwarding_unit_ic_inst_1_forwardeddata4;
assign led6_1 = w_level7_data_forwarding_unit_ic_inst_1_forwardeddata5;
assign led7_1 = w_level7_data_forwarding_unit_ic_inst_1_forwardeddata6;
assign led8_1 = w_level7_data_forwarding_unit_ic_inst_1_forwardeddata7;
endmodule
