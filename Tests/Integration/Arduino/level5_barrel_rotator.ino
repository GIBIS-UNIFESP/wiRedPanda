// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 11/18 pins
//


#include <elapsedMillis.h>
/* ========= Inputs ========== */
const int input_switch1 = A0;
const int input_switch2 = A1;
const int input_switch3 = A2;
const int input_switch4 = A3;
const int input_switch5 = A4;
const int input_switch6 = A5;
const int input_switch7 = 2;

/* ========= Outputs ========== */
const int led1_1 = 3;
const int led2_1 = 4;
const int led3_1 = 5;
const int led4_1 = 6;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
bool input_switch7_val = LOW;
// IC: LEVEL5_BARREL_ROTATOR
bool aux_level5_barrel_rotator_0_result0 = LOW;
bool aux_level5_barrel_rotator_0_result1_1 = LOW;
bool aux_level5_barrel_rotator_0_result2_2 = LOW;
bool aux_level5_barrel_rotator_0_result3_3 = LOW;
bool aux_level5_barrel_rotator_0_node_0 = LOW;
bool aux_level5_barrel_rotator_0_node_1 = LOW;
bool aux_level5_barrel_rotator_0_node_2 = LOW;
bool aux_level5_barrel_rotator_0_node_3 = LOW;
bool aux_level5_barrel_rotator_0_node_4 = LOW;
bool aux_level5_barrel_rotator_0_node_5 = LOW;
bool aux_level5_barrel_rotator_0_node_6 = LOW;
// IC: LEFT 1
bool aux_level5_barrel_rotator_0_left_1_7_out0 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_out1_1 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_out2_2 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_out3_3 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_0 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_1 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_2 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_3 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_4 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_5 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_6 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_7 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_8 = LOW;
// IC: BIT 0
bool aux_level5_barrel_rotator_0_left_1_7_bit_0_9_out = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_0 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_1 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_0_9_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_3 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_4 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_0_9_and_5 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_6 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_0_9_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_0_9_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_0_9_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_0_9_3 = LOW;
// End IC: BIT 0
// IC: BIT 1
bool aux_level5_barrel_rotator_0_left_1_7_bit_1_10_out = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_0 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_1 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_1_10_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_3 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_4 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_1_10_and_5 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_6 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_1_10_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_1_10_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_1_10_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_1_10_3 = LOW;
// End IC: BIT 1
// IC: BIT 2
bool aux_level5_barrel_rotator_0_left_1_7_bit_2_11_out = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_0 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_1 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_2_11_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_3 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_4 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_2_11_and_5 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_6 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_2_11_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_2_11_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_2_11_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_2_11_3 = LOW;
// End IC: BIT 2
// IC: BIT 3
bool aux_level5_barrel_rotator_0_left_1_7_bit_3_12_out = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_0 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_1 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_3_12_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_3 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_4 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_3_12_and_5 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_6 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_3_12_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_3_12_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_3_12_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_3_12_3 = LOW;
// End IC: BIT 3
bool aux_level5_barrel_rotator_0_left_1_7_node_13 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_14 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_15 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_16 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_17 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_18 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_19 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_20 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_21 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_22 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_23 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_24 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_25 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_26 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_27 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_28 = LOW;
bool aux_level5_barrel_rotator_0_left_1_7_node_29 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_3 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_4 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_5 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_6 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_1_7_8 = LOW;
// End IC: LEFT 1
// IC: LEFT 2
bool aux_level5_barrel_rotator_0_left_2_8_out0 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_out1_1 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_out2_2 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_out3_3 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_0 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_1 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_2 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_3 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_4 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_5 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_6 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_7 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_8 = LOW;
// IC: BIT 0
bool aux_level5_barrel_rotator_0_left_2_8_bit_0_9_out = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_0 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_1 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_0_9_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_3 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_4 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_0_9_and_5 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_6 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_0_9_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_0_9_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_0_9_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_0_9_3 = LOW;
// End IC: BIT 0
// IC: BIT 1
bool aux_level5_barrel_rotator_0_left_2_8_bit_1_10_out = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_0 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_1 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_1_10_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_3 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_4 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_1_10_and_5 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_6 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_1_10_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_1_10_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_1_10_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_1_10_3 = LOW;
// End IC: BIT 1
// IC: BIT 2
bool aux_level5_barrel_rotator_0_left_2_8_bit_2_11_out = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_0 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_1 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_2_11_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_3 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_4 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_2_11_and_5 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_6 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_2_11_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_2_11_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_2_11_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_2_11_3 = LOW;
// End IC: BIT 2
// IC: BIT 3
bool aux_level5_barrel_rotator_0_left_2_8_bit_3_12_out = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_0 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_1 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_3_12_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_3 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_4 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_3_12_and_5 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_6 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_3_12_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_3_12_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_3_12_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_3_12_3 = LOW;
// End IC: BIT 3
bool aux_level5_barrel_rotator_0_left_2_8_node_13 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_14 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_15 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_16 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_17 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_18 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_19 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_20 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_21 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_22 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_23 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_24 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_25 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_26 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_27 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_28 = LOW;
bool aux_level5_barrel_rotator_0_left_2_8_node_29 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_3 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_4 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_5 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_6 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_left_2_8_8 = LOW;
// End IC: LEFT 2
// IC: RIGHT 1
bool aux_level5_barrel_rotator_0_right_1_9_out0 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_out1_1 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_out2_2 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_out3_3 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_0 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_1 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_2 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_3 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_4 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_5 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_6 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_7 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_8 = LOW;
// IC: BIT 0
bool aux_level5_barrel_rotator_0_right_1_9_bit_0_9_out = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_0 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_1 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_0_9_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_3 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_4 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_0_9_and_5 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_6 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_0_9_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_0_9_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_0_9_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_0_9_3 = LOW;
// End IC: BIT 0
// IC: BIT 1
bool aux_level5_barrel_rotator_0_right_1_9_bit_1_10_out = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_0 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_1 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_1_10_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_3 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_4 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_1_10_and_5 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_6 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_1_10_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_1_10_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_1_10_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_1_10_3 = LOW;
// End IC: BIT 1
// IC: BIT 2
bool aux_level5_barrel_rotator_0_right_1_9_bit_2_11_out = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_0 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_1 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_2_11_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_3 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_4 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_2_11_and_5 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_6 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_2_11_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_2_11_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_2_11_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_2_11_3 = LOW;
// End IC: BIT 2
// IC: BIT 3
bool aux_level5_barrel_rotator_0_right_1_9_bit_3_12_out = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_0 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_1 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_3_12_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_3 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_4 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_3_12_and_5 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_6 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_3_12_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_3_12_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_3_12_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_3_12_3 = LOW;
// End IC: BIT 3
bool aux_level5_barrel_rotator_0_right_1_9_node_13 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_14 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_15 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_16 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_17 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_18 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_19 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_20 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_21 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_22 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_23 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_24 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_25 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_26 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_27 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_28 = LOW;
bool aux_level5_barrel_rotator_0_right_1_9_node_29 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_3 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_4 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_5 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_6 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_1_9_8 = LOW;
// End IC: RIGHT 1
// IC: RIGHT 2
bool aux_level5_barrel_rotator_0_right_2_10_out0 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_out1_1 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_out2_2 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_out3_3 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_0 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_1 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_2 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_3 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_4 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_5 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_6 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_7 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_8 = LOW;
// IC: BIT 0
bool aux_level5_barrel_rotator_0_right_2_10_bit_0_9_out = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_0 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_1 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_0_9_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_3 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_4 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_0_9_and_5 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_6 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_0_9_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_0_9_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_0_9_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_0_9_3 = LOW;
// End IC: BIT 0
// IC: BIT 1
bool aux_level5_barrel_rotator_0_right_2_10_bit_1_10_out = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_0 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_1 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_1_10_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_3 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_4 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_1_10_and_5 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_6 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_1_10_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_1_10_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_1_10_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_1_10_3 = LOW;
// End IC: BIT 1
// IC: BIT 2
bool aux_level5_barrel_rotator_0_right_2_10_bit_2_11_out = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_0 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_1 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_2_11_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_3 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_4 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_2_11_and_5 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_6 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_2_11_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_2_11_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_2_11_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_2_11_3 = LOW;
// End IC: BIT 2
// IC: BIT 3
bool aux_level5_barrel_rotator_0_right_2_10_bit_3_12_out = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_0 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_1 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_3_12_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_3 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_4 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_3_12_and_5 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_6 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_3_12_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_3_12_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_3_12_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_3_12_3 = LOW;
// End IC: BIT 3
bool aux_level5_barrel_rotator_0_right_2_10_node_13 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_14 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_15 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_16 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_17 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_18 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_19 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_20 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_21 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_22 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_23 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_24 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_25 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_26 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_27 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_28 = LOW;
bool aux_level5_barrel_rotator_0_right_2_10_node_29 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_3 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_4 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_5 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_6 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_right_2_10_8 = LOW;
// End IC: RIGHT 2
bool aux_level5_barrel_rotator_0_node_11 = LOW;
bool aux_level5_barrel_rotator_0_node_12 = LOW;
bool aux_level5_barrel_rotator_0_node_13 = LOW;
bool aux_level5_barrel_rotator_0_node_14 = LOW;
bool aux_level5_barrel_rotator_0_node_15 = LOW;
bool aux_level5_barrel_rotator_0_node_16 = LOW;
// IC: WHICH WAY
bool aux_level5_barrel_rotator_0_which_way_17_out0 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_out1_1 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_out2_2 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_out3_3 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_0 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_1 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_2 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_3 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_4 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_5 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_6 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_7 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_8 = LOW;
// IC: BIT 0
bool aux_level5_barrel_rotator_0_which_way_17_bit_0_9_out = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_0 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_1 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_0_9_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_3 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_4 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_0_9_and_5 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_6 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_0_9_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_0_9_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_0_9_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_0_9_3 = LOW;
// End IC: BIT 0
// IC: BIT 1
bool aux_level5_barrel_rotator_0_which_way_17_bit_1_10_out = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_0 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_1 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_1_10_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_3 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_4 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_1_10_and_5 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_6 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_1_10_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_1_10_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_1_10_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_1_10_3 = LOW;
// End IC: BIT 1
// IC: BIT 2
bool aux_level5_barrel_rotator_0_which_way_17_bit_2_11_out = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_0 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_1 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_2_11_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_3 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_4 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_2_11_and_5 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_6 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_2_11_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_2_11_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_2_11_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_2_11_3 = LOW;
// End IC: BIT 2
// IC: BIT 3
bool aux_level5_barrel_rotator_0_which_way_17_bit_3_12_out = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_0 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_1 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_3_12_mux_2 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_3 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_4 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_3_12_and_5 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_6 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_3_12_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_3_12_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_3_12_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_3_12_3 = LOW;
// End IC: BIT 3
bool aux_level5_barrel_rotator_0_which_way_17_node_13 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_14 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_15 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_16 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_17 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_18 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_19 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_20 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_21 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_22 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_23 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_24 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_25 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_26 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_27 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_28 = LOW;
bool aux_level5_barrel_rotator_0_which_way_17_node_29 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_3 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_4 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_5 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_6 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_7 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_which_way_17_8 = LOW;
// End IC: WHICH WAY
bool aux_level5_barrel_rotator_0_node_18 = LOW;
bool aux_level5_barrel_rotator_0_node_19 = LOW;
bool aux_level5_barrel_rotator_0_node_20 = LOW;
bool aux_level5_barrel_rotator_0_node_21 = LOW;
bool aux_level5_barrel_rotator_0_node_22 = LOW;
bool aux_level5_barrel_rotator_0_node_23 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_0 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_1 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_2 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_3 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_4 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_5 = LOW;
bool aux_ic_input_level5_barrel_rotator_0_6 = LOW;
// End IC: LEVEL5_BARREL_ROTATOR

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(input_switch6, INPUT);
    pinMode(input_switch7, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL5_BARREL_ROTATOR
    aux_ic_input_level5_barrel_rotator_0_0 = input_switch1_val;
    aux_ic_input_level5_barrel_rotator_0_1 = input_switch2_val;
    aux_ic_input_level5_barrel_rotator_0_2 = input_switch3_val;
    aux_ic_input_level5_barrel_rotator_0_3 = input_switch4_val;
    aux_ic_input_level5_barrel_rotator_0_4 = input_switch5_val;
    aux_ic_input_level5_barrel_rotator_0_5 = input_switch6_val;
    aux_ic_input_level5_barrel_rotator_0_6 = input_switch7_val;
    aux_level5_barrel_rotator_0_node_4 = aux_ic_input_level5_barrel_rotator_0_4;
    aux_level5_barrel_rotator_0_node_5 = aux_ic_input_level5_barrel_rotator_0_5;
    aux_level5_barrel_rotator_0_node_0 = aux_ic_input_level5_barrel_rotator_0_0;
    aux_level5_barrel_rotator_0_node_1 = aux_ic_input_level5_barrel_rotator_0_1;
    aux_level5_barrel_rotator_0_node_2 = aux_ic_input_level5_barrel_rotator_0_2;
    aux_level5_barrel_rotator_0_node_3 = aux_ic_input_level5_barrel_rotator_0_3;
    aux_level5_barrel_rotator_0_node_6 = aux_ic_input_level5_barrel_rotator_0_6;
    aux_level5_barrel_rotator_0_node_11 = aux_level5_barrel_rotator_0_node_4;
    aux_level5_barrel_rotator_0_node_12 = aux_level5_barrel_rotator_0_node_11;
    aux_level5_barrel_rotator_0_node_14 = aux_level5_barrel_rotator_0_node_5;
    aux_level5_barrel_rotator_0_node_13 = aux_level5_barrel_rotator_0_node_12;
    aux_level5_barrel_rotator_0_node_15 = aux_level5_barrel_rotator_0_node_14;
    // IC: LEFT 1
    aux_ic_input_level5_barrel_rotator_0_left_1_7_0 = aux_level5_barrel_rotator_0_node_0;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_1 = aux_level5_barrel_rotator_0_node_1;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_2 = aux_level5_barrel_rotator_0_node_2;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_3 = aux_level5_barrel_rotator_0_node_3;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_4 = aux_level5_barrel_rotator_0_node_3;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_5 = aux_level5_barrel_rotator_0_node_0;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_6 = aux_level5_barrel_rotator_0_node_1;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_7 = aux_level5_barrel_rotator_0_node_2;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_8 = aux_level5_barrel_rotator_0_node_13;
    aux_level5_barrel_rotator_0_left_1_7_node_8 = aux_ic_input_level5_barrel_rotator_0_left_1_7_8;
    aux_level5_barrel_rotator_0_left_1_7_node_4 = aux_ic_input_level5_barrel_rotator_0_left_1_7_4;
    aux_level5_barrel_rotator_0_left_1_7_node_5 = aux_ic_input_level5_barrel_rotator_0_left_1_7_5;
    aux_level5_barrel_rotator_0_left_1_7_node_6 = aux_ic_input_level5_barrel_rotator_0_left_1_7_6;
    aux_level5_barrel_rotator_0_left_1_7_node_7 = aux_ic_input_level5_barrel_rotator_0_left_1_7_7;
    aux_level5_barrel_rotator_0_left_1_7_node_0 = aux_ic_input_level5_barrel_rotator_0_left_1_7_0;
    aux_level5_barrel_rotator_0_left_1_7_node_1 = aux_ic_input_level5_barrel_rotator_0_left_1_7_1;
    aux_level5_barrel_rotator_0_left_1_7_node_2 = aux_ic_input_level5_barrel_rotator_0_left_1_7_2;
    aux_level5_barrel_rotator_0_left_1_7_node_3 = aux_ic_input_level5_barrel_rotator_0_left_1_7_3;
    aux_level5_barrel_rotator_0_left_1_7_node_21 = aux_level5_barrel_rotator_0_left_1_7_node_8;
    aux_level5_barrel_rotator_0_left_1_7_node_22 = aux_level5_barrel_rotator_0_left_1_7_node_21;
    aux_level5_barrel_rotator_0_left_1_7_node_23 = aux_level5_barrel_rotator_0_left_1_7_node_22;
    aux_level5_barrel_rotator_0_left_1_7_node_13 = aux_level5_barrel_rotator_0_left_1_7_node_4;
    aux_level5_barrel_rotator_0_left_1_7_node_15 = aux_level5_barrel_rotator_0_left_1_7_node_5;
    aux_level5_barrel_rotator_0_left_1_7_node_17 = aux_level5_barrel_rotator_0_left_1_7_node_6;
    aux_level5_barrel_rotator_0_left_1_7_node_19 = aux_level5_barrel_rotator_0_left_1_7_node_7;
    aux_level5_barrel_rotator_0_left_1_7_node_24 = aux_level5_barrel_rotator_0_left_1_7_node_23;
    aux_level5_barrel_rotator_0_left_1_7_node_14 = aux_level5_barrel_rotator_0_left_1_7_node_13;
    aux_level5_barrel_rotator_0_left_1_7_node_16 = aux_level5_barrel_rotator_0_left_1_7_node_15;
    aux_level5_barrel_rotator_0_left_1_7_node_18 = aux_level5_barrel_rotator_0_left_1_7_node_17;
    aux_level5_barrel_rotator_0_left_1_7_node_20 = aux_level5_barrel_rotator_0_left_1_7_node_19;
    aux_level5_barrel_rotator_0_left_1_7_node_25 = aux_level5_barrel_rotator_0_left_1_7_node_24;
    // IC: BIT 0
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_0_9_0 = aux_level5_barrel_rotator_0_left_1_7_node_0;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_0_9_1 = aux_level5_barrel_rotator_0_left_1_7_node_14;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_0_9_2 = aux_level5_barrel_rotator_0_left_1_7_node_25;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_0_9_3 = HIGH;
    aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_0 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_0_9_0;
    aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_1 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_0_9_1;
    aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_3 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_0_9_2;
    aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_4 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_0_9_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_3) == 0) {
        aux_level5_barrel_rotator_0_left_1_7_bit_0_9_mux_2 = aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_0;
    } else if ((aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_3) == 1) {
        aux_level5_barrel_rotator_0_left_1_7_bit_0_9_mux_2 = aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_1;
    } else {
        aux_level5_barrel_rotator_0_left_1_7_bit_0_9_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_6 = aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_4;
    aux_level5_barrel_rotator_0_left_1_7_bit_0_9_and_5 = aux_level5_barrel_rotator_0_left_1_7_bit_0_9_mux_2 && aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_6;
    aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_7 = aux_level5_barrel_rotator_0_left_1_7_bit_0_9_and_5;
    aux_level5_barrel_rotator_0_left_1_7_bit_0_9_out = aux_level5_barrel_rotator_0_left_1_7_bit_0_9_node_7;
    // End IC: BIT 0
    // IC: BIT 1
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_1_10_0 = aux_level5_barrel_rotator_0_left_1_7_node_1;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_1_10_1 = aux_level5_barrel_rotator_0_left_1_7_node_16;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_1_10_2 = aux_level5_barrel_rotator_0_left_1_7_node_24;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_1_10_3 = HIGH;
    aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_0 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_1_10_0;
    aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_1 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_1_10_1;
    aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_3 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_1_10_2;
    aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_4 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_1_10_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_3) == 0) {
        aux_level5_barrel_rotator_0_left_1_7_bit_1_10_mux_2 = aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_0;
    } else if ((aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_3) == 1) {
        aux_level5_barrel_rotator_0_left_1_7_bit_1_10_mux_2 = aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_1;
    } else {
        aux_level5_barrel_rotator_0_left_1_7_bit_1_10_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_6 = aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_4;
    aux_level5_barrel_rotator_0_left_1_7_bit_1_10_and_5 = aux_level5_barrel_rotator_0_left_1_7_bit_1_10_mux_2 && aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_6;
    aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_7 = aux_level5_barrel_rotator_0_left_1_7_bit_1_10_and_5;
    aux_level5_barrel_rotator_0_left_1_7_bit_1_10_out = aux_level5_barrel_rotator_0_left_1_7_bit_1_10_node_7;
    // End IC: BIT 1
    // IC: BIT 2
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_2_11_0 = aux_level5_barrel_rotator_0_left_1_7_node_2;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_2_11_1 = aux_level5_barrel_rotator_0_left_1_7_node_18;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_2_11_2 = aux_level5_barrel_rotator_0_left_1_7_node_23;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_2_11_3 = HIGH;
    aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_0 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_2_11_0;
    aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_1 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_2_11_1;
    aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_3 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_2_11_2;
    aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_4 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_2_11_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_3) == 0) {
        aux_level5_barrel_rotator_0_left_1_7_bit_2_11_mux_2 = aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_0;
    } else if ((aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_3) == 1) {
        aux_level5_barrel_rotator_0_left_1_7_bit_2_11_mux_2 = aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_1;
    } else {
        aux_level5_barrel_rotator_0_left_1_7_bit_2_11_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_6 = aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_4;
    aux_level5_barrel_rotator_0_left_1_7_bit_2_11_and_5 = aux_level5_barrel_rotator_0_left_1_7_bit_2_11_mux_2 && aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_6;
    aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_7 = aux_level5_barrel_rotator_0_left_1_7_bit_2_11_and_5;
    aux_level5_barrel_rotator_0_left_1_7_bit_2_11_out = aux_level5_barrel_rotator_0_left_1_7_bit_2_11_node_7;
    // End IC: BIT 2
    // IC: BIT 3
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_3_12_0 = aux_level5_barrel_rotator_0_left_1_7_node_3;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_3_12_1 = aux_level5_barrel_rotator_0_left_1_7_node_20;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_3_12_2 = aux_level5_barrel_rotator_0_left_1_7_node_22;
    aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_3_12_3 = HIGH;
    aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_0 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_3_12_0;
    aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_1 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_3_12_1;
    aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_3 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_3_12_2;
    aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_4 = aux_ic_input_level5_barrel_rotator_0_left_1_7_bit_3_12_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_3) == 0) {
        aux_level5_barrel_rotator_0_left_1_7_bit_3_12_mux_2 = aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_0;
    } else if ((aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_3) == 1) {
        aux_level5_barrel_rotator_0_left_1_7_bit_3_12_mux_2 = aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_1;
    } else {
        aux_level5_barrel_rotator_0_left_1_7_bit_3_12_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_6 = aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_4;
    aux_level5_barrel_rotator_0_left_1_7_bit_3_12_and_5 = aux_level5_barrel_rotator_0_left_1_7_bit_3_12_mux_2 && aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_6;
    aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_7 = aux_level5_barrel_rotator_0_left_1_7_bit_3_12_and_5;
    aux_level5_barrel_rotator_0_left_1_7_bit_3_12_out = aux_level5_barrel_rotator_0_left_1_7_bit_3_12_node_7;
    // End IC: BIT 3
    aux_level5_barrel_rotator_0_left_1_7_node_26 = aux_level5_barrel_rotator_0_left_1_7_bit_0_9_out;
    aux_level5_barrel_rotator_0_left_1_7_node_27 = aux_level5_barrel_rotator_0_left_1_7_bit_1_10_out;
    aux_level5_barrel_rotator_0_left_1_7_node_28 = aux_level5_barrel_rotator_0_left_1_7_bit_2_11_out;
    aux_level5_barrel_rotator_0_left_1_7_node_29 = aux_level5_barrel_rotator_0_left_1_7_bit_3_12_out;
    aux_level5_barrel_rotator_0_left_1_7_out0 = aux_level5_barrel_rotator_0_left_1_7_node_26;
    aux_level5_barrel_rotator_0_left_1_7_out1_1 = aux_level5_barrel_rotator_0_left_1_7_node_27;
    aux_level5_barrel_rotator_0_left_1_7_out2_2 = aux_level5_barrel_rotator_0_left_1_7_node_28;
    aux_level5_barrel_rotator_0_left_1_7_out3_3 = aux_level5_barrel_rotator_0_left_1_7_node_29;
    // End IC: LEFT 1
    // IC: RIGHT 1
    aux_ic_input_level5_barrel_rotator_0_right_1_9_0 = aux_level5_barrel_rotator_0_node_0;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_1 = aux_level5_barrel_rotator_0_node_1;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_2 = aux_level5_barrel_rotator_0_node_2;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_3 = aux_level5_barrel_rotator_0_node_3;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_4 = aux_level5_barrel_rotator_0_node_1;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_5 = aux_level5_barrel_rotator_0_node_2;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_6 = aux_level5_barrel_rotator_0_node_3;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_7 = aux_level5_barrel_rotator_0_node_0;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_8 = aux_level5_barrel_rotator_0_node_12;
    aux_level5_barrel_rotator_0_right_1_9_node_8 = aux_ic_input_level5_barrel_rotator_0_right_1_9_8;
    aux_level5_barrel_rotator_0_right_1_9_node_4 = aux_ic_input_level5_barrel_rotator_0_right_1_9_4;
    aux_level5_barrel_rotator_0_right_1_9_node_5 = aux_ic_input_level5_barrel_rotator_0_right_1_9_5;
    aux_level5_barrel_rotator_0_right_1_9_node_6 = aux_ic_input_level5_barrel_rotator_0_right_1_9_6;
    aux_level5_barrel_rotator_0_right_1_9_node_7 = aux_ic_input_level5_barrel_rotator_0_right_1_9_7;
    aux_level5_barrel_rotator_0_right_1_9_node_0 = aux_ic_input_level5_barrel_rotator_0_right_1_9_0;
    aux_level5_barrel_rotator_0_right_1_9_node_1 = aux_ic_input_level5_barrel_rotator_0_right_1_9_1;
    aux_level5_barrel_rotator_0_right_1_9_node_2 = aux_ic_input_level5_barrel_rotator_0_right_1_9_2;
    aux_level5_barrel_rotator_0_right_1_9_node_3 = aux_ic_input_level5_barrel_rotator_0_right_1_9_3;
    aux_level5_barrel_rotator_0_right_1_9_node_21 = aux_level5_barrel_rotator_0_right_1_9_node_8;
    aux_level5_barrel_rotator_0_right_1_9_node_22 = aux_level5_barrel_rotator_0_right_1_9_node_21;
    aux_level5_barrel_rotator_0_right_1_9_node_23 = aux_level5_barrel_rotator_0_right_1_9_node_22;
    aux_level5_barrel_rotator_0_right_1_9_node_13 = aux_level5_barrel_rotator_0_right_1_9_node_4;
    aux_level5_barrel_rotator_0_right_1_9_node_15 = aux_level5_barrel_rotator_0_right_1_9_node_5;
    aux_level5_barrel_rotator_0_right_1_9_node_17 = aux_level5_barrel_rotator_0_right_1_9_node_6;
    aux_level5_barrel_rotator_0_right_1_9_node_19 = aux_level5_barrel_rotator_0_right_1_9_node_7;
    aux_level5_barrel_rotator_0_right_1_9_node_24 = aux_level5_barrel_rotator_0_right_1_9_node_23;
    aux_level5_barrel_rotator_0_right_1_9_node_14 = aux_level5_barrel_rotator_0_right_1_9_node_13;
    aux_level5_barrel_rotator_0_right_1_9_node_16 = aux_level5_barrel_rotator_0_right_1_9_node_15;
    aux_level5_barrel_rotator_0_right_1_9_node_18 = aux_level5_barrel_rotator_0_right_1_9_node_17;
    aux_level5_barrel_rotator_0_right_1_9_node_20 = aux_level5_barrel_rotator_0_right_1_9_node_19;
    aux_level5_barrel_rotator_0_right_1_9_node_25 = aux_level5_barrel_rotator_0_right_1_9_node_24;
    // IC: BIT 0
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_0_9_0 = aux_level5_barrel_rotator_0_right_1_9_node_0;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_0_9_1 = aux_level5_barrel_rotator_0_right_1_9_node_14;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_0_9_2 = aux_level5_barrel_rotator_0_right_1_9_node_25;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_0_9_3 = HIGH;
    aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_0 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_0_9_0;
    aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_1 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_0_9_1;
    aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_3 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_0_9_2;
    aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_4 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_0_9_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_3) == 0) {
        aux_level5_barrel_rotator_0_right_1_9_bit_0_9_mux_2 = aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_0;
    } else if ((aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_3) == 1) {
        aux_level5_barrel_rotator_0_right_1_9_bit_0_9_mux_2 = aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_1;
    } else {
        aux_level5_barrel_rotator_0_right_1_9_bit_0_9_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_6 = aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_4;
    aux_level5_barrel_rotator_0_right_1_9_bit_0_9_and_5 = aux_level5_barrel_rotator_0_right_1_9_bit_0_9_mux_2 && aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_6;
    aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_7 = aux_level5_barrel_rotator_0_right_1_9_bit_0_9_and_5;
    aux_level5_barrel_rotator_0_right_1_9_bit_0_9_out = aux_level5_barrel_rotator_0_right_1_9_bit_0_9_node_7;
    // End IC: BIT 0
    // IC: BIT 1
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_1_10_0 = aux_level5_barrel_rotator_0_right_1_9_node_1;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_1_10_1 = aux_level5_barrel_rotator_0_right_1_9_node_16;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_1_10_2 = aux_level5_barrel_rotator_0_right_1_9_node_24;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_1_10_3 = HIGH;
    aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_0 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_1_10_0;
    aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_1 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_1_10_1;
    aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_3 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_1_10_2;
    aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_4 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_1_10_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_3) == 0) {
        aux_level5_barrel_rotator_0_right_1_9_bit_1_10_mux_2 = aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_0;
    } else if ((aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_3) == 1) {
        aux_level5_barrel_rotator_0_right_1_9_bit_1_10_mux_2 = aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_1;
    } else {
        aux_level5_barrel_rotator_0_right_1_9_bit_1_10_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_6 = aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_4;
    aux_level5_barrel_rotator_0_right_1_9_bit_1_10_and_5 = aux_level5_barrel_rotator_0_right_1_9_bit_1_10_mux_2 && aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_6;
    aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_7 = aux_level5_barrel_rotator_0_right_1_9_bit_1_10_and_5;
    aux_level5_barrel_rotator_0_right_1_9_bit_1_10_out = aux_level5_barrel_rotator_0_right_1_9_bit_1_10_node_7;
    // End IC: BIT 1
    // IC: BIT 2
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_2_11_0 = aux_level5_barrel_rotator_0_right_1_9_node_2;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_2_11_1 = aux_level5_barrel_rotator_0_right_1_9_node_18;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_2_11_2 = aux_level5_barrel_rotator_0_right_1_9_node_23;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_2_11_3 = HIGH;
    aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_0 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_2_11_0;
    aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_1 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_2_11_1;
    aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_3 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_2_11_2;
    aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_4 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_2_11_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_3) == 0) {
        aux_level5_barrel_rotator_0_right_1_9_bit_2_11_mux_2 = aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_0;
    } else if ((aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_3) == 1) {
        aux_level5_barrel_rotator_0_right_1_9_bit_2_11_mux_2 = aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_1;
    } else {
        aux_level5_barrel_rotator_0_right_1_9_bit_2_11_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_6 = aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_4;
    aux_level5_barrel_rotator_0_right_1_9_bit_2_11_and_5 = aux_level5_barrel_rotator_0_right_1_9_bit_2_11_mux_2 && aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_6;
    aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_7 = aux_level5_barrel_rotator_0_right_1_9_bit_2_11_and_5;
    aux_level5_barrel_rotator_0_right_1_9_bit_2_11_out = aux_level5_barrel_rotator_0_right_1_9_bit_2_11_node_7;
    // End IC: BIT 2
    // IC: BIT 3
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_3_12_0 = aux_level5_barrel_rotator_0_right_1_9_node_3;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_3_12_1 = aux_level5_barrel_rotator_0_right_1_9_node_20;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_3_12_2 = aux_level5_barrel_rotator_0_right_1_9_node_22;
    aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_3_12_3 = HIGH;
    aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_0 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_3_12_0;
    aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_1 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_3_12_1;
    aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_3 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_3_12_2;
    aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_4 = aux_ic_input_level5_barrel_rotator_0_right_1_9_bit_3_12_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_3) == 0) {
        aux_level5_barrel_rotator_0_right_1_9_bit_3_12_mux_2 = aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_0;
    } else if ((aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_3) == 1) {
        aux_level5_barrel_rotator_0_right_1_9_bit_3_12_mux_2 = aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_1;
    } else {
        aux_level5_barrel_rotator_0_right_1_9_bit_3_12_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_6 = aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_4;
    aux_level5_barrel_rotator_0_right_1_9_bit_3_12_and_5 = aux_level5_barrel_rotator_0_right_1_9_bit_3_12_mux_2 && aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_6;
    aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_7 = aux_level5_barrel_rotator_0_right_1_9_bit_3_12_and_5;
    aux_level5_barrel_rotator_0_right_1_9_bit_3_12_out = aux_level5_barrel_rotator_0_right_1_9_bit_3_12_node_7;
    // End IC: BIT 3
    aux_level5_barrel_rotator_0_right_1_9_node_26 = aux_level5_barrel_rotator_0_right_1_9_bit_0_9_out;
    aux_level5_barrel_rotator_0_right_1_9_node_27 = aux_level5_barrel_rotator_0_right_1_9_bit_1_10_out;
    aux_level5_barrel_rotator_0_right_1_9_node_28 = aux_level5_barrel_rotator_0_right_1_9_bit_2_11_out;
    aux_level5_barrel_rotator_0_right_1_9_node_29 = aux_level5_barrel_rotator_0_right_1_9_bit_3_12_out;
    aux_level5_barrel_rotator_0_right_1_9_out0 = aux_level5_barrel_rotator_0_right_1_9_node_26;
    aux_level5_barrel_rotator_0_right_1_9_out1_1 = aux_level5_barrel_rotator_0_right_1_9_node_27;
    aux_level5_barrel_rotator_0_right_1_9_out2_2 = aux_level5_barrel_rotator_0_right_1_9_node_28;
    aux_level5_barrel_rotator_0_right_1_9_out3_3 = aux_level5_barrel_rotator_0_right_1_9_node_29;
    // End IC: RIGHT 1
    aux_level5_barrel_rotator_0_node_16 = aux_level5_barrel_rotator_0_node_15;
    aux_level5_barrel_rotator_0_node_18 = aux_level5_barrel_rotator_0_node_6;
    // IC: LEFT 2
    aux_ic_input_level5_barrel_rotator_0_left_2_8_0 = aux_level5_barrel_rotator_0_left_1_7_out0;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_1 = aux_level5_barrel_rotator_0_left_1_7_out1_1;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_2 = aux_level5_barrel_rotator_0_left_1_7_out2_2;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_3 = aux_level5_barrel_rotator_0_left_1_7_out3_3;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_4 = aux_level5_barrel_rotator_0_left_1_7_out2_2;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_5 = aux_level5_barrel_rotator_0_left_1_7_out3_3;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_6 = aux_level5_barrel_rotator_0_left_1_7_out0;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_7 = aux_level5_barrel_rotator_0_left_1_7_out1_1;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_8 = aux_level5_barrel_rotator_0_node_16;
    aux_level5_barrel_rotator_0_left_2_8_node_8 = aux_ic_input_level5_barrel_rotator_0_left_2_8_8;
    aux_level5_barrel_rotator_0_left_2_8_node_4 = aux_ic_input_level5_barrel_rotator_0_left_2_8_4;
    aux_level5_barrel_rotator_0_left_2_8_node_5 = aux_ic_input_level5_barrel_rotator_0_left_2_8_5;
    aux_level5_barrel_rotator_0_left_2_8_node_6 = aux_ic_input_level5_barrel_rotator_0_left_2_8_6;
    aux_level5_barrel_rotator_0_left_2_8_node_7 = aux_ic_input_level5_barrel_rotator_0_left_2_8_7;
    aux_level5_barrel_rotator_0_left_2_8_node_0 = aux_ic_input_level5_barrel_rotator_0_left_2_8_0;
    aux_level5_barrel_rotator_0_left_2_8_node_1 = aux_ic_input_level5_barrel_rotator_0_left_2_8_1;
    aux_level5_barrel_rotator_0_left_2_8_node_2 = aux_ic_input_level5_barrel_rotator_0_left_2_8_2;
    aux_level5_barrel_rotator_0_left_2_8_node_3 = aux_ic_input_level5_barrel_rotator_0_left_2_8_3;
    aux_level5_barrel_rotator_0_left_2_8_node_21 = aux_level5_barrel_rotator_0_left_2_8_node_8;
    aux_level5_barrel_rotator_0_left_2_8_node_22 = aux_level5_barrel_rotator_0_left_2_8_node_21;
    aux_level5_barrel_rotator_0_left_2_8_node_23 = aux_level5_barrel_rotator_0_left_2_8_node_22;
    aux_level5_barrel_rotator_0_left_2_8_node_13 = aux_level5_barrel_rotator_0_left_2_8_node_4;
    aux_level5_barrel_rotator_0_left_2_8_node_15 = aux_level5_barrel_rotator_0_left_2_8_node_5;
    aux_level5_barrel_rotator_0_left_2_8_node_17 = aux_level5_barrel_rotator_0_left_2_8_node_6;
    aux_level5_barrel_rotator_0_left_2_8_node_19 = aux_level5_barrel_rotator_0_left_2_8_node_7;
    aux_level5_barrel_rotator_0_left_2_8_node_24 = aux_level5_barrel_rotator_0_left_2_8_node_23;
    aux_level5_barrel_rotator_0_left_2_8_node_14 = aux_level5_barrel_rotator_0_left_2_8_node_13;
    aux_level5_barrel_rotator_0_left_2_8_node_16 = aux_level5_barrel_rotator_0_left_2_8_node_15;
    aux_level5_barrel_rotator_0_left_2_8_node_18 = aux_level5_barrel_rotator_0_left_2_8_node_17;
    aux_level5_barrel_rotator_0_left_2_8_node_20 = aux_level5_barrel_rotator_0_left_2_8_node_19;
    aux_level5_barrel_rotator_0_left_2_8_node_25 = aux_level5_barrel_rotator_0_left_2_8_node_24;
    // IC: BIT 0
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_0_9_0 = aux_level5_barrel_rotator_0_left_2_8_node_0;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_0_9_1 = aux_level5_barrel_rotator_0_left_2_8_node_14;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_0_9_2 = aux_level5_barrel_rotator_0_left_2_8_node_25;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_0_9_3 = HIGH;
    aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_0 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_0_9_0;
    aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_1 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_0_9_1;
    aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_3 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_0_9_2;
    aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_4 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_0_9_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_3) == 0) {
        aux_level5_barrel_rotator_0_left_2_8_bit_0_9_mux_2 = aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_0;
    } else if ((aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_3) == 1) {
        aux_level5_barrel_rotator_0_left_2_8_bit_0_9_mux_2 = aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_1;
    } else {
        aux_level5_barrel_rotator_0_left_2_8_bit_0_9_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_6 = aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_4;
    aux_level5_barrel_rotator_0_left_2_8_bit_0_9_and_5 = aux_level5_barrel_rotator_0_left_2_8_bit_0_9_mux_2 && aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_6;
    aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_7 = aux_level5_barrel_rotator_0_left_2_8_bit_0_9_and_5;
    aux_level5_barrel_rotator_0_left_2_8_bit_0_9_out = aux_level5_barrel_rotator_0_left_2_8_bit_0_9_node_7;
    // End IC: BIT 0
    // IC: BIT 1
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_1_10_0 = aux_level5_barrel_rotator_0_left_2_8_node_1;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_1_10_1 = aux_level5_barrel_rotator_0_left_2_8_node_16;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_1_10_2 = aux_level5_barrel_rotator_0_left_2_8_node_24;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_1_10_3 = HIGH;
    aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_0 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_1_10_0;
    aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_1 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_1_10_1;
    aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_3 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_1_10_2;
    aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_4 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_1_10_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_3) == 0) {
        aux_level5_barrel_rotator_0_left_2_8_bit_1_10_mux_2 = aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_0;
    } else if ((aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_3) == 1) {
        aux_level5_barrel_rotator_0_left_2_8_bit_1_10_mux_2 = aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_1;
    } else {
        aux_level5_barrel_rotator_0_left_2_8_bit_1_10_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_6 = aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_4;
    aux_level5_barrel_rotator_0_left_2_8_bit_1_10_and_5 = aux_level5_barrel_rotator_0_left_2_8_bit_1_10_mux_2 && aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_6;
    aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_7 = aux_level5_barrel_rotator_0_left_2_8_bit_1_10_and_5;
    aux_level5_barrel_rotator_0_left_2_8_bit_1_10_out = aux_level5_barrel_rotator_0_left_2_8_bit_1_10_node_7;
    // End IC: BIT 1
    // IC: BIT 2
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_2_11_0 = aux_level5_barrel_rotator_0_left_2_8_node_2;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_2_11_1 = aux_level5_barrel_rotator_0_left_2_8_node_18;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_2_11_2 = aux_level5_barrel_rotator_0_left_2_8_node_23;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_2_11_3 = HIGH;
    aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_0 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_2_11_0;
    aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_1 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_2_11_1;
    aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_3 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_2_11_2;
    aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_4 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_2_11_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_3) == 0) {
        aux_level5_barrel_rotator_0_left_2_8_bit_2_11_mux_2 = aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_0;
    } else if ((aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_3) == 1) {
        aux_level5_barrel_rotator_0_left_2_8_bit_2_11_mux_2 = aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_1;
    } else {
        aux_level5_barrel_rotator_0_left_2_8_bit_2_11_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_6 = aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_4;
    aux_level5_barrel_rotator_0_left_2_8_bit_2_11_and_5 = aux_level5_barrel_rotator_0_left_2_8_bit_2_11_mux_2 && aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_6;
    aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_7 = aux_level5_barrel_rotator_0_left_2_8_bit_2_11_and_5;
    aux_level5_barrel_rotator_0_left_2_8_bit_2_11_out = aux_level5_barrel_rotator_0_left_2_8_bit_2_11_node_7;
    // End IC: BIT 2
    // IC: BIT 3
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_3_12_0 = aux_level5_barrel_rotator_0_left_2_8_node_3;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_3_12_1 = aux_level5_barrel_rotator_0_left_2_8_node_20;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_3_12_2 = aux_level5_barrel_rotator_0_left_2_8_node_22;
    aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_3_12_3 = HIGH;
    aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_0 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_3_12_0;
    aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_1 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_3_12_1;
    aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_3 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_3_12_2;
    aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_4 = aux_ic_input_level5_barrel_rotator_0_left_2_8_bit_3_12_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_3) == 0) {
        aux_level5_barrel_rotator_0_left_2_8_bit_3_12_mux_2 = aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_0;
    } else if ((aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_3) == 1) {
        aux_level5_barrel_rotator_0_left_2_8_bit_3_12_mux_2 = aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_1;
    } else {
        aux_level5_barrel_rotator_0_left_2_8_bit_3_12_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_6 = aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_4;
    aux_level5_barrel_rotator_0_left_2_8_bit_3_12_and_5 = aux_level5_barrel_rotator_0_left_2_8_bit_3_12_mux_2 && aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_6;
    aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_7 = aux_level5_barrel_rotator_0_left_2_8_bit_3_12_and_5;
    aux_level5_barrel_rotator_0_left_2_8_bit_3_12_out = aux_level5_barrel_rotator_0_left_2_8_bit_3_12_node_7;
    // End IC: BIT 3
    aux_level5_barrel_rotator_0_left_2_8_node_26 = aux_level5_barrel_rotator_0_left_2_8_bit_0_9_out;
    aux_level5_barrel_rotator_0_left_2_8_node_27 = aux_level5_barrel_rotator_0_left_2_8_bit_1_10_out;
    aux_level5_barrel_rotator_0_left_2_8_node_28 = aux_level5_barrel_rotator_0_left_2_8_bit_2_11_out;
    aux_level5_barrel_rotator_0_left_2_8_node_29 = aux_level5_barrel_rotator_0_left_2_8_bit_3_12_out;
    aux_level5_barrel_rotator_0_left_2_8_out0 = aux_level5_barrel_rotator_0_left_2_8_node_26;
    aux_level5_barrel_rotator_0_left_2_8_out1_1 = aux_level5_barrel_rotator_0_left_2_8_node_27;
    aux_level5_barrel_rotator_0_left_2_8_out2_2 = aux_level5_barrel_rotator_0_left_2_8_node_28;
    aux_level5_barrel_rotator_0_left_2_8_out3_3 = aux_level5_barrel_rotator_0_left_2_8_node_29;
    // End IC: LEFT 2
    // IC: RIGHT 2
    aux_ic_input_level5_barrel_rotator_0_right_2_10_0 = aux_level5_barrel_rotator_0_right_1_9_out0;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_1 = aux_level5_barrel_rotator_0_right_1_9_out1_1;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_2 = aux_level5_barrel_rotator_0_right_1_9_out2_2;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_3 = aux_level5_barrel_rotator_0_right_1_9_out3_3;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_4 = aux_level5_barrel_rotator_0_right_1_9_out2_2;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_5 = aux_level5_barrel_rotator_0_right_1_9_out3_3;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_6 = aux_level5_barrel_rotator_0_right_1_9_out0;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_7 = aux_level5_barrel_rotator_0_right_1_9_out1_1;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_8 = aux_level5_barrel_rotator_0_node_15;
    aux_level5_barrel_rotator_0_right_2_10_node_8 = aux_ic_input_level5_barrel_rotator_0_right_2_10_8;
    aux_level5_barrel_rotator_0_right_2_10_node_4 = aux_ic_input_level5_barrel_rotator_0_right_2_10_4;
    aux_level5_barrel_rotator_0_right_2_10_node_5 = aux_ic_input_level5_barrel_rotator_0_right_2_10_5;
    aux_level5_barrel_rotator_0_right_2_10_node_6 = aux_ic_input_level5_barrel_rotator_0_right_2_10_6;
    aux_level5_barrel_rotator_0_right_2_10_node_7 = aux_ic_input_level5_barrel_rotator_0_right_2_10_7;
    aux_level5_barrel_rotator_0_right_2_10_node_0 = aux_ic_input_level5_barrel_rotator_0_right_2_10_0;
    aux_level5_barrel_rotator_0_right_2_10_node_1 = aux_ic_input_level5_barrel_rotator_0_right_2_10_1;
    aux_level5_barrel_rotator_0_right_2_10_node_2 = aux_ic_input_level5_barrel_rotator_0_right_2_10_2;
    aux_level5_barrel_rotator_0_right_2_10_node_3 = aux_ic_input_level5_barrel_rotator_0_right_2_10_3;
    aux_level5_barrel_rotator_0_right_2_10_node_21 = aux_level5_barrel_rotator_0_right_2_10_node_8;
    aux_level5_barrel_rotator_0_right_2_10_node_22 = aux_level5_barrel_rotator_0_right_2_10_node_21;
    aux_level5_barrel_rotator_0_right_2_10_node_23 = aux_level5_barrel_rotator_0_right_2_10_node_22;
    aux_level5_barrel_rotator_0_right_2_10_node_13 = aux_level5_barrel_rotator_0_right_2_10_node_4;
    aux_level5_barrel_rotator_0_right_2_10_node_15 = aux_level5_barrel_rotator_0_right_2_10_node_5;
    aux_level5_barrel_rotator_0_right_2_10_node_17 = aux_level5_barrel_rotator_0_right_2_10_node_6;
    aux_level5_barrel_rotator_0_right_2_10_node_19 = aux_level5_barrel_rotator_0_right_2_10_node_7;
    aux_level5_barrel_rotator_0_right_2_10_node_24 = aux_level5_barrel_rotator_0_right_2_10_node_23;
    aux_level5_barrel_rotator_0_right_2_10_node_14 = aux_level5_barrel_rotator_0_right_2_10_node_13;
    aux_level5_barrel_rotator_0_right_2_10_node_16 = aux_level5_barrel_rotator_0_right_2_10_node_15;
    aux_level5_barrel_rotator_0_right_2_10_node_18 = aux_level5_barrel_rotator_0_right_2_10_node_17;
    aux_level5_barrel_rotator_0_right_2_10_node_20 = aux_level5_barrel_rotator_0_right_2_10_node_19;
    aux_level5_barrel_rotator_0_right_2_10_node_25 = aux_level5_barrel_rotator_0_right_2_10_node_24;
    // IC: BIT 0
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_0_9_0 = aux_level5_barrel_rotator_0_right_2_10_node_0;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_0_9_1 = aux_level5_barrel_rotator_0_right_2_10_node_14;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_0_9_2 = aux_level5_barrel_rotator_0_right_2_10_node_25;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_0_9_3 = HIGH;
    aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_0 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_0_9_0;
    aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_1 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_0_9_1;
    aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_3 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_0_9_2;
    aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_4 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_0_9_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_3) == 0) {
        aux_level5_barrel_rotator_0_right_2_10_bit_0_9_mux_2 = aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_0;
    } else if ((aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_3) == 1) {
        aux_level5_barrel_rotator_0_right_2_10_bit_0_9_mux_2 = aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_1;
    } else {
        aux_level5_barrel_rotator_0_right_2_10_bit_0_9_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_6 = aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_4;
    aux_level5_barrel_rotator_0_right_2_10_bit_0_9_and_5 = aux_level5_barrel_rotator_0_right_2_10_bit_0_9_mux_2 && aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_6;
    aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_7 = aux_level5_barrel_rotator_0_right_2_10_bit_0_9_and_5;
    aux_level5_barrel_rotator_0_right_2_10_bit_0_9_out = aux_level5_barrel_rotator_0_right_2_10_bit_0_9_node_7;
    // End IC: BIT 0
    // IC: BIT 1
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_1_10_0 = aux_level5_barrel_rotator_0_right_2_10_node_1;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_1_10_1 = aux_level5_barrel_rotator_0_right_2_10_node_16;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_1_10_2 = aux_level5_barrel_rotator_0_right_2_10_node_24;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_1_10_3 = HIGH;
    aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_0 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_1_10_0;
    aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_1 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_1_10_1;
    aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_3 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_1_10_2;
    aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_4 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_1_10_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_3) == 0) {
        aux_level5_barrel_rotator_0_right_2_10_bit_1_10_mux_2 = aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_0;
    } else if ((aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_3) == 1) {
        aux_level5_barrel_rotator_0_right_2_10_bit_1_10_mux_2 = aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_1;
    } else {
        aux_level5_barrel_rotator_0_right_2_10_bit_1_10_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_6 = aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_4;
    aux_level5_barrel_rotator_0_right_2_10_bit_1_10_and_5 = aux_level5_barrel_rotator_0_right_2_10_bit_1_10_mux_2 && aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_6;
    aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_7 = aux_level5_barrel_rotator_0_right_2_10_bit_1_10_and_5;
    aux_level5_barrel_rotator_0_right_2_10_bit_1_10_out = aux_level5_barrel_rotator_0_right_2_10_bit_1_10_node_7;
    // End IC: BIT 1
    // IC: BIT 2
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_2_11_0 = aux_level5_barrel_rotator_0_right_2_10_node_2;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_2_11_1 = aux_level5_barrel_rotator_0_right_2_10_node_18;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_2_11_2 = aux_level5_barrel_rotator_0_right_2_10_node_23;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_2_11_3 = HIGH;
    aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_0 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_2_11_0;
    aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_1 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_2_11_1;
    aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_3 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_2_11_2;
    aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_4 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_2_11_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_3) == 0) {
        aux_level5_barrel_rotator_0_right_2_10_bit_2_11_mux_2 = aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_0;
    } else if ((aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_3) == 1) {
        aux_level5_barrel_rotator_0_right_2_10_bit_2_11_mux_2 = aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_1;
    } else {
        aux_level5_barrel_rotator_0_right_2_10_bit_2_11_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_6 = aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_4;
    aux_level5_barrel_rotator_0_right_2_10_bit_2_11_and_5 = aux_level5_barrel_rotator_0_right_2_10_bit_2_11_mux_2 && aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_6;
    aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_7 = aux_level5_barrel_rotator_0_right_2_10_bit_2_11_and_5;
    aux_level5_barrel_rotator_0_right_2_10_bit_2_11_out = aux_level5_barrel_rotator_0_right_2_10_bit_2_11_node_7;
    // End IC: BIT 2
    // IC: BIT 3
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_3_12_0 = aux_level5_barrel_rotator_0_right_2_10_node_3;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_3_12_1 = aux_level5_barrel_rotator_0_right_2_10_node_20;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_3_12_2 = aux_level5_barrel_rotator_0_right_2_10_node_22;
    aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_3_12_3 = HIGH;
    aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_0 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_3_12_0;
    aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_1 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_3_12_1;
    aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_3 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_3_12_2;
    aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_4 = aux_ic_input_level5_barrel_rotator_0_right_2_10_bit_3_12_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_3) == 0) {
        aux_level5_barrel_rotator_0_right_2_10_bit_3_12_mux_2 = aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_0;
    } else if ((aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_3) == 1) {
        aux_level5_barrel_rotator_0_right_2_10_bit_3_12_mux_2 = aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_1;
    } else {
        aux_level5_barrel_rotator_0_right_2_10_bit_3_12_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_6 = aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_4;
    aux_level5_barrel_rotator_0_right_2_10_bit_3_12_and_5 = aux_level5_barrel_rotator_0_right_2_10_bit_3_12_mux_2 && aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_6;
    aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_7 = aux_level5_barrel_rotator_0_right_2_10_bit_3_12_and_5;
    aux_level5_barrel_rotator_0_right_2_10_bit_3_12_out = aux_level5_barrel_rotator_0_right_2_10_bit_3_12_node_7;
    // End IC: BIT 3
    aux_level5_barrel_rotator_0_right_2_10_node_26 = aux_level5_barrel_rotator_0_right_2_10_bit_0_9_out;
    aux_level5_barrel_rotator_0_right_2_10_node_27 = aux_level5_barrel_rotator_0_right_2_10_bit_1_10_out;
    aux_level5_barrel_rotator_0_right_2_10_node_28 = aux_level5_barrel_rotator_0_right_2_10_bit_2_11_out;
    aux_level5_barrel_rotator_0_right_2_10_node_29 = aux_level5_barrel_rotator_0_right_2_10_bit_3_12_out;
    aux_level5_barrel_rotator_0_right_2_10_out0 = aux_level5_barrel_rotator_0_right_2_10_node_26;
    aux_level5_barrel_rotator_0_right_2_10_out1_1 = aux_level5_barrel_rotator_0_right_2_10_node_27;
    aux_level5_barrel_rotator_0_right_2_10_out2_2 = aux_level5_barrel_rotator_0_right_2_10_node_28;
    aux_level5_barrel_rotator_0_right_2_10_out3_3 = aux_level5_barrel_rotator_0_right_2_10_node_29;
    // End IC: RIGHT 2
    aux_level5_barrel_rotator_0_node_19 = aux_level5_barrel_rotator_0_node_18;
    // IC: WHICH WAY
    aux_ic_input_level5_barrel_rotator_0_which_way_17_0 = aux_level5_barrel_rotator_0_left_2_8_out0;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_1 = aux_level5_barrel_rotator_0_left_2_8_out1_1;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_2 = aux_level5_barrel_rotator_0_left_2_8_out2_2;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_3 = aux_level5_barrel_rotator_0_left_2_8_out3_3;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_4 = aux_level5_barrel_rotator_0_right_2_10_out0;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_5 = aux_level5_barrel_rotator_0_right_2_10_out1_1;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_6 = aux_level5_barrel_rotator_0_right_2_10_out2_2;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_7 = aux_level5_barrel_rotator_0_right_2_10_out3_3;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_8 = aux_level5_barrel_rotator_0_node_19;
    aux_level5_barrel_rotator_0_which_way_17_node_8 = aux_ic_input_level5_barrel_rotator_0_which_way_17_8;
    aux_level5_barrel_rotator_0_which_way_17_node_4 = aux_ic_input_level5_barrel_rotator_0_which_way_17_4;
    aux_level5_barrel_rotator_0_which_way_17_node_5 = aux_ic_input_level5_barrel_rotator_0_which_way_17_5;
    aux_level5_barrel_rotator_0_which_way_17_node_6 = aux_ic_input_level5_barrel_rotator_0_which_way_17_6;
    aux_level5_barrel_rotator_0_which_way_17_node_7 = aux_ic_input_level5_barrel_rotator_0_which_way_17_7;
    aux_level5_barrel_rotator_0_which_way_17_node_0 = aux_ic_input_level5_barrel_rotator_0_which_way_17_0;
    aux_level5_barrel_rotator_0_which_way_17_node_1 = aux_ic_input_level5_barrel_rotator_0_which_way_17_1;
    aux_level5_barrel_rotator_0_which_way_17_node_2 = aux_ic_input_level5_barrel_rotator_0_which_way_17_2;
    aux_level5_barrel_rotator_0_which_way_17_node_3 = aux_ic_input_level5_barrel_rotator_0_which_way_17_3;
    aux_level5_barrel_rotator_0_which_way_17_node_21 = aux_level5_barrel_rotator_0_which_way_17_node_8;
    aux_level5_barrel_rotator_0_which_way_17_node_22 = aux_level5_barrel_rotator_0_which_way_17_node_21;
    aux_level5_barrel_rotator_0_which_way_17_node_23 = aux_level5_barrel_rotator_0_which_way_17_node_22;
    aux_level5_barrel_rotator_0_which_way_17_node_13 = aux_level5_barrel_rotator_0_which_way_17_node_4;
    aux_level5_barrel_rotator_0_which_way_17_node_15 = aux_level5_barrel_rotator_0_which_way_17_node_5;
    aux_level5_barrel_rotator_0_which_way_17_node_17 = aux_level5_barrel_rotator_0_which_way_17_node_6;
    aux_level5_barrel_rotator_0_which_way_17_node_19 = aux_level5_barrel_rotator_0_which_way_17_node_7;
    aux_level5_barrel_rotator_0_which_way_17_node_24 = aux_level5_barrel_rotator_0_which_way_17_node_23;
    aux_level5_barrel_rotator_0_which_way_17_node_14 = aux_level5_barrel_rotator_0_which_way_17_node_13;
    aux_level5_barrel_rotator_0_which_way_17_node_16 = aux_level5_barrel_rotator_0_which_way_17_node_15;
    aux_level5_barrel_rotator_0_which_way_17_node_18 = aux_level5_barrel_rotator_0_which_way_17_node_17;
    aux_level5_barrel_rotator_0_which_way_17_node_20 = aux_level5_barrel_rotator_0_which_way_17_node_19;
    aux_level5_barrel_rotator_0_which_way_17_node_25 = aux_level5_barrel_rotator_0_which_way_17_node_24;
    // IC: BIT 0
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_0_9_0 = aux_level5_barrel_rotator_0_which_way_17_node_0;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_0_9_1 = aux_level5_barrel_rotator_0_which_way_17_node_14;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_0_9_2 = aux_level5_barrel_rotator_0_which_way_17_node_25;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_0_9_3 = HIGH;
    aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_0 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_0_9_0;
    aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_1 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_0_9_1;
    aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_3 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_0_9_2;
    aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_4 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_0_9_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_3) == 0) {
        aux_level5_barrel_rotator_0_which_way_17_bit_0_9_mux_2 = aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_0;
    } else if ((aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_3) == 1) {
        aux_level5_barrel_rotator_0_which_way_17_bit_0_9_mux_2 = aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_1;
    } else {
        aux_level5_barrel_rotator_0_which_way_17_bit_0_9_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_6 = aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_4;
    aux_level5_barrel_rotator_0_which_way_17_bit_0_9_and_5 = aux_level5_barrel_rotator_0_which_way_17_bit_0_9_mux_2 && aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_6;
    aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_7 = aux_level5_barrel_rotator_0_which_way_17_bit_0_9_and_5;
    aux_level5_barrel_rotator_0_which_way_17_bit_0_9_out = aux_level5_barrel_rotator_0_which_way_17_bit_0_9_node_7;
    // End IC: BIT 0
    // IC: BIT 1
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_1_10_0 = aux_level5_barrel_rotator_0_which_way_17_node_1;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_1_10_1 = aux_level5_barrel_rotator_0_which_way_17_node_16;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_1_10_2 = aux_level5_barrel_rotator_0_which_way_17_node_24;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_1_10_3 = HIGH;
    aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_0 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_1_10_0;
    aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_1 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_1_10_1;
    aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_3 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_1_10_2;
    aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_4 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_1_10_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_3) == 0) {
        aux_level5_barrel_rotator_0_which_way_17_bit_1_10_mux_2 = aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_0;
    } else if ((aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_3) == 1) {
        aux_level5_barrel_rotator_0_which_way_17_bit_1_10_mux_2 = aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_1;
    } else {
        aux_level5_barrel_rotator_0_which_way_17_bit_1_10_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_6 = aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_4;
    aux_level5_barrel_rotator_0_which_way_17_bit_1_10_and_5 = aux_level5_barrel_rotator_0_which_way_17_bit_1_10_mux_2 && aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_6;
    aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_7 = aux_level5_barrel_rotator_0_which_way_17_bit_1_10_and_5;
    aux_level5_barrel_rotator_0_which_way_17_bit_1_10_out = aux_level5_barrel_rotator_0_which_way_17_bit_1_10_node_7;
    // End IC: BIT 1
    // IC: BIT 2
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_2_11_0 = aux_level5_barrel_rotator_0_which_way_17_node_2;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_2_11_1 = aux_level5_barrel_rotator_0_which_way_17_node_18;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_2_11_2 = aux_level5_barrel_rotator_0_which_way_17_node_23;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_2_11_3 = HIGH;
    aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_0 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_2_11_0;
    aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_1 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_2_11_1;
    aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_3 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_2_11_2;
    aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_4 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_2_11_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_3) == 0) {
        aux_level5_barrel_rotator_0_which_way_17_bit_2_11_mux_2 = aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_0;
    } else if ((aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_3) == 1) {
        aux_level5_barrel_rotator_0_which_way_17_bit_2_11_mux_2 = aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_1;
    } else {
        aux_level5_barrel_rotator_0_which_way_17_bit_2_11_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_6 = aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_4;
    aux_level5_barrel_rotator_0_which_way_17_bit_2_11_and_5 = aux_level5_barrel_rotator_0_which_way_17_bit_2_11_mux_2 && aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_6;
    aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_7 = aux_level5_barrel_rotator_0_which_way_17_bit_2_11_and_5;
    aux_level5_barrel_rotator_0_which_way_17_bit_2_11_out = aux_level5_barrel_rotator_0_which_way_17_bit_2_11_node_7;
    // End IC: BIT 2
    // IC: BIT 3
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_3_12_0 = aux_level5_barrel_rotator_0_which_way_17_node_3;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_3_12_1 = aux_level5_barrel_rotator_0_which_way_17_node_20;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_3_12_2 = aux_level5_barrel_rotator_0_which_way_17_node_22;
    aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_3_12_3 = HIGH;
    aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_0 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_3_12_0;
    aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_1 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_3_12_1;
    aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_3 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_3_12_2;
    aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_4 = aux_ic_input_level5_barrel_rotator_0_which_way_17_bit_3_12_3;
    //Multiplexer
    if ((aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_3) == 0) {
        aux_level5_barrel_rotator_0_which_way_17_bit_3_12_mux_2 = aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_0;
    } else if ((aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_3) == 1) {
        aux_level5_barrel_rotator_0_which_way_17_bit_3_12_mux_2 = aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_1;
    } else {
        aux_level5_barrel_rotator_0_which_way_17_bit_3_12_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_6 = aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_4;
    aux_level5_barrel_rotator_0_which_way_17_bit_3_12_and_5 = aux_level5_barrel_rotator_0_which_way_17_bit_3_12_mux_2 && aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_6;
    aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_7 = aux_level5_barrel_rotator_0_which_way_17_bit_3_12_and_5;
    aux_level5_barrel_rotator_0_which_way_17_bit_3_12_out = aux_level5_barrel_rotator_0_which_way_17_bit_3_12_node_7;
    // End IC: BIT 3
    aux_level5_barrel_rotator_0_which_way_17_node_26 = aux_level5_barrel_rotator_0_which_way_17_bit_0_9_out;
    aux_level5_barrel_rotator_0_which_way_17_node_27 = aux_level5_barrel_rotator_0_which_way_17_bit_1_10_out;
    aux_level5_barrel_rotator_0_which_way_17_node_28 = aux_level5_barrel_rotator_0_which_way_17_bit_2_11_out;
    aux_level5_barrel_rotator_0_which_way_17_node_29 = aux_level5_barrel_rotator_0_which_way_17_bit_3_12_out;
    aux_level5_barrel_rotator_0_which_way_17_out0 = aux_level5_barrel_rotator_0_which_way_17_node_26;
    aux_level5_barrel_rotator_0_which_way_17_out1_1 = aux_level5_barrel_rotator_0_which_way_17_node_27;
    aux_level5_barrel_rotator_0_which_way_17_out2_2 = aux_level5_barrel_rotator_0_which_way_17_node_28;
    aux_level5_barrel_rotator_0_which_way_17_out3_3 = aux_level5_barrel_rotator_0_which_way_17_node_29;
    // End IC: WHICH WAY
    aux_level5_barrel_rotator_0_node_20 = aux_level5_barrel_rotator_0_which_way_17_out0;
    aux_level5_barrel_rotator_0_node_21 = aux_level5_barrel_rotator_0_which_way_17_out1_1;
    aux_level5_barrel_rotator_0_node_22 = aux_level5_barrel_rotator_0_which_way_17_out2_2;
    aux_level5_barrel_rotator_0_node_23 = aux_level5_barrel_rotator_0_which_way_17_out3_3;
    aux_level5_barrel_rotator_0_result0 = aux_level5_barrel_rotator_0_node_20;
    aux_level5_barrel_rotator_0_result1_1 = aux_level5_barrel_rotator_0_node_21;
    aux_level5_barrel_rotator_0_result2_2 = aux_level5_barrel_rotator_0_node_22;
    aux_level5_barrel_rotator_0_result3_3 = aux_level5_barrel_rotator_0_node_23;
    // End IC: LEVEL5_BARREL_ROTATOR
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

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level5_barrel_rotator_0_result0);
    digitalWrite(led2_1, aux_level5_barrel_rotator_0_result1_1);
    digitalWrite(led3_1, aux_level5_barrel_rotator_0_result2_2);
    digitalWrite(led4_1, aux_level5_barrel_rotator_0_result3_3);
}
