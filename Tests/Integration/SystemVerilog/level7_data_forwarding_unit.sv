// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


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

// Module for EX (generated from level3_comparator_4bit_equality.panda)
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

wire aux_and_1;
wire aux_xnor_2;
wire aux_node_3;
wire aux_node_4;
wire aux_xnor_5;
wire aux_node_6;
wire aux_node_7;
wire aux_xnor_8;
wire aux_node_9;
wire aux_node_10;
wire aux_xnor_11;
wire aux_node_12;
wire aux_node_13;

// Internal logic
assign aux_and_1 = (aux_xnor_2 & aux_xnor_5 & aux_xnor_8 & aux_xnor_11);
assign aux_xnor_2 = ~(a0 ^ aux_node_4);
assign aux_node_3 = b0;
assign aux_node_4 = aux_node_3;
assign aux_xnor_5 = ~(a1 ^ aux_node_7);
assign aux_node_6 = b1;
assign aux_node_7 = aux_node_6;
assign aux_xnor_8 = ~(a2 ^ aux_node_10);
assign aux_node_9 = b2;
assign aux_node_10 = aux_node_9;
assign aux_xnor_11 = ~(a3 ^ aux_node_13);
assign aux_node_12 = b3;
assign aux_node_13 = aux_node_12;

assign equal = aux_and_1;
endmodule

// Module for BITS 0 TO 3 (generated from level4_bus_mux_4bit.panda)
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

// Module for REGISTER OR MEM (generated from level4_bus_mux_8bit.panda)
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

// IC instance: EX (level3_comparator_4bit_equality)
wire w_level3_comparator_4bit_equality_inst_1_equal;
// IC instance: MEM (level3_comparator_4bit_equality)
wire w_level3_comparator_4bit_equality_inst_2_equal;
wire aux_and_3;
wire aux_and_4;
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
// IC instance: REGISTER OR MEM (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_30_out0;
wire w_level4_bus_mux_8bit_inst_30_out1;
wire w_level4_bus_mux_8bit_inst_30_out2;
wire w_level4_bus_mux_8bit_inst_30_out3;
wire w_level4_bus_mux_8bit_inst_30_out4;
wire w_level4_bus_mux_8bit_inst_30_out5;
wire w_level4_bus_mux_8bit_inst_30_out6;
wire w_level4_bus_mux_8bit_inst_30_out7;
// IC instance: THAT OR EX (level4_bus_mux_8bit)
wire w_level4_bus_mux_8bit_inst_31_out0;
wire w_level4_bus_mux_8bit_inst_31_out1;
wire w_level4_bus_mux_8bit_inst_31_out2;
wire w_level4_bus_mux_8bit_inst_31_out3;
wire w_level4_bus_mux_8bit_inst_31_out4;
wire w_level4_bus_mux_8bit_inst_31_out5;
wire w_level4_bus_mux_8bit_inst_31_out6;
wire w_level4_bus_mux_8bit_inst_31_out7;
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

