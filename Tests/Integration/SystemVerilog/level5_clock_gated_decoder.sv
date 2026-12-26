// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for WHICH ONE (generated from level2_decoder_3to8.panda)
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

wire aux_and_1;
wire aux_and_2;
wire aux_and_3;
wire aux_and_4;
wire aux_and_5;
wire aux_and_6;
wire aux_and_7;
wire aux_and_8;
wire aux_node_9;
wire aux_not_10;
wire aux_node_11;
wire aux_node_12;
wire aux_node_13;
wire aux_node_14;
wire aux_node_15;
wire aux_node_16;
wire aux_node_17;
wire aux_node_18;
wire aux_node_19;
wire aux_not_20;
wire aux_node_21;
wire aux_node_22;
wire aux_node_23;
wire aux_node_24;
wire aux_node_25;
wire aux_node_26;
wire aux_node_27;
wire aux_node_28;
wire aux_node_29;
wire aux_not_30;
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

// Internal logic
assign aux_and_1 = (aux_node_11 & aux_node_21 & aux_node_31 & aux_node_40);
assign aux_and_2 = (aux_node_15 & aux_node_22 & aux_node_32 & aux_node_41);
assign aux_and_3 = (aux_node_12 & aux_node_25 & aux_node_33 & aux_node_42);
assign aux_and_4 = (aux_node_16 & aux_node_26 & aux_node_34 & aux_node_43);
assign aux_and_5 = (aux_node_13 & aux_node_23 & aux_node_35 & aux_node_44);
assign aux_and_6 = (aux_node_17 & aux_node_24 & aux_node_36 & aux_node_45);
assign aux_and_7 = (aux_node_14 & aux_node_27 & aux_node_37 & aux_node_46);
assign aux_and_8 = (aux_node_18 & aux_node_28 & aux_node_38 & aux_node_47);
assign aux_node_9 = addr0;
assign aux_not_10 = ~aux_node_9;
assign aux_node_11 = aux_not_10;
assign aux_node_12 = aux_node_11;
assign aux_node_13 = aux_node_12;
assign aux_node_14 = aux_node_13;
assign aux_node_15 = aux_node_9;
assign aux_node_16 = aux_node_15;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = aux_node_17;
assign aux_node_19 = addr1;
assign aux_not_20 = ~aux_node_19;
assign aux_node_21 = aux_not_20;
assign aux_node_22 = aux_node_21;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = aux_node_23;
assign aux_node_25 = aux_node_19;
assign aux_node_26 = aux_node_25;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = aux_node_27;
assign aux_node_29 = addr2;
assign aux_not_30 = ~aux_node_29;
assign aux_node_31 = aux_not_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_29;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_37;
assign aux_node_39 = enable;
assign aux_node_40 = aux_node_39;
assign aux_node_41 = aux_node_40;
assign aux_node_42 = aux_node_41;
assign aux_node_43 = aux_node_42;
assign aux_node_44 = aux_node_43;
assign aux_node_45 = aux_node_44;
assign aux_node_46 = aux_node_45;
assign aux_node_47 = aux_node_46;

assign out0 = aux_and_1;
assign out1 = aux_and_2;
assign out2 = aux_and_3;
assign out3 = aux_and_4;
assign out4 = aux_and_5;
assign out5 = aux_and_6;
assign out6 = aux_and_7;
assign out7 = aux_and_8;
endmodule

// Module for LEVEL5_CLOCK_GATED_DECODER (generated from level5_clock_gated_decoder.panda)
module level5_clock_gated_decoder_ic (
    input addr0,
    input addr1,
    input addr2,
    input writeenable,
    input clock,
    output out0,
    output out1,
    output out2,
    output out3,
    output out4,
    output out5,
    output out6,
    output out7
);

// IC instance: WHICH ONE (level2_decoder_3to8)
wire w_level2_decoder_3to8_inst_1_out0;
wire w_level2_decoder_3to8_inst_1_out1;
wire w_level2_decoder_3to8_inst_1_out2;
wire w_level2_decoder_3to8_inst_1_out3;
wire w_level2_decoder_3to8_inst_1_out4;
wire w_level2_decoder_3to8_inst_1_out5;
wire w_level2_decoder_3to8_inst_1_out6;
wire w_level2_decoder_3to8_inst_1_out7;
wire aux_node_2;
wire aux_node_3;
wire aux_node_4;
wire aux_node_5;
wire aux_node_6;
wire aux_node_7;
wire aux_and_8;
wire aux_and_9;
wire aux_and_10;
wire aux_and_11;
wire aux_and_12;
wire aux_and_13;
wire aux_and_14;
wire aux_and_15;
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

