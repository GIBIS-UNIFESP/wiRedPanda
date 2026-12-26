// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //


// Module for LEVEL3_BCD_7SEGMENT_DECODER (generated from level3_bcd_7segment_decoder.panda)
module level3_bcd_7segment_decoder_ic (
    input bcd0,
    input bcd1,
    input bcd2,
    input bcd3,
    output segmenta,
    output segmentb,
    output segmentc,
    output segmentd,
    output segmente,
    output segmentf,
    output segmentg
);

wire aux_not_1;
wire aux_not_2;
wire aux_not_3;
wire aux_not_4;
wire aux_and_5;
wire aux_and_6;
wire aux_and_7;
wire aux_and_8;
wire aux_and_9;
wire aux_and_10;
wire aux_and_11;
wire aux_and_12;
wire aux_and_13;
wire aux_and_14;
wire aux_or_15;
wire aux_or_16;
wire aux_or_17;
wire aux_or_18;
wire aux_or_19;
wire aux_or_20;
wire aux_or_21;
wire aux_or_22;

// Internal logic
assign aux_not_1 = ~bcd0;
assign aux_not_2 = ~bcd1;
assign aux_not_3 = ~bcd2;
assign aux_not_4 = ~bcd3;
assign aux_and_5 = (aux_not_1 & aux_not_2 & aux_not_3 & aux_not_4);
assign aux_and_6 = (bcd0 & aux_not_2 & aux_not_3 & aux_not_4);
assign aux_and_7 = (aux_not_1 & bcd1 & aux_not_3 & aux_not_4);
assign aux_and_8 = (bcd0 & bcd1 & aux_not_3 & aux_not_4);
assign aux_and_9 = (aux_not_1 & aux_not_2 & bcd2 & aux_not_4);
assign aux_and_10 = (bcd0 & aux_not_2 & bcd2 & aux_not_4);
assign aux_and_11 = (aux_not_1 & bcd1 & bcd2 & aux_not_4);
assign aux_and_12 = (bcd0 & bcd1 & bcd2 & aux_not_4);
assign aux_and_13 = (aux_not_1 & aux_not_2 & aux_not_3 & bcd3);
assign aux_and_14 = (bcd0 & aux_not_2 & aux_not_3 & bcd3);
assign aux_or_15 = (aux_and_5 | aux_and_7 | aux_and_8 | aux_and_10 | aux_and_11 | aux_and_12 | aux_and_13 | aux_and_14);
assign aux_or_16 = (aux_and_5 | aux_and_6 | aux_and_7 | aux_and_8 | aux_and_9 | aux_and_12 | aux_and_13 | aux_and_14);
assign aux_or_17 = (aux_and_5 | aux_and_6 | aux_and_8 | aux_and_9 | aux_and_10 | aux_and_11 | aux_and_12 | aux_and_13);
assign aux_or_18 = (aux_or_17 | aux_and_14);
assign aux_or_19 = (aux_and_5 | aux_and_7 | aux_and_8 | aux_and_10 | aux_and_11 | aux_and_13 | aux_and_14);
assign aux_or_20 = (aux_and_5 | aux_and_7 | aux_and_11 | aux_and_13);
assign aux_or_21 = (aux_and_5 | aux_and_9 | aux_and_10 | aux_and_11 | aux_and_13 | aux_and_14);
assign aux_or_22 = (aux_and_7 | aux_and_8 | aux_and_9 | aux_and_10 | aux_and_11 | aux_and_13 | aux_and_14);

assign segmenta = aux_or_15;
assign segmentb = aux_or_16;
assign segmentc = aux_or_18;
assign segmentd = aux_or_19;
assign segmente = aux_or_20;
assign segmentf = aux_or_21;
assign segmentg = aux_or_22;
endmodule

module level3_bcd_7segment_decoder (
/* ========= Inputs ========== */
input input_switch1,
input input_switch2,
input input_switch3,
input input_switch4,

/* ========= Outputs ========== */
output led1_1,
output led2_1,
output led3_1,
output led4_1,
output led5_1,
output led6_1,
output led7_1
);
/* ====== Aux. Variables ====== */
// IC instance: LEVEL3_BCD_7SEGMENT_DECODER (level3_bcd_7segment_decoder_ic)
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmenta;
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmentb;
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmentc;
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmentd;
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmente;
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmentf;
wire w_level3_bcd_7segment_decoder_ic_inst_1_segmentg;


// Assigning aux variables. //
level3_bcd_7segment_decoder_ic level3_bcd_7segment_decoder_ic_inst_1 (
    .bcd0(input_switch1),
    .bcd1(input_switch2),
    .bcd2(input_switch3),
    .bcd3(input_switch4),
    .segmenta(w_level3_bcd_7segment_decoder_ic_inst_1_segmenta),
    .segmentb(w_level3_bcd_7segment_decoder_ic_inst_1_segmentb),
    .segmentc(w_level3_bcd_7segment_decoder_ic_inst_1_segmentc),
    .segmentd(w_level3_bcd_7segment_decoder_ic_inst_1_segmentd),
    .segmente(w_level3_bcd_7segment_decoder_ic_inst_1_segmente),
    .segmentf(w_level3_bcd_7segment_decoder_ic_inst_1_segmentf),
    .segmentg(w_level3_bcd_7segment_decoder_ic_inst_1_segmentg)
);

// Writing output data. //
assign led1_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmenta;
assign led2_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmentb;
assign led3_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmentc;
assign led4_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmentd;
assign led5_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmente;
assign led6_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmentf;
assign led7_1 = w_level3_bcd_7segment_decoder_ic_inst_1_segmentg;
endmodule
