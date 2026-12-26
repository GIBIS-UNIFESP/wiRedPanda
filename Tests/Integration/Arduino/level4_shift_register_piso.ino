// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 7/18 pins
//


#include <elapsedMillis.h>
/* ========= Inputs ========== */
const int input_switch1 = A0;
const int input_switch2 = A1;
const int input_switch3 = A2;
const int input_switch4 = A3;
const int input_switch5 = A4;
const int input_switch6 = A5;

/* ========= Outputs ========== */
const int led1_1 = 2;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
// IC: LEVEL4_SHIFT_REGISTER_PISO
bool aux_level4_shift_register_piso_0_serialout = LOW;
bool aux_level4_shift_register_piso_0_node_0 = LOW;
bool aux_level4_shift_register_piso_0_node_1 = LOW;
bool aux_level4_shift_register_piso_0_node_2 = LOW;
bool aux_level4_shift_register_piso_0_node_3 = LOW;
bool aux_level4_shift_register_piso_0_node_4 = LOW;
bool aux_level4_shift_register_piso_0_node_5 = LOW;
// IC: SHIFT OR LOAD
bool aux_level4_shift_register_piso_0_shift_or_load_7_out0 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_out1_1 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_out2_2 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_out3_3 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_0 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_1 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_2 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_3 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_4 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_5 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_6 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_7 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_8 = LOW;
// IC: BIT 0
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_out = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_0 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_1 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_mux_2 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_3 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_4 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_and_5 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_6 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_7 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_3 = LOW;
// End IC: BIT 0
// IC: BIT 1
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_out = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_0 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_1 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_mux_2 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_3 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_4 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_and_5 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_6 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_7 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_3 = LOW;
// End IC: BIT 1
// IC: BIT 2
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_out = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_0 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_1 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_mux_2 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_3 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_4 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_and_5 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_6 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_7 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_3 = LOW;
// End IC: BIT 2
// IC: BIT 3
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_out = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_0 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_1 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_mux_2 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_3 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_4 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_and_5 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_6 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_7 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_3 = LOW;
// End IC: BIT 3
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_13 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_14 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_15 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_16 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_17 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_18 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_19 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_20 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_21 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_22 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_23 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_24 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_25 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_26 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_27 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_28 = LOW;
bool aux_level4_shift_register_piso_0_shift_or_load_7_node_29 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_3 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_4 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_5 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_6 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_7 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_8 = LOW;
// End IC: SHIFT OR LOAD
// IC: BIT 0
bool aux_level4_shift_register_piso_0_bit_0_8_q = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_q_bar_1 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_0 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_1 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_2 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_3 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_not_4 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_not_5 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_not_6 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_not_7 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_and_8 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_and_9 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_or_10 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_or_11 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_nor_12 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_nor_13 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_14 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_15 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_and_16 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_and_17 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_or_18 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_or_19 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_nor_20 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_nor_21 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_22 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_23 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_24 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_25 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_26 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_27 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_28 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_29 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_30 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_31 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_32 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_33 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_34 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_35 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_36 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_37 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_38 = LOW;
bool aux_level4_shift_register_piso_0_bit_0_8_node_39 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_0_8_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_0_8_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_0_8_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_0_8_3 = LOW;
// End IC: BIT 0
// IC: BIT 1
bool aux_level4_shift_register_piso_0_bit_1_9_q = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_q_bar_1 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_0 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_1 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_2 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_3 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_not_4 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_not_5 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_not_6 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_not_7 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_and_8 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_and_9 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_or_10 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_or_11 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_nor_12 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_nor_13 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_14 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_15 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_and_16 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_and_17 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_or_18 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_or_19 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_nor_20 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_nor_21 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_22 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_23 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_24 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_25 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_26 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_27 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_28 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_29 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_30 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_31 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_32 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_33 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_34 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_35 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_36 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_37 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_38 = LOW;
bool aux_level4_shift_register_piso_0_bit_1_9_node_39 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_1_9_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_1_9_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_1_9_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_1_9_3 = LOW;
// End IC: BIT 1
// IC: BIT 2
bool aux_level4_shift_register_piso_0_bit_2_10_q = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_q_bar_1 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_0 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_1 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_2 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_3 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_not_4 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_not_5 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_not_6 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_not_7 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_and_8 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_and_9 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_or_10 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_or_11 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_nor_12 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_nor_13 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_14 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_15 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_and_16 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_and_17 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_or_18 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_or_19 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_nor_20 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_nor_21 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_22 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_23 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_24 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_25 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_26 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_27 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_28 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_29 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_30 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_31 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_32 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_33 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_34 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_35 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_36 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_37 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_38 = LOW;
bool aux_level4_shift_register_piso_0_bit_2_10_node_39 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_2_10_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_2_10_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_2_10_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_2_10_3 = LOW;
// End IC: BIT 2
// IC: BIT 3
bool aux_level4_shift_register_piso_0_bit_3_11_q = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_q_bar_1 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_0 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_1 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_2 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_3 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_not_4 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_not_5 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_not_6 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_not_7 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_and_8 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_and_9 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_or_10 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_or_11 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_nor_12 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_nor_13 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_14 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_15 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_and_16 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_and_17 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_or_18 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_or_19 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_nor_20 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_nor_21 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_22 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_23 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_24 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_25 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_26 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_27 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_28 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_29 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_30 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_31 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_32 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_33 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_34 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_35 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_36 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_37 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_38 = LOW;
bool aux_level4_shift_register_piso_0_bit_3_11_node_39 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_3_11_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_3_11_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_3_11_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_bit_3_11_3 = LOW;
// End IC: BIT 3
bool aux_level4_shift_register_piso_0_node_12 = LOW;
bool aux_level4_shift_register_piso_0_node_13 = LOW;
bool aux_level4_shift_register_piso_0_node_14 = LOW;
bool aux_level4_shift_register_piso_0_node_15 = LOW;
bool aux_level4_shift_register_piso_0_node_16 = LOW;
bool aux_level4_shift_register_piso_0_node_17 = LOW;
bool aux_level4_shift_register_piso_0_node_18 = LOW;
bool aux_level4_shift_register_piso_0_node_19 = LOW;
bool aux_level4_shift_register_piso_0_node_20 = LOW;
bool aux_level4_shift_register_piso_0_node_21 = LOW;
bool aux_level4_shift_register_piso_0_node_22 = LOW;
bool aux_level4_shift_register_piso_0_node_23 = LOW;
bool aux_level4_shift_register_piso_0_node_24 = LOW;
bool aux_level4_shift_register_piso_0_node_25 = LOW;
bool aux_level4_shift_register_piso_0_node_26 = LOW;
bool aux_level4_shift_register_piso_0_node_27 = LOW;
bool aux_level4_shift_register_piso_0_node_28 = LOW;
bool aux_level4_shift_register_piso_0_node_29 = LOW;
bool aux_level4_shift_register_piso_0_node_30 = LOW;
bool aux_level4_shift_register_piso_0_node_31 = LOW;
bool aux_level4_shift_register_piso_0_node_32 = LOW;
bool aux_level4_shift_register_piso_0_node_33 = LOW;
bool aux_level4_shift_register_piso_0_node_34 = LOW;
bool aux_level4_shift_register_piso_0_node_35 = LOW;
bool aux_level4_shift_register_piso_0_node_36 = LOW;
bool aux_level4_shift_register_piso_0_node_37 = LOW;
bool aux_level4_shift_register_piso_0_node_38 = LOW;
bool aux_level4_shift_register_piso_0_node_39 = LOW;
bool aux_level4_shift_register_piso_0_node_40 = LOW;
bool aux_level4_shift_register_piso_0_node_41 = LOW;
bool aux_level4_shift_register_piso_0_node_42 = LOW;
bool aux_level4_shift_register_piso_0_node_43 = LOW;
bool aux_level4_shift_register_piso_0_node_44 = LOW;
bool aux_level4_shift_register_piso_0_node_45 = LOW;
bool aux_level4_shift_register_piso_0_node_46 = LOW;
bool aux_level4_shift_register_piso_0_node_47 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_3 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_4 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_5 = LOW;
// End IC: LEVEL4_SHIFT_REGISTER_PISO

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(input_switch6, INPUT);
    pinMode(led1_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL4_SHIFT_REGISTER_PISO
    aux_ic_input_level4_shift_register_piso_0_0 = input_switch1_val;
    aux_ic_input_level4_shift_register_piso_0_1 = input_switch2_val;
    aux_ic_input_level4_shift_register_piso_0_2 = input_switch3_val;
    aux_ic_input_level4_shift_register_piso_0_3 = input_switch4_val;
    aux_ic_input_level4_shift_register_piso_0_4 = input_switch5_val;
    aux_ic_input_level4_shift_register_piso_0_5 = input_switch6_val;
    aux_level4_shift_register_piso_0_node_0 = aux_ic_input_level4_shift_register_piso_0_0;
    aux_level4_shift_register_piso_0_node_1 = aux_ic_input_level4_shift_register_piso_0_1;
    aux_level4_shift_register_piso_0_node_2 = aux_ic_input_level4_shift_register_piso_0_2;
    aux_level4_shift_register_piso_0_node_3 = aux_ic_input_level4_shift_register_piso_0_3;
    aux_level4_shift_register_piso_0_node_4 = aux_ic_input_level4_shift_register_piso_0_4;
    aux_level4_shift_register_piso_0_node_5 = aux_ic_input_level4_shift_register_piso_0_5;
    aux_level4_shift_register_piso_0_node_14 = aux_level4_shift_register_piso_0_node_0;
    aux_level4_shift_register_piso_0_node_15 = aux_level4_shift_register_piso_0_node_14;
    aux_level4_shift_register_piso_0_node_16 = aux_level4_shift_register_piso_0_node_15;
    aux_level4_shift_register_piso_0_node_17 = aux_level4_shift_register_piso_0_node_16;
    aux_level4_shift_register_piso_0_node_18 = aux_level4_shift_register_piso_0_node_17;
    // IC: BIT 1
    aux_ic_input_level4_shift_register_piso_0_bit_1_9_0 = aux_level4_shift_register_piso_0_node_26;
    aux_ic_input_level4_shift_register_piso_0_bit_1_9_1 = aux_level4_shift_register_piso_0_node_16;
    aux_ic_input_level4_shift_register_piso_0_bit_1_9_2 = HIGH;
    aux_ic_input_level4_shift_register_piso_0_bit_1_9_3 = HIGH;
    aux_level4_shift_register_piso_0_bit_1_9_node_1 = aux_ic_input_level4_shift_register_piso_0_bit_1_9_1;
    aux_level4_shift_register_piso_0_bit_1_9_node_0 = aux_ic_input_level4_shift_register_piso_0_bit_1_9_0;
    aux_level4_shift_register_piso_0_bit_1_9_node_3 = aux_ic_input_level4_shift_register_piso_0_bit_1_9_3;
    aux_level4_shift_register_piso_0_bit_1_9_node_2 = aux_ic_input_level4_shift_register_piso_0_bit_1_9_2;
    aux_level4_shift_register_piso_0_bit_1_9_node_24 = aux_level4_shift_register_piso_0_bit_1_9_node_1;
    aux_level4_shift_register_piso_0_bit_1_9_not_4 = !aux_level4_shift_register_piso_0_bit_1_9_node_24;
    aux_level4_shift_register_piso_0_bit_1_9_node_14 = aux_level4_shift_register_piso_0_bit_1_9_node_0;
    aux_level4_shift_register_piso_0_bit_1_9_not_6 = !aux_level4_shift_register_piso_0_bit_1_9_node_3;
    aux_level4_shift_register_piso_0_bit_1_9_node_15 = aux_level4_shift_register_piso_0_bit_1_9_node_14;
    aux_level4_shift_register_piso_0_bit_1_9_node_25 = aux_level4_shift_register_piso_0_bit_1_9_not_4;
    aux_level4_shift_register_piso_0_bit_1_9_not_7 = !aux_level4_shift_register_piso_0_bit_1_9_node_15;
    aux_level4_shift_register_piso_0_bit_1_9_node_27 = aux_level4_shift_register_piso_0_bit_1_9_node_25;
    aux_level4_shift_register_piso_0_bit_1_9_node_36 = aux_level4_shift_register_piso_0_bit_1_9_not_6;
    aux_level4_shift_register_piso_0_bit_1_9_not_5 = !aux_level4_shift_register_piso_0_bit_1_9_node_2;
    aux_level4_shift_register_piso_0_bit_1_9_and_9 = aux_level4_shift_register_piso_0_bit_1_9_node_27 && aux_level4_shift_register_piso_0_bit_1_9_not_7;
    aux_level4_shift_register_piso_0_bit_1_9_node_28 = aux_level4_shift_register_piso_0_bit_1_9_node_24;
    aux_level4_shift_register_piso_0_bit_1_9_node_37 = aux_level4_shift_register_piso_0_bit_1_9_node_36;
    aux_level4_shift_register_piso_0_bit_1_9_or_11 = aux_level4_shift_register_piso_0_bit_1_9_and_9 || aux_level4_shift_register_piso_0_bit_1_9_node_37;
    aux_level4_shift_register_piso_0_bit_1_9_node_29 = aux_level4_shift_register_piso_0_bit_1_9_node_28;
    aux_level4_shift_register_piso_0_bit_1_9_node_32 = aux_level4_shift_register_piso_0_bit_1_9_not_5;
    aux_level4_shift_register_piso_0_bit_1_9_nor_13 = !(aux_level4_shift_register_piso_0_bit_1_9_nor_12 || aux_level4_shift_register_piso_0_bit_1_9_or_11);
    aux_level4_shift_register_piso_0_bit_1_9_node_30 = aux_level4_shift_register_piso_0_bit_1_9_node_29;
    aux_level4_shift_register_piso_0_bit_1_9_node_34 = aux_level4_shift_register_piso_0_bit_1_9_node_32;
    aux_level4_shift_register_piso_0_bit_1_9_and_17 = aux_level4_shift_register_piso_0_bit_1_9_nor_13 && aux_level4_shift_register_piso_0_bit_1_9_node_30;
    aux_level4_shift_register_piso_0_bit_1_9_node_26 = aux_level4_shift_register_piso_0_bit_1_9_node_25;
    aux_level4_shift_register_piso_0_bit_1_9_node_35 = aux_level4_shift_register_piso_0_bit_1_9_node_34;
    aux_level4_shift_register_piso_0_bit_1_9_node_38 = aux_level4_shift_register_piso_0_bit_1_9_node_36;
    aux_level4_shift_register_piso_0_bit_1_9_and_8 = aux_level4_shift_register_piso_0_bit_1_9_node_14 && aux_level4_shift_register_piso_0_bit_1_9_node_26;
    aux_level4_shift_register_piso_0_bit_1_9_and_16 = aux_level4_shift_register_piso_0_bit_1_9_nor_12 && aux_level4_shift_register_piso_0_bit_1_9_node_31;
    aux_level4_shift_register_piso_0_bit_1_9_or_18 = aux_level4_shift_register_piso_0_bit_1_9_and_17 || aux_level4_shift_register_piso_0_bit_1_9_node_35;
    aux_level4_shift_register_piso_0_bit_1_9_node_33 = aux_level4_shift_register_piso_0_bit_1_9_node_32;
    aux_level4_shift_register_piso_0_bit_1_9_node_39 = aux_level4_shift_register_piso_0_bit_1_9_node_38;
    aux_level4_shift_register_piso_0_bit_1_9_or_10 = aux_level4_shift_register_piso_0_bit_1_9_and_8 || aux_level4_shift_register_piso_0_bit_1_9_node_33;
    aux_level4_shift_register_piso_0_bit_1_9_or_19 = aux_level4_shift_register_piso_0_bit_1_9_and_16 || aux_level4_shift_register_piso_0_bit_1_9_node_39;
    aux_level4_shift_register_piso_0_bit_1_9_nor_21 = !(aux_level4_shift_register_piso_0_bit_1_9_nor_20 || aux_level4_shift_register_piso_0_bit_1_9_or_18);
    aux_level4_shift_register_piso_0_bit_1_9_nor_12 = !(aux_level4_shift_register_piso_0_bit_1_9_or_10 || aux_level4_shift_register_piso_0_bit_1_9_nor_13);
    aux_level4_shift_register_piso_0_bit_1_9_nor_20 = !(aux_level4_shift_register_piso_0_bit_1_9_or_19 || aux_level4_shift_register_piso_0_bit_1_9_nor_21);
    aux_level4_shift_register_piso_0_bit_1_9_node_22 = aux_level4_shift_register_piso_0_bit_1_9_nor_20;
    aux_level4_shift_register_piso_0_bit_1_9_node_23 = aux_level4_shift_register_piso_0_bit_1_9_nor_21;
    aux_level4_shift_register_piso_0_bit_1_9_node_31 = aux_level4_shift_register_piso_0_bit_1_9_node_30;
    aux_level4_shift_register_piso_0_bit_1_9_q = aux_level4_shift_register_piso_0_bit_1_9_node_22;
    aux_level4_shift_register_piso_0_bit_1_9_q_bar_1 = aux_level4_shift_register_piso_0_bit_1_9_node_23;
    // End IC: BIT 1
    // IC: BIT 2
    aux_ic_input_level4_shift_register_piso_0_bit_2_10_0 = aux_level4_shift_register_piso_0_node_34;
    aux_ic_input_level4_shift_register_piso_0_bit_2_10_1 = aux_level4_shift_register_piso_0_node_17;
    aux_ic_input_level4_shift_register_piso_0_bit_2_10_2 = HIGH;
    aux_ic_input_level4_shift_register_piso_0_bit_2_10_3 = HIGH;
    aux_level4_shift_register_piso_0_bit_2_10_node_1 = aux_ic_input_level4_shift_register_piso_0_bit_2_10_1;
    aux_level4_shift_register_piso_0_bit_2_10_node_0 = aux_ic_input_level4_shift_register_piso_0_bit_2_10_0;
    aux_level4_shift_register_piso_0_bit_2_10_node_3 = aux_ic_input_level4_shift_register_piso_0_bit_2_10_3;
    aux_level4_shift_register_piso_0_bit_2_10_node_2 = aux_ic_input_level4_shift_register_piso_0_bit_2_10_2;
    aux_level4_shift_register_piso_0_bit_2_10_node_24 = aux_level4_shift_register_piso_0_bit_2_10_node_1;
    aux_level4_shift_register_piso_0_bit_2_10_not_4 = !aux_level4_shift_register_piso_0_bit_2_10_node_24;
    aux_level4_shift_register_piso_0_bit_2_10_node_14 = aux_level4_shift_register_piso_0_bit_2_10_node_0;
    aux_level4_shift_register_piso_0_bit_2_10_not_6 = !aux_level4_shift_register_piso_0_bit_2_10_node_3;
    aux_level4_shift_register_piso_0_bit_2_10_node_15 = aux_level4_shift_register_piso_0_bit_2_10_node_14;
    aux_level4_shift_register_piso_0_bit_2_10_node_25 = aux_level4_shift_register_piso_0_bit_2_10_not_4;
    aux_level4_shift_register_piso_0_bit_2_10_not_7 = !aux_level4_shift_register_piso_0_bit_2_10_node_15;
    aux_level4_shift_register_piso_0_bit_2_10_node_27 = aux_level4_shift_register_piso_0_bit_2_10_node_25;
    aux_level4_shift_register_piso_0_bit_2_10_node_36 = aux_level4_shift_register_piso_0_bit_2_10_not_6;
    aux_level4_shift_register_piso_0_bit_2_10_not_5 = !aux_level4_shift_register_piso_0_bit_2_10_node_2;
    aux_level4_shift_register_piso_0_bit_2_10_and_9 = aux_level4_shift_register_piso_0_bit_2_10_node_27 && aux_level4_shift_register_piso_0_bit_2_10_not_7;
    aux_level4_shift_register_piso_0_bit_2_10_node_28 = aux_level4_shift_register_piso_0_bit_2_10_node_24;
    aux_level4_shift_register_piso_0_bit_2_10_node_37 = aux_level4_shift_register_piso_0_bit_2_10_node_36;
    aux_level4_shift_register_piso_0_bit_2_10_or_11 = aux_level4_shift_register_piso_0_bit_2_10_and_9 || aux_level4_shift_register_piso_0_bit_2_10_node_37;
    aux_level4_shift_register_piso_0_bit_2_10_node_29 = aux_level4_shift_register_piso_0_bit_2_10_node_28;
    aux_level4_shift_register_piso_0_bit_2_10_node_32 = aux_level4_shift_register_piso_0_bit_2_10_not_5;
    aux_level4_shift_register_piso_0_bit_2_10_nor_13 = !(aux_level4_shift_register_piso_0_bit_2_10_nor_12 || aux_level4_shift_register_piso_0_bit_2_10_or_11);
    aux_level4_shift_register_piso_0_bit_2_10_node_30 = aux_level4_shift_register_piso_0_bit_2_10_node_29;
    aux_level4_shift_register_piso_0_bit_2_10_node_34 = aux_level4_shift_register_piso_0_bit_2_10_node_32;
    aux_level4_shift_register_piso_0_bit_2_10_and_17 = aux_level4_shift_register_piso_0_bit_2_10_nor_13 && aux_level4_shift_register_piso_0_bit_2_10_node_30;
    aux_level4_shift_register_piso_0_bit_2_10_node_26 = aux_level4_shift_register_piso_0_bit_2_10_node_25;
    aux_level4_shift_register_piso_0_bit_2_10_node_35 = aux_level4_shift_register_piso_0_bit_2_10_node_34;
    aux_level4_shift_register_piso_0_bit_2_10_node_38 = aux_level4_shift_register_piso_0_bit_2_10_node_36;
    aux_level4_shift_register_piso_0_bit_2_10_and_8 = aux_level4_shift_register_piso_0_bit_2_10_node_14 && aux_level4_shift_register_piso_0_bit_2_10_node_26;
    aux_level4_shift_register_piso_0_bit_2_10_and_16 = aux_level4_shift_register_piso_0_bit_2_10_nor_12 && aux_level4_shift_register_piso_0_bit_2_10_node_31;
    aux_level4_shift_register_piso_0_bit_2_10_or_18 = aux_level4_shift_register_piso_0_bit_2_10_and_17 || aux_level4_shift_register_piso_0_bit_2_10_node_35;
    aux_level4_shift_register_piso_0_bit_2_10_node_33 = aux_level4_shift_register_piso_0_bit_2_10_node_32;
    aux_level4_shift_register_piso_0_bit_2_10_node_39 = aux_level4_shift_register_piso_0_bit_2_10_node_38;
    aux_level4_shift_register_piso_0_bit_2_10_or_10 = aux_level4_shift_register_piso_0_bit_2_10_and_8 || aux_level4_shift_register_piso_0_bit_2_10_node_33;
    aux_level4_shift_register_piso_0_bit_2_10_or_19 = aux_level4_shift_register_piso_0_bit_2_10_and_16 || aux_level4_shift_register_piso_0_bit_2_10_node_39;
    aux_level4_shift_register_piso_0_bit_2_10_nor_21 = !(aux_level4_shift_register_piso_0_bit_2_10_nor_20 || aux_level4_shift_register_piso_0_bit_2_10_or_18);
    aux_level4_shift_register_piso_0_bit_2_10_nor_12 = !(aux_level4_shift_register_piso_0_bit_2_10_or_10 || aux_level4_shift_register_piso_0_bit_2_10_nor_13);
    aux_level4_shift_register_piso_0_bit_2_10_nor_20 = !(aux_level4_shift_register_piso_0_bit_2_10_or_19 || aux_level4_shift_register_piso_0_bit_2_10_nor_21);
    aux_level4_shift_register_piso_0_bit_2_10_node_22 = aux_level4_shift_register_piso_0_bit_2_10_nor_20;
    aux_level4_shift_register_piso_0_bit_2_10_node_23 = aux_level4_shift_register_piso_0_bit_2_10_nor_21;
    aux_level4_shift_register_piso_0_bit_2_10_node_31 = aux_level4_shift_register_piso_0_bit_2_10_node_30;
    aux_level4_shift_register_piso_0_bit_2_10_q = aux_level4_shift_register_piso_0_bit_2_10_node_22;
    aux_level4_shift_register_piso_0_bit_2_10_q_bar_1 = aux_level4_shift_register_piso_0_bit_2_10_node_23;
    // End IC: BIT 2
    // IC: BIT 3
    aux_ic_input_level4_shift_register_piso_0_bit_3_11_0 = aux_level4_shift_register_piso_0_node_42;
    aux_ic_input_level4_shift_register_piso_0_bit_3_11_1 = aux_level4_shift_register_piso_0_node_18;
    aux_ic_input_level4_shift_register_piso_0_bit_3_11_2 = HIGH;
    aux_ic_input_level4_shift_register_piso_0_bit_3_11_3 = HIGH;
    aux_level4_shift_register_piso_0_bit_3_11_node_1 = aux_ic_input_level4_shift_register_piso_0_bit_3_11_1;
    aux_level4_shift_register_piso_0_bit_3_11_node_0 = aux_ic_input_level4_shift_register_piso_0_bit_3_11_0;
    aux_level4_shift_register_piso_0_bit_3_11_node_3 = aux_ic_input_level4_shift_register_piso_0_bit_3_11_3;
    aux_level4_shift_register_piso_0_bit_3_11_node_2 = aux_ic_input_level4_shift_register_piso_0_bit_3_11_2;
    aux_level4_shift_register_piso_0_bit_3_11_node_24 = aux_level4_shift_register_piso_0_bit_3_11_node_1;
    aux_level4_shift_register_piso_0_bit_3_11_not_4 = !aux_level4_shift_register_piso_0_bit_3_11_node_24;
    aux_level4_shift_register_piso_0_bit_3_11_node_14 = aux_level4_shift_register_piso_0_bit_3_11_node_0;
    aux_level4_shift_register_piso_0_bit_3_11_not_6 = !aux_level4_shift_register_piso_0_bit_3_11_node_3;
    aux_level4_shift_register_piso_0_bit_3_11_node_15 = aux_level4_shift_register_piso_0_bit_3_11_node_14;
    aux_level4_shift_register_piso_0_bit_3_11_node_25 = aux_level4_shift_register_piso_0_bit_3_11_not_4;
    aux_level4_shift_register_piso_0_bit_3_11_not_7 = !aux_level4_shift_register_piso_0_bit_3_11_node_15;
    aux_level4_shift_register_piso_0_bit_3_11_node_27 = aux_level4_shift_register_piso_0_bit_3_11_node_25;
    aux_level4_shift_register_piso_0_bit_3_11_node_36 = aux_level4_shift_register_piso_0_bit_3_11_not_6;
    aux_level4_shift_register_piso_0_bit_3_11_not_5 = !aux_level4_shift_register_piso_0_bit_3_11_node_2;
    aux_level4_shift_register_piso_0_bit_3_11_and_9 = aux_level4_shift_register_piso_0_bit_3_11_node_27 && aux_level4_shift_register_piso_0_bit_3_11_not_7;
    aux_level4_shift_register_piso_0_bit_3_11_node_28 = aux_level4_shift_register_piso_0_bit_3_11_node_24;
    aux_level4_shift_register_piso_0_bit_3_11_node_37 = aux_level4_shift_register_piso_0_bit_3_11_node_36;
    aux_level4_shift_register_piso_0_bit_3_11_or_11 = aux_level4_shift_register_piso_0_bit_3_11_and_9 || aux_level4_shift_register_piso_0_bit_3_11_node_37;
    aux_level4_shift_register_piso_0_bit_3_11_node_29 = aux_level4_shift_register_piso_0_bit_3_11_node_28;
    aux_level4_shift_register_piso_0_bit_3_11_node_32 = aux_level4_shift_register_piso_0_bit_3_11_not_5;
    aux_level4_shift_register_piso_0_bit_3_11_nor_13 = !(aux_level4_shift_register_piso_0_bit_3_11_nor_12 || aux_level4_shift_register_piso_0_bit_3_11_or_11);
    aux_level4_shift_register_piso_0_bit_3_11_node_30 = aux_level4_shift_register_piso_0_bit_3_11_node_29;
    aux_level4_shift_register_piso_0_bit_3_11_node_34 = aux_level4_shift_register_piso_0_bit_3_11_node_32;
    aux_level4_shift_register_piso_0_bit_3_11_and_17 = aux_level4_shift_register_piso_0_bit_3_11_nor_13 && aux_level4_shift_register_piso_0_bit_3_11_node_30;
    aux_level4_shift_register_piso_0_bit_3_11_node_26 = aux_level4_shift_register_piso_0_bit_3_11_node_25;
    aux_level4_shift_register_piso_0_bit_3_11_node_35 = aux_level4_shift_register_piso_0_bit_3_11_node_34;
    aux_level4_shift_register_piso_0_bit_3_11_node_38 = aux_level4_shift_register_piso_0_bit_3_11_node_36;
    aux_level4_shift_register_piso_0_bit_3_11_and_8 = aux_level4_shift_register_piso_0_bit_3_11_node_14 && aux_level4_shift_register_piso_0_bit_3_11_node_26;
    aux_level4_shift_register_piso_0_bit_3_11_and_16 = aux_level4_shift_register_piso_0_bit_3_11_nor_12 && aux_level4_shift_register_piso_0_bit_3_11_node_31;
    aux_level4_shift_register_piso_0_bit_3_11_or_18 = aux_level4_shift_register_piso_0_bit_3_11_and_17 || aux_level4_shift_register_piso_0_bit_3_11_node_35;
    aux_level4_shift_register_piso_0_bit_3_11_node_33 = aux_level4_shift_register_piso_0_bit_3_11_node_32;
    aux_level4_shift_register_piso_0_bit_3_11_node_39 = aux_level4_shift_register_piso_0_bit_3_11_node_38;
    aux_level4_shift_register_piso_0_bit_3_11_or_10 = aux_level4_shift_register_piso_0_bit_3_11_and_8 || aux_level4_shift_register_piso_0_bit_3_11_node_33;
    aux_level4_shift_register_piso_0_bit_3_11_or_19 = aux_level4_shift_register_piso_0_bit_3_11_and_16 || aux_level4_shift_register_piso_0_bit_3_11_node_39;
    aux_level4_shift_register_piso_0_bit_3_11_nor_21 = !(aux_level4_shift_register_piso_0_bit_3_11_nor_20 || aux_level4_shift_register_piso_0_bit_3_11_or_18);
    aux_level4_shift_register_piso_0_bit_3_11_nor_12 = !(aux_level4_shift_register_piso_0_bit_3_11_or_10 || aux_level4_shift_register_piso_0_bit_3_11_nor_13);
    aux_level4_shift_register_piso_0_bit_3_11_nor_20 = !(aux_level4_shift_register_piso_0_bit_3_11_or_19 || aux_level4_shift_register_piso_0_bit_3_11_nor_21);
    aux_level4_shift_register_piso_0_bit_3_11_node_22 = aux_level4_shift_register_piso_0_bit_3_11_nor_20;
    aux_level4_shift_register_piso_0_bit_3_11_node_23 = aux_level4_shift_register_piso_0_bit_3_11_nor_21;
    aux_level4_shift_register_piso_0_bit_3_11_node_31 = aux_level4_shift_register_piso_0_bit_3_11_node_30;
    aux_level4_shift_register_piso_0_bit_3_11_q = aux_level4_shift_register_piso_0_bit_3_11_node_22;
    aux_level4_shift_register_piso_0_bit_3_11_q_bar_1 = aux_level4_shift_register_piso_0_bit_3_11_node_23;
    // End IC: BIT 3
    aux_level4_shift_register_piso_0_node_27 = aux_level4_shift_register_piso_0_bit_1_9_q;
    aux_level4_shift_register_piso_0_node_35 = aux_level4_shift_register_piso_0_bit_2_10_q;
    aux_level4_shift_register_piso_0_node_43 = aux_level4_shift_register_piso_0_bit_3_11_q;
    aux_level4_shift_register_piso_0_node_28 = aux_level4_shift_register_piso_0_node_27;
    aux_level4_shift_register_piso_0_node_36 = aux_level4_shift_register_piso_0_node_35;
    aux_level4_shift_register_piso_0_node_44 = aux_level4_shift_register_piso_0_node_43;
    aux_level4_shift_register_piso_0_node_12 = aux_level4_shift_register_piso_0_node_1;
    aux_level4_shift_register_piso_0_node_19 = aux_level4_shift_register_piso_0_node_2;
    aux_level4_shift_register_piso_0_node_23 = aux_level4_shift_register_piso_0_node_3;
    aux_level4_shift_register_piso_0_node_29 = aux_level4_shift_register_piso_0_node_28;
    aux_level4_shift_register_piso_0_node_31 = aux_level4_shift_register_piso_0_node_4;
    aux_level4_shift_register_piso_0_node_37 = aux_level4_shift_register_piso_0_node_36;
    aux_level4_shift_register_piso_0_node_39 = aux_level4_shift_register_piso_0_node_5;
    aux_level4_shift_register_piso_0_node_45 = aux_level4_shift_register_piso_0_node_44;
    aux_level4_shift_register_piso_0_node_13 = aux_level4_shift_register_piso_0_node_12;
    aux_level4_shift_register_piso_0_node_20 = aux_level4_shift_register_piso_0_node_19;
    aux_level4_shift_register_piso_0_node_24 = aux_level4_shift_register_piso_0_node_23;
    aux_level4_shift_register_piso_0_node_30 = aux_level4_shift_register_piso_0_node_29;
    aux_level4_shift_register_piso_0_node_32 = aux_level4_shift_register_piso_0_node_31;
    aux_level4_shift_register_piso_0_node_38 = aux_level4_shift_register_piso_0_node_37;
    aux_level4_shift_register_piso_0_node_40 = aux_level4_shift_register_piso_0_node_39;
    aux_level4_shift_register_piso_0_node_46 = aux_level4_shift_register_piso_0_node_45;
    // IC: SHIFT OR LOAD
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_0 = aux_level4_shift_register_piso_0_node_30;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_1 = aux_level4_shift_register_piso_0_node_38;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_2 = aux_level4_shift_register_piso_0_node_46;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_3 = LOW;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_4 = aux_level4_shift_register_piso_0_node_20;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_5 = aux_level4_shift_register_piso_0_node_24;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_6 = aux_level4_shift_register_piso_0_node_32;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_7 = aux_level4_shift_register_piso_0_node_40;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_8 = aux_level4_shift_register_piso_0_node_13;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_8 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_8;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_4 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_4;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_5 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_5;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_6 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_6;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_7 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_7;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_0 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_0;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_1 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_1;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_2 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_2;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_3 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_3;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_21 = aux_level4_shift_register_piso_0_shift_or_load_7_node_8;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_22 = aux_level4_shift_register_piso_0_shift_or_load_7_node_21;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_23 = aux_level4_shift_register_piso_0_shift_or_load_7_node_22;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_13 = aux_level4_shift_register_piso_0_shift_or_load_7_node_4;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_15 = aux_level4_shift_register_piso_0_shift_or_load_7_node_5;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_17 = aux_level4_shift_register_piso_0_shift_or_load_7_node_6;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_19 = aux_level4_shift_register_piso_0_shift_or_load_7_node_7;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_24 = aux_level4_shift_register_piso_0_shift_or_load_7_node_23;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_14 = aux_level4_shift_register_piso_0_shift_or_load_7_node_13;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_16 = aux_level4_shift_register_piso_0_shift_or_load_7_node_15;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_18 = aux_level4_shift_register_piso_0_shift_or_load_7_node_17;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_20 = aux_level4_shift_register_piso_0_shift_or_load_7_node_19;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_25 = aux_level4_shift_register_piso_0_shift_or_load_7_node_24;
    // IC: BIT 0
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_0 = aux_level4_shift_register_piso_0_shift_or_load_7_node_0;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_1 = aux_level4_shift_register_piso_0_shift_or_load_7_node_14;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_2 = aux_level4_shift_register_piso_0_shift_or_load_7_node_25;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_3 = HIGH;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_0 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_0;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_1 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_1;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_3 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_2;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_4 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_3;
    //Multiplexer
    if ((aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_3) == 0) {
        aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_mux_2 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_0;
    } else if ((aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_3) == 1) {
        aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_mux_2 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_1;
    } else {
        aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_6 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_4;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_and_5 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_mux_2 && aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_6;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_7 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_and_5;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_out = aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_node_7;
    // End IC: BIT 0
    // IC: BIT 1
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_0 = aux_level4_shift_register_piso_0_shift_or_load_7_node_1;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_1 = aux_level4_shift_register_piso_0_shift_or_load_7_node_16;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_2 = aux_level4_shift_register_piso_0_shift_or_load_7_node_24;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_3 = HIGH;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_0 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_0;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_1 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_1;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_3 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_2;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_4 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_3;
    //Multiplexer
    if ((aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_3) == 0) {
        aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_mux_2 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_0;
    } else if ((aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_3) == 1) {
        aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_mux_2 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_1;
    } else {
        aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_6 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_4;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_and_5 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_mux_2 && aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_6;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_7 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_and_5;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_out = aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_node_7;
    // End IC: BIT 1
    // IC: BIT 2
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_0 = aux_level4_shift_register_piso_0_shift_or_load_7_node_2;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_1 = aux_level4_shift_register_piso_0_shift_or_load_7_node_18;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_2 = aux_level4_shift_register_piso_0_shift_or_load_7_node_23;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_3 = HIGH;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_0 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_0;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_1 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_1;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_3 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_2;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_4 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_3;
    //Multiplexer
    if ((aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_3) == 0) {
        aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_mux_2 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_0;
    } else if ((aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_3) == 1) {
        aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_mux_2 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_1;
    } else {
        aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_6 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_4;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_and_5 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_mux_2 && aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_6;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_7 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_and_5;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_out = aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_node_7;
    // End IC: BIT 2
    // IC: BIT 3
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_0 = aux_level4_shift_register_piso_0_shift_or_load_7_node_3;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_1 = aux_level4_shift_register_piso_0_shift_or_load_7_node_20;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_2 = aux_level4_shift_register_piso_0_shift_or_load_7_node_22;
    aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_3 = HIGH;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_0 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_0;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_1 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_1;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_3 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_2;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_4 = aux_ic_input_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_3;
    //Multiplexer
    if ((aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_3) == 0) {
        aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_mux_2 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_0;
    } else if ((aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_3) == 1) {
        aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_mux_2 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_1;
    } else {
        aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_6 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_4;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_and_5 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_mux_2 && aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_6;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_7 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_and_5;
    aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_out = aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_node_7;
    // End IC: BIT 3
    aux_level4_shift_register_piso_0_shift_or_load_7_node_26 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_0_9_out;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_27 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_1_10_out;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_28 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_2_11_out;
    aux_level4_shift_register_piso_0_shift_or_load_7_node_29 = aux_level4_shift_register_piso_0_shift_or_load_7_bit_3_12_out;
    aux_level4_shift_register_piso_0_shift_or_load_7_out0 = aux_level4_shift_register_piso_0_shift_or_load_7_node_26;
    aux_level4_shift_register_piso_0_shift_or_load_7_out1_1 = aux_level4_shift_register_piso_0_shift_or_load_7_node_27;
    aux_level4_shift_register_piso_0_shift_or_load_7_out2_2 = aux_level4_shift_register_piso_0_shift_or_load_7_node_28;
    aux_level4_shift_register_piso_0_shift_or_load_7_out3_3 = aux_level4_shift_register_piso_0_shift_or_load_7_node_29;
    // End IC: SHIFT OR LOAD
    // IC: BIT 0
    aux_ic_input_level4_shift_register_piso_0_bit_0_8_0 = aux_level4_shift_register_piso_0_node_22;
    aux_ic_input_level4_shift_register_piso_0_bit_0_8_1 = aux_level4_shift_register_piso_0_node_15;
    aux_ic_input_level4_shift_register_piso_0_bit_0_8_2 = HIGH;
    aux_ic_input_level4_shift_register_piso_0_bit_0_8_3 = HIGH;
    aux_level4_shift_register_piso_0_bit_0_8_node_1 = aux_ic_input_level4_shift_register_piso_0_bit_0_8_1;
    aux_level4_shift_register_piso_0_bit_0_8_node_0 = aux_ic_input_level4_shift_register_piso_0_bit_0_8_0;
    aux_level4_shift_register_piso_0_bit_0_8_node_3 = aux_ic_input_level4_shift_register_piso_0_bit_0_8_3;
    aux_level4_shift_register_piso_0_bit_0_8_node_2 = aux_ic_input_level4_shift_register_piso_0_bit_0_8_2;
    aux_level4_shift_register_piso_0_bit_0_8_node_24 = aux_level4_shift_register_piso_0_bit_0_8_node_1;
    aux_level4_shift_register_piso_0_bit_0_8_not_4 = !aux_level4_shift_register_piso_0_bit_0_8_node_24;
    aux_level4_shift_register_piso_0_bit_0_8_node_14 = aux_level4_shift_register_piso_0_bit_0_8_node_0;
    aux_level4_shift_register_piso_0_bit_0_8_not_6 = !aux_level4_shift_register_piso_0_bit_0_8_node_3;
    aux_level4_shift_register_piso_0_bit_0_8_node_15 = aux_level4_shift_register_piso_0_bit_0_8_node_14;
    aux_level4_shift_register_piso_0_bit_0_8_node_25 = aux_level4_shift_register_piso_0_bit_0_8_not_4;
    aux_level4_shift_register_piso_0_bit_0_8_not_7 = !aux_level4_shift_register_piso_0_bit_0_8_node_15;
    aux_level4_shift_register_piso_0_bit_0_8_node_27 = aux_level4_shift_register_piso_0_bit_0_8_node_25;
    aux_level4_shift_register_piso_0_bit_0_8_node_36 = aux_level4_shift_register_piso_0_bit_0_8_not_6;
    aux_level4_shift_register_piso_0_bit_0_8_not_5 = !aux_level4_shift_register_piso_0_bit_0_8_node_2;
    aux_level4_shift_register_piso_0_bit_0_8_and_9 = aux_level4_shift_register_piso_0_bit_0_8_node_27 && aux_level4_shift_register_piso_0_bit_0_8_not_7;
    aux_level4_shift_register_piso_0_bit_0_8_node_28 = aux_level4_shift_register_piso_0_bit_0_8_node_24;
    aux_level4_shift_register_piso_0_bit_0_8_node_37 = aux_level4_shift_register_piso_0_bit_0_8_node_36;
    aux_level4_shift_register_piso_0_bit_0_8_or_11 = aux_level4_shift_register_piso_0_bit_0_8_and_9 || aux_level4_shift_register_piso_0_bit_0_8_node_37;
    aux_level4_shift_register_piso_0_bit_0_8_node_29 = aux_level4_shift_register_piso_0_bit_0_8_node_28;
    aux_level4_shift_register_piso_0_bit_0_8_node_32 = aux_level4_shift_register_piso_0_bit_0_8_not_5;
    aux_level4_shift_register_piso_0_bit_0_8_nor_13 = !(aux_level4_shift_register_piso_0_bit_0_8_nor_12 || aux_level4_shift_register_piso_0_bit_0_8_or_11);
    aux_level4_shift_register_piso_0_bit_0_8_node_30 = aux_level4_shift_register_piso_0_bit_0_8_node_29;
    aux_level4_shift_register_piso_0_bit_0_8_node_34 = aux_level4_shift_register_piso_0_bit_0_8_node_32;
    aux_level4_shift_register_piso_0_bit_0_8_and_17 = aux_level4_shift_register_piso_0_bit_0_8_nor_13 && aux_level4_shift_register_piso_0_bit_0_8_node_30;
    aux_level4_shift_register_piso_0_bit_0_8_node_26 = aux_level4_shift_register_piso_0_bit_0_8_node_25;
    aux_level4_shift_register_piso_0_bit_0_8_node_35 = aux_level4_shift_register_piso_0_bit_0_8_node_34;
    aux_level4_shift_register_piso_0_bit_0_8_node_38 = aux_level4_shift_register_piso_0_bit_0_8_node_36;
    aux_level4_shift_register_piso_0_bit_0_8_and_8 = aux_level4_shift_register_piso_0_bit_0_8_node_14 && aux_level4_shift_register_piso_0_bit_0_8_node_26;
    aux_level4_shift_register_piso_0_bit_0_8_and_16 = aux_level4_shift_register_piso_0_bit_0_8_nor_12 && aux_level4_shift_register_piso_0_bit_0_8_node_31;
    aux_level4_shift_register_piso_0_bit_0_8_or_18 = aux_level4_shift_register_piso_0_bit_0_8_and_17 || aux_level4_shift_register_piso_0_bit_0_8_node_35;
    aux_level4_shift_register_piso_0_bit_0_8_node_33 = aux_level4_shift_register_piso_0_bit_0_8_node_32;
    aux_level4_shift_register_piso_0_bit_0_8_node_39 = aux_level4_shift_register_piso_0_bit_0_8_node_38;
    aux_level4_shift_register_piso_0_bit_0_8_or_10 = aux_level4_shift_register_piso_0_bit_0_8_and_8 || aux_level4_shift_register_piso_0_bit_0_8_node_33;
    aux_level4_shift_register_piso_0_bit_0_8_or_19 = aux_level4_shift_register_piso_0_bit_0_8_and_16 || aux_level4_shift_register_piso_0_bit_0_8_node_39;
    aux_level4_shift_register_piso_0_bit_0_8_nor_21 = !(aux_level4_shift_register_piso_0_bit_0_8_nor_20 || aux_level4_shift_register_piso_0_bit_0_8_or_18);
    aux_level4_shift_register_piso_0_bit_0_8_nor_12 = !(aux_level4_shift_register_piso_0_bit_0_8_or_10 || aux_level4_shift_register_piso_0_bit_0_8_nor_13);
    aux_level4_shift_register_piso_0_bit_0_8_nor_20 = !(aux_level4_shift_register_piso_0_bit_0_8_or_19 || aux_level4_shift_register_piso_0_bit_0_8_nor_21);
    aux_level4_shift_register_piso_0_bit_0_8_node_22 = aux_level4_shift_register_piso_0_bit_0_8_nor_20;
    aux_level4_shift_register_piso_0_bit_0_8_node_23 = aux_level4_shift_register_piso_0_bit_0_8_nor_21;
    aux_level4_shift_register_piso_0_bit_0_8_node_31 = aux_level4_shift_register_piso_0_bit_0_8_node_30;
    aux_level4_shift_register_piso_0_bit_0_8_q = aux_level4_shift_register_piso_0_bit_0_8_node_22;
    aux_level4_shift_register_piso_0_bit_0_8_q_bar_1 = aux_level4_shift_register_piso_0_bit_0_8_node_23;
    // End IC: BIT 0
    aux_level4_shift_register_piso_0_node_21 = aux_level4_shift_register_piso_0_shift_or_load_7_out0;
    aux_level4_shift_register_piso_0_node_25 = aux_level4_shift_register_piso_0_shift_or_load_7_out1_1;
    aux_level4_shift_register_piso_0_node_33 = aux_level4_shift_register_piso_0_shift_or_load_7_out2_2;
    aux_level4_shift_register_piso_0_node_41 = aux_level4_shift_register_piso_0_shift_or_load_7_out3_3;
    aux_level4_shift_register_piso_0_node_22 = aux_level4_shift_register_piso_0_node_21;
    aux_level4_shift_register_piso_0_node_26 = aux_level4_shift_register_piso_0_node_25;
    aux_level4_shift_register_piso_0_node_34 = aux_level4_shift_register_piso_0_node_33;
    aux_level4_shift_register_piso_0_node_42 = aux_level4_shift_register_piso_0_node_41;
    aux_level4_shift_register_piso_0_node_47 = aux_level4_shift_register_piso_0_bit_0_8_q;
    aux_level4_shift_register_piso_0_serialout = aux_level4_shift_register_piso_0_node_47;
    // End IC: LEVEL4_SHIFT_REGISTER_PISO
}

void loop() {
    // Reading input data //.
    input_switch1_val = digitalRead(input_switch1);
    input_switch2_val = digitalRead(input_switch2);
    input_switch3_val = digitalRead(input_switch3);
    input_switch4_val = digitalRead(input_switch4);
    input_switch5_val = digitalRead(input_switch5);
    input_switch6_val = digitalRead(input_switch6);

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level4_shift_register_piso_0_serialout);
}
