// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino Mega 2560
// Pin Usage: 22/68 pins
//


#include <elapsedMillis.h>
/* ========= Inputs ========== */
const int input_switch1 = A0;
const int input_switch2 = A1;
const int input_switch3 = A2;
const int input_switch4 = A3;
const int input_switch5 = A4;
const int input_switch6 = A5;
const int input_switch7 = A6;
const int input_switch8 = A7;
const int input_switch9 = A8;
const int input_switch10 = A9;
const int input_switch11 = A10;
const int input_switch12 = A11;
const int input_switch13 = A12;
const int input_switch14 = A13;

/* ========= Outputs ========== */
const int led1_1 = A14;
const int led2_1 = A15;
const int led3_1 = 2;
const int led4_1 = 3;
const int led5_1 = 4;
const int led6_1 = 5;
const int led7_1 = 6;
const int led8_1 = 7;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
bool input_switch7_val = LOW;
bool input_switch8_val = LOW;
bool input_switch9_val = LOW;
bool input_switch10_val = LOW;
bool input_switch11_val = LOW;
bool input_switch12_val = LOW;
bool input_switch13_val = LOW;
bool input_switch14_val = LOW;
// IC: LEVEL6_RAM_8X8
bool aux_level6_ram_8x8_0_dataout0 = LOW;
bool aux_level6_ram_8x8_0_dataout1_1 = LOW;
bool aux_level6_ram_8x8_0_dataout2_2 = LOW;
bool aux_level6_ram_8x8_0_dataout3_3 = LOW;
bool aux_level6_ram_8x8_0_dataout4_4 = LOW;
bool aux_level6_ram_8x8_0_dataout5_5 = LOW;
bool aux_level6_ram_8x8_0_dataout6_6 = LOW;
bool aux_level6_ram_8x8_0_dataout7_7 = LOW;
// IC: Bit0
bool aux_level6_ram_8x8_0_bit0_0_dataout = LOW;
bool aux_level6_ram_8x8_0_bit0_0_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_node_6 = LOW;
// IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_3 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_4 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_5 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_15 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_17 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_19 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_21 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_22 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_writedecoder_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_writedecoder_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_writedecoder_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_writedecoder_7_3 = LOW;
// End IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit0_0_not_8 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_mux_9 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_mux_10 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_mux_12 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_mux_13 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_mux_14 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_mux_15 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_mux_16 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q_last = LOW;
// IC: ReadMux
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_out = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit0_0_readmux_25_node_14 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_11 = LOW;
// End IC: ReadMux
bool aux_level6_ram_8x8_0_bit0_0_node_26 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit0_0_6 = LOW;
// End IC: Bit0
// IC: Bit1
bool aux_level6_ram_8x8_0_bit1_1_dataout = LOW;
bool aux_level6_ram_8x8_0_bit1_1_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_node_6 = LOW;
// IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_3 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_4 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_5 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_15 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_17 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_19 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_21 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_22 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_writedecoder_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_writedecoder_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_writedecoder_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_writedecoder_7_3 = LOW;
// End IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit1_1_not_8 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_mux_9 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_mux_10 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_mux_12 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_mux_13 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_mux_14 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_mux_15 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_mux_16 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q_last = LOW;
// IC: ReadMux
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_out = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit1_1_readmux_25_node_14 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_11 = LOW;
// End IC: ReadMux
bool aux_level6_ram_8x8_0_bit1_1_node_26 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit1_1_6 = LOW;
// End IC: Bit1
// IC: Bit2
bool aux_level6_ram_8x8_0_bit2_2_dataout = LOW;
bool aux_level6_ram_8x8_0_bit2_2_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_node_6 = LOW;
// IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_3 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_4 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_5 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_15 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_17 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_19 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_21 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_22 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_writedecoder_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_writedecoder_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_writedecoder_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_writedecoder_7_3 = LOW;
// End IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit2_2_not_8 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_mux_9 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_mux_10 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_mux_12 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_mux_13 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_mux_14 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_mux_15 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_mux_16 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q_last = LOW;
// IC: ReadMux
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_out = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit2_2_readmux_25_node_14 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_11 = LOW;
// End IC: ReadMux
bool aux_level6_ram_8x8_0_bit2_2_node_26 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit2_2_6 = LOW;
// End IC: Bit2
// IC: Bit3
bool aux_level6_ram_8x8_0_bit3_3_dataout = LOW;
bool aux_level6_ram_8x8_0_bit3_3_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_node_6 = LOW;
// IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_3 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_4 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_5 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_15 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_17 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_19 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_21 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_22 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_writedecoder_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_writedecoder_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_writedecoder_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_writedecoder_7_3 = LOW;
// End IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit3_3_not_8 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_mux_9 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_mux_10 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_mux_12 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_mux_13 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_mux_14 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_mux_15 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_mux_16 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q_last = LOW;
// IC: ReadMux
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_out = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit3_3_readmux_25_node_14 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_11 = LOW;
// End IC: ReadMux
bool aux_level6_ram_8x8_0_bit3_3_node_26 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit3_3_6 = LOW;
// End IC: Bit3
// IC: Bit4
bool aux_level6_ram_8x8_0_bit4_4_dataout = LOW;
bool aux_level6_ram_8x8_0_bit4_4_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_node_6 = LOW;
// IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_3 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_4 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_5 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_15 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_17 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_19 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_21 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_22 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_writedecoder_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_writedecoder_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_writedecoder_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_writedecoder_7_3 = LOW;
// End IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit4_4_not_8 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_mux_9 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_mux_10 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_mux_12 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_mux_13 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_mux_14 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_mux_15 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_mux_16 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q_last = LOW;
// IC: ReadMux
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_out = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit4_4_readmux_25_node_14 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_11 = LOW;
// End IC: ReadMux
bool aux_level6_ram_8x8_0_bit4_4_node_26 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit4_4_6 = LOW;
// End IC: Bit4
// IC: Bit5
bool aux_level6_ram_8x8_0_bit5_5_dataout = LOW;
bool aux_level6_ram_8x8_0_bit5_5_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_node_6 = LOW;
// IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_3 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_4 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_5 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_15 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_17 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_19 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_21 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_22 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_writedecoder_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_writedecoder_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_writedecoder_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_writedecoder_7_3 = LOW;
// End IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit5_5_not_8 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_mux_9 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_mux_10 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_mux_12 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_mux_13 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_mux_14 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_mux_15 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_mux_16 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q_last = LOW;
// IC: ReadMux
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_out = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit5_5_readmux_25_node_14 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_11 = LOW;
// End IC: ReadMux
bool aux_level6_ram_8x8_0_bit5_5_node_26 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit5_5_6 = LOW;
// End IC: Bit5
// IC: Bit6
bool aux_level6_ram_8x8_0_bit6_6_dataout = LOW;
bool aux_level6_ram_8x8_0_bit6_6_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_node_6 = LOW;
// IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_3 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_4 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_5 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_15 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_17 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_19 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_21 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_22 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_writedecoder_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_writedecoder_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_writedecoder_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_writedecoder_7_3 = LOW;
// End IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit6_6_not_8 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_mux_9 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_mux_10 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_mux_12 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_mux_13 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_mux_14 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_mux_15 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_mux_16 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q_last = LOW;
// IC: ReadMux
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_out = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit6_6_readmux_25_node_14 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_11 = LOW;
// End IC: ReadMux
bool aux_level6_ram_8x8_0_bit6_6_node_26 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit6_6_6 = LOW;
// End IC: Bit6
// IC: Bit7
bool aux_level6_ram_8x8_0_bit7_7_dataout = LOW;
bool aux_level6_ram_8x8_0_bit7_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_node_6 = LOW;
// IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_3 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_4 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_5 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_15 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_17 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_19 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_21 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_22 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_writedecoder_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_writedecoder_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_writedecoder_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_writedecoder_7_3 = LOW;
// End IC: WriteDecoder
bool aux_level6_ram_8x8_0_bit7_7_not_8 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_mux_9 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_mux_10 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_mux_12 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_mux_13 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_mux_14 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_mux_15 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_mux_16 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q_last = LOW;
// IC: ReadMux
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_out = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_mux_11 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit7_7_readmux_25_node_14 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_11 = LOW;
// End IC: ReadMux
bool aux_level6_ram_8x8_0_bit7_7_node_26 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit7_7_6 = LOW;
// End IC: Bit7
bool aux_level6_ram_8x8_0_node_8 = LOW;
bool aux_level6_ram_8x8_0_node_9 = LOW;
bool aux_level6_ram_8x8_0_node_10 = LOW;
bool aux_level6_ram_8x8_0_node_11 = LOW;
bool aux_level6_ram_8x8_0_node_12 = LOW;
bool aux_level6_ram_8x8_0_node_13 = LOW;
bool aux_level6_ram_8x8_0_node_14 = LOW;
bool aux_level6_ram_8x8_0_node_15 = LOW;
bool aux_level6_ram_8x8_0_node_16 = LOW;
bool aux_level6_ram_8x8_0_node_17 = LOW;
bool aux_level6_ram_8x8_0_node_18 = LOW;
bool aux_level6_ram_8x8_0_node_19 = LOW;
bool aux_level6_ram_8x8_0_node_20 = LOW;
bool aux_level6_ram_8x8_0_node_21 = LOW;
bool aux_level6_ram_8x8_0_node_22 = LOW;
bool aux_level6_ram_8x8_0_node_23 = LOW;
bool aux_level6_ram_8x8_0_node_24 = LOW;
bool aux_level6_ram_8x8_0_node_25 = LOW;
bool aux_level6_ram_8x8_0_node_26 = LOW;
bool aux_level6_ram_8x8_0_node_27 = LOW;
bool aux_level6_ram_8x8_0_node_28 = LOW;
bool aux_level6_ram_8x8_0_node_29 = LOW;
bool aux_ic_input_level6_ram_8x8_0_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_11 = LOW;
bool aux_ic_input_level6_ram_8x8_0_12 = LOW;
bool aux_ic_input_level6_ram_8x8_0_13 = LOW;
// End IC: LEVEL6_RAM_8X8