// Internal logic
level3_comparator_4bit_equality level3_comparator_4bit_equality_inst_1 (
    .a0(aux_node_7),
    .a1(aux_node_14),
    .a2(aux_node_21),
    .a3(1'b0),
    .b0(aux_node_9),
    .b1(aux_node_16),
    .b2(aux_node_23),
    .b3(1'b0),
    .equal(w_level3_comparator_4bit_equality_inst_1_equal)
);
level3_comparator_4bit_equality level3_comparator_4bit_equality_inst_2 (
    .a0(aux_node_6),
    .a1(aux_node_13),
    .a2(aux_node_20),
    .a3(1'b0),
    .b0(aux_node_11),
    .b1(aux_node_18),
    .b2(aux_node_25),
    .b3(1'b0),
    .equal(w_level3_comparator_4bit_equality_inst_2_equal)
);
assign aux_and_3 = (w_level3_comparator_4bit_equality_inst_1_equal & aux_node_27);
assign aux_and_4 = (w_level3_comparator_4bit_equality_inst_2_equal & aux_node_29);
assign aux_node_5 = sourcereg0;
assign aux_node_6 = aux_node_5;
assign aux_node_7 = aux_node_6;
assign aux_node_8 = exreg0;
assign aux_node_9 = aux_node_8;
assign aux_node_10 = memreg0;
assign aux_node_11 = aux_node_10;
assign aux_node_12 = sourcereg1;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = exreg1;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = memreg1;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = sourcereg2;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = exreg2;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = memreg2;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = exregwrite;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = memregwrite;
assign aux_node_29 = aux_node_28;
level4_bus_mux_8bit level4_bus_mux_8bit_inst_30 (
    .in00(aux_node_33),
    .in01(aux_node_39),
    .in02(aux_node_45),
    .in03(aux_node_51),
    .in04(aux_node_57),
    .in05(aux_node_63),
    .in06(aux_node_69),
    .in07(aux_node_75),
    .in10(aux_node_35),
    .in11(aux_node_41),
    .in12(aux_node_47),
    .in13(aux_node_53),
    .in14(aux_node_59),
    .in15(aux_node_65),
    .in16(aux_node_71),
    .in17(aux_node_77),
    .sel(aux_node_83),
    .out0(w_level4_bus_mux_8bit_inst_30_out0),
    .out1(w_level4_bus_mux_8bit_inst_30_out1),
    .out2(w_level4_bus_mux_8bit_inst_30_out2),
    .out3(w_level4_bus_mux_8bit_inst_30_out3),
    .out4(w_level4_bus_mux_8bit_inst_30_out4),
    .out5(w_level4_bus_mux_8bit_inst_30_out5),
    .out6(w_level4_bus_mux_8bit_inst_30_out6),
    .out7(w_level4_bus_mux_8bit_inst_30_out7)
);
level4_bus_mux_8bit level4_bus_mux_8bit_inst_31 (
    .in00(w_level4_bus_mux_8bit_inst_30_out0),
    .in01(w_level4_bus_mux_8bit_inst_30_out1),
    .in02(w_level4_bus_mux_8bit_inst_30_out2),
    .in03(w_level4_bus_mux_8bit_inst_30_out3),
    .in04(w_level4_bus_mux_8bit_inst_30_out4),
    .in05(w_level4_bus_mux_8bit_inst_30_out5),
    .in06(w_level4_bus_mux_8bit_inst_30_out6),
    .in07(w_level4_bus_mux_8bit_inst_30_out7),
    .in10(aux_node_37),
    .in11(aux_node_43),
    .in12(aux_node_49),
    .in13(aux_node_55),
    .in14(aux_node_61),
    .in15(aux_node_67),
    .in16(aux_node_73),
    .in17(aux_node_79),
    .sel(aux_node_87),
    .out0(w_level4_bus_mux_8bit_inst_31_out0),
    .out1(w_level4_bus_mux_8bit_inst_31_out1),
    .out2(w_level4_bus_mux_8bit_inst_31_out2),
    .out3(w_level4_bus_mux_8bit_inst_31_out3),
    .out4(w_level4_bus_mux_8bit_inst_31_out4),
    .out5(w_level4_bus_mux_8bit_inst_31_out5),
    .out6(w_level4_bus_mux_8bit_inst_31_out6),
    .out7(w_level4_bus_mux_8bit_inst_31_out7)
);
assign aux_node_32 = registerdata0;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = memdata0;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = exdata0;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = registerdata1;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = memdata1;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = exdata1;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = registerdata2;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = memdata2;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = exdata2;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = registerdata3;
assign aux_node_51 = aux_node_50;
assign aux_node_52 = memdata3;
assign aux_node_53 = aux_node_52;
assign aux_node_54 = exdata3;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = registerdata4;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = memdata4;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = exdata4;
assign aux_node_61 = aux_node_60;
assign aux_node_62 = registerdata5;
assign aux_node_63 = aux_node_62;
assign aux_node_64 = memdata5;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = exdata5;
assign aux_node_67 = aux_node_66;
assign aux_node_68 = registerdata6;
assign aux_node_69 = aux_node_68;
assign aux_node_70 = memdata6;
assign aux_node_71 = aux_node_70;
assign aux_node_72 = exdata6;
assign aux_node_73 = aux_node_72;
assign aux_node_74 = registerdata7;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = memdata7;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = exdata7;
assign aux_node_79 = aux_node_78;
assign aux_node_80 = aux_and_4;
assign aux_node_81 = aux_node_80;
assign aux_node_82 = aux_node_81;
assign aux_node_83 = aux_node_82;
assign aux_node_84 = aux_and_3;
assign aux_node_85 = aux_node_84;
assign aux_node_86 = aux_node_85;
assign aux_node_87 = aux_node_86;

assign forwardeddata0 = w_level4_bus_mux_8bit_inst_31_out0;
assign forwardeddata1 = w_level4_bus_mux_8bit_inst_31_out1;
assign forwardeddata2 = w_level4_bus_mux_8bit_inst_31_out2;
assign forwardeddata3 = w_level4_bus_mux_8bit_inst_31_out3;
assign forwardeddata4 = w_level4_bus_mux_8bit_inst_31_out4;
assign forwardeddata5 = w_level4_bus_mux_8bit_inst_31_out5;
assign forwardeddata6 = w_level4_bus_mux_8bit_inst_31_out6;
assign forwardeddata7 = w_level4_bus_mux_8bit_inst_31_out7;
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