// Internal logic
level2_decoder_3to8 level2_decoder_3to8_inst_1 (
    .addr0(addr0),
    .addr1(aux_node_3),
    .addr2(aux_node_5),
    .enable(aux_node_7),
    .out0(w_level2_decoder_3to8_inst_1_out0),
    .out1(w_level2_decoder_3to8_inst_1_out1),
    .out2(w_level2_decoder_3to8_inst_1_out2),
    .out3(w_level2_decoder_3to8_inst_1_out3),
    .out4(w_level2_decoder_3to8_inst_1_out4),
    .out5(w_level2_decoder_3to8_inst_1_out5),
    .out6(w_level2_decoder_3to8_inst_1_out6),
    .out7(w_level2_decoder_3to8_inst_1_out7)
);
assign aux_node_2 = addr1;
assign aux_node_3 = aux_node_2;
assign aux_node_4 = addr2;
assign aux_node_5 = aux_node_4;
assign aux_node_6 = writeenable;
assign aux_node_7 = aux_node_6;
assign aux_and_8 = (aux_node_17 & aux_node_38);
assign aux_and_9 = (aux_node_19 & aux_node_37);
assign aux_and_10 = (aux_node_21 & aux_node_36);
assign aux_and_11 = (w_level2_decoder_3to8_inst_1_out3 & aux_node_35);
assign aux_and_12 = (aux_node_23 & aux_node_34);
assign aux_and_13 = (aux_node_25 & aux_node_33);
assign aux_and_14 = (aux_node_27 & aux_node_32);
assign aux_and_15 = (aux_node_29 & aux_node_31);
assign aux_node_16 = w_level2_decoder_3to8_inst_1_out0;
assign aux_node_17 = aux_node_16;
assign aux_node_18 = w_level2_decoder_3to8_inst_1_out1;
assign aux_node_19 = aux_node_18;
assign aux_node_20 = w_level2_decoder_3to8_inst_1_out2;
assign aux_node_21 = aux_node_20;
assign aux_node_22 = w_level2_decoder_3to8_inst_1_out4;
assign aux_node_23 = aux_node_22;
assign aux_node_24 = w_level2_decoder_3to8_inst_1_out5;
assign aux_node_25 = aux_node_24;
assign aux_node_26 = w_level2_decoder_3to8_inst_1_out6;
assign aux_node_27 = aux_node_26;
assign aux_node_28 = w_level2_decoder_3to8_inst_1_out7;
assign aux_node_29 = aux_node_28;
assign aux_node_30 = clock;
assign aux_node_31 = aux_node_30;
assign aux_node_32 = aux_node_31;
assign aux_node_33 = aux_node_32;
assign aux_node_34 = aux_node_33;
assign aux_node_35 = aux_node_34;
assign aux_node_36 = aux_node_35;
assign aux_node_37 = aux_node_36;
assign aux_node_38 = aux_node_37;

assign out0 = aux_and_8;
assign out1 = aux_and_9;
assign out2 = aux_and_10;
assign out3 = aux_and_11;
assign out4 = aux_and_12;
assign out5 = aux_and_13;
assign out6 = aux_and_14;
assign out7 = aux_and_15;
endmodule

module level5_clock_gated_decoder (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,
input input_switch5,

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
// IC instance: LEVEL5_CLOCK_GATED_DECODER (level5_clock_gated_decoder_ic)
wire w_level5_clock_gated_decoder_ic_inst_1_out0;
wire w_level5_clock_gated_decoder_ic_inst_1_out1;
wire w_level5_clock_gated_decoder_ic_inst_1_out2;
wire w_level5_clock_gated_decoder_ic_inst_1_out3;
wire w_level5_clock_gated_decoder_ic_inst_1_out4;
wire w_level5_clock_gated_decoder_ic_inst_1_out5;
wire w_level5_clock_gated_decoder_ic_inst_1_out6;
wire w_level5_clock_gated_decoder_ic_inst_1_out7;


// Assigning aux variables. //
level5_clock_gated_decoder_ic level5_clock_gated_decoder_ic_inst_1 (
    .addr0(input_switch1),
    .addr1(input_switch2),
    .addr2(input_switch3),
    .writeenable(input_switch4),
    .clock(input_switch5),
    .out0(w_level5_clock_gated_decoder_ic_inst_1_out0),
    .out1(w_level5_clock_gated_decoder_ic_inst_1_out1),
    .out2(w_level5_clock_gated_decoder_ic_inst_1_out2),
    .out3(w_level5_clock_gated_decoder_ic_inst_1_out3),
    .out4(w_level5_clock_gated_decoder_ic_inst_1_out4),
    .out5(w_level5_clock_gated_decoder_ic_inst_1_out5),
    .out6(w_level5_clock_gated_decoder_ic_inst_1_out6),
    .out7(w_level5_clock_gated_decoder_ic_inst_1_out7)
);

// Writing output data. //
assign led1_1 = w_level5_clock_gated_decoder_ic_inst_1_out0;
assign led2_1 = w_level5_clock_gated_decoder_ic_inst_1_out1;
assign led3_1 = w_level5_clock_gated_decoder_ic_inst_1_out2;
assign led4_1 = w_level5_clock_gated_decoder_ic_inst_1_out3;
assign led5_1 = w_level5_clock_gated_decoder_ic_inst_1_out4;
assign led6_1 = w_level5_clock_gated_decoder_ic_inst_1_out5;
assign led7_1 = w_level5_clock_gated_decoder_ic_inst_1_out6;
assign led8_1 = w_level5_clock_gated_decoder_ic_inst_1_out7;
endmodule
