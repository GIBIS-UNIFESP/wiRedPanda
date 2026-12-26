// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL2_PRIORITY_ENCODER_8TO3 (generated from level2_priority_encoder_8to3.panda)
module level2_priority_encoder_8to3_ic (
    input data0,
    input data1,
    input data2,
    input data3,
    input data4,
    input data5,
    input data6,
    input data7,
    input ei,
    output addr0,
    output addr1,
    output addr2,
    output valid,
    output eo
);

wire aux_or_1;
wire aux_nor_2;
wire aux_nor_3;
wire aux_nor_4;
wire aux_nor_5;
wire aux_nor_6;
wire aux_not_7;
wire aux_and_8;
wire aux_and_9;
wire aux_and_10;
wire aux_and_11;
wire aux_and_12;
wire aux_and_13;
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
wire aux_or_61;
wire aux_or_62;
wire aux_or_63;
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
wire aux_and_83;
wire aux_and_84;
wire aux_and_85;
wire aux_and_86;
wire aux_and_87;
wire aux_node_88;
wire aux_node_89;
wire aux_not_90;
wire aux_node_91;
wire aux_node_92;
wire aux_node_93;
wire aux_node_94;
wire aux_node_95;
wire aux_node_96;
wire aux_node_97;

// Internal logic
assign aux_or_1 = (data0 | aux_node_15 | aux_node_20 | aux_node_26 | aux_node_33 | aux_node_41 | aux_node_50 | aux_node_60);
assign aux_nor_2 = ~(aux_node_19 | aux_node_25 | aux_node_32 | aux_node_40 | aux_node_49 | aux_node_59);
assign aux_nor_3 = ~(aux_node_24 | aux_node_31 | aux_node_39 | aux_node_48 | aux_node_58);
assign aux_nor_4 = ~(aux_node_30 | aux_node_38 | aux_node_47 | aux_node_57);
assign aux_nor_5 = ~(aux_node_37 | aux_node_46 | aux_node_56);
assign aux_nor_6 = ~(aux_node_45 | aux_node_55);
assign aux_not_7 = ~aux_node_54;
assign aux_and_8 = (aux_node_14 & aux_node_17);
assign aux_and_9 = (aux_node_18 & aux_node_22);
assign aux_and_10 = (aux_node_23 & aux_node_28);
assign aux_and_11 = (aux_node_29 & aux_node_35);
assign aux_and_12 = (aux_node_36 & aux_node_43);
assign aux_and_13 = (aux_node_44 & aux_node_52);
assign aux_node_14 = data1;
assign aux_node_15 = aux_node_14;
assign aux_node_16 = aux_nor_2;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = data2;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = aux_node_19;
assign aux_node_21 = aux_nor_3;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = data3;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_nor_4;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = data4;
assign aux_node_30 = aux_node_29;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_nor_5;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = data5;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = aux_node_38;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_nor_6;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = data6;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;
assign aux_node_48 = aux_node_47;
assign aux_node_49 = aux_node_48;
assign aux_node_50 = aux_node_49;
assign aux_node_51 = aux_not_7;
assign aux_node_52 = aux_node_51;
assign aux_node_53 = data7;
assign aux_node_54 = aux_node_53;
assign aux_node_55 = aux_node_54;
assign aux_node_56 = aux_node_55;
assign aux_node_57 = aux_node_56;
assign aux_node_58 = aux_node_57;
assign aux_node_59 = aux_node_58;
assign aux_node_60 = aux_node_59;
assign aux_or_61 = (aux_node_65 | aux_node_70 | aux_node_75 | aux_node_82);
assign aux_or_62 = (aux_node_67 | aux_node_69 | aux_node_78 | aux_node_81);
assign aux_or_63 = (aux_node_72 | aux_node_74 | aux_node_77 | aux_node_80);
assign aux_node_64 = aux_and_8;
assign aux_node_65 = aux_node_64;
assign aux_node_66 = aux_and_9;
assign aux_node_67 = aux_node_66;
assign aux_node_68 = aux_and_10;
assign aux_node_69 = aux_node_68;
assign aux_node_70 = aux_node_69;
assign aux_node_71 = aux_and_11;
assign aux_node_72 = aux_node_71;
assign aux_node_73 = aux_and_12;
assign aux_node_74 = aux_node_73;
assign aux_node_75 = aux_node_74;
assign aux_node_76 = aux_and_13;
assign aux_node_77 = aux_node_76;
assign aux_node_78 = aux_node_77;
assign aux_node_79 = aux_node_53;
assign aux_node_80 = aux_node_79;
assign aux_node_81 = aux_node_80;
assign aux_node_82 = aux_node_81;
assign aux_and_83 = (aux_or_61 & aux_node_97);
assign aux_and_84 = (aux_or_62 & aux_node_96);
assign aux_and_85 = (aux_or_63 & aux_node_95);
assign aux_and_86 = (aux_node_89 & aux_node_94);
assign aux_and_87 = (aux_node_91 & aux_node_93);
assign aux_node_88 = aux_or_1;
assign aux_node_89 = aux_node_88;
assign aux_not_90 = ~aux_node_89;
assign aux_node_91 = aux_not_90;
assign aux_node_92 = ei;
assign aux_node_93 = aux_node_92;
assign aux_node_94 = aux_node_93;
assign aux_node_95 = aux_node_94;
assign aux_node_96 = aux_node_95;
assign aux_node_97 = aux_node_96;

assign addr0 = aux_and_83;
assign addr1 = aux_and_84;
assign addr2 = aux_and_85;
assign valid = aux_and_86;
assign eo = aux_and_87;
endmodule

module level2_priority_encoder_8to3 (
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

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1,
output led5_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL2_PRIORITY_ENCODER_8TO3 (level2_priority_encoder_8to3_ic)
wire w_level2_priority_encoder_8to3_ic_inst_1_addr0;
wire w_level2_priority_encoder_8to3_ic_inst_1_addr1;
wire w_level2_priority_encoder_8to3_ic_inst_1_addr2;
wire w_level2_priority_encoder_8to3_ic_inst_1_valid;
wire w_level2_priority_encoder_8to3_ic_inst_1_eo;


// Assigning aux variables. //
level2_priority_encoder_8to3_ic level2_priority_encoder_8to3_ic_inst_1 (
    .data0(input_switch1),
    .data1(input_switch2),
    .data2(input_switch3),
    .data3(input_switch4),
    .data4(input_switch5),
    .data5(input_switch6),
    .data6(input_switch7),
    .data7(input_switch8),
    .ei(input_switch9),
    .addr0(w_level2_priority_encoder_8to3_ic_inst_1_addr0),
    .addr1(w_level2_priority_encoder_8to3_ic_inst_1_addr1),
    .addr2(w_level2_priority_encoder_8to3_ic_inst_1_addr2),
    .valid(w_level2_priority_encoder_8to3_ic_inst_1_valid),
    .eo(w_level2_priority_encoder_8to3_ic_inst_1_eo)
);

// Writing output data. //
assign led1_1 = w_level2_priority_encoder_8to3_ic_inst_1_addr0;
assign led2_1 = w_level2_priority_encoder_8to3_ic_inst_1_addr1;
assign led3_1 = w_level2_priority_encoder_8to3_ic_inst_1_addr2;
assign led4_1 = w_level2_priority_encoder_8to3_ic_inst_1_valid;
assign led5_1 = w_level2_priority_encoder_8to3_ic_inst_1_eo;
endmodule
