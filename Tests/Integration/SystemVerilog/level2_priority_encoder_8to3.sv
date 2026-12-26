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

wire aux_not_1;
wire aux_and_2;
wire aux_nor_3;
wire aux_and_4;
wire aux_nor_5;
wire aux_and_6;
wire aux_nor_7;
wire aux_and_8;
wire aux_nor_9;
wire aux_and_10;
wire aux_nor_11;
wire aux_and_12;
wire aux_or_13;
wire aux_or_14;
wire aux_or_15;
wire aux_or_16;
wire aux_not_17;
wire aux_and_18;
wire aux_and_19;
wire aux_and_20;
wire aux_and_21;
wire aux_and_22;

// Internal logic
assign aux_not_1 = ~data7;
assign aux_and_2 = (data6 & aux_not_1);
assign aux_nor_3 = ~(data6 | data7);
assign aux_and_4 = (data5 & aux_nor_3);
assign aux_nor_5 = ~(data5 | data6 | data7);
assign aux_and_6 = (data4 & aux_nor_5);
assign aux_nor_7 = ~(data4 | data5 | data6 | data7);
assign aux_and_8 = (data3 & aux_nor_7);
assign aux_nor_9 = ~(data3 | data4 | data5 | data6 | data7);
assign aux_and_10 = (data2 & aux_nor_9);
assign aux_nor_11 = ~(data2 | data3 | data4 | data5 | data6 | data7);
assign aux_and_12 = (data1 & aux_nor_11);
assign aux_or_13 = (aux_and_12 | aux_and_8 | aux_and_4 | data7);
assign aux_or_14 = (aux_and_10 | aux_and_8 | aux_and_2 | data7);
assign aux_or_15 = (aux_and_6 | aux_and_4 | aux_and_2 | data7);
assign aux_or_16 = (data0 | data1 | data2 | data3 | data4 | data5 | data6 | data7);
assign aux_not_17 = ~aux_or_16;
assign aux_and_18 = (aux_or_13 & ei);
assign aux_and_19 = (aux_or_14 & ei);
assign aux_and_20 = (aux_or_15 & ei);
assign aux_and_21 = (aux_or_16 & ei);
assign aux_and_22 = (aux_not_17 & ei);

assign addr0 = aux_and_18;
assign addr1 = aux_and_19;
assign addr2 = aux_and_20;
assign valid = aux_and_21;
assign eo = aux_and_22;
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
