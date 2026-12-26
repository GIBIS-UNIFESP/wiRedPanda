// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino Mega 2560
// Pin Usage: 19/68 pins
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

/* ========= Outputs ========== */
const int led1_1 = A11;
const int led2_1 = A12;
const int led3_1 = A13;
const int led4_1 = A14;
const int led5_1 = A15;
const int led6_1 = 2;
const int led7_1 = 3;
const int led8_1 = 4;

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
// IC: LEVEL6_REGISTER_8BIT
bool aux_level6_register_8bit_0_q0 = LOW;
bool aux_level6_register_8bit_0_q1_1 = LOW;
bool aux_level6_register_8bit_0_q2_2 = LOW;
bool aux_level6_register_8bit_0_q3_3 = LOW;
bool aux_level6_register_8bit_0_q4_4 = LOW;
bool aux_level6_register_8bit_0_q5_5 = LOW;
bool aux_level6_register_8bit_0_q6_6 = LOW;
bool aux_level6_register_8bit_0_q7_7 = LOW;
bool aux_level6_register_8bit_0_node_0 = LOW;
bool aux_level6_register_8bit_0_node_1 = LOW;
bool aux_level6_register_8bit_0_node_2 = LOW;
bool aux_level6_register_8bit_0_node_3 = LOW;
bool aux_level6_register_8bit_0_node_4 = LOW;
bool aux_level6_register_8bit_0_node_5 = LOW;
bool aux_level6_register_8bit_0_node_6 = LOW;
bool aux_level6_register_8bit_0_node_7 = LOW;
bool aux_level6_register_8bit_0_node_8 = LOW;
bool aux_level6_register_8bit_0_node_9 = LOW;
bool aux_level6_register_8bit_0_node_10 = LOW;
// IC: BIT 0
bool aux_level6_register_8bit_0_bit_0_11_q = LOW;
bool aux_level6_register_8bit_0_bit_0_11_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_0 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_1 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_2 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_3 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_mux_4 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q = LOW;
bool aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q_next = LOW;
bool aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_1_q = HIGH;
bool aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_1_q_next = HIGH;
bool aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q_last = LOW;
bool aux_level6_register_8bit_0_bit_0_11_not_6 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_7 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_8 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_9 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_10 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_11 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_12 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_13 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_14 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_15 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_16 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_17 = LOW;
bool aux_level6_register_8bit_0_bit_0_11_node_18 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_0_11_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_0_11_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_0_11_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_0_11_3 = LOW;
// End IC: BIT 0
// IC: BIT 1
bool aux_level6_register_8bit_0_bit_1_12_q = LOW;
bool aux_level6_register_8bit_0_bit_1_12_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_0 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_1 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_2 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_3 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_mux_4 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q = LOW;
bool aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q_next = LOW;
bool aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_1_q = HIGH;
bool aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_1_q_next = HIGH;
bool aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q_last = LOW;
bool aux_level6_register_8bit_0_bit_1_12_not_6 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_7 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_8 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_9 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_10 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_11 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_12 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_13 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_14 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_15 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_16 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_17 = LOW;
bool aux_level6_register_8bit_0_bit_1_12_node_18 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_1_12_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_1_12_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_1_12_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_1_12_3 = LOW;
// End IC: BIT 1
// IC: BIT 2
bool aux_level6_register_8bit_0_bit_2_13_q = LOW;
bool aux_level6_register_8bit_0_bit_2_13_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_0 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_1 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_2 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_3 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_mux_4 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q = LOW;
bool aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q_next = LOW;
bool aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_1_q = HIGH;
bool aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_1_q_next = HIGH;
bool aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q_last = LOW;
bool aux_level6_register_8bit_0_bit_2_13_not_6 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_7 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_8 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_9 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_10 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_11 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_12 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_13 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_14 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_15 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_16 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_17 = LOW;
bool aux_level6_register_8bit_0_bit_2_13_node_18 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_2_13_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_2_13_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_2_13_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_2_13_3 = LOW;
// End IC: BIT 2
// IC: BIT 3
bool aux_level6_register_8bit_0_bit_3_14_q = LOW;
bool aux_level6_register_8bit_0_bit_3_14_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_0 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_1 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_2 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_3 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_mux_4 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q = LOW;
bool aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q_next = LOW;
bool aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_1_q = HIGH;
bool aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_1_q_next = HIGH;
bool aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q_last = LOW;
bool aux_level6_register_8bit_0_bit_3_14_not_6 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_7 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_8 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_9 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_10 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_11 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_12 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_13 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_14 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_15 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_16 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_17 = LOW;
bool aux_level6_register_8bit_0_bit_3_14_node_18 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_3_14_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_3_14_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_3_14_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_3_14_3 = LOW;
// End IC: BIT 3
// IC: BIT 4
bool aux_level6_register_8bit_0_bit_4_15_q = LOW;
bool aux_level6_register_8bit_0_bit_4_15_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_0 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_1 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_2 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_3 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_mux_4 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q = LOW;
bool aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q_next = LOW;
bool aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_1_q = HIGH;
bool aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_1_q_next = HIGH;
bool aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q_last = LOW;
bool aux_level6_register_8bit_0_bit_4_15_not_6 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_7 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_8 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_9 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_10 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_11 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_12 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_13 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_14 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_15 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_16 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_17 = LOW;
bool aux_level6_register_8bit_0_bit_4_15_node_18 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_4_15_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_4_15_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_4_15_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_4_15_3 = LOW;
// End IC: BIT 4
// IC: BIT 5
bool aux_level6_register_8bit_0_bit_5_16_q = LOW;
bool aux_level6_register_8bit_0_bit_5_16_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_0 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_1 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_2 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_3 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_mux_4 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q = LOW;
bool aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q_next = LOW;
bool aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_1_q = HIGH;
bool aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_1_q_next = HIGH;
bool aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q_last = LOW;
bool aux_level6_register_8bit_0_bit_5_16_not_6 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_7 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_8 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_9 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_10 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_11 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_12 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_13 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_14 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_15 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_16 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_17 = LOW;
bool aux_level6_register_8bit_0_bit_5_16_node_18 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_5_16_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_5_16_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_5_16_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_5_16_3 = LOW;
// End IC: BIT 5
// IC: BIT 6
bool aux_level6_register_8bit_0_bit_6_17_q = LOW;
bool aux_level6_register_8bit_0_bit_6_17_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_0 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_1 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_2 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_3 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_mux_4 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q = LOW;
bool aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q_next = LOW;
bool aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_1_q = HIGH;
bool aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_1_q_next = HIGH;
bool aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q_last = LOW;
bool aux_level6_register_8bit_0_bit_6_17_not_6 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_7 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_8 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_9 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_10 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_11 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_12 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_13 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_14 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_15 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_16 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_17 = LOW;
bool aux_level6_register_8bit_0_bit_6_17_node_18 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_6_17_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_6_17_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_6_17_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_6_17_3 = LOW;
// End IC: BIT 6
// IC: BIT 7
bool aux_level6_register_8bit_0_bit_7_18_q = LOW;
bool aux_level6_register_8bit_0_bit_7_18_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_0 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_1 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_2 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_3 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_mux_4 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q = LOW;
bool aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q_next = LOW;
bool aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_1_q = HIGH;
bool aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_1_q_next = HIGH;
bool aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q_last = LOW;
bool aux_level6_register_8bit_0_bit_7_18_not_6 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_7 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_8 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_9 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_10 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_11 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_12 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_13 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_14 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_15 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_16 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_17 = LOW;
bool aux_level6_register_8bit_0_bit_7_18_node_18 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_7_18_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_7_18_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_7_18_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_bit_7_18_3 = LOW;
// End IC: BIT 7
bool aux_level6_register_8bit_0_node_19 = LOW;
bool aux_level6_register_8bit_0_node_20 = LOW;
bool aux_level6_register_8bit_0_node_21 = LOW;
bool aux_level6_register_8bit_0_node_22 = LOW;
bool aux_level6_register_8bit_0_node_23 = LOW;
bool aux_level6_register_8bit_0_node_24 = LOW;
bool aux_level6_register_8bit_0_node_25 = LOW;
bool aux_level6_register_8bit_0_node_26 = LOW;
bool aux_level6_register_8bit_0_node_27 = LOW;
bool aux_level6_register_8bit_0_node_28 = LOW;
bool aux_level6_register_8bit_0_node_29 = LOW;
bool aux_level6_register_8bit_0_node_30 = LOW;
bool aux_level6_register_8bit_0_node_31 = LOW;
bool aux_level6_register_8bit_0_node_32 = LOW;
bool aux_level6_register_8bit_0_node_33 = LOW;
bool aux_level6_register_8bit_0_node_34 = LOW;
bool aux_level6_register_8bit_0_node_35 = LOW;
bool aux_level6_register_8bit_0_node_36 = LOW;
bool aux_level6_register_8bit_0_node_37 = LOW;
bool aux_level6_register_8bit_0_node_38 = LOW;
bool aux_level6_register_8bit_0_node_39 = LOW;
bool aux_level6_register_8bit_0_node_40 = LOW;
bool aux_level6_register_8bit_0_node_41 = LOW;
bool aux_level6_register_8bit_0_node_42 = LOW;
bool aux_level6_register_8bit_0_node_43 = LOW;
bool aux_level6_register_8bit_0_node_44 = LOW;
bool aux_level6_register_8bit_0_node_45 = LOW;
bool aux_level6_register_8bit_0_node_46 = LOW;
bool aux_level6_register_8bit_0_node_47 = LOW;
bool aux_level6_register_8bit_0_node_48 = LOW;
bool aux_level6_register_8bit_0_node_49 = LOW;
bool aux_level6_register_8bit_0_node_50 = LOW;
bool aux_level6_register_8bit_0_node_51 = LOW;
bool aux_level6_register_8bit_0_node_52 = LOW;
bool aux_level6_register_8bit_0_node_53 = LOW;
bool aux_level6_register_8bit_0_node_54 = LOW;
bool aux_level6_register_8bit_0_node_55 = LOW;
bool aux_level6_register_8bit_0_node_56 = LOW;
bool aux_level6_register_8bit_0_node_57 = LOW;
bool aux_level6_register_8bit_0_node_58 = LOW;
bool aux_level6_register_8bit_0_node_59 = LOW;
bool aux_level6_register_8bit_0_node_60 = LOW;
bool aux_level6_register_8bit_0_node_61 = LOW;
bool aux_level6_register_8bit_0_node_62 = LOW;
bool aux_level6_register_8bit_0_node_63 = LOW;
bool aux_level6_register_8bit_0_node_64 = LOW;
bool aux_level6_register_8bit_0_node_65 = LOW;
bool aux_level6_register_8bit_0_node_66 = LOW;
bool aux_level6_register_8bit_0_node_67 = LOW;
bool aux_level6_register_8bit_0_node_68 = LOW;
bool aux_level6_register_8bit_0_node_69 = LOW;
bool aux_ic_input_level6_register_8bit_0_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_3 = LOW;
bool aux_ic_input_level6_register_8bit_0_4 = LOW;
bool aux_ic_input_level6_register_8bit_0_5 = LOW;
bool aux_ic_input_level6_register_8bit_0_6 = LOW;
bool aux_ic_input_level6_register_8bit_0_7 = LOW;
bool aux_ic_input_level6_register_8bit_0_8 = LOW;
bool aux_ic_input_level6_register_8bit_0_9 = LOW;
bool aux_ic_input_level6_register_8bit_0_10 = LOW;
// End IC: LEVEL6_REGISTER_8BIT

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
    // IC: LEVEL6_REGISTER_8BIT
    aux_ic_input_level6_register_8bit_0_0 = input_switch1_val;
    aux_ic_input_level6_register_8bit_0_1 = input_switch2_val;
    aux_ic_input_level6_register_8bit_0_2 = input_switch3_val;
    aux_ic_input_level6_register_8bit_0_3 = input_switch4_val;
    aux_ic_input_level6_register_8bit_0_4 = input_switch5_val;
    aux_ic_input_level6_register_8bit_0_5 = input_switch6_val;
    aux_ic_input_level6_register_8bit_0_6 = input_switch7_val;
    aux_ic_input_level6_register_8bit_0_7 = input_switch8_val;
    aux_ic_input_level6_register_8bit_0_8 = input_switch9_val;
    aux_ic_input_level6_register_8bit_0_9 = input_switch10_val;
    aux_ic_input_level6_register_8bit_0_10 = input_switch11_val;
    aux_level6_register_8bit_0_node_8 = aux_ic_input_level6_register_8bit_0_8;
    aux_level6_register_8bit_0_node_9 = aux_ic_input_level6_register_8bit_0_9;
    aux_level6_register_8bit_0_node_10 = aux_ic_input_level6_register_8bit_0_10;
    aux_level6_register_8bit_0_node_0 = aux_ic_input_level6_register_8bit_0_0;
    aux_level6_register_8bit_0_node_1 = aux_ic_input_level6_register_8bit_0_1;
    aux_level6_register_8bit_0_node_2 = aux_ic_input_level6_register_8bit_0_2;
    aux_level6_register_8bit_0_node_3 = aux_ic_input_level6_register_8bit_0_3;
    aux_level6_register_8bit_0_node_4 = aux_ic_input_level6_register_8bit_0_4;
    aux_level6_register_8bit_0_node_5 = aux_ic_input_level6_register_8bit_0_5;
    aux_level6_register_8bit_0_node_6 = aux_ic_input_level6_register_8bit_0_6;
    aux_level6_register_8bit_0_node_7 = aux_ic_input_level6_register_8bit_0_7;
    aux_level6_register_8bit_0_node_35 = aux_level6_register_8bit_0_node_8;
    aux_level6_register_8bit_0_node_44 = aux_level6_register_8bit_0_node_9;
    aux_level6_register_8bit_0_node_53 = aux_level6_register_8bit_0_node_10;
    aux_level6_register_8bit_0_node_36 = aux_level6_register_8bit_0_node_35;
    aux_level6_register_8bit_0_node_45 = aux_level6_register_8bit_0_node_44;
    aux_level6_register_8bit_0_node_54 = aux_level6_register_8bit_0_node_53;
    aux_level6_register_8bit_0_node_37 = aux_level6_register_8bit_0_node_36;
    aux_level6_register_8bit_0_node_46 = aux_level6_register_8bit_0_node_45;
    aux_level6_register_8bit_0_node_55 = aux_level6_register_8bit_0_node_54;
    aux_level6_register_8bit_0_node_38 = aux_level6_register_8bit_0_node_37;
    aux_level6_register_8bit_0_node_47 = aux_level6_register_8bit_0_node_46;
    aux_level6_register_8bit_0_node_56 = aux_level6_register_8bit_0_node_55;
    aux_level6_register_8bit_0_node_39 = aux_level6_register_8bit_0_node_38;
    aux_level6_register_8bit_0_node_48 = aux_level6_register_8bit_0_node_47;
    aux_level6_register_8bit_0_node_57 = aux_level6_register_8bit_0_node_56;
    aux_level6_register_8bit_0_node_40 = aux_level6_register_8bit_0_node_39;
    aux_level6_register_8bit_0_node_49 = aux_level6_register_8bit_0_node_48;
    aux_level6_register_8bit_0_node_58 = aux_level6_register_8bit_0_node_57;
    aux_level6_register_8bit_0_node_41 = aux_level6_register_8bit_0_node_40;
    aux_level6_register_8bit_0_node_50 = aux_level6_register_8bit_0_node_49;
    aux_level6_register_8bit_0_node_59 = aux_level6_register_8bit_0_node_58;
    aux_level6_register_8bit_0_node_19 = aux_level6_register_8bit_0_node_0;
    aux_level6_register_8bit_0_node_21 = aux_level6_register_8bit_0_node_1;
    aux_level6_register_8bit_0_node_23 = aux_level6_register_8bit_0_node_2;
    aux_level6_register_8bit_0_node_25 = aux_level6_register_8bit_0_node_3;
    aux_level6_register_8bit_0_node_27 = aux_level6_register_8bit_0_node_4;
    aux_level6_register_8bit_0_node_29 = aux_level6_register_8bit_0_node_5;
    aux_level6_register_8bit_0_node_31 = aux_level6_register_8bit_0_node_6;
    aux_level6_register_8bit_0_node_33 = aux_level6_register_8bit_0_node_7;
    aux_level6_register_8bit_0_node_42 = aux_level6_register_8bit_0_node_41;
    aux_level6_register_8bit_0_node_51 = aux_level6_register_8bit_0_node_50;
    aux_level6_register_8bit_0_node_60 = aux_level6_register_8bit_0_node_59;
    aux_level6_register_8bit_0_node_20 = aux_level6_register_8bit_0_node_19;
    aux_level6_register_8bit_0_node_22 = aux_level6_register_8bit_0_node_21;
    aux_level6_register_8bit_0_node_24 = aux_level6_register_8bit_0_node_23;
    aux_level6_register_8bit_0_node_26 = aux_level6_register_8bit_0_node_25;
    aux_level6_register_8bit_0_node_28 = aux_level6_register_8bit_0_node_27;
    aux_level6_register_8bit_0_node_30 = aux_level6_register_8bit_0_node_29;
    aux_level6_register_8bit_0_node_32 = aux_level6_register_8bit_0_node_31;
    aux_level6_register_8bit_0_node_34 = aux_level6_register_8bit_0_node_33;
    aux_level6_register_8bit_0_node_43 = aux_level6_register_8bit_0_node_42;
    aux_level6_register_8bit_0_node_52 = aux_level6_register_8bit_0_node_51;
    aux_level6_register_8bit_0_node_61 = aux_level6_register_8bit_0_node_60;
    // IC: BIT 0
    aux_ic_input_level6_register_8bit_0_bit_0_11_0 = aux_level6_register_8bit_0_node_20;
    aux_ic_input_level6_register_8bit_0_bit_0_11_1 = aux_level6_register_8bit_0_node_43;
    aux_ic_input_level6_register_8bit_0_bit_0_11_2 = aux_level6_register_8bit_0_node_52;
    aux_ic_input_level6_register_8bit_0_bit_0_11_3 = aux_level6_register_8bit_0_node_61;
    aux_level6_register_8bit_0_bit_0_11_node_1 = aux_ic_input_level6_register_8bit_0_bit_0_11_1;
    aux_level6_register_8bit_0_bit_0_11_node_2 = aux_ic_input_level6_register_8bit_0_bit_0_11_2;
    aux_level6_register_8bit_0_bit_0_11_node_3 = aux_ic_input_level6_register_8bit_0_bit_0_11_3;
    aux_level6_register_8bit_0_bit_0_11_node_0 = aux_ic_input_level6_register_8bit_0_bit_0_11_0;
    aux_level6_register_8bit_0_bit_0_11_not_6 = !aux_level6_register_8bit_0_bit_0_11_node_3;
    aux_level6_register_8bit_0_bit_0_11_node_7 = aux_level6_register_8bit_0_bit_0_11_node_2;
    aux_level6_register_8bit_0_bit_0_11_node_8 = aux_level6_register_8bit_0_bit_0_11_node_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_bit_0_11_node_7) == 0) {
        aux_level6_register_8bit_0_bit_0_11_mux_4 = aux_level6_register_8bit_0_bit_0_11_node_15;
    } else if ((aux_level6_register_8bit_0_bit_0_11_node_7) == 1) {
        aux_level6_register_8bit_0_bit_0_11_mux_4 = aux_level6_register_8bit_0_bit_0_11_node_0;
    } else {
        aux_level6_register_8bit_0_bit_0_11_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_bit_0_11_node_9 = aux_level6_register_8bit_0_bit_0_11_node_8;
    aux_level6_register_8bit_0_bit_0_11_node_10 = aux_level6_register_8bit_0_bit_0_11_not_6;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_1_q_next = aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_1_q;
    if (aux_level6_register_8bit_0_bit_0_11_node_9 && !aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q_inclk) { 
        aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q_last;
        aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_bit_0_11_node_10) { 
        aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_0_11_node_10; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_bit_0_11_node_11 = aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_0_11_node_13 = aux_level6_register_8bit_0_bit_0_11_node_11;
    aux_level6_register_8bit_0_bit_0_11_node_17 = aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_1_q;
    aux_level6_register_8bit_0_bit_0_11_node_14 = aux_level6_register_8bit_0_bit_0_11_node_13;
    aux_level6_register_8bit_0_bit_0_11_node_18 = aux_level6_register_8bit_0_bit_0_11_node_17;
    aux_level6_register_8bit_0_bit_0_11_node_12 = aux_level6_register_8bit_0_bit_0_11_node_11;
    aux_level6_register_8bit_0_bit_0_11_node_15 = aux_level6_register_8bit_0_bit_0_11_node_14;
    aux_level6_register_8bit_0_bit_0_11_node_16 = aux_level6_register_8bit_0_bit_0_11_node_18;
    aux_level6_register_8bit_0_bit_0_11_q = aux_level6_register_8bit_0_bit_0_11_node_12;
    aux_level6_register_8bit_0_bit_0_11_q_bar_1 = aux_level6_register_8bit_0_bit_0_11_node_16;
    // End IC: BIT 0
    // IC: BIT 1
    aux_ic_input_level6_register_8bit_0_bit_1_12_0 = aux_level6_register_8bit_0_node_22;
    aux_ic_input_level6_register_8bit_0_bit_1_12_1 = aux_level6_register_8bit_0_node_42;
    aux_ic_input_level6_register_8bit_0_bit_1_12_2 = aux_level6_register_8bit_0_node_51;
    aux_ic_input_level6_register_8bit_0_bit_1_12_3 = aux_level6_register_8bit_0_node_60;
    aux_level6_register_8bit_0_bit_1_12_node_1 = aux_ic_input_level6_register_8bit_0_bit_1_12_1;
    aux_level6_register_8bit_0_bit_1_12_node_2 = aux_ic_input_level6_register_8bit_0_bit_1_12_2;
    aux_level6_register_8bit_0_bit_1_12_node_3 = aux_ic_input_level6_register_8bit_0_bit_1_12_3;
    aux_level6_register_8bit_0_bit_1_12_node_0 = aux_ic_input_level6_register_8bit_0_bit_1_12_0;
    aux_level6_register_8bit_0_bit_1_12_not_6 = !aux_level6_register_8bit_0_bit_1_12_node_3;
    aux_level6_register_8bit_0_bit_1_12_node_7 = aux_level6_register_8bit_0_bit_1_12_node_2;
    aux_level6_register_8bit_0_bit_1_12_node_8 = aux_level6_register_8bit_0_bit_1_12_node_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_bit_1_12_node_7) == 0) {
        aux_level6_register_8bit_0_bit_1_12_mux_4 = aux_level6_register_8bit_0_bit_1_12_node_15;
    } else if ((aux_level6_register_8bit_0_bit_1_12_node_7) == 1) {
        aux_level6_register_8bit_0_bit_1_12_mux_4 = aux_level6_register_8bit_0_bit_1_12_node_0;
    } else {
        aux_level6_register_8bit_0_bit_1_12_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_bit_1_12_node_9 = aux_level6_register_8bit_0_bit_1_12_node_8;
    aux_level6_register_8bit_0_bit_1_12_node_10 = aux_level6_register_8bit_0_bit_1_12_not_6;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_1_q_next = aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_1_q;
    if (aux_level6_register_8bit_0_bit_1_12_node_9 && !aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q_inclk) { 
        aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q_last;
        aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_bit_1_12_node_10) { 
        aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_1_12_node_10; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_bit_1_12_node_11 = aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_1_12_node_13 = aux_level6_register_8bit_0_bit_1_12_node_11;
    aux_level6_register_8bit_0_bit_1_12_node_17 = aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_1_q;
    aux_level6_register_8bit_0_bit_1_12_node_14 = aux_level6_register_8bit_0_bit_1_12_node_13;
    aux_level6_register_8bit_0_bit_1_12_node_18 = aux_level6_register_8bit_0_bit_1_12_node_17;
    aux_level6_register_8bit_0_bit_1_12_node_12 = aux_level6_register_8bit_0_bit_1_12_node_11;
    aux_level6_register_8bit_0_bit_1_12_node_15 = aux_level6_register_8bit_0_bit_1_12_node_14;
    aux_level6_register_8bit_0_bit_1_12_node_16 = aux_level6_register_8bit_0_bit_1_12_node_18;
    aux_level6_register_8bit_0_bit_1_12_q = aux_level6_register_8bit_0_bit_1_12_node_12;
    aux_level6_register_8bit_0_bit_1_12_q_bar_1 = aux_level6_register_8bit_0_bit_1_12_node_16;
    // End IC: BIT 1
    // IC: BIT 2
    aux_ic_input_level6_register_8bit_0_bit_2_13_0 = aux_level6_register_8bit_0_node_24;
    aux_ic_input_level6_register_8bit_0_bit_2_13_1 = aux_level6_register_8bit_0_node_41;
    aux_ic_input_level6_register_8bit_0_bit_2_13_2 = aux_level6_register_8bit_0_node_50;
    aux_ic_input_level6_register_8bit_0_bit_2_13_3 = aux_level6_register_8bit_0_node_59;
    aux_level6_register_8bit_0_bit_2_13_node_1 = aux_ic_input_level6_register_8bit_0_bit_2_13_1;
    aux_level6_register_8bit_0_bit_2_13_node_2 = aux_ic_input_level6_register_8bit_0_bit_2_13_2;
    aux_level6_register_8bit_0_bit_2_13_node_3 = aux_ic_input_level6_register_8bit_0_bit_2_13_3;
    aux_level6_register_8bit_0_bit_2_13_node_0 = aux_ic_input_level6_register_8bit_0_bit_2_13_0;
    aux_level6_register_8bit_0_bit_2_13_not_6 = !aux_level6_register_8bit_0_bit_2_13_node_3;
    aux_level6_register_8bit_0_bit_2_13_node_7 = aux_level6_register_8bit_0_bit_2_13_node_2;
    aux_level6_register_8bit_0_bit_2_13_node_8 = aux_level6_register_8bit_0_bit_2_13_node_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_bit_2_13_node_7) == 0) {
        aux_level6_register_8bit_0_bit_2_13_mux_4 = aux_level6_register_8bit_0_bit_2_13_node_15;
    } else if ((aux_level6_register_8bit_0_bit_2_13_node_7) == 1) {
        aux_level6_register_8bit_0_bit_2_13_mux_4 = aux_level6_register_8bit_0_bit_2_13_node_0;
    } else {
        aux_level6_register_8bit_0_bit_2_13_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_bit_2_13_node_9 = aux_level6_register_8bit_0_bit_2_13_node_8;
    aux_level6_register_8bit_0_bit_2_13_node_10 = aux_level6_register_8bit_0_bit_2_13_not_6;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_1_q_next = aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_1_q;
    if (aux_level6_register_8bit_0_bit_2_13_node_9 && !aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q_inclk) { 
        aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q_last;
        aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_bit_2_13_node_10) { 
        aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_2_13_node_10; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_bit_2_13_node_11 = aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_2_13_node_13 = aux_level6_register_8bit_0_bit_2_13_node_11;
    aux_level6_register_8bit_0_bit_2_13_node_17 = aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_1_q;
    aux_level6_register_8bit_0_bit_2_13_node_14 = aux_level6_register_8bit_0_bit_2_13_node_13;
    aux_level6_register_8bit_0_bit_2_13_node_18 = aux_level6_register_8bit_0_bit_2_13_node_17;
    aux_level6_register_8bit_0_bit_2_13_node_12 = aux_level6_register_8bit_0_bit_2_13_node_11;
    aux_level6_register_8bit_0_bit_2_13_node_15 = aux_level6_register_8bit_0_bit_2_13_node_14;
    aux_level6_register_8bit_0_bit_2_13_node_16 = aux_level6_register_8bit_0_bit_2_13_node_18;
    aux_level6_register_8bit_0_bit_2_13_q = aux_level6_register_8bit_0_bit_2_13_node_12;
    aux_level6_register_8bit_0_bit_2_13_q_bar_1 = aux_level6_register_8bit_0_bit_2_13_node_16;
    // End IC: BIT 2
    // IC: BIT 3
    aux_ic_input_level6_register_8bit_0_bit_3_14_0 = aux_level6_register_8bit_0_node_26;
    aux_ic_input_level6_register_8bit_0_bit_3_14_1 = aux_level6_register_8bit_0_node_40;
    aux_ic_input_level6_register_8bit_0_bit_3_14_2 = aux_level6_register_8bit_0_node_49;
    aux_ic_input_level6_register_8bit_0_bit_3_14_3 = aux_level6_register_8bit_0_node_58;
    aux_level6_register_8bit_0_bit_3_14_node_1 = aux_ic_input_level6_register_8bit_0_bit_3_14_1;
    aux_level6_register_8bit_0_bit_3_14_node_2 = aux_ic_input_level6_register_8bit_0_bit_3_14_2;
    aux_level6_register_8bit_0_bit_3_14_node_3 = aux_ic_input_level6_register_8bit_0_bit_3_14_3;
    aux_level6_register_8bit_0_bit_3_14_node_0 = aux_ic_input_level6_register_8bit_0_bit_3_14_0;
    aux_level6_register_8bit_0_bit_3_14_not_6 = !aux_level6_register_8bit_0_bit_3_14_node_3;
    aux_level6_register_8bit_0_bit_3_14_node_7 = aux_level6_register_8bit_0_bit_3_14_node_2;
    aux_level6_register_8bit_0_bit_3_14_node_8 = aux_level6_register_8bit_0_bit_3_14_node_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_bit_3_14_node_7) == 0) {
        aux_level6_register_8bit_0_bit_3_14_mux_4 = aux_level6_register_8bit_0_bit_3_14_node_15;
    } else if ((aux_level6_register_8bit_0_bit_3_14_node_7) == 1) {
        aux_level6_register_8bit_0_bit_3_14_mux_4 = aux_level6_register_8bit_0_bit_3_14_node_0;
    } else {
        aux_level6_register_8bit_0_bit_3_14_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_bit_3_14_node_9 = aux_level6_register_8bit_0_bit_3_14_node_8;
    aux_level6_register_8bit_0_bit_3_14_node_10 = aux_level6_register_8bit_0_bit_3_14_not_6;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_1_q_next = aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_1_q;
    if (aux_level6_register_8bit_0_bit_3_14_node_9 && !aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q_inclk) { 
        aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q_last;
        aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_bit_3_14_node_10) { 
        aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_3_14_node_10; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_bit_3_14_node_11 = aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_3_14_node_13 = aux_level6_register_8bit_0_bit_3_14_node_11;
    aux_level6_register_8bit_0_bit_3_14_node_17 = aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_1_q;
    aux_level6_register_8bit_0_bit_3_14_node_14 = aux_level6_register_8bit_0_bit_3_14_node_13;
    aux_level6_register_8bit_0_bit_3_14_node_18 = aux_level6_register_8bit_0_bit_3_14_node_17;
    aux_level6_register_8bit_0_bit_3_14_node_12 = aux_level6_register_8bit_0_bit_3_14_node_11;
    aux_level6_register_8bit_0_bit_3_14_node_15 = aux_level6_register_8bit_0_bit_3_14_node_14;
    aux_level6_register_8bit_0_bit_3_14_node_16 = aux_level6_register_8bit_0_bit_3_14_node_18;
    aux_level6_register_8bit_0_bit_3_14_q = aux_level6_register_8bit_0_bit_3_14_node_12;
    aux_level6_register_8bit_0_bit_3_14_q_bar_1 = aux_level6_register_8bit_0_bit_3_14_node_16;
    // End IC: BIT 3
    // IC: BIT 4
    aux_ic_input_level6_register_8bit_0_bit_4_15_0 = aux_level6_register_8bit_0_node_28;
    aux_ic_input_level6_register_8bit_0_bit_4_15_1 = aux_level6_register_8bit_0_node_39;
    aux_ic_input_level6_register_8bit_0_bit_4_15_2 = aux_level6_register_8bit_0_node_48;
    aux_ic_input_level6_register_8bit_0_bit_4_15_3 = aux_level6_register_8bit_0_node_57;
    aux_level6_register_8bit_0_bit_4_15_node_1 = aux_ic_input_level6_register_8bit_0_bit_4_15_1;
    aux_level6_register_8bit_0_bit_4_15_node_2 = aux_ic_input_level6_register_8bit_0_bit_4_15_2;
    aux_level6_register_8bit_0_bit_4_15_node_3 = aux_ic_input_level6_register_8bit_0_bit_4_15_3;
    aux_level6_register_8bit_0_bit_4_15_node_0 = aux_ic_input_level6_register_8bit_0_bit_4_15_0;
    aux_level6_register_8bit_0_bit_4_15_not_6 = !aux_level6_register_8bit_0_bit_4_15_node_3;
    aux_level6_register_8bit_0_bit_4_15_node_7 = aux_level6_register_8bit_0_bit_4_15_node_2;
    aux_level6_register_8bit_0_bit_4_15_node_8 = aux_level6_register_8bit_0_bit_4_15_node_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_bit_4_15_node_7) == 0) {
        aux_level6_register_8bit_0_bit_4_15_mux_4 = aux_level6_register_8bit_0_bit_4_15_node_15;
    } else if ((aux_level6_register_8bit_0_bit_4_15_node_7) == 1) {
        aux_level6_register_8bit_0_bit_4_15_mux_4 = aux_level6_register_8bit_0_bit_4_15_node_0;
    } else {
        aux_level6_register_8bit_0_bit_4_15_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_bit_4_15_node_9 = aux_level6_register_8bit_0_bit_4_15_node_8;
    aux_level6_register_8bit_0_bit_4_15_node_10 = aux_level6_register_8bit_0_bit_4_15_not_6;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_1_q_next = aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_1_q;
    if (aux_level6_register_8bit_0_bit_4_15_node_9 && !aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q_inclk) { 
        aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q_last;
        aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_bit_4_15_node_10) { 
        aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_4_15_node_10; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_bit_4_15_node_11 = aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_4_15_node_13 = aux_level6_register_8bit_0_bit_4_15_node_11;
    aux_level6_register_8bit_0_bit_4_15_node_17 = aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_1_q;
    aux_level6_register_8bit_0_bit_4_15_node_14 = aux_level6_register_8bit_0_bit_4_15_node_13;
    aux_level6_register_8bit_0_bit_4_15_node_18 = aux_level6_register_8bit_0_bit_4_15_node_17;
    aux_level6_register_8bit_0_bit_4_15_node_12 = aux_level6_register_8bit_0_bit_4_15_node_11;
    aux_level6_register_8bit_0_bit_4_15_node_15 = aux_level6_register_8bit_0_bit_4_15_node_14;
    aux_level6_register_8bit_0_bit_4_15_node_16 = aux_level6_register_8bit_0_bit_4_15_node_18;
    aux_level6_register_8bit_0_bit_4_15_q = aux_level6_register_8bit_0_bit_4_15_node_12;
    aux_level6_register_8bit_0_bit_4_15_q_bar_1 = aux_level6_register_8bit_0_bit_4_15_node_16;
    // End IC: BIT 4
    // IC: BIT 5
    aux_ic_input_level6_register_8bit_0_bit_5_16_0 = aux_level6_register_8bit_0_node_30;
    aux_ic_input_level6_register_8bit_0_bit_5_16_1 = aux_level6_register_8bit_0_node_38;
    aux_ic_input_level6_register_8bit_0_bit_5_16_2 = aux_level6_register_8bit_0_node_47;
    aux_ic_input_level6_register_8bit_0_bit_5_16_3 = aux_level6_register_8bit_0_node_56;
    aux_level6_register_8bit_0_bit_5_16_node_1 = aux_ic_input_level6_register_8bit_0_bit_5_16_1;
    aux_level6_register_8bit_0_bit_5_16_node_2 = aux_ic_input_level6_register_8bit_0_bit_5_16_2;
    aux_level6_register_8bit_0_bit_5_16_node_3 = aux_ic_input_level6_register_8bit_0_bit_5_16_3;
    aux_level6_register_8bit_0_bit_5_16_node_0 = aux_ic_input_level6_register_8bit_0_bit_5_16_0;
    aux_level6_register_8bit_0_bit_5_16_not_6 = !aux_level6_register_8bit_0_bit_5_16_node_3;
    aux_level6_register_8bit_0_bit_5_16_node_7 = aux_level6_register_8bit_0_bit_5_16_node_2;
    aux_level6_register_8bit_0_bit_5_16_node_8 = aux_level6_register_8bit_0_bit_5_16_node_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_bit_5_16_node_7) == 0) {
        aux_level6_register_8bit_0_bit_5_16_mux_4 = aux_level6_register_8bit_0_bit_5_16_node_15;
    } else if ((aux_level6_register_8bit_0_bit_5_16_node_7) == 1) {
        aux_level6_register_8bit_0_bit_5_16_mux_4 = aux_level6_register_8bit_0_bit_5_16_node_0;
    } else {
        aux_level6_register_8bit_0_bit_5_16_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_bit_5_16_node_9 = aux_level6_register_8bit_0_bit_5_16_node_8;
    aux_level6_register_8bit_0_bit_5_16_node_10 = aux_level6_register_8bit_0_bit_5_16_not_6;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_1_q_next = aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_1_q;
    if (aux_level6_register_8bit_0_bit_5_16_node_9 && !aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q_inclk) { 
        aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q_last;
        aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_bit_5_16_node_10) { 
        aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_5_16_node_10; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_bit_5_16_node_11 = aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_5_16_node_13 = aux_level6_register_8bit_0_bit_5_16_node_11;
    aux_level6_register_8bit_0_bit_5_16_node_17 = aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_1_q;
    aux_level6_register_8bit_0_bit_5_16_node_14 = aux_level6_register_8bit_0_bit_5_16_node_13;
    aux_level6_register_8bit_0_bit_5_16_node_18 = aux_level6_register_8bit_0_bit_5_16_node_17;
    aux_level6_register_8bit_0_bit_5_16_node_12 = aux_level6_register_8bit_0_bit_5_16_node_11;
    aux_level6_register_8bit_0_bit_5_16_node_15 = aux_level6_register_8bit_0_bit_5_16_node_14;
    aux_level6_register_8bit_0_bit_5_16_node_16 = aux_level6_register_8bit_0_bit_5_16_node_18;
    aux_level6_register_8bit_0_bit_5_16_q = aux_level6_register_8bit_0_bit_5_16_node_12;
    aux_level6_register_8bit_0_bit_5_16_q_bar_1 = aux_level6_register_8bit_0_bit_5_16_node_16;
    // End IC: BIT 5
    // IC: BIT 6
    aux_ic_input_level6_register_8bit_0_bit_6_17_0 = aux_level6_register_8bit_0_node_32;
    aux_ic_input_level6_register_8bit_0_bit_6_17_1 = aux_level6_register_8bit_0_node_37;
    aux_ic_input_level6_register_8bit_0_bit_6_17_2 = aux_level6_register_8bit_0_node_46;
    aux_ic_input_level6_register_8bit_0_bit_6_17_3 = aux_level6_register_8bit_0_node_55;
    aux_level6_register_8bit_0_bit_6_17_node_1 = aux_ic_input_level6_register_8bit_0_bit_6_17_1;
    aux_level6_register_8bit_0_bit_6_17_node_2 = aux_ic_input_level6_register_8bit_0_bit_6_17_2;
    aux_level6_register_8bit_0_bit_6_17_node_3 = aux_ic_input_level6_register_8bit_0_bit_6_17_3;
    aux_level6_register_8bit_0_bit_6_17_node_0 = aux_ic_input_level6_register_8bit_0_bit_6_17_0;
    aux_level6_register_8bit_0_bit_6_17_not_6 = !aux_level6_register_8bit_0_bit_6_17_node_3;
    aux_level6_register_8bit_0_bit_6_17_node_7 = aux_level6_register_8bit_0_bit_6_17_node_2;
    aux_level6_register_8bit_0_bit_6_17_node_8 = aux_level6_register_8bit_0_bit_6_17_node_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_bit_6_17_node_7) == 0) {
        aux_level6_register_8bit_0_bit_6_17_mux_4 = aux_level6_register_8bit_0_bit_6_17_node_15;
    } else if ((aux_level6_register_8bit_0_bit_6_17_node_7) == 1) {
        aux_level6_register_8bit_0_bit_6_17_mux_4 = aux_level6_register_8bit_0_bit_6_17_node_0;
    } else {
        aux_level6_register_8bit_0_bit_6_17_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_bit_6_17_node_9 = aux_level6_register_8bit_0_bit_6_17_node_8;
    aux_level6_register_8bit_0_bit_6_17_node_10 = aux_level6_register_8bit_0_bit_6_17_not_6;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_1_q_next = aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_1_q;
    if (aux_level6_register_8bit_0_bit_6_17_node_9 && !aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q_inclk) { 
        aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q_last;
        aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_bit_6_17_node_10) { 
        aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_6_17_node_10; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_bit_6_17_node_11 = aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_6_17_node_13 = aux_level6_register_8bit_0_bit_6_17_node_11;
    aux_level6_register_8bit_0_bit_6_17_node_17 = aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_1_q;
    aux_level6_register_8bit_0_bit_6_17_node_14 = aux_level6_register_8bit_0_bit_6_17_node_13;
    aux_level6_register_8bit_0_bit_6_17_node_18 = aux_level6_register_8bit_0_bit_6_17_node_17;
    aux_level6_register_8bit_0_bit_6_17_node_12 = aux_level6_register_8bit_0_bit_6_17_node_11;
    aux_level6_register_8bit_0_bit_6_17_node_15 = aux_level6_register_8bit_0_bit_6_17_node_14;
    aux_level6_register_8bit_0_bit_6_17_node_16 = aux_level6_register_8bit_0_bit_6_17_node_18;
    aux_level6_register_8bit_0_bit_6_17_q = aux_level6_register_8bit_0_bit_6_17_node_12;
    aux_level6_register_8bit_0_bit_6_17_q_bar_1 = aux_level6_register_8bit_0_bit_6_17_node_16;
    // End IC: BIT 6
    // IC: BIT 7
    aux_ic_input_level6_register_8bit_0_bit_7_18_0 = aux_level6_register_8bit_0_node_34;
    aux_ic_input_level6_register_8bit_0_bit_7_18_1 = aux_level6_register_8bit_0_node_36;
    aux_ic_input_level6_register_8bit_0_bit_7_18_2 = aux_level6_register_8bit_0_node_45;
    aux_ic_input_level6_register_8bit_0_bit_7_18_3 = aux_level6_register_8bit_0_node_54;
    aux_level6_register_8bit_0_bit_7_18_node_1 = aux_ic_input_level6_register_8bit_0_bit_7_18_1;
    aux_level6_register_8bit_0_bit_7_18_node_2 = aux_ic_input_level6_register_8bit_0_bit_7_18_2;
    aux_level6_register_8bit_0_bit_7_18_node_3 = aux_ic_input_level6_register_8bit_0_bit_7_18_3;
    aux_level6_register_8bit_0_bit_7_18_node_0 = aux_ic_input_level6_register_8bit_0_bit_7_18_0;
    aux_level6_register_8bit_0_bit_7_18_not_6 = !aux_level6_register_8bit_0_bit_7_18_node_3;
    aux_level6_register_8bit_0_bit_7_18_node_7 = aux_level6_register_8bit_0_bit_7_18_node_2;
    aux_level6_register_8bit_0_bit_7_18_node_8 = aux_level6_register_8bit_0_bit_7_18_node_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_bit_7_18_node_7) == 0) {
        aux_level6_register_8bit_0_bit_7_18_mux_4 = aux_level6_register_8bit_0_bit_7_18_node_15;
    } else if ((aux_level6_register_8bit_0_bit_7_18_node_7) == 1) {
        aux_level6_register_8bit_0_bit_7_18_mux_4 = aux_level6_register_8bit_0_bit_7_18_node_0;
    } else {
        aux_level6_register_8bit_0_bit_7_18_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_bit_7_18_node_9 = aux_level6_register_8bit_0_bit_7_18_node_8;
    aux_level6_register_8bit_0_bit_7_18_node_10 = aux_level6_register_8bit_0_bit_7_18_not_6;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_1_q_next = aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_1_q;
    if (aux_level6_register_8bit_0_bit_7_18_node_9 && !aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q_inclk) { 
        aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q_next = aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q_last;
        aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_bit_7_18_node_10) { 
        aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_1_q_next = !aux_level6_register_8bit_0_bit_7_18_node_10; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_bit_7_18_node_11 = aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q;
    aux_level6_register_8bit_0_bit_7_18_node_13 = aux_level6_register_8bit_0_bit_7_18_node_11;
    aux_level6_register_8bit_0_bit_7_18_node_17 = aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_1_q;
    aux_level6_register_8bit_0_bit_7_18_node_14 = aux_level6_register_8bit_0_bit_7_18_node_13;
    aux_level6_register_8bit_0_bit_7_18_node_18 = aux_level6_register_8bit_0_bit_7_18_node_17;
    aux_level6_register_8bit_0_bit_7_18_node_12 = aux_level6_register_8bit_0_bit_7_18_node_11;
    aux_level6_register_8bit_0_bit_7_18_node_15 = aux_level6_register_8bit_0_bit_7_18_node_14;
    aux_level6_register_8bit_0_bit_7_18_node_16 = aux_level6_register_8bit_0_bit_7_18_node_18;
    aux_level6_register_8bit_0_bit_7_18_q = aux_level6_register_8bit_0_bit_7_18_node_12;
    aux_level6_register_8bit_0_bit_7_18_q_bar_1 = aux_level6_register_8bit_0_bit_7_18_node_16;
    // End IC: BIT 7
    aux_level6_register_8bit_0_node_62 = aux_level6_register_8bit_0_bit_0_11_q;
    aux_level6_register_8bit_0_node_63 = aux_level6_register_8bit_0_bit_1_12_q;
    aux_level6_register_8bit_0_node_64 = aux_level6_register_8bit_0_bit_2_13_q;
    aux_level6_register_8bit_0_node_65 = aux_level6_register_8bit_0_bit_3_14_q;
    aux_level6_register_8bit_0_node_66 = aux_level6_register_8bit_0_bit_4_15_q;
    aux_level6_register_8bit_0_node_67 = aux_level6_register_8bit_0_bit_5_16_q;
    aux_level6_register_8bit_0_node_68 = aux_level6_register_8bit_0_bit_6_17_q;
    aux_level6_register_8bit_0_node_69 = aux_level6_register_8bit_0_bit_7_18_q;
    aux_level6_register_8bit_0_q0 = aux_level6_register_8bit_0_node_62;
    aux_level6_register_8bit_0_q1_1 = aux_level6_register_8bit_0_node_63;
    aux_level6_register_8bit_0_q2_2 = aux_level6_register_8bit_0_node_64;
    aux_level6_register_8bit_0_q3_3 = aux_level6_register_8bit_0_node_65;
    aux_level6_register_8bit_0_q4_4 = aux_level6_register_8bit_0_node_66;
    aux_level6_register_8bit_0_q5_5 = aux_level6_register_8bit_0_node_67;
    aux_level6_register_8bit_0_q6_6 = aux_level6_register_8bit_0_node_68;
    aux_level6_register_8bit_0_q7_7 = aux_level6_register_8bit_0_node_69;
    // End IC: LEVEL6_REGISTER_8BIT
}

void commitFlipFlops() {
    // Clocks and data at the end of this tick, for the next one to compare with. //
    aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q_inclk = aux_level6_register_8bit_0_bit_0_11_node_9;
    aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q_last = aux_level6_register_8bit_0_bit_0_11_mux_4;
    aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q_inclk = aux_level6_register_8bit_0_bit_1_12_node_9;
    aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q_last = aux_level6_register_8bit_0_bit_1_12_mux_4;
    aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q_inclk = aux_level6_register_8bit_0_bit_2_13_node_9;
    aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q_last = aux_level6_register_8bit_0_bit_2_13_mux_4;
    aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q_inclk = aux_level6_register_8bit_0_bit_3_14_node_9;
    aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q_last = aux_level6_register_8bit_0_bit_3_14_mux_4;
    aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q_inclk = aux_level6_register_8bit_0_bit_4_15_node_9;
    aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q_last = aux_level6_register_8bit_0_bit_4_15_mux_4;
    aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q_inclk = aux_level6_register_8bit_0_bit_5_16_node_9;
    aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q_last = aux_level6_register_8bit_0_bit_5_16_mux_4;
    aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q_inclk = aux_level6_register_8bit_0_bit_6_17_node_9;
    aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q_last = aux_level6_register_8bit_0_bit_6_17_mux_4;
    aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q_inclk = aux_level6_register_8bit_0_bit_7_18_node_9;
    aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q_last = aux_level6_register_8bit_0_bit_7_18_mux_4;
    // All outputs at once. //
    aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q = aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_0_q_next;
    aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_1_q = aux_level6_register_8bit_0_bit_0_11_d_flip_flop_5_1_q_next;
    aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q = aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_0_q_next;
    aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_1_q = aux_level6_register_8bit_0_bit_1_12_d_flip_flop_5_1_q_next;
    aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q = aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_0_q_next;
    aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_1_q = aux_level6_register_8bit_0_bit_2_13_d_flip_flop_5_1_q_next;
    aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q = aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_0_q_next;
    aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_1_q = aux_level6_register_8bit_0_bit_3_14_d_flip_flop_5_1_q_next;
    aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q = aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_0_q_next;
    aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_1_q = aux_level6_register_8bit_0_bit_4_15_d_flip_flop_5_1_q_next;
    aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q = aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_0_q_next;
    aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_1_q = aux_level6_register_8bit_0_bit_5_16_d_flip_flop_5_1_q_next;
    aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q = aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_0_q_next;
    aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_1_q = aux_level6_register_8bit_0_bit_6_17_d_flip_flop_5_1_q_next;
    aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q = aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_0_q_next;
    aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_1_q = aux_level6_register_8bit_0_bit_7_18_d_flip_flop_5_1_q_next;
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

    // Updating clocks. //

    g_sample = true;
    for (int s = 0; s < 10; s++) { computeLogic(); }
    commitFlipFlops();
    g_sample = false;
    for (int s = 0; s < 10; s++) { computeLogic(); }

    // Writing output data. //
    digitalWrite(led1_1, aux_level6_register_8bit_0_q0);
    digitalWrite(led2_1, aux_level6_register_8bit_0_q1_1);
    digitalWrite(led3_1, aux_level6_register_8bit_0_q2_2);
    digitalWrite(led4_1, aux_level6_register_8bit_0_q3_3);
    digitalWrite(led5_1, aux_level6_register_8bit_0_q4_4);
    digitalWrite(led6_1, aux_level6_register_8bit_0_q5_5);
    digitalWrite(led7_1, aux_level6_register_8bit_0_q6_6);
    digitalWrite(led8_1, aux_level6_register_8bit_0_q7_7);
}