bool g_sample = true;

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(input_switch6, INPUT);
    pinMode(input_switch7, INPUT);
    pinMode(input_switch8, INPUT);
    pinMode(input_switch9, INPUT);
    pinMode(input_switch10, INPUT);
    pinMode(input_switch11, INPUT);
    pinMode(input_switch12, INPUT);
    pinMode(input_switch13, INPUT);
    pinMode(input_switch14, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
    pinMode(led5_1, OUTPUT);
    pinMode(led6_1, OUTPUT);
    pinMode(led7_1, OUTPUT);
    pinMode(led8_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL6_RAM_8X8
    aux_ic_input_level6_ram_8x8_0_0 = input_switch1_val;
    aux_ic_input_level6_ram_8x8_0_1 = input_switch2_val;
    aux_ic_input_level6_ram_8x8_0_2 = input_switch3_val;
    aux_ic_input_level6_ram_8x8_0_3 = input_switch4_val;
    aux_ic_input_level6_ram_8x8_0_4 = input_switch5_val;
    aux_ic_input_level6_ram_8x8_0_5 = input_switch6_val;
    aux_ic_input_level6_ram_8x8_0_6 = input_switch7_val;
    aux_ic_input_level6_ram_8x8_0_7 = input_switch8_val;
    aux_ic_input_level6_ram_8x8_0_8 = input_switch9_val;
    aux_ic_input_level6_ram_8x8_0_9 = input_switch10_val;
    aux_ic_input_level6_ram_8x8_0_10 = input_switch11_val;
    aux_ic_input_level6_ram_8x8_0_11 = input_switch12_val;
    aux_ic_input_level6_ram_8x8_0_12 = input_switch13_val;
    aux_ic_input_level6_ram_8x8_0_13 = input_switch14_val;
    aux_level6_ram_8x8_0_node_8 = aux_ic_input_level6_ram_8x8_0_0;
    aux_level6_ram_8x8_0_node_9 = aux_ic_input_level6_ram_8x8_0_1;
    aux_level6_ram_8x8_0_node_10 = aux_ic_input_level6_ram_8x8_0_2;
    aux_level6_ram_8x8_0_node_11 = aux_ic_input_level6_ram_8x8_0_3;
    aux_level6_ram_8x8_0_node_12 = aux_ic_input_level6_ram_8x8_0_4;
    aux_level6_ram_8x8_0_node_13 = aux_ic_input_level6_ram_8x8_0_5;
    aux_level6_ram_8x8_0_node_14 = aux_ic_input_level6_ram_8x8_0_6;
    aux_level6_ram_8x8_0_node_15 = aux_ic_input_level6_ram_8x8_0_7;
    aux_level6_ram_8x8_0_node_16 = aux_ic_input_level6_ram_8x8_0_8;
    aux_level6_ram_8x8_0_node_17 = aux_ic_input_level6_ram_8x8_0_9;
    aux_level6_ram_8x8_0_node_18 = aux_ic_input_level6_ram_8x8_0_10;
    aux_level6_ram_8x8_0_node_19 = aux_ic_input_level6_ram_8x8_0_11;
    aux_level6_ram_8x8_0_node_20 = aux_ic_input_level6_ram_8x8_0_12;
    aux_level6_ram_8x8_0_node_21 = aux_ic_input_level6_ram_8x8_0_13;
    // IC: Bit0
    aux_ic_input_level6_ram_8x8_0_bit0_0_0 = aux_level6_ram_8x8_0_node_8;
    aux_ic_input_level6_ram_8x8_0_bit0_0_1 = aux_level6_ram_8x8_0_node_9;
    aux_ic_input_level6_ram_8x8_0_bit0_0_2 = aux_level6_ram_8x8_0_node_10;
    aux_ic_input_level6_ram_8x8_0_bit0_0_3 = aux_level6_ram_8x8_0_node_11;
    aux_ic_input_level6_ram_8x8_0_bit0_0_4 = aux_level6_ram_8x8_0_node_19;
    aux_ic_input_level6_ram_8x8_0_bit0_0_5 = aux_level6_ram_8x8_0_node_20;
    aux_ic_input_level6_ram_8x8_0_bit0_0_6 = aux_level6_ram_8x8_0_node_21;
    aux_level6_ram_8x8_0_bit0_0_node_0 = aux_ic_input_level6_ram_8x8_0_bit0_0_0;
    aux_level6_ram_8x8_0_bit0_0_node_1 = aux_ic_input_level6_ram_8x8_0_bit0_0_1;
    aux_level6_ram_8x8_0_bit0_0_node_2 = aux_ic_input_level6_ram_8x8_0_bit0_0_2;
    aux_level6_ram_8x8_0_bit0_0_node_4 = aux_ic_input_level6_ram_8x8_0_bit0_0_4;
    aux_level6_ram_8x8_0_bit0_0_node_3 = aux_ic_input_level6_ram_8x8_0_bit0_0_3;
    aux_level6_ram_8x8_0_bit0_0_node_6 = aux_ic_input_level6_ram_8x8_0_bit0_0_6;
    aux_level6_ram_8x8_0_bit0_0_node_5 = aux_ic_input_level6_ram_8x8_0_bit0_0_5;
    // IC: WriteDecoder
    aux_ic_input_level6_ram_8x8_0_bit0_0_writedecoder_7_0 = aux_level6_ram_8x8_0_bit0_0_node_0;
    aux_ic_input_level6_ram_8x8_0_bit0_0_writedecoder_7_1 = aux_level6_ram_8x8_0_bit0_0_node_1;
    aux_ic_input_level6_ram_8x8_0_bit0_0_writedecoder_7_2 = aux_level6_ram_8x8_0_bit0_0_node_2;
    aux_ic_input_level6_ram_8x8_0_bit0_0_writedecoder_7_3 = aux_level6_ram_8x8_0_bit0_0_node_4;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit0_0_writedecoder_7_0;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit0_0_writedecoder_7_1;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit0_0_writedecoder_7_2;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_6 = aux_ic_input_level6_ram_8x8_0_bit0_0_writedecoder_7_3;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_3 = !aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_0;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_4 = !aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_1;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_5 = !aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_2;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_7 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_9 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_11 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_13 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_15 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_17 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_19 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_21 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_8 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_7;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_10 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_9;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_12 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_11;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_14 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_13;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_16 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_15;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_18 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_17;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_20 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_19;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_22 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_and_21;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out0 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_8;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out1_1 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_10;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out2_2 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_12;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out3_3 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_14;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out4_4 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_16;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out5_5 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_18;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out6_6 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_20;
    aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out7_7 = aux_level6_ram_8x8_0_bit0_0_writedecoder_7_node_22;
    // End IC: WriteDecoder
    aux_level6_ram_8x8_0_bit0_0_not_8 = !aux_level6_ram_8x8_0_bit0_0_node_6;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out0) == 0) {
        aux_level6_ram_8x8_0_bit0_0_mux_9 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q;
    } else if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out0) == 1) {
        aux_level6_ram_8x8_0_bit0_0_mux_9 = aux_level6_ram_8x8_0_bit0_0_node_3;
    } else {
        aux_level6_ram_8x8_0_bit0_0_mux_9 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out1_1) == 0) {
        aux_level6_ram_8x8_0_bit0_0_mux_10 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q;
    } else if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out1_1) == 1) {
        aux_level6_ram_8x8_0_bit0_0_mux_10 = aux_level6_ram_8x8_0_bit0_0_node_3;
    } else {
        aux_level6_ram_8x8_0_bit0_0_mux_10 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out2_2) == 0) {
        aux_level6_ram_8x8_0_bit0_0_mux_11 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q;
    } else if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out2_2) == 1) {
        aux_level6_ram_8x8_0_bit0_0_mux_11 = aux_level6_ram_8x8_0_bit0_0_node_3;
    } else {
        aux_level6_ram_8x8_0_bit0_0_mux_11 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out3_3) == 0) {
        aux_level6_ram_8x8_0_bit0_0_mux_12 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q;
    } else if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out3_3) == 1) {
        aux_level6_ram_8x8_0_bit0_0_mux_12 = aux_level6_ram_8x8_0_bit0_0_node_3;
    } else {
        aux_level6_ram_8x8_0_bit0_0_mux_12 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out4_4) == 0) {
        aux_level6_ram_8x8_0_bit0_0_mux_13 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q;
    } else if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out4_4) == 1) {
        aux_level6_ram_8x8_0_bit0_0_mux_13 = aux_level6_ram_8x8_0_bit0_0_node_3;
    } else {
        aux_level6_ram_8x8_0_bit0_0_mux_13 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out5_5) == 0) {
        aux_level6_ram_8x8_0_bit0_0_mux_14 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q;
    } else if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out5_5) == 1) {
        aux_level6_ram_8x8_0_bit0_0_mux_14 = aux_level6_ram_8x8_0_bit0_0_node_3;
    } else {
        aux_level6_ram_8x8_0_bit0_0_mux_14 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out6_6) == 0) {
        aux_level6_ram_8x8_0_bit0_0_mux_15 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q;
    } else if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out6_6) == 1) {
        aux_level6_ram_8x8_0_bit0_0_mux_15 = aux_level6_ram_8x8_0_bit0_0_node_3;
    } else {
        aux_level6_ram_8x8_0_bit0_0_mux_15 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out7_7) == 0) {
        aux_level6_ram_8x8_0_bit0_0_mux_16 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q;
    } else if ((aux_level6_ram_8x8_0_bit0_0_writedecoder_7_out7_7) == 1) {
        aux_level6_ram_8x8_0_bit0_0_mux_16 = aux_level6_ram_8x8_0_bit0_0_node_3;
    } else {
        aux_level6_ram_8x8_0_bit0_0_mux_16 = LOW;
    }
    //End of Multiplexer
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_1_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_1_q;
    if (aux_level6_ram_8x8_0_bit0_0_node_5 && !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q_last;
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit0_0_not_8) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit0_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit0_0_node_5 && !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit0_0_not_8) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit0_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_1_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_1_q;
    if (aux_level6_ram_8x8_0_bit0_0_node_5 && !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q_last;
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit0_0_not_8) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit0_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_1_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_1_q;
    if (aux_level6_ram_8x8_0_bit0_0_node_5 && !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q_last;
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit0_0_not_8) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit0_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_1_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_1_q;
    if (aux_level6_ram_8x8_0_bit0_0_node_5 && !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q_last;
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit0_0_not_8) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit0_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_1_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_1_q;
    if (aux_level6_ram_8x8_0_bit0_0_node_5 && !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q_last;
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit0_0_not_8) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit0_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_1_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_1_q;
    if (aux_level6_ram_8x8_0_bit0_0_node_5 && !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q_last;
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit0_0_not_8) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit0_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_1_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_1_q;
    if (aux_level6_ram_8x8_0_bit0_0_node_5 && !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q_last;
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit0_0_not_8) { 
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit0_0_not_8; //Clear
    }
    }
    //End of D FlipFlop
    // IC: ReadMux
    aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_0 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q;
    aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_1 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q;
    aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_2 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q;
    aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_3 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q;
    aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_4 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q;
    aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_5 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q;
    aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_6 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q;
    aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_7 = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q;
    aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_8 = aux_level6_ram_8x8_0_bit0_0_node_0;
    aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_9 = aux_level6_ram_8x8_0_bit0_0_node_1;
    aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_10 = aux_level6_ram_8x8_0_bit0_0_node_2;
    aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_11 = HIGH;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_0 = aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_0;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_1 = aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_1;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_2 = aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_2;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_3 = aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_3;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_4 = aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_4;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_5 = aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_5;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_6 = aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_6;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_7 = aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_7;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_8 = aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_8;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_9 = aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_9;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_10 = aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_10;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_12 = aux_ic_input_level6_ram_8x8_0_bit0_0_readmux_25_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit0_0_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_10 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit0_0_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit0_0_readmux_25_node_0;
    } else if ((aux_level6_ram_8x8_0_bit0_0_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_10 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit0_0_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit0_0_readmux_25_node_1;
    } else if ((aux_level6_ram_8x8_0_bit0_0_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_10 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit0_0_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit0_0_readmux_25_node_2;
    } else if ((aux_level6_ram_8x8_0_bit0_0_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_10 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit0_0_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit0_0_readmux_25_node_3;
    } else if ((aux_level6_ram_8x8_0_bit0_0_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_10 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit0_0_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit0_0_readmux_25_node_4;
    } else if ((aux_level6_ram_8x8_0_bit0_0_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_10 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit0_0_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit0_0_readmux_25_node_5;
    } else if ((aux_level6_ram_8x8_0_bit0_0_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_10 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit0_0_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit0_0_readmux_25_node_6;
    } else if ((aux_level6_ram_8x8_0_bit0_0_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit0_0_readmux_25_node_10 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit0_0_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit0_0_readmux_25_node_7;
    } else {
        aux_level6_ram_8x8_0_bit0_0_readmux_25_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit0_0_readmux_25_and_13 = aux_level6_ram_8x8_0_bit0_0_readmux_25_mux_11 && aux_level6_ram_8x8_0_bit0_0_readmux_25_node_12;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_node_14 = aux_level6_ram_8x8_0_bit0_0_readmux_25_and_13;
    aux_level6_ram_8x8_0_bit0_0_readmux_25_out = aux_level6_ram_8x8_0_bit0_0_readmux_25_node_14;
    // End IC: ReadMux
    aux_level6_ram_8x8_0_bit0_0_node_26 = aux_level6_ram_8x8_0_bit0_0_readmux_25_out;
    aux_level6_ram_8x8_0_bit0_0_dataout = aux_level6_ram_8x8_0_bit0_0_node_26;
    // End IC: Bit0
    // IC: Bit1
    aux_ic_input_level6_ram_8x8_0_bit1_1_0 = aux_level6_ram_8x8_0_node_8;
    aux_ic_input_level6_ram_8x8_0_bit1_1_1 = aux_level6_ram_8x8_0_node_9;
    aux_ic_input_level6_ram_8x8_0_bit1_1_2 = aux_level6_ram_8x8_0_node_10;
    aux_ic_input_level6_ram_8x8_0_bit1_1_3 = aux_level6_ram_8x8_0_node_12;
    aux_ic_input_level6_ram_8x8_0_bit1_1_4 = aux_level6_ram_8x8_0_node_19;
    aux_ic_input_level6_ram_8x8_0_bit1_1_5 = aux_level6_ram_8x8_0_node_20;
    aux_ic_input_level6_ram_8x8_0_bit1_1_6 = aux_level6_ram_8x8_0_node_21;
    aux_level6_ram_8x8_0_bit1_1_node_0 = aux_ic_input_level6_ram_8x8_0_bit1_1_0;
    aux_level6_ram_8x8_0_bit1_1_node_1 = aux_ic_input_level6_ram_8x8_0_bit1_1_1;
    aux_level6_ram_8x8_0_bit1_1_node_2 = aux_ic_input_level6_ram_8x8_0_bit1_1_2;
    aux_level6_ram_8x8_0_bit1_1_node_4 = aux_ic_input_level6_ram_8x8_0_bit1_1_4;
    aux_level6_ram_8x8_0_bit1_1_node_3 = aux_ic_input_level6_ram_8x8_0_bit1_1_3;
    aux_level6_ram_8x8_0_bit1_1_node_6 = aux_ic_input_level6_ram_8x8_0_bit1_1_6;
    aux_level6_ram_8x8_0_bit1_1_node_5 = aux_ic_input_level6_ram_8x8_0_bit1_1_5;
    // IC: WriteDecoder
    aux_ic_input_level6_ram_8x8_0_bit1_1_writedecoder_7_0 = aux_level6_ram_8x8_0_bit1_1_node_0;
    aux_ic_input_level6_ram_8x8_0_bit1_1_writedecoder_7_1 = aux_level6_ram_8x8_0_bit1_1_node_1;
    aux_ic_input_level6_ram_8x8_0_bit1_1_writedecoder_7_2 = aux_level6_ram_8x8_0_bit1_1_node_2;
    aux_ic_input_level6_ram_8x8_0_bit1_1_writedecoder_7_3 = aux_level6_ram_8x8_0_bit1_1_node_4;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit1_1_writedecoder_7_0;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit1_1_writedecoder_7_1;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit1_1_writedecoder_7_2;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_6 = aux_ic_input_level6_ram_8x8_0_bit1_1_writedecoder_7_3;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_3 = !aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_0;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_4 = !aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_1;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_5 = !aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_2;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_7 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_9 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_11 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_13 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_15 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_17 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_19 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_21 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_8 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_7;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_10 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_9;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_12 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_11;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_14 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_13;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_16 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_15;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_18 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_17;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_20 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_19;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_22 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_and_21;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out0 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_8;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out1_1 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_10;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out2_2 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_12;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out3_3 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_14;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out4_4 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_16;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out5_5 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_18;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out6_6 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_20;
    aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out7_7 = aux_level6_ram_8x8_0_bit1_1_writedecoder_7_node_22;
    // End IC: WriteDecoder
    aux_level6_ram_8x8_0_bit1_1_not_8 = !aux_level6_ram_8x8_0_bit1_1_node_6;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out0) == 0) {
        aux_level6_ram_8x8_0_bit1_1_mux_9 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q;
    } else if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out0) == 1) {
        aux_level6_ram_8x8_0_bit1_1_mux_9 = aux_level6_ram_8x8_0_bit1_1_node_3;
    } else {
        aux_level6_ram_8x8_0_bit1_1_mux_9 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out1_1) == 0) {
        aux_level6_ram_8x8_0_bit1_1_mux_10 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q;
    } else if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out1_1) == 1) {
        aux_level6_ram_8x8_0_bit1_1_mux_10 = aux_level6_ram_8x8_0_bit1_1_node_3;
    } else {
        aux_level6_ram_8x8_0_bit1_1_mux_10 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out2_2) == 0) {
        aux_level6_ram_8x8_0_bit1_1_mux_11 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q;
    } else if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out2_2) == 1) {
        aux_level6_ram_8x8_0_bit1_1_mux_11 = aux_level6_ram_8x8_0_bit1_1_node_3;
    } else {
        aux_level6_ram_8x8_0_bit1_1_mux_11 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out3_3) == 0) {
        aux_level6_ram_8x8_0_bit1_1_mux_12 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q;
    } else if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out3_3) == 1) {
        aux_level6_ram_8x8_0_bit1_1_mux_12 = aux_level6_ram_8x8_0_bit1_1_node_3;
    } else {
        aux_level6_ram_8x8_0_bit1_1_mux_12 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out4_4) == 0) {
        aux_level6_ram_8x8_0_bit1_1_mux_13 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q;
    } else if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out4_4) == 1) {
        aux_level6_ram_8x8_0_bit1_1_mux_13 = aux_level6_ram_8x8_0_bit1_1_node_3;
    } else {
        aux_level6_ram_8x8_0_bit1_1_mux_13 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out5_5) == 0) {
        aux_level6_ram_8x8_0_bit1_1_mux_14 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q;
    } else if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out5_5) == 1) {
        aux_level6_ram_8x8_0_bit1_1_mux_14 = aux_level6_ram_8x8_0_bit1_1_node_3;
    } else {
        aux_level6_ram_8x8_0_bit1_1_mux_14 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out6_6) == 0) {
        aux_level6_ram_8x8_0_bit1_1_mux_15 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q;
    } else if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out6_6) == 1) {
        aux_level6_ram_8x8_0_bit1_1_mux_15 = aux_level6_ram_8x8_0_bit1_1_node_3;
    } else {
        aux_level6_ram_8x8_0_bit1_1_mux_15 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out7_7) == 0) {
        aux_level6_ram_8x8_0_bit1_1_mux_16 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q;
    } else if ((aux_level6_ram_8x8_0_bit1_1_writedecoder_7_out7_7) == 1) {
        aux_level6_ram_8x8_0_bit1_1_mux_16 = aux_level6_ram_8x8_0_bit1_1_node_3;
    } else {
        aux_level6_ram_8x8_0_bit1_1_mux_16 = LOW;
    }
    //End of Multiplexer
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_1_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_1_q;
    if (aux_level6_ram_8x8_0_bit1_1_node_5 && !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q_last;
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit1_1_not_8) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit1_1_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit1_1_node_5 && !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit1_1_not_8) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit1_1_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_1_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_1_q;
    if (aux_level6_ram_8x8_0_bit1_1_node_5 && !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q_last;
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit1_1_not_8) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit1_1_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_1_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_1_q;
    if (aux_level6_ram_8x8_0_bit1_1_node_5 && !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q_last;
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit1_1_not_8) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit1_1_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_1_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_1_q;
    if (aux_level6_ram_8x8_0_bit1_1_node_5 && !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q_last;
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit1_1_not_8) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit1_1_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_1_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_1_q;
    if (aux_level6_ram_8x8_0_bit1_1_node_5 && !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q_last;
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit1_1_not_8) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit1_1_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_1_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_1_q;
    if (aux_level6_ram_8x8_0_bit1_1_node_5 && !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q_last;
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit1_1_not_8) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit1_1_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_1_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_1_q;
    if (aux_level6_ram_8x8_0_bit1_1_node_5 && !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q_last;
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit1_1_not_8) { 
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit1_1_not_8; //Clear
    }
    }
    //End of D FlipFlop
    // IC: ReadMux
    aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_0 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q;
    aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_1 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q;
    aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_2 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q;
    aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_3 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q;
    aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_4 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q;
    aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_5 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q;
    aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_6 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q;
    aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_7 = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q;
    aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_8 = aux_level6_ram_8x8_0_bit1_1_node_0;
    aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_9 = aux_level6_ram_8x8_0_bit1_1_node_1;
    aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_10 = aux_level6_ram_8x8_0_bit1_1_node_2;
    aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_11 = HIGH;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_0 = aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_0;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_1 = aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_1;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_2 = aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_2;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_3 = aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_3;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_4 = aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_4;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_5 = aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_5;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_6 = aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_6;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_7 = aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_7;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_8 = aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_8;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_9 = aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_9;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_10 = aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_10;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_12 = aux_ic_input_level6_ram_8x8_0_bit1_1_readmux_25_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit1_1_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_10 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit1_1_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit1_1_readmux_25_node_0;
    } else if ((aux_level6_ram_8x8_0_bit1_1_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_10 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit1_1_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit1_1_readmux_25_node_1;
    } else if ((aux_level6_ram_8x8_0_bit1_1_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_10 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit1_1_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit1_1_readmux_25_node_2;
    } else if ((aux_level6_ram_8x8_0_bit1_1_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_10 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit1_1_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit1_1_readmux_25_node_3;
    } else if ((aux_level6_ram_8x8_0_bit1_1_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_10 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit1_1_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit1_1_readmux_25_node_4;
    } else if ((aux_level6_ram_8x8_0_bit1_1_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_10 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit1_1_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit1_1_readmux_25_node_5;
    } else if ((aux_level6_ram_8x8_0_bit1_1_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_10 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit1_1_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit1_1_readmux_25_node_6;
    } else if ((aux_level6_ram_8x8_0_bit1_1_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit1_1_readmux_25_node_10 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit1_1_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit1_1_readmux_25_node_7;
    } else {
        aux_level6_ram_8x8_0_bit1_1_readmux_25_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit1_1_readmux_25_and_13 = aux_level6_ram_8x8_0_bit1_1_readmux_25_mux_11 && aux_level6_ram_8x8_0_bit1_1_readmux_25_node_12;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_node_14 = aux_level6_ram_8x8_0_bit1_1_readmux_25_and_13;
    aux_level6_ram_8x8_0_bit1_1_readmux_25_out = aux_level6_ram_8x8_0_bit1_1_readmux_25_node_14;
    // End IC: ReadMux
    aux_level6_ram_8x8_0_bit1_1_node_26 = aux_level6_ram_8x8_0_bit1_1_readmux_25_out;
    aux_level6_ram_8x8_0_bit1_1_dataout = aux_level6_ram_8x8_0_bit1_1_node_26;
    // End IC: Bit1
    // IC: Bit2
    aux_ic_input_level6_ram_8x8_0_bit2_2_0 = aux_level6_ram_8x8_0_node_8;
    aux_ic_input_level6_ram_8x8_0_bit2_2_1 = aux_level6_ram_8x8_0_node_9;
    aux_ic_input_level6_ram_8x8_0_bit2_2_2 = aux_level6_ram_8x8_0_node_10;
    aux_ic_input_level6_ram_8x8_0_bit2_2_3 = aux_level6_ram_8x8_0_node_13;
    aux_ic_input_level6_ram_8x8_0_bit2_2_4 = aux_level6_ram_8x8_0_node_19;
    aux_ic_input_level6_ram_8x8_0_bit2_2_5 = aux_level6_ram_8x8_0_node_20;
    aux_ic_input_level6_ram_8x8_0_bit2_2_6 = aux_level6_ram_8x8_0_node_21;
    aux_level6_ram_8x8_0_bit2_2_node_0 = aux_ic_input_level6_ram_8x8_0_bit2_2_0;
    aux_level6_ram_8x8_0_bit2_2_node_1 = aux_ic_input_level6_ram_8x8_0_bit2_2_1;
    aux_level6_ram_8x8_0_bit2_2_node_2 = aux_ic_input_level6_ram_8x8_0_bit2_2_2;
    aux_level6_ram_8x8_0_bit2_2_node_4 = aux_ic_input_level6_ram_8x8_0_bit2_2_4;
    aux_level6_ram_8x8_0_bit2_2_node_3 = aux_ic_input_level6_ram_8x8_0_bit2_2_3;
    aux_level6_ram_8x8_0_bit2_2_node_6 = aux_ic_input_level6_ram_8x8_0_bit2_2_6;
    aux_level6_ram_8x8_0_bit2_2_node_5 = aux_ic_input_level6_ram_8x8_0_bit2_2_5;
    // IC: WriteDecoder
    aux_ic_input_level6_ram_8x8_0_bit2_2_writedecoder_7_0 = aux_level6_ram_8x8_0_bit2_2_node_0;
    aux_ic_input_level6_ram_8x8_0_bit2_2_writedecoder_7_1 = aux_level6_ram_8x8_0_bit2_2_node_1;
    aux_ic_input_level6_ram_8x8_0_bit2_2_writedecoder_7_2 = aux_level6_ram_8x8_0_bit2_2_node_2;
    aux_ic_input_level6_ram_8x8_0_bit2_2_writedecoder_7_3 = aux_level6_ram_8x8_0_bit2_2_node_4;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit2_2_writedecoder_7_0;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit2_2_writedecoder_7_1;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit2_2_writedecoder_7_2;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_6 = aux_ic_input_level6_ram_8x8_0_bit2_2_writedecoder_7_3;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_3 = !aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_0;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_4 = !aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_1;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_5 = !aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_2;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_7 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_9 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_11 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_13 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_15 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_17 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_19 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_21 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_8 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_7;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_10 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_9;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_12 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_11;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_14 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_13;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_16 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_15;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_18 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_17;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_20 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_19;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_22 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_and_21;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out0 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_8;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out1_1 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_10;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out2_2 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_12;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out3_3 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_14;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out4_4 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_16;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out5_5 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_18;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out6_6 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_20;
    aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out7_7 = aux_level6_ram_8x8_0_bit2_2_writedecoder_7_node_22;
    // End IC: WriteDecoder
    aux_level6_ram_8x8_0_bit2_2_not_8 = !aux_level6_ram_8x8_0_bit2_2_node_6;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out0) == 0) {
        aux_level6_ram_8x8_0_bit2_2_mux_9 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q;
    } else if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out0) == 1) {
        aux_level6_ram_8x8_0_bit2_2_mux_9 = aux_level6_ram_8x8_0_bit2_2_node_3;
    } else {
        aux_level6_ram_8x8_0_bit2_2_mux_9 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out1_1) == 0) {
        aux_level6_ram_8x8_0_bit2_2_mux_10 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q;
    } else if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out1_1) == 1) {
        aux_level6_ram_8x8_0_bit2_2_mux_10 = aux_level6_ram_8x8_0_bit2_2_node_3;
    } else {
        aux_level6_ram_8x8_0_bit2_2_mux_10 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out2_2) == 0) {
        aux_level6_ram_8x8_0_bit2_2_mux_11 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q;
    } else if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out2_2) == 1) {
        aux_level6_ram_8x8_0_bit2_2_mux_11 = aux_level6_ram_8x8_0_bit2_2_node_3;
    } else {
        aux_level6_ram_8x8_0_bit2_2_mux_11 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out3_3) == 0) {
        aux_level6_ram_8x8_0_bit2_2_mux_12 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q;
    } else if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out3_3) == 1) {
        aux_level6_ram_8x8_0_bit2_2_mux_12 = aux_level6_ram_8x8_0_bit2_2_node_3;
    } else {
        aux_level6_ram_8x8_0_bit2_2_mux_12 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out4_4) == 0) {
        aux_level6_ram_8x8_0_bit2_2_mux_13 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q;
    } else if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out4_4) == 1) {
        aux_level6_ram_8x8_0_bit2_2_mux_13 = aux_level6_ram_8x8_0_bit2_2_node_3;
    } else {
        aux_level6_ram_8x8_0_bit2_2_mux_13 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out5_5) == 0) {
        aux_level6_ram_8x8_0_bit2_2_mux_14 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q;
    } else if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out5_5) == 1) {
        aux_level6_ram_8x8_0_bit2_2_mux_14 = aux_level6_ram_8x8_0_bit2_2_node_3;
    } else {
        aux_level6_ram_8x8_0_bit2_2_mux_14 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out6_6) == 0) {
        aux_level6_ram_8x8_0_bit2_2_mux_15 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q;
    } else if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out6_6) == 1) {
        aux_level6_ram_8x8_0_bit2_2_mux_15 = aux_level6_ram_8x8_0_bit2_2_node_3;
    } else {
        aux_level6_ram_8x8_0_bit2_2_mux_15 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out7_7) == 0) {
        aux_level6_ram_8x8_0_bit2_2_mux_16 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q;
    } else if ((aux_level6_ram_8x8_0_bit2_2_writedecoder_7_out7_7) == 1) {
        aux_level6_ram_8x8_0_bit2_2_mux_16 = aux_level6_ram_8x8_0_bit2_2_node_3;
    } else {
        aux_level6_ram_8x8_0_bit2_2_mux_16 = LOW;
    }
    //End of Multiplexer
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_1_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_1_q;
    if (aux_level6_ram_8x8_0_bit2_2_node_5 && !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q_last;
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit2_2_not_8) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit2_2_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit2_2_node_5 && !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit2_2_not_8) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit2_2_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_1_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_1_q;
    if (aux_level6_ram_8x8_0_bit2_2_node_5 && !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q_last;
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit2_2_not_8) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit2_2_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_1_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_1_q;
    if (aux_level6_ram_8x8_0_bit2_2_node_5 && !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q_last;
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit2_2_not_8) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit2_2_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_1_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_1_q;
    if (aux_level6_ram_8x8_0_bit2_2_node_5 && !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q_last;
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit2_2_not_8) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit2_2_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_1_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_1_q;
    if (aux_level6_ram_8x8_0_bit2_2_node_5 && !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q_last;
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit2_2_not_8) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit2_2_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_1_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_1_q;
    if (aux_level6_ram_8x8_0_bit2_2_node_5 && !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q_last;
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit2_2_not_8) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit2_2_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_1_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_1_q;
    if (aux_level6_ram_8x8_0_bit2_2_node_5 && !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q_last;
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit2_2_not_8) { 
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit2_2_not_8; //Clear
    }
    }
    //End of D FlipFlop
    // IC: ReadMux
    aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_0 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q;
    aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_1 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q;
    aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_2 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q;
    aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_3 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q;
    aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_4 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q;
    aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_5 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q;
    aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_6 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q;
    aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_7 = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q;
    aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_8 = aux_level6_ram_8x8_0_bit2_2_node_0;
    aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_9 = aux_level6_ram_8x8_0_bit2_2_node_1;
    aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_10 = aux_level6_ram_8x8_0_bit2_2_node_2;
    aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_11 = HIGH;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_0 = aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_0;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_1 = aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_1;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_2 = aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_2;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_3 = aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_3;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_4 = aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_4;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_5 = aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_5;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_6 = aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_6;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_7 = aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_7;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_8 = aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_8;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_9 = aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_9;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_10 = aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_10;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_12 = aux_ic_input_level6_ram_8x8_0_bit2_2_readmux_25_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit2_2_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_10 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit2_2_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit2_2_readmux_25_node_0;
    } else if ((aux_level6_ram_8x8_0_bit2_2_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_10 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit2_2_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit2_2_readmux_25_node_1;
    } else if ((aux_level6_ram_8x8_0_bit2_2_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_10 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit2_2_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit2_2_readmux_25_node_2;
    } else if ((aux_level6_ram_8x8_0_bit2_2_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_10 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit2_2_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit2_2_readmux_25_node_3;
    } else if ((aux_level6_ram_8x8_0_bit2_2_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_10 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit2_2_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit2_2_readmux_25_node_4;
    } else if ((aux_level6_ram_8x8_0_bit2_2_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_10 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit2_2_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit2_2_readmux_25_node_5;
    } else if ((aux_level6_ram_8x8_0_bit2_2_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_10 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit2_2_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit2_2_readmux_25_node_6;
    } else if ((aux_level6_ram_8x8_0_bit2_2_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit2_2_readmux_25_node_10 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit2_2_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit2_2_readmux_25_node_7;
    } else {
        aux_level6_ram_8x8_0_bit2_2_readmux_25_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit2_2_readmux_25_and_13 = aux_level6_ram_8x8_0_bit2_2_readmux_25_mux_11 && aux_level6_ram_8x8_0_bit2_2_readmux_25_node_12;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_node_14 = aux_level6_ram_8x8_0_bit2_2_readmux_25_and_13;
    aux_level6_ram_8x8_0_bit2_2_readmux_25_out = aux_level6_ram_8x8_0_bit2_2_readmux_25_node_14;
    // End IC: ReadMux
    aux_level6_ram_8x8_0_bit2_2_node_26 = aux_level6_ram_8x8_0_bit2_2_readmux_25_out;
    aux_level6_ram_8x8_0_bit2_2_dataout = aux_level6_ram_8x8_0_bit2_2_node_26;
    // End IC: Bit2
    // IC: Bit3
    aux_ic_input_level6_ram_8x8_0_bit3_3_0 = aux_level6_ram_8x8_0_node_8;
    aux_ic_input_level6_ram_8x8_0_bit3_3_1 = aux_level6_ram_8x8_0_node_9;
    aux_ic_input_level6_ram_8x8_0_bit3_3_2 = aux_level6_ram_8x8_0_node_10;
    aux_ic_input_level6_ram_8x8_0_bit3_3_3 = aux_level6_ram_8x8_0_node_14;
    aux_ic_input_level6_ram_8x8_0_bit3_3_4 = aux_level6_ram_8x8_0_node_19;
    aux_ic_input_level6_ram_8x8_0_bit3_3_5 = aux_level6_ram_8x8_0_node_20;
    aux_ic_input_level6_ram_8x8_0_bit3_3_6 = aux_level6_ram_8x8_0_node_21;
    aux_level6_ram_8x8_0_bit3_3_node_0 = aux_ic_input_level6_ram_8x8_0_bit3_3_0;
    aux_level6_ram_8x8_0_bit3_3_node_1 = aux_ic_input_level6_ram_8x8_0_bit3_3_1;
    aux_level6_ram_8x8_0_bit3_3_node_2 = aux_ic_input_level6_ram_8x8_0_bit3_3_2;
    aux_level6_ram_8x8_0_bit3_3_node_4 = aux_ic_input_level6_ram_8x8_0_bit3_3_4;
    aux_level6_ram_8x8_0_bit3_3_node_3 = aux_ic_input_level6_ram_8x8_0_bit3_3_3;
    aux_level6_ram_8x8_0_bit3_3_node_6 = aux_ic_input_level6_ram_8x8_0_bit3_3_6;
    aux_level6_ram_8x8_0_bit3_3_node_5 = aux_ic_input_level6_ram_8x8_0_bit3_3_5;
    // IC: WriteDecoder
    aux_ic_input_level6_ram_8x8_0_bit3_3_writedecoder_7_0 = aux_level6_ram_8x8_0_bit3_3_node_0;
    aux_ic_input_level6_ram_8x8_0_bit3_3_writedecoder_7_1 = aux_level6_ram_8x8_0_bit3_3_node_1;
    aux_ic_input_level6_ram_8x8_0_bit3_3_writedecoder_7_2 = aux_level6_ram_8x8_0_bit3_3_node_2;
    aux_ic_input_level6_ram_8x8_0_bit3_3_writedecoder_7_3 = aux_level6_ram_8x8_0_bit3_3_node_4;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit3_3_writedecoder_7_0;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit3_3_writedecoder_7_1;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit3_3_writedecoder_7_2;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_6 = aux_ic_input_level6_ram_8x8_0_bit3_3_writedecoder_7_3;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_3 = !aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_0;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_4 = !aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_1;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_5 = !aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_2;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_7 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_9 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_11 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_13 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_15 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_17 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_19 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_21 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_8 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_7;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_10 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_9;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_12 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_11;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_14 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_13;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_16 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_15;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_18 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_17;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_20 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_19;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_22 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_and_21;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out0 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_8;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out1_1 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_10;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out2_2 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_12;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out3_3 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_14;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out4_4 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_16;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out5_5 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_18;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out6_6 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_20;
    aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out7_7 = aux_level6_ram_8x8_0_bit3_3_writedecoder_7_node_22;
    // End IC: WriteDecoder
    aux_level6_ram_8x8_0_bit3_3_not_8 = !aux_level6_ram_8x8_0_bit3_3_node_6;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out0) == 0) {
        aux_level6_ram_8x8_0_bit3_3_mux_9 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q;
    } else if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out0) == 1) {
        aux_level6_ram_8x8_0_bit3_3_mux_9 = aux_level6_ram_8x8_0_bit3_3_node_3;
    } else {
        aux_level6_ram_8x8_0_bit3_3_mux_9 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out1_1) == 0) {
        aux_level6_ram_8x8_0_bit3_3_mux_10 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q;
    } else if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out1_1) == 1) {
        aux_level6_ram_8x8_0_bit3_3_mux_10 = aux_level6_ram_8x8_0_bit3_3_node_3;
    } else {
        aux_level6_ram_8x8_0_bit3_3_mux_10 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out2_2) == 0) {
        aux_level6_ram_8x8_0_bit3_3_mux_11 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q;
    } else if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out2_2) == 1) {
        aux_level6_ram_8x8_0_bit3_3_mux_11 = aux_level6_ram_8x8_0_bit3_3_node_3;
    } else {
        aux_level6_ram_8x8_0_bit3_3_mux_11 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out3_3) == 0) {
        aux_level6_ram_8x8_0_bit3_3_mux_12 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q;
    } else if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out3_3) == 1) {
        aux_level6_ram_8x8_0_bit3_3_mux_12 = aux_level6_ram_8x8_0_bit3_3_node_3;
    } else {
        aux_level6_ram_8x8_0_bit3_3_mux_12 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out4_4) == 0) {
        aux_level6_ram_8x8_0_bit3_3_mux_13 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q;
    } else if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out4_4) == 1) {
        aux_level6_ram_8x8_0_bit3_3_mux_13 = aux_level6_ram_8x8_0_bit3_3_node_3;
    } else {
        aux_level6_ram_8x8_0_bit3_3_mux_13 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out5_5) == 0) {
        aux_level6_ram_8x8_0_bit3_3_mux_14 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q;
    } else if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out5_5) == 1) {
        aux_level6_ram_8x8_0_bit3_3_mux_14 = aux_level6_ram_8x8_0_bit3_3_node_3;
    } else {
        aux_level6_ram_8x8_0_bit3_3_mux_14 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out6_6) == 0) {
        aux_level6_ram_8x8_0_bit3_3_mux_15 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q;
    } else if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out6_6) == 1) {
        aux_level6_ram_8x8_0_bit3_3_mux_15 = aux_level6_ram_8x8_0_bit3_3_node_3;
    } else {
        aux_level6_ram_8x8_0_bit3_3_mux_15 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out7_7) == 0) {
        aux_level6_ram_8x8_0_bit3_3_mux_16 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q;
    } else if ((aux_level6_ram_8x8_0_bit3_3_writedecoder_7_out7_7) == 1) {
        aux_level6_ram_8x8_0_bit3_3_mux_16 = aux_level6_ram_8x8_0_bit3_3_node_3;
    } else {
        aux_level6_ram_8x8_0_bit3_3_mux_16 = LOW;
    }
    //End of Multiplexer
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_1_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_1_q;
    if (aux_level6_ram_8x8_0_bit3_3_node_5 && !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q_last;
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit3_3_not_8) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit3_3_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit3_3_node_5 && !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit3_3_not_8) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit3_3_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_1_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_1_q;
    if (aux_level6_ram_8x8_0_bit3_3_node_5 && !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q_last;
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit3_3_not_8) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit3_3_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_1_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_1_q;
    if (aux_level6_ram_8x8_0_bit3_3_node_5 && !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q_last;
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit3_3_not_8) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit3_3_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_1_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_1_q;
    if (aux_level6_ram_8x8_0_bit3_3_node_5 && !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q_last;
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit3_3_not_8) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit3_3_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_1_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_1_q;
    if (aux_level6_ram_8x8_0_bit3_3_node_5 && !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q_last;
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit3_3_not_8) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit3_3_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_1_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_1_q;
    if (aux_level6_ram_8x8_0_bit3_3_node_5 && !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q_last;
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit3_3_not_8) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit3_3_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_1_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_1_q;
    if (aux_level6_ram_8x8_0_bit3_3_node_5 && !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q_last;
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit3_3_not_8) { 
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit3_3_not_8; //Clear
    }
    }
    //End of D FlipFlop
    // IC: ReadMux
    aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_0 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q;
    aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_1 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q;
    aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_2 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q;
    aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_3 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q;
    aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_4 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q;
    aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_5 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q;
    aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_6 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q;
    aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_7 = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q;
    aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_8 = aux_level6_ram_8x8_0_bit3_3_node_0;
    aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_9 = aux_level6_ram_8x8_0_bit3_3_node_1;
    aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_10 = aux_level6_ram_8x8_0_bit3_3_node_2;
    aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_11 = HIGH;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_0 = aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_0;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_1 = aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_1;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_2 = aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_2;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_3 = aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_3;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_4 = aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_4;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_5 = aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_5;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_6 = aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_6;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_7 = aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_7;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_8 = aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_8;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_9 = aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_9;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_10 = aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_10;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_12 = aux_ic_input_level6_ram_8x8_0_bit3_3_readmux_25_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit3_3_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_10 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit3_3_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit3_3_readmux_25_node_0;
    } else if ((aux_level6_ram_8x8_0_bit3_3_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_10 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit3_3_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit3_3_readmux_25_node_1;
    } else if ((aux_level6_ram_8x8_0_bit3_3_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_10 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit3_3_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit3_3_readmux_25_node_2;
    } else if ((aux_level6_ram_8x8_0_bit3_3_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_10 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit3_3_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit3_3_readmux_25_node_3;
    } else if ((aux_level6_ram_8x8_0_bit3_3_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_10 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit3_3_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit3_3_readmux_25_node_4;
    } else if ((aux_level6_ram_8x8_0_bit3_3_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_10 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit3_3_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit3_3_readmux_25_node_5;
    } else if ((aux_level6_ram_8x8_0_bit3_3_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_10 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit3_3_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit3_3_readmux_25_node_6;
    } else if ((aux_level6_ram_8x8_0_bit3_3_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit3_3_readmux_25_node_10 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit3_3_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit3_3_readmux_25_node_7;
    } else {
        aux_level6_ram_8x8_0_bit3_3_readmux_25_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit3_3_readmux_25_and_13 = aux_level6_ram_8x8_0_bit3_3_readmux_25_mux_11 && aux_level6_ram_8x8_0_bit3_3_readmux_25_node_12;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_node_14 = aux_level6_ram_8x8_0_bit3_3_readmux_25_and_13;
    aux_level6_ram_8x8_0_bit3_3_readmux_25_out = aux_level6_ram_8x8_0_bit3_3_readmux_25_node_14;
    // End IC: ReadMux
    aux_level6_ram_8x8_0_bit3_3_node_26 = aux_level6_ram_8x8_0_bit3_3_readmux_25_out;
    aux_level6_ram_8x8_0_bit3_3_dataout = aux_level6_ram_8x8_0_bit3_3_node_26;
    // End IC: Bit3
    // IC: Bit4
    aux_ic_input_level6_ram_8x8_0_bit4_4_0 = aux_level6_ram_8x8_0_node_8;
    aux_ic_input_level6_ram_8x8_0_bit4_4_1 = aux_level6_ram_8x8_0_node_9;
    aux_ic_input_level6_ram_8x8_0_bit4_4_2 = aux_level6_ram_8x8_0_node_10;
    aux_ic_input_level6_ram_8x8_0_bit4_4_3 = aux_level6_ram_8x8_0_node_15;
    aux_ic_input_level6_ram_8x8_0_bit4_4_4 = aux_level6_ram_8x8_0_node_19;
    aux_ic_input_level6_ram_8x8_0_bit4_4_5 = aux_level6_ram_8x8_0_node_20;
    aux_ic_input_level6_ram_8x8_0_bit4_4_6 = aux_level6_ram_8x8_0_node_21;
    aux_level6_ram_8x8_0_bit4_4_node_0 = aux_ic_input_level6_ram_8x8_0_bit4_4_0;
    aux_level6_ram_8x8_0_bit4_4_node_1 = aux_ic_input_level6_ram_8x8_0_bit4_4_1;
    aux_level6_ram_8x8_0_bit4_4_node_2 = aux_ic_input_level6_ram_8x8_0_bit4_4_2;
    aux_level6_ram_8x8_0_bit4_4_node_4 = aux_ic_input_level6_ram_8x8_0_bit4_4_4;
    aux_level6_ram_8x8_0_bit4_4_node_3 = aux_ic_input_level6_ram_8x8_0_bit4_4_3;
    aux_level6_ram_8x8_0_bit4_4_node_6 = aux_ic_input_level6_ram_8x8_0_bit4_4_6;
    aux_level6_ram_8x8_0_bit4_4_node_5 = aux_ic_input_level6_ram_8x8_0_bit4_4_5;
    // IC: WriteDecoder
    aux_ic_input_level6_ram_8x8_0_bit4_4_writedecoder_7_0 = aux_level6_ram_8x8_0_bit4_4_node_0;
    aux_ic_input_level6_ram_8x8_0_bit4_4_writedecoder_7_1 = aux_level6_ram_8x8_0_bit4_4_node_1;
    aux_ic_input_level6_ram_8x8_0_bit4_4_writedecoder_7_2 = aux_level6_ram_8x8_0_bit4_4_node_2;
    aux_ic_input_level6_ram_8x8_0_bit4_4_writedecoder_7_3 = aux_level6_ram_8x8_0_bit4_4_node_4;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit4_4_writedecoder_7_0;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit4_4_writedecoder_7_1;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit4_4_writedecoder_7_2;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_6 = aux_ic_input_level6_ram_8x8_0_bit4_4_writedecoder_7_3;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_3 = !aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_0;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_4 = !aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_1;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_5 = !aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_2;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_7 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_9 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_11 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_13 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_15 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_17 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_19 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_21 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_8 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_7;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_10 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_9;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_12 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_11;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_14 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_13;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_16 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_15;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_18 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_17;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_20 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_19;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_22 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_and_21;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out0 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_8;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out1_1 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_10;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out2_2 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_12;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out3_3 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_14;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out4_4 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_16;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out5_5 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_18;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out6_6 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_20;
    aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out7_7 = aux_level6_ram_8x8_0_bit4_4_writedecoder_7_node_22;
    // End IC: WriteDecoder
    aux_level6_ram_8x8_0_bit4_4_not_8 = !aux_level6_ram_8x8_0_bit4_4_node_6;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out0) == 0) {
        aux_level6_ram_8x8_0_bit4_4_mux_9 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q;
    } else if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out0) == 1) {
        aux_level6_ram_8x8_0_bit4_4_mux_9 = aux_level6_ram_8x8_0_bit4_4_node_3;
    } else {
        aux_level6_ram_8x8_0_bit4_4_mux_9 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out1_1) == 0) {
        aux_level6_ram_8x8_0_bit4_4_mux_10 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q;
    } else if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out1_1) == 1) {
        aux_level6_ram_8x8_0_bit4_4_mux_10 = aux_level6_ram_8x8_0_bit4_4_node_3;
    } else {
        aux_level6_ram_8x8_0_bit4_4_mux_10 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out2_2) == 0) {
        aux_level6_ram_8x8_0_bit4_4_mux_11 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q;
    } else if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out2_2) == 1) {
        aux_level6_ram_8x8_0_bit4_4_mux_11 = aux_level6_ram_8x8_0_bit4_4_node_3;
    } else {
        aux_level6_ram_8x8_0_bit4_4_mux_11 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out3_3) == 0) {
        aux_level6_ram_8x8_0_bit4_4_mux_12 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q;
    } else if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out3_3) == 1) {
        aux_level6_ram_8x8_0_bit4_4_mux_12 = aux_level6_ram_8x8_0_bit4_4_node_3;
    } else {
        aux_level6_ram_8x8_0_bit4_4_mux_12 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out4_4) == 0) {
        aux_level6_ram_8x8_0_bit4_4_mux_13 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q;
    } else if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out4_4) == 1) {
        aux_level6_ram_8x8_0_bit4_4_mux_13 = aux_level6_ram_8x8_0_bit4_4_node_3;
    } else {
        aux_level6_ram_8x8_0_bit4_4_mux_13 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out5_5) == 0) {
        aux_level6_ram_8x8_0_bit4_4_mux_14 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q;
    } else if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out5_5) == 1) {
        aux_level6_ram_8x8_0_bit4_4_mux_14 = aux_level6_ram_8x8_0_bit4_4_node_3;
    } else {
        aux_level6_ram_8x8_0_bit4_4_mux_14 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out6_6) == 0) {
        aux_level6_ram_8x8_0_bit4_4_mux_15 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q;
    } else if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out6_6) == 1) {
        aux_level6_ram_8x8_0_bit4_4_mux_15 = aux_level6_ram_8x8_0_bit4_4_node_3;
    } else {
        aux_level6_ram_8x8_0_bit4_4_mux_15 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out7_7) == 0) {
        aux_level6_ram_8x8_0_bit4_4_mux_16 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q;
    } else if ((aux_level6_ram_8x8_0_bit4_4_writedecoder_7_out7_7) == 1) {
        aux_level6_ram_8x8_0_bit4_4_mux_16 = aux_level6_ram_8x8_0_bit4_4_node_3;
    } else {
        aux_level6_ram_8x8_0_bit4_4_mux_16 = LOW;
    }
    //End of Multiplexer
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_1_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_1_q;
    if (aux_level6_ram_8x8_0_bit4_4_node_5 && !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q_last;
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit4_4_not_8) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit4_4_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit4_4_node_5 && !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit4_4_not_8) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit4_4_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_1_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_1_q;
    if (aux_level6_ram_8x8_0_bit4_4_node_5 && !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q_last;
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit4_4_not_8) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit4_4_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_1_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_1_q;
    if (aux_level6_ram_8x8_0_bit4_4_node_5 && !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q_last;
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit4_4_not_8) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit4_4_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_1_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_1_q;
    if (aux_level6_ram_8x8_0_bit4_4_node_5 && !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q_last;
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit4_4_not_8) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit4_4_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_1_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_1_q;
    if (aux_level6_ram_8x8_0_bit4_4_node_5 && !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q_last;
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit4_4_not_8) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit4_4_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_1_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_1_q;
    if (aux_level6_ram_8x8_0_bit4_4_node_5 && !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q_last;
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit4_4_not_8) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit4_4_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_1_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_1_q;
    if (aux_level6_ram_8x8_0_bit4_4_node_5 && !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q_last;
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit4_4_not_8) { 
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit4_4_not_8; //Clear
    }
    }
    //End of D FlipFlop
    // IC: ReadMux
    aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_0 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q;
    aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_1 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q;
    aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_2 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q;
    aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_3 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q;
    aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_4 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q;
    aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_5 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q;
    aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_6 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q;
    aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_7 = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q;
    aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_8 = aux_level6_ram_8x8_0_bit4_4_node_0;
    aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_9 = aux_level6_ram_8x8_0_bit4_4_node_1;
    aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_10 = aux_level6_ram_8x8_0_bit4_4_node_2;
    aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_11 = HIGH;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_0 = aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_0;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_1 = aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_1;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_2 = aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_2;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_3 = aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_3;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_4 = aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_4;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_5 = aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_5;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_6 = aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_6;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_7 = aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_7;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_8 = aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_8;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_9 = aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_9;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_10 = aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_10;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_12 = aux_ic_input_level6_ram_8x8_0_bit4_4_readmux_25_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit4_4_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_10 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit4_4_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit4_4_readmux_25_node_0;
    } else if ((aux_level6_ram_8x8_0_bit4_4_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_10 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit4_4_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit4_4_readmux_25_node_1;
    } else if ((aux_level6_ram_8x8_0_bit4_4_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_10 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit4_4_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit4_4_readmux_25_node_2;
    } else if ((aux_level6_ram_8x8_0_bit4_4_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_10 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit4_4_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit4_4_readmux_25_node_3;
    } else if ((aux_level6_ram_8x8_0_bit4_4_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_10 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit4_4_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit4_4_readmux_25_node_4;
    } else if ((aux_level6_ram_8x8_0_bit4_4_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_10 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit4_4_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit4_4_readmux_25_node_5;
    } else if ((aux_level6_ram_8x8_0_bit4_4_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_10 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit4_4_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit4_4_readmux_25_node_6;
    } else if ((aux_level6_ram_8x8_0_bit4_4_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit4_4_readmux_25_node_10 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit4_4_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit4_4_readmux_25_node_7;
    } else {
        aux_level6_ram_8x8_0_bit4_4_readmux_25_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit4_4_readmux_25_and_13 = aux_level6_ram_8x8_0_bit4_4_readmux_25_mux_11 && aux_level6_ram_8x8_0_bit4_4_readmux_25_node_12;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_node_14 = aux_level6_ram_8x8_0_bit4_4_readmux_25_and_13;
    aux_level6_ram_8x8_0_bit4_4_readmux_25_out = aux_level6_ram_8x8_0_bit4_4_readmux_25_node_14;
    // End IC: ReadMux
    aux_level6_ram_8x8_0_bit4_4_node_26 = aux_level6_ram_8x8_0_bit4_4_readmux_25_out;
    aux_level6_ram_8x8_0_bit4_4_dataout = aux_level6_ram_8x8_0_bit4_4_node_26;
    // End IC: Bit4
    // IC: Bit5
    aux_ic_input_level6_ram_8x8_0_bit5_5_0 = aux_level6_ram_8x8_0_node_8;
    aux_ic_input_level6_ram_8x8_0_bit5_5_1 = aux_level6_ram_8x8_0_node_9;
    aux_ic_input_level6_ram_8x8_0_bit5_5_2 = aux_level6_ram_8x8_0_node_10;
    aux_ic_input_level6_ram_8x8_0_bit5_5_3 = aux_level6_ram_8x8_0_node_16;
    aux_ic_input_level6_ram_8x8_0_bit5_5_4 = aux_level6_ram_8x8_0_node_19;
    aux_ic_input_level6_ram_8x8_0_bit5_5_5 = aux_level6_ram_8x8_0_node_20;
    aux_ic_input_level6_ram_8x8_0_bit5_5_6 = aux_level6_ram_8x8_0_node_21;
    aux_level6_ram_8x8_0_bit5_5_node_0 = aux_ic_input_level6_ram_8x8_0_bit5_5_0;
    aux_level6_ram_8x8_0_bit5_5_node_1 = aux_ic_input_level6_ram_8x8_0_bit5_5_1;
    aux_level6_ram_8x8_0_bit5_5_node_2 = aux_ic_input_level6_ram_8x8_0_bit5_5_2;
    aux_level6_ram_8x8_0_bit5_5_node_4 = aux_ic_input_level6_ram_8x8_0_bit5_5_4;
    aux_level6_ram_8x8_0_bit5_5_node_3 = aux_ic_input_level6_ram_8x8_0_bit5_5_3;
    aux_level6_ram_8x8_0_bit5_5_node_6 = aux_ic_input_level6_ram_8x8_0_bit5_5_6;
    aux_level6_ram_8x8_0_bit5_5_node_5 = aux_ic_input_level6_ram_8x8_0_bit5_5_5;
    // IC: WriteDecoder
    aux_ic_input_level6_ram_8x8_0_bit5_5_writedecoder_7_0 = aux_level6_ram_8x8_0_bit5_5_node_0;
    aux_ic_input_level6_ram_8x8_0_bit5_5_writedecoder_7_1 = aux_level6_ram_8x8_0_bit5_5_node_1;
    aux_ic_input_level6_ram_8x8_0_bit5_5_writedecoder_7_2 = aux_level6_ram_8x8_0_bit5_5_node_2;
    aux_ic_input_level6_ram_8x8_0_bit5_5_writedecoder_7_3 = aux_level6_ram_8x8_0_bit5_5_node_4;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit5_5_writedecoder_7_0;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit5_5_writedecoder_7_1;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit5_5_writedecoder_7_2;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_6 = aux_ic_input_level6_ram_8x8_0_bit5_5_writedecoder_7_3;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_3 = !aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_0;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_4 = !aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_1;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_5 = !aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_2;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_7 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_9 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_11 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_13 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_15 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_17 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_19 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_21 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_8 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_7;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_10 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_9;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_12 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_11;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_14 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_13;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_16 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_15;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_18 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_17;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_20 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_19;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_22 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_and_21;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out0 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_8;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out1_1 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_10;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out2_2 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_12;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out3_3 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_14;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out4_4 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_16;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out5_5 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_18;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out6_6 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_20;
    aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out7_7 = aux_level6_ram_8x8_0_bit5_5_writedecoder_7_node_22;
    // End IC: WriteDecoder
    aux_level6_ram_8x8_0_bit5_5_not_8 = !aux_level6_ram_8x8_0_bit5_5_node_6;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out0) == 0) {
        aux_level6_ram_8x8_0_bit5_5_mux_9 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q;
    } else if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out0) == 1) {
        aux_level6_ram_8x8_0_bit5_5_mux_9 = aux_level6_ram_8x8_0_bit5_5_node_3;
    } else {
        aux_level6_ram_8x8_0_bit5_5_mux_9 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out1_1) == 0) {
        aux_level6_ram_8x8_0_bit5_5_mux_10 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q;
    } else if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out1_1) == 1) {
        aux_level6_ram_8x8_0_bit5_5_mux_10 = aux_level6_ram_8x8_0_bit5_5_node_3;
    } else {
        aux_level6_ram_8x8_0_bit5_5_mux_10 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out2_2) == 0) {
        aux_level6_ram_8x8_0_bit5_5_mux_11 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q;
    } else if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out2_2) == 1) {
        aux_level6_ram_8x8_0_bit5_5_mux_11 = aux_level6_ram_8x8_0_bit5_5_node_3;
    } else {
        aux_level6_ram_8x8_0_bit5_5_mux_11 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out3_3) == 0) {
        aux_level6_ram_8x8_0_bit5_5_mux_12 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q;
    } else if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out3_3) == 1) {
        aux_level6_ram_8x8_0_bit5_5_mux_12 = aux_level6_ram_8x8_0_bit5_5_node_3;
    } else {
        aux_level6_ram_8x8_0_bit5_5_mux_12 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out4_4) == 0) {
        aux_level6_ram_8x8_0_bit5_5_mux_13 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q;
    } else if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out4_4) == 1) {
        aux_level6_ram_8x8_0_bit5_5_mux_13 = aux_level6_ram_8x8_0_bit5_5_node_3;
    } else {
        aux_level6_ram_8x8_0_bit5_5_mux_13 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out5_5) == 0) {
        aux_level6_ram_8x8_0_bit5_5_mux_14 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q;
    } else if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out5_5) == 1) {
        aux_level6_ram_8x8_0_bit5_5_mux_14 = aux_level6_ram_8x8_0_bit5_5_node_3;
    } else {
        aux_level6_ram_8x8_0_bit5_5_mux_14 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out6_6) == 0) {
        aux_level6_ram_8x8_0_bit5_5_mux_15 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q;
    } else if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out6_6) == 1) {
        aux_level6_ram_8x8_0_bit5_5_mux_15 = aux_level6_ram_8x8_0_bit5_5_node_3;
    } else {
        aux_level6_ram_8x8_0_bit5_5_mux_15 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out7_7) == 0) {
        aux_level6_ram_8x8_0_bit5_5_mux_16 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q;
    } else if ((aux_level6_ram_8x8_0_bit5_5_writedecoder_7_out7_7) == 1) {
        aux_level6_ram_8x8_0_bit5_5_mux_16 = aux_level6_ram_8x8_0_bit5_5_node_3;
    } else {
        aux_level6_ram_8x8_0_bit5_5_mux_16 = LOW;
    }
    //End of Multiplexer
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_1_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_1_q;
    if (aux_level6_ram_8x8_0_bit5_5_node_5 && !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q_last;
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit5_5_not_8) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit5_5_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit5_5_node_5 && !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit5_5_not_8) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit5_5_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_1_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_1_q;
    if (aux_level6_ram_8x8_0_bit5_5_node_5 && !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q_last;
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit5_5_not_8) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit5_5_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_1_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_1_q;
    if (aux_level6_ram_8x8_0_bit5_5_node_5 && !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q_last;
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit5_5_not_8) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit5_5_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_1_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_1_q;
    if (aux_level6_ram_8x8_0_bit5_5_node_5 && !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q_last;
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit5_5_not_8) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit5_5_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_1_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_1_q;
    if (aux_level6_ram_8x8_0_bit5_5_node_5 && !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q_last;
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit5_5_not_8) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit5_5_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_1_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_1_q;
    if (aux_level6_ram_8x8_0_bit5_5_node_5 && !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q_last;
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit5_5_not_8) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit5_5_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_1_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_1_q;
    if (aux_level6_ram_8x8_0_bit5_5_node_5 && !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q_last;
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit5_5_not_8) { 
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit5_5_not_8; //Clear
    }
    }
    //End of D FlipFlop
    // IC: ReadMux
    aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_0 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q;
    aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_1 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q;
    aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_2 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q;
    aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_3 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q;
    aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_4 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q;
    aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_5 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q;
    aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_6 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q;
    aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_7 = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q;
    aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_8 = aux_level6_ram_8x8_0_bit5_5_node_0;
    aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_9 = aux_level6_ram_8x8_0_bit5_5_node_1;
    aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_10 = aux_level6_ram_8x8_0_bit5_5_node_2;
    aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_11 = HIGH;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_0 = aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_0;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_1 = aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_1;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_2 = aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_2;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_3 = aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_3;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_4 = aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_4;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_5 = aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_5;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_6 = aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_6;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_7 = aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_7;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_8 = aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_8;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_9 = aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_9;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_10 = aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_10;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_12 = aux_ic_input_level6_ram_8x8_0_bit5_5_readmux_25_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit5_5_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_10 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit5_5_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit5_5_readmux_25_node_0;
    } else if ((aux_level6_ram_8x8_0_bit5_5_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_10 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit5_5_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit5_5_readmux_25_node_1;
    } else if ((aux_level6_ram_8x8_0_bit5_5_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_10 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit5_5_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit5_5_readmux_25_node_2;
    } else if ((aux_level6_ram_8x8_0_bit5_5_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_10 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit5_5_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit5_5_readmux_25_node_3;
    } else if ((aux_level6_ram_8x8_0_bit5_5_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_10 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit5_5_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit5_5_readmux_25_node_4;
    } else if ((aux_level6_ram_8x8_0_bit5_5_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_10 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit5_5_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit5_5_readmux_25_node_5;
    } else if ((aux_level6_ram_8x8_0_bit5_5_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_10 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit5_5_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit5_5_readmux_25_node_6;
    } else if ((aux_level6_ram_8x8_0_bit5_5_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit5_5_readmux_25_node_10 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit5_5_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit5_5_readmux_25_node_7;
    } else {
        aux_level6_ram_8x8_0_bit5_5_readmux_25_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit5_5_readmux_25_and_13 = aux_level6_ram_8x8_0_bit5_5_readmux_25_mux_11 && aux_level6_ram_8x8_0_bit5_5_readmux_25_node_12;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_node_14 = aux_level6_ram_8x8_0_bit5_5_readmux_25_and_13;
    aux_level6_ram_8x8_0_bit5_5_readmux_25_out = aux_level6_ram_8x8_0_bit5_5_readmux_25_node_14;
    // End IC: ReadMux
    aux_level6_ram_8x8_0_bit5_5_node_26 = aux_level6_ram_8x8_0_bit5_5_readmux_25_out;
    aux_level6_ram_8x8_0_bit5_5_dataout = aux_level6_ram_8x8_0_bit5_5_node_26;
    // End IC: Bit5
    // IC: Bit6
    aux_ic_input_level6_ram_8x8_0_bit6_6_0 = aux_level6_ram_8x8_0_node_8;
    aux_ic_input_level6_ram_8x8_0_bit6_6_1 = aux_level6_ram_8x8_0_node_9;
    aux_ic_input_level6_ram_8x8_0_bit6_6_2 = aux_level6_ram_8x8_0_node_10;
    aux_ic_input_level6_ram_8x8_0_bit6_6_3 = aux_level6_ram_8x8_0_node_17;
    aux_ic_input_level6_ram_8x8_0_bit6_6_4 = aux_level6_ram_8x8_0_node_19;
    aux_ic_input_level6_ram_8x8_0_bit6_6_5 = aux_level6_ram_8x8_0_node_20;
    aux_ic_input_level6_ram_8x8_0_bit6_6_6 = aux_level6_ram_8x8_0_node_21;
    aux_level6_ram_8x8_0_bit6_6_node_0 = aux_ic_input_level6_ram_8x8_0_bit6_6_0;
    aux_level6_ram_8x8_0_bit6_6_node_1 = aux_ic_input_level6_ram_8x8_0_bit6_6_1;
    aux_level6_ram_8x8_0_bit6_6_node_2 = aux_ic_input_level6_ram_8x8_0_bit6_6_2;
    aux_level6_ram_8x8_0_bit6_6_node_4 = aux_ic_input_level6_ram_8x8_0_bit6_6_4;
    aux_level6_ram_8x8_0_bit6_6_node_3 = aux_ic_input_level6_ram_8x8_0_bit6_6_3;
    aux_level6_ram_8x8_0_bit6_6_node_6 = aux_ic_input_level6_ram_8x8_0_bit6_6_6;
    aux_level6_ram_8x8_0_bit6_6_node_5 = aux_ic_input_level6_ram_8x8_0_bit6_6_5;
    // IC: WriteDecoder
    aux_ic_input_level6_ram_8x8_0_bit6_6_writedecoder_7_0 = aux_level6_ram_8x8_0_bit6_6_node_0;
    aux_ic_input_level6_ram_8x8_0_bit6_6_writedecoder_7_1 = aux_level6_ram_8x8_0_bit6_6_node_1;
    aux_ic_input_level6_ram_8x8_0_bit6_6_writedecoder_7_2 = aux_level6_ram_8x8_0_bit6_6_node_2;
    aux_ic_input_level6_ram_8x8_0_bit6_6_writedecoder_7_3 = aux_level6_ram_8x8_0_bit6_6_node_4;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit6_6_writedecoder_7_0;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit6_6_writedecoder_7_1;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit6_6_writedecoder_7_2;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_6 = aux_ic_input_level6_ram_8x8_0_bit6_6_writedecoder_7_3;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_3 = !aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_0;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_4 = !aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_1;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_5 = !aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_2;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_7 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_9 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_11 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_13 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_15 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_17 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_19 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_21 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_8 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_7;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_10 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_9;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_12 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_11;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_14 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_13;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_16 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_15;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_18 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_17;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_20 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_19;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_22 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_and_21;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out0 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_8;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out1_1 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_10;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out2_2 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_12;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out3_3 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_14;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out4_4 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_16;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out5_5 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_18;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out6_6 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_20;
    aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out7_7 = aux_level6_ram_8x8_0_bit6_6_writedecoder_7_node_22;
    // End IC: WriteDecoder
    aux_level6_ram_8x8_0_bit6_6_not_8 = !aux_level6_ram_8x8_0_bit6_6_node_6;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out0) == 0) {
        aux_level6_ram_8x8_0_bit6_6_mux_9 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q;
    } else if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out0) == 1) {
        aux_level6_ram_8x8_0_bit6_6_mux_9 = aux_level6_ram_8x8_0_bit6_6_node_3;
    } else {
        aux_level6_ram_8x8_0_bit6_6_mux_9 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out1_1) == 0) {
        aux_level6_ram_8x8_0_bit6_6_mux_10 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q;
    } else if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out1_1) == 1) {
        aux_level6_ram_8x8_0_bit6_6_mux_10 = aux_level6_ram_8x8_0_bit6_6_node_3;
    } else {
        aux_level6_ram_8x8_0_bit6_6_mux_10 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out2_2) == 0) {
        aux_level6_ram_8x8_0_bit6_6_mux_11 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q;
    } else if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out2_2) == 1) {
        aux_level6_ram_8x8_0_bit6_6_mux_11 = aux_level6_ram_8x8_0_bit6_6_node_3;
    } else {
        aux_level6_ram_8x8_0_bit6_6_mux_11 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out3_3) == 0) {
        aux_level6_ram_8x8_0_bit6_6_mux_12 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q;
    } else if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out3_3) == 1) {
        aux_level6_ram_8x8_0_bit6_6_mux_12 = aux_level6_ram_8x8_0_bit6_6_node_3;
    } else {
        aux_level6_ram_8x8_0_bit6_6_mux_12 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out4_4) == 0) {
        aux_level6_ram_8x8_0_bit6_6_mux_13 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q;
    } else if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out4_4) == 1) {
        aux_level6_ram_8x8_0_bit6_6_mux_13 = aux_level6_ram_8x8_0_bit6_6_node_3;
    } else {
        aux_level6_ram_8x8_0_bit6_6_mux_13 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out5_5) == 0) {
        aux_level6_ram_8x8_0_bit6_6_mux_14 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q;
    } else if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out5_5) == 1) {
        aux_level6_ram_8x8_0_bit6_6_mux_14 = aux_level6_ram_8x8_0_bit6_6_node_3;
    } else {
        aux_level6_ram_8x8_0_bit6_6_mux_14 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out6_6) == 0) {
        aux_level6_ram_8x8_0_bit6_6_mux_15 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q;
    } else if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out6_6) == 1) {
        aux_level6_ram_8x8_0_bit6_6_mux_15 = aux_level6_ram_8x8_0_bit6_6_node_3;
    } else {
        aux_level6_ram_8x8_0_bit6_6_mux_15 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out7_7) == 0) {
        aux_level6_ram_8x8_0_bit6_6_mux_16 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q;
    } else if ((aux_level6_ram_8x8_0_bit6_6_writedecoder_7_out7_7) == 1) {
        aux_level6_ram_8x8_0_bit6_6_mux_16 = aux_level6_ram_8x8_0_bit6_6_node_3;
    } else {
        aux_level6_ram_8x8_0_bit6_6_mux_16 = LOW;
    }
    //End of Multiplexer
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_1_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_1_q;
    if (aux_level6_ram_8x8_0_bit6_6_node_5 && !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q_last;
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit6_6_not_8) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit6_6_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit6_6_node_5 && !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit6_6_not_8) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit6_6_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_1_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_1_q;
    if (aux_level6_ram_8x8_0_bit6_6_node_5 && !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q_last;
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit6_6_not_8) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit6_6_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_1_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_1_q;
    if (aux_level6_ram_8x8_0_bit6_6_node_5 && !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q_last;
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit6_6_not_8) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit6_6_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_1_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_1_q;
    if (aux_level6_ram_8x8_0_bit6_6_node_5 && !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q_last;
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit6_6_not_8) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit6_6_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_1_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_1_q;
    if (aux_level6_ram_8x8_0_bit6_6_node_5 && !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q_last;
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit6_6_not_8) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit6_6_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_1_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_1_q;
    if (aux_level6_ram_8x8_0_bit6_6_node_5 && !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q_last;
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit6_6_not_8) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit6_6_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_1_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_1_q;
    if (aux_level6_ram_8x8_0_bit6_6_node_5 && !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q_last;
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit6_6_not_8) { 
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit6_6_not_8; //Clear
    }
    }
    //End of D FlipFlop
    // IC: ReadMux
    aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_0 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q;
    aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_1 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q;
    aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_2 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q;
    aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_3 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q;
    aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_4 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q;
    aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_5 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q;
    aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_6 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q;
    aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_7 = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q;
    aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_8 = aux_level6_ram_8x8_0_bit6_6_node_0;
    aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_9 = aux_level6_ram_8x8_0_bit6_6_node_1;
    aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_10 = aux_level6_ram_8x8_0_bit6_6_node_2;
    aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_11 = HIGH;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_0 = aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_0;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_1 = aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_1;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_2 = aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_2;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_3 = aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_3;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_4 = aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_4;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_5 = aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_5;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_6 = aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_6;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_7 = aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_7;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_8 = aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_8;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_9 = aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_9;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_10 = aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_10;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_12 = aux_ic_input_level6_ram_8x8_0_bit6_6_readmux_25_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit6_6_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_10 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit6_6_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit6_6_readmux_25_node_0;
    } else if ((aux_level6_ram_8x8_0_bit6_6_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_10 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit6_6_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit6_6_readmux_25_node_1;
    } else if ((aux_level6_ram_8x8_0_bit6_6_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_10 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit6_6_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit6_6_readmux_25_node_2;
    } else if ((aux_level6_ram_8x8_0_bit6_6_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_10 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit6_6_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit6_6_readmux_25_node_3;
    } else if ((aux_level6_ram_8x8_0_bit6_6_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_10 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit6_6_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit6_6_readmux_25_node_4;
    } else if ((aux_level6_ram_8x8_0_bit6_6_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_10 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit6_6_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit6_6_readmux_25_node_5;
    } else if ((aux_level6_ram_8x8_0_bit6_6_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_10 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit6_6_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit6_6_readmux_25_node_6;
    } else if ((aux_level6_ram_8x8_0_bit6_6_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit6_6_readmux_25_node_10 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit6_6_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit6_6_readmux_25_node_7;
    } else {
        aux_level6_ram_8x8_0_bit6_6_readmux_25_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit6_6_readmux_25_and_13 = aux_level6_ram_8x8_0_bit6_6_readmux_25_mux_11 && aux_level6_ram_8x8_0_bit6_6_readmux_25_node_12;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_node_14 = aux_level6_ram_8x8_0_bit6_6_readmux_25_and_13;
    aux_level6_ram_8x8_0_bit6_6_readmux_25_out = aux_level6_ram_8x8_0_bit6_6_readmux_25_node_14;
    // End IC: ReadMux
    aux_level6_ram_8x8_0_bit6_6_node_26 = aux_level6_ram_8x8_0_bit6_6_readmux_25_out;
    aux_level6_ram_8x8_0_bit6_6_dataout = aux_level6_ram_8x8_0_bit6_6_node_26;
    // End IC: Bit6
    // IC: Bit7
    aux_ic_input_level6_ram_8x8_0_bit7_7_0 = aux_level6_ram_8x8_0_node_8;
    aux_ic_input_level6_ram_8x8_0_bit7_7_1 = aux_level6_ram_8x8_0_node_9;
    aux_ic_input_level6_ram_8x8_0_bit7_7_2 = aux_level6_ram_8x8_0_node_10;
    aux_ic_input_level6_ram_8x8_0_bit7_7_3 = aux_level6_ram_8x8_0_node_18;
    aux_ic_input_level6_ram_8x8_0_bit7_7_4 = aux_level6_ram_8x8_0_node_19;
    aux_ic_input_level6_ram_8x8_0_bit7_7_5 = aux_level6_ram_8x8_0_node_20;
    aux_ic_input_level6_ram_8x8_0_bit7_7_6 = aux_level6_ram_8x8_0_node_21;
    aux_level6_ram_8x8_0_bit7_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit7_7_0;
    aux_level6_ram_8x8_0_bit7_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit7_7_1;
    aux_level6_ram_8x8_0_bit7_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit7_7_2;
    aux_level6_ram_8x8_0_bit7_7_node_4 = aux_ic_input_level6_ram_8x8_0_bit7_7_4;
    aux_level6_ram_8x8_0_bit7_7_node_3 = aux_ic_input_level6_ram_8x8_0_bit7_7_3;
    aux_level6_ram_8x8_0_bit7_7_node_6 = aux_ic_input_level6_ram_8x8_0_bit7_7_6;
    aux_level6_ram_8x8_0_bit7_7_node_5 = aux_ic_input_level6_ram_8x8_0_bit7_7_5;
    // IC: WriteDecoder
    aux_ic_input_level6_ram_8x8_0_bit7_7_writedecoder_7_0 = aux_level6_ram_8x8_0_bit7_7_node_0;
    aux_ic_input_level6_ram_8x8_0_bit7_7_writedecoder_7_1 = aux_level6_ram_8x8_0_bit7_7_node_1;
    aux_ic_input_level6_ram_8x8_0_bit7_7_writedecoder_7_2 = aux_level6_ram_8x8_0_bit7_7_node_2;
    aux_ic_input_level6_ram_8x8_0_bit7_7_writedecoder_7_3 = aux_level6_ram_8x8_0_bit7_7_node_4;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit7_7_writedecoder_7_0;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit7_7_writedecoder_7_1;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit7_7_writedecoder_7_2;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_6 = aux_ic_input_level6_ram_8x8_0_bit7_7_writedecoder_7_3;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_3 = !aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_0;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_4 = !aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_1;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_5 = !aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_2;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_7 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_9 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_11 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_13 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_5 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_15 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_17 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_4 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_19 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_not_3 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_21 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_0 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_1 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_2 && aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_6;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_8 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_7;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_10 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_9;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_12 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_11;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_14 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_13;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_16 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_15;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_18 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_17;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_20 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_19;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_22 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_and_21;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out0 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_8;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out1_1 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_10;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out2_2 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_12;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out3_3 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_14;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out4_4 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_16;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out5_5 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_18;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out6_6 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_20;
    aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out7_7 = aux_level6_ram_8x8_0_bit7_7_writedecoder_7_node_22;
    // End IC: WriteDecoder
    aux_level6_ram_8x8_0_bit7_7_not_8 = !aux_level6_ram_8x8_0_bit7_7_node_6;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out0) == 0) {
        aux_level6_ram_8x8_0_bit7_7_mux_9 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q;
    } else if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out0) == 1) {
        aux_level6_ram_8x8_0_bit7_7_mux_9 = aux_level6_ram_8x8_0_bit7_7_node_3;
    } else {
        aux_level6_ram_8x8_0_bit7_7_mux_9 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out1_1) == 0) {
        aux_level6_ram_8x8_0_bit7_7_mux_10 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q;
    } else if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out1_1) == 1) {
        aux_level6_ram_8x8_0_bit7_7_mux_10 = aux_level6_ram_8x8_0_bit7_7_node_3;
    } else {
        aux_level6_ram_8x8_0_bit7_7_mux_10 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out2_2) == 0) {
        aux_level6_ram_8x8_0_bit7_7_mux_11 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q;
    } else if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out2_2) == 1) {
        aux_level6_ram_8x8_0_bit7_7_mux_11 = aux_level6_ram_8x8_0_bit7_7_node_3;
    } else {
        aux_level6_ram_8x8_0_bit7_7_mux_11 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out3_3) == 0) {
        aux_level6_ram_8x8_0_bit7_7_mux_12 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q;
    } else if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out3_3) == 1) {
        aux_level6_ram_8x8_0_bit7_7_mux_12 = aux_level6_ram_8x8_0_bit7_7_node_3;
    } else {
        aux_level6_ram_8x8_0_bit7_7_mux_12 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out4_4) == 0) {
        aux_level6_ram_8x8_0_bit7_7_mux_13 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q;
    } else if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out4_4) == 1) {
        aux_level6_ram_8x8_0_bit7_7_mux_13 = aux_level6_ram_8x8_0_bit7_7_node_3;
    } else {
        aux_level6_ram_8x8_0_bit7_7_mux_13 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out5_5) == 0) {
        aux_level6_ram_8x8_0_bit7_7_mux_14 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q;
    } else if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out5_5) == 1) {
        aux_level6_ram_8x8_0_bit7_7_mux_14 = aux_level6_ram_8x8_0_bit7_7_node_3;
    } else {
        aux_level6_ram_8x8_0_bit7_7_mux_14 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out6_6) == 0) {
        aux_level6_ram_8x8_0_bit7_7_mux_15 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q;
    } else if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out6_6) == 1) {
        aux_level6_ram_8x8_0_bit7_7_mux_15 = aux_level6_ram_8x8_0_bit7_7_node_3;
    } else {
        aux_level6_ram_8x8_0_bit7_7_mux_15 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out7_7) == 0) {
        aux_level6_ram_8x8_0_bit7_7_mux_16 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q;
    } else if ((aux_level6_ram_8x8_0_bit7_7_writedecoder_7_out7_7) == 1) {
        aux_level6_ram_8x8_0_bit7_7_mux_16 = aux_level6_ram_8x8_0_bit7_7_node_3;
    } else {
        aux_level6_ram_8x8_0_bit7_7_mux_16 = LOW;
    }
    //End of Multiplexer
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_1_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_1_q;
    if (aux_level6_ram_8x8_0_bit7_7_node_5 && !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q_last;
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit7_7_not_8) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_1_q_next = !aux_level6_ram_8x8_0_bit7_7_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit7_7_node_5 && !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit7_7_not_8) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit7_7_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_1_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_1_q;
    if (aux_level6_ram_8x8_0_bit7_7_node_5 && !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q_last;
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit7_7_not_8) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_1_q_next = !aux_level6_ram_8x8_0_bit7_7_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_1_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_1_q;
    if (aux_level6_ram_8x8_0_bit7_7_node_5 && !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q_last;
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit7_7_not_8) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_1_q_next = !aux_level6_ram_8x8_0_bit7_7_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_1_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_1_q;
    if (aux_level6_ram_8x8_0_bit7_7_node_5 && !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q_last;
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit7_7_not_8) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_1_q_next = !aux_level6_ram_8x8_0_bit7_7_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_1_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_1_q;
    if (aux_level6_ram_8x8_0_bit7_7_node_5 && !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q_last;
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit7_7_not_8) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_1_q_next = !aux_level6_ram_8x8_0_bit7_7_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_1_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_1_q;
    if (aux_level6_ram_8x8_0_bit7_7_node_5 && !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q_last;
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit7_7_not_8) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_1_q_next = !aux_level6_ram_8x8_0_bit7_7_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_1_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_1_q;
    if (aux_level6_ram_8x8_0_bit7_7_node_5 && !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q_next = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q_last;
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit7_7_not_8) { 
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_1_q_next = !aux_level6_ram_8x8_0_bit7_7_not_8; //Clear
    }
    }
    //End of D FlipFlop
    // IC: ReadMux
    aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_0 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q;
    aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_1 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q;
    aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_2 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q;
    aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_3 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q;
    aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_4 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q;
    aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_5 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q;
    aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_6 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q;
    aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_7 = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q;
    aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_8 = aux_level6_ram_8x8_0_bit7_7_node_0;
    aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_9 = aux_level6_ram_8x8_0_bit7_7_node_1;
    aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_10 = aux_level6_ram_8x8_0_bit7_7_node_2;
    aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_11 = HIGH;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_0 = aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_0;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_1 = aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_1;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_2 = aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_2;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_3 = aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_3;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_4 = aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_4;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_5 = aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_5;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_6 = aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_6;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_7 = aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_7;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_8 = aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_8;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_9 = aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_9;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_10 = aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_10;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_12 = aux_ic_input_level6_ram_8x8_0_bit7_7_readmux_25_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit7_7_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_10 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit7_7_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit7_7_readmux_25_node_0;
    } else if ((aux_level6_ram_8x8_0_bit7_7_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_10 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit7_7_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit7_7_readmux_25_node_1;
    } else if ((aux_level6_ram_8x8_0_bit7_7_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_10 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit7_7_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit7_7_readmux_25_node_2;
    } else if ((aux_level6_ram_8x8_0_bit7_7_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_10 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit7_7_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit7_7_readmux_25_node_3;
    } else if ((aux_level6_ram_8x8_0_bit7_7_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_10 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit7_7_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit7_7_readmux_25_node_4;
    } else if ((aux_level6_ram_8x8_0_bit7_7_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_10 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit7_7_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit7_7_readmux_25_node_5;
    } else if ((aux_level6_ram_8x8_0_bit7_7_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_10 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit7_7_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit7_7_readmux_25_node_6;
    } else if ((aux_level6_ram_8x8_0_bit7_7_readmux_25_node_8 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_9 + (aux_level6_ram_8x8_0_bit7_7_readmux_25_node_10 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit7_7_readmux_25_mux_11 = aux_level6_ram_8x8_0_bit7_7_readmux_25_node_7;
    } else {
        aux_level6_ram_8x8_0_bit7_7_readmux_25_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit7_7_readmux_25_and_13 = aux_level6_ram_8x8_0_bit7_7_readmux_25_mux_11 && aux_level6_ram_8x8_0_bit7_7_readmux_25_node_12;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_node_14 = aux_level6_ram_8x8_0_bit7_7_readmux_25_and_13;
    aux_level6_ram_8x8_0_bit7_7_readmux_25_out = aux_level6_ram_8x8_0_bit7_7_readmux_25_node_14;
    // End IC: ReadMux
    aux_level6_ram_8x8_0_bit7_7_node_26 = aux_level6_ram_8x8_0_bit7_7_readmux_25_out;
    aux_level6_ram_8x8_0_bit7_7_dataout = aux_level6_ram_8x8_0_bit7_7_node_26;
    // End IC: Bit7
    aux_level6_ram_8x8_0_node_22 = aux_level6_ram_8x8_0_bit0_0_dataout;
    aux_level6_ram_8x8_0_node_23 = aux_level6_ram_8x8_0_bit1_1_dataout;
    aux_level6_ram_8x8_0_node_24 = aux_level6_ram_8x8_0_bit2_2_dataout;
    aux_level6_ram_8x8_0_node_25 = aux_level6_ram_8x8_0_bit3_3_dataout;
    aux_level6_ram_8x8_0_node_26 = aux_level6_ram_8x8_0_bit4_4_dataout;
    aux_level6_ram_8x8_0_node_27 = aux_level6_ram_8x8_0_bit5_5_dataout;
    aux_level6_ram_8x8_0_node_28 = aux_level6_ram_8x8_0_bit6_6_dataout;
    aux_level6_ram_8x8_0_node_29 = aux_level6_ram_8x8_0_bit7_7_dataout;
    aux_level6_ram_8x8_0_dataout0 = aux_level6_ram_8x8_0_node_22;
    aux_level6_ram_8x8_0_dataout1_1 = aux_level6_ram_8x8_0_node_23;
    aux_level6_ram_8x8_0_dataout2_2 = aux_level6_ram_8x8_0_node_24;
    aux_level6_ram_8x8_0_dataout3_3 = aux_level6_ram_8x8_0_node_25;
    aux_level6_ram_8x8_0_dataout4_4 = aux_level6_ram_8x8_0_node_26;
    aux_level6_ram_8x8_0_dataout5_5 = aux_level6_ram_8x8_0_node_27;
    aux_level6_ram_8x8_0_dataout6_6 = aux_level6_ram_8x8_0_node_28;
    aux_level6_ram_8x8_0_dataout7_7 = aux_level6_ram_8x8_0_node_29;
    // End IC: LEVEL6_RAM_8X8
}

void commitFlipFlops() {
    // Clocks and data at the end of this tick, for the next one to compare with. //
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q_inclk = aux_level6_ram_8x8_0_bit0_0_node_5;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q_last = aux_level6_ram_8x8_0_bit0_0_mux_9;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit0_0_node_5;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit0_0_mux_10;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q_inclk = aux_level6_ram_8x8_0_bit0_0_node_5;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q_last = aux_level6_ram_8x8_0_bit0_0_mux_11;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q_inclk = aux_level6_ram_8x8_0_bit0_0_node_5;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q_last = aux_level6_ram_8x8_0_bit0_0_mux_12;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q_inclk = aux_level6_ram_8x8_0_bit0_0_node_5;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q_last = aux_level6_ram_8x8_0_bit0_0_mux_13;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q_inclk = aux_level6_ram_8x8_0_bit0_0_node_5;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q_last = aux_level6_ram_8x8_0_bit0_0_mux_14;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q_inclk = aux_level6_ram_8x8_0_bit0_0_node_5;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q_last = aux_level6_ram_8x8_0_bit0_0_mux_15;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q_inclk = aux_level6_ram_8x8_0_bit0_0_node_5;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q_last = aux_level6_ram_8x8_0_bit0_0_mux_16;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q_inclk = aux_level6_ram_8x8_0_bit1_1_node_5;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q_last = aux_level6_ram_8x8_0_bit1_1_mux_9;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit1_1_node_5;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit1_1_mux_10;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q_inclk = aux_level6_ram_8x8_0_bit1_1_node_5;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q_last = aux_level6_ram_8x8_0_bit1_1_mux_11;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q_inclk = aux_level6_ram_8x8_0_bit1_1_node_5;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q_last = aux_level6_ram_8x8_0_bit1_1_mux_12;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q_inclk = aux_level6_ram_8x8_0_bit1_1_node_5;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q_last = aux_level6_ram_8x8_0_bit1_1_mux_13;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q_inclk = aux_level6_ram_8x8_0_bit1_1_node_5;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q_last = aux_level6_ram_8x8_0_bit1_1_mux_14;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q_inclk = aux_level6_ram_8x8_0_bit1_1_node_5;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q_last = aux_level6_ram_8x8_0_bit1_1_mux_15;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q_inclk = aux_level6_ram_8x8_0_bit1_1_node_5;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q_last = aux_level6_ram_8x8_0_bit1_1_mux_16;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q_inclk = aux_level6_ram_8x8_0_bit2_2_node_5;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q_last = aux_level6_ram_8x8_0_bit2_2_mux_9;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit2_2_node_5;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit2_2_mux_10;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q_inclk = aux_level6_ram_8x8_0_bit2_2_node_5;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q_last = aux_level6_ram_8x8_0_bit2_2_mux_11;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q_inclk = aux_level6_ram_8x8_0_bit2_2_node_5;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q_last = aux_level6_ram_8x8_0_bit2_2_mux_12;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q_inclk = aux_level6_ram_8x8_0_bit2_2_node_5;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q_last = aux_level6_ram_8x8_0_bit2_2_mux_13;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q_inclk = aux_level6_ram_8x8_0_bit2_2_node_5;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q_last = aux_level6_ram_8x8_0_bit2_2_mux_14;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q_inclk = aux_level6_ram_8x8_0_bit2_2_node_5;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q_last = aux_level6_ram_8x8_0_bit2_2_mux_15;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q_inclk = aux_level6_ram_8x8_0_bit2_2_node_5;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q_last = aux_level6_ram_8x8_0_bit2_2_mux_16;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q_inclk = aux_level6_ram_8x8_0_bit3_3_node_5;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q_last = aux_level6_ram_8x8_0_bit3_3_mux_9;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit3_3_node_5;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit3_3_mux_10;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q_inclk = aux_level6_ram_8x8_0_bit3_3_node_5;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q_last = aux_level6_ram_8x8_0_bit3_3_mux_11;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q_inclk = aux_level6_ram_8x8_0_bit3_3_node_5;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q_last = aux_level6_ram_8x8_0_bit3_3_mux_12;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q_inclk = aux_level6_ram_8x8_0_bit3_3_node_5;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q_last = aux_level6_ram_8x8_0_bit3_3_mux_13;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q_inclk = aux_level6_ram_8x8_0_bit3_3_node_5;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q_last = aux_level6_ram_8x8_0_bit3_3_mux_14;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q_inclk = aux_level6_ram_8x8_0_bit3_3_node_5;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q_last = aux_level6_ram_8x8_0_bit3_3_mux_15;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q_inclk = aux_level6_ram_8x8_0_bit3_3_node_5;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q_last = aux_level6_ram_8x8_0_bit3_3_mux_16;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q_inclk = aux_level6_ram_8x8_0_bit4_4_node_5;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q_last = aux_level6_ram_8x8_0_bit4_4_mux_9;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit4_4_node_5;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit4_4_mux_10;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q_inclk = aux_level6_ram_8x8_0_bit4_4_node_5;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q_last = aux_level6_ram_8x8_0_bit4_4_mux_11;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q_inclk = aux_level6_ram_8x8_0_bit4_4_node_5;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q_last = aux_level6_ram_8x8_0_bit4_4_mux_12;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q_inclk = aux_level6_ram_8x8_0_bit4_4_node_5;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q_last = aux_level6_ram_8x8_0_bit4_4_mux_13;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q_inclk = aux_level6_ram_8x8_0_bit4_4_node_5;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q_last = aux_level6_ram_8x8_0_bit4_4_mux_14;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q_inclk = aux_level6_ram_8x8_0_bit4_4_node_5;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q_last = aux_level6_ram_8x8_0_bit4_4_mux_15;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q_inclk = aux_level6_ram_8x8_0_bit4_4_node_5;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q_last = aux_level6_ram_8x8_0_bit4_4_mux_16;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q_inclk = aux_level6_ram_8x8_0_bit5_5_node_5;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q_last = aux_level6_ram_8x8_0_bit5_5_mux_9;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit5_5_node_5;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit5_5_mux_10;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q_inclk = aux_level6_ram_8x8_0_bit5_5_node_5;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q_last = aux_level6_ram_8x8_0_bit5_5_mux_11;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q_inclk = aux_level6_ram_8x8_0_bit5_5_node_5;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q_last = aux_level6_ram_8x8_0_bit5_5_mux_12;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q_inclk = aux_level6_ram_8x8_0_bit5_5_node_5;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q_last = aux_level6_ram_8x8_0_bit5_5_mux_13;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q_inclk = aux_level6_ram_8x8_0_bit5_5_node_5;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q_last = aux_level6_ram_8x8_0_bit5_5_mux_14;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q_inclk = aux_level6_ram_8x8_0_bit5_5_node_5;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q_last = aux_level6_ram_8x8_0_bit5_5_mux_15;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q_inclk = aux_level6_ram_8x8_0_bit5_5_node_5;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q_last = aux_level6_ram_8x8_0_bit5_5_mux_16;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q_inclk = aux_level6_ram_8x8_0_bit6_6_node_5;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q_last = aux_level6_ram_8x8_0_bit6_6_mux_9;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit6_6_node_5;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit6_6_mux_10;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q_inclk = aux_level6_ram_8x8_0_bit6_6_node_5;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q_last = aux_level6_ram_8x8_0_bit6_6_mux_11;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q_inclk = aux_level6_ram_8x8_0_bit6_6_node_5;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q_last = aux_level6_ram_8x8_0_bit6_6_mux_12;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q_inclk = aux_level6_ram_8x8_0_bit6_6_node_5;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q_last = aux_level6_ram_8x8_0_bit6_6_mux_13;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q_inclk = aux_level6_ram_8x8_0_bit6_6_node_5;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q_last = aux_level6_ram_8x8_0_bit6_6_mux_14;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q_inclk = aux_level6_ram_8x8_0_bit6_6_node_5;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q_last = aux_level6_ram_8x8_0_bit6_6_mux_15;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q_inclk = aux_level6_ram_8x8_0_bit6_6_node_5;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q_last = aux_level6_ram_8x8_0_bit6_6_mux_16;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q_inclk = aux_level6_ram_8x8_0_bit7_7_node_5;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q_last = aux_level6_ram_8x8_0_bit7_7_mux_9;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit7_7_node_5;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit7_7_mux_10;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q_inclk = aux_level6_ram_8x8_0_bit7_7_node_5;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q_last = aux_level6_ram_8x8_0_bit7_7_mux_11;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q_inclk = aux_level6_ram_8x8_0_bit7_7_node_5;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q_last = aux_level6_ram_8x8_0_bit7_7_mux_12;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q_inclk = aux_level6_ram_8x8_0_bit7_7_node_5;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q_last = aux_level6_ram_8x8_0_bit7_7_mux_13;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q_inclk = aux_level6_ram_8x8_0_bit7_7_node_5;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q_last = aux_level6_ram_8x8_0_bit7_7_mux_14;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q_inclk = aux_level6_ram_8x8_0_bit7_7_node_5;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q_last = aux_level6_ram_8x8_0_bit7_7_mux_15;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q_inclk = aux_level6_ram_8x8_0_bit7_7_node_5;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q_last = aux_level6_ram_8x8_0_bit7_7_mux_16;
    // All outputs at once. //
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_0_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_1_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_17_1_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_0_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_1_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_19_1_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_0_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_1_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_20_1_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_0_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_1_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_21_1_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_0_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_1_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_22_1_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_0_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_1_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_23_1_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_0_q_next;
    aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_1_q = aux_level6_ram_8x8_0_bit0_0_d_flip_flop_24_1_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_0_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_1_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_17_1_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_0_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_1_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_19_1_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_0_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_1_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_20_1_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_0_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_1_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_21_1_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_0_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_1_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_22_1_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_0_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_1_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_23_1_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_0_q_next;
    aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_1_q = aux_level6_ram_8x8_0_bit1_1_d_flip_flop_24_1_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_0_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_1_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_17_1_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_0_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_1_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_19_1_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_0_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_1_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_20_1_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_0_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_1_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_21_1_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_0_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_1_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_22_1_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_0_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_1_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_23_1_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_0_q_next;
    aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_1_q = aux_level6_ram_8x8_0_bit2_2_d_flip_flop_24_1_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_0_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_1_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_17_1_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_0_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_1_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_19_1_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_0_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_1_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_20_1_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_0_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_1_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_21_1_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_0_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_1_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_22_1_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_0_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_1_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_23_1_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_0_q_next;
    aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_1_q = aux_level6_ram_8x8_0_bit3_3_d_flip_flop_24_1_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_0_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_1_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_17_1_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_0_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_1_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_19_1_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_0_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_1_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_20_1_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_0_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_1_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_21_1_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_0_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_1_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_22_1_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_0_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_1_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_23_1_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_0_q_next;
    aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_1_q = aux_level6_ram_8x8_0_bit4_4_d_flip_flop_24_1_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_0_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_1_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_17_1_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_0_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_1_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_19_1_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_0_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_1_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_20_1_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_0_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_1_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_21_1_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_0_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_1_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_22_1_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_0_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_1_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_23_1_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_0_q_next;
    aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_1_q = aux_level6_ram_8x8_0_bit5_5_d_flip_flop_24_1_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_0_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_1_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_17_1_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_0_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_1_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_19_1_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_0_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_1_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_20_1_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_0_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_1_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_21_1_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_0_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_1_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_22_1_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_0_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_1_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_23_1_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_0_q_next;
    aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_1_q = aux_level6_ram_8x8_0_bit6_6_d_flip_flop_24_1_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_0_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_1_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_17_1_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_0_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_1_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_19_1_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_0_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_1_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_20_1_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_0_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_1_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_21_1_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_0_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_1_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_22_1_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_0_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_1_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_23_1_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_0_q_next;
    aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_1_q = aux_level6_ram_8x8_0_bit7_7_d_flip_flop_24_1_q_next;
}

void loop() {
    // Reading input data //.
    input_switch1_val = digitalRead(input_switch1);
    input_switch2_val = digitalRead(input_switch2);
    input_switch3_val = digitalRead(input_switch3);
    input_switch4_val = digitalRead(input_switch4);
    input_switch5_val = digitalRead(input_switch5);
    input_switch6_val = digitalRead(input_switch6);
    input_switch7_val = digitalRead(input_switch7);
    input_switch8_val = digitalRead(input_switch8);
    input_switch9_val = digitalRead(input_switch9);
    input_switch10_val = digitalRead(input_switch10);
    input_switch11_val = digitalRead(input_switch11);
    input_switch12_val = digitalRead(input_switch12);
    input_switch13_val = digitalRead(input_switch13);
    input_switch14_val = digitalRead(input_switch14);

    // Updating clocks. //

    g_sample = true;
    for (int s = 0; s < 10; s++) { computeLogic(); }
    commitFlipFlops();
    g_sample = false;
    for (int s = 0; s < 10; s++) { computeLogic(); }

    // Writing output data. //
    digitalWrite(led1_1, aux_level6_ram_8x8_0_dataout0);
    digitalWrite(led2_1, aux_level6_ram_8x8_0_dataout1_1);
    digitalWrite(led3_1, aux_level6_ram_8x8_0_dataout2_2);
    digitalWrite(led4_1, aux_level6_ram_8x8_0_dataout3_3);
    digitalWrite(led5_1, aux_level6_ram_8x8_0_dataout4_4);
    digitalWrite(led6_1, aux_level6_ram_8x8_0_dataout5_5);
    digitalWrite(led7_1, aux_level6_ram_8x8_0_dataout6_6);
    digitalWrite(led8_1, aux_level6_ram_8x8_0_dataout7_7);
}
