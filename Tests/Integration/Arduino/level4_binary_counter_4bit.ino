// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 12/18 pins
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
const int input_switch8 = 3;

/* ========= Outputs ========== */
const int led1_1 = 4;
const int led2_1 = 5;
const int led3_1 = 6;
const int led4_1 = 7;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
bool input_switch7_val = LOW;
bool input_switch8_val = LOW;
// IC: LEVEL4_BINARY_COUNTER_4BIT
bool aux_level4_binary_counter_4bit_0_q0 = LOW;
bool aux_level4_binary_counter_4bit_0_q1_1 = LOW;
bool aux_level4_binary_counter_4bit_0_q2_2 = LOW;
bool aux_level4_binary_counter_4bit_0_q3_3 = LOW;
bool aux_level4_binary_counter_4bit_0_node_0 = LOW;
bool aux_level4_binary_counter_4bit_0_node_1 = LOW;
bool aux_level4_binary_counter_4bit_0_node_2 = LOW;
bool aux_level4_binary_counter_4bit_0_node_3 = LOW;
bool aux_level4_binary_counter_4bit_0_node_4 = LOW;
bool aux_level4_binary_counter_4bit_0_node_5 = LOW;
bool aux_level4_binary_counter_4bit_0_node_6 = LOW;
bool aux_level4_binary_counter_4bit_0_node_7 = LOW;
bool aux_level4_binary_counter_4bit_0_not_8 = LOW;
bool aux_level4_binary_counter_4bit_0_node_9 = LOW;
bool aux_level4_binary_counter_4bit_0_node_10 = LOW;
bool aux_level4_binary_counter_4bit_0_xor_11 = LOW;
bool aux_level4_binary_counter_4bit_0_node_12 = LOW;
// IC: LOAD
bool aux_level4_binary_counter_4bit_0_load_13_out = LOW;
bool aux_level4_binary_counter_4bit_0_load_13_node_0 = LOW;
bool aux_level4_binary_counter_4bit_0_load_13_node_1 = LOW;
bool aux_level4_binary_counter_4bit_0_load_13_mux_2 = LOW;
bool aux_level4_binary_counter_4bit_0_load_13_node_3 = LOW;
bool aux_level4_binary_counter_4bit_0_load_13_node_4 = LOW;
bool aux_level4_binary_counter_4bit_0_load_13_and_5 = LOW;
bool aux_level4_binary_counter_4bit_0_load_13_node_6 = LOW;
bool aux_level4_binary_counter_4bit_0_load_13_node_7 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_13_0 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_13_1 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_13_2 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_13_3 = LOW;
// End IC: LOAD
bool aux_level4_binary_counter_4bit_0_node_14 = LOW;
bool aux_level4_binary_counter_4bit_0_node_15 = LOW;
// IC: BIT 0
bool aux_level4_binary_counter_4bit_0_bit_0_16_q = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_q_bar_1 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_0 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_1 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_2 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_3 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_not_4 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_not_5 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_not_6 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_not_7 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_and_8 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_and_9 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_or_10 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_or_11 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_nor_12 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_nor_13 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_14 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_15 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_and_16 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_and_17 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_or_18 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_or_19 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_nor_20 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_nor_21 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_22 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_23 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_24 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_25 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_26 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_27 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_28 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_29 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_30 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_31 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_32 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_33 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_34 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_35 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_36 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_37 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_38 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_0_16_node_39 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_0_16_0 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_0_16_1 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_0_16_2 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_0_16_3 = LOW;
// End IC: BIT 0
bool aux_level4_binary_counter_4bit_0_node_17 = LOW;
bool aux_level4_binary_counter_4bit_0_node_18 = LOW;
bool aux_level4_binary_counter_4bit_0_node_19 = LOW;
bool aux_level4_binary_counter_4bit_0_node_20 = LOW;
bool aux_level4_binary_counter_4bit_0_and_21 = LOW;
bool aux_level4_binary_counter_4bit_0_node_22 = LOW;
bool aux_level4_binary_counter_4bit_0_xor_23 = LOW;
bool aux_level4_binary_counter_4bit_0_node_24 = LOW;
// IC: LOAD
bool aux_level4_binary_counter_4bit_0_load_25_out = LOW;
bool aux_level4_binary_counter_4bit_0_load_25_node_0 = LOW;
bool aux_level4_binary_counter_4bit_0_load_25_node_1 = LOW;
bool aux_level4_binary_counter_4bit_0_load_25_mux_2 = LOW;
bool aux_level4_binary_counter_4bit_0_load_25_node_3 = LOW;
bool aux_level4_binary_counter_4bit_0_load_25_node_4 = LOW;
bool aux_level4_binary_counter_4bit_0_load_25_and_5 = LOW;
bool aux_level4_binary_counter_4bit_0_load_25_node_6 = LOW;
bool aux_level4_binary_counter_4bit_0_load_25_node_7 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_25_0 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_25_1 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_25_2 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_25_3 = LOW;
// End IC: LOAD
bool aux_level4_binary_counter_4bit_0_node_26 = LOW;
bool aux_level4_binary_counter_4bit_0_node_27 = LOW;
// IC: BIT 1
bool aux_level4_binary_counter_4bit_0_bit_1_28_q = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_q_bar_1 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_0 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_1 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_2 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_3 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_not_4 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_not_5 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_not_6 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_not_7 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_and_8 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_and_9 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_or_10 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_or_11 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_nor_12 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_nor_13 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_14 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_15 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_and_16 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_and_17 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_or_18 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_or_19 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_nor_20 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_nor_21 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_22 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_23 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_24 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_25 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_26 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_27 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_28 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_29 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_30 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_31 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_32 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_33 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_34 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_35 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_36 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_37 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_38 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_1_28_node_39 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_1_28_0 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_1_28_1 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_1_28_2 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_1_28_3 = LOW;
// End IC: BIT 1
bool aux_level4_binary_counter_4bit_0_node_29 = LOW;
bool aux_level4_binary_counter_4bit_0_node_30 = LOW;
bool aux_level4_binary_counter_4bit_0_node_31 = LOW;
bool aux_level4_binary_counter_4bit_0_node_32 = LOW;
bool aux_level4_binary_counter_4bit_0_and_33 = LOW;
bool aux_level4_binary_counter_4bit_0_node_34 = LOW;
bool aux_level4_binary_counter_4bit_0_xor_35 = LOW;
bool aux_level4_binary_counter_4bit_0_node_36 = LOW;
// IC: LOAD
bool aux_level4_binary_counter_4bit_0_load_37_out = LOW;
bool aux_level4_binary_counter_4bit_0_load_37_node_0 = LOW;
bool aux_level4_binary_counter_4bit_0_load_37_node_1 = LOW;
bool aux_level4_binary_counter_4bit_0_load_37_mux_2 = LOW;
bool aux_level4_binary_counter_4bit_0_load_37_node_3 = LOW;
bool aux_level4_binary_counter_4bit_0_load_37_node_4 = LOW;
bool aux_level4_binary_counter_4bit_0_load_37_and_5 = LOW;
bool aux_level4_binary_counter_4bit_0_load_37_node_6 = LOW;
bool aux_level4_binary_counter_4bit_0_load_37_node_7 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_37_0 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_37_1 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_37_2 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_37_3 = LOW;
// End IC: LOAD
bool aux_level4_binary_counter_4bit_0_node_38 = LOW;
bool aux_level4_binary_counter_4bit_0_node_39 = LOW;
// IC: BIT 2
bool aux_level4_binary_counter_4bit_0_bit_2_40_q = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_q_bar_1 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_0 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_1 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_2 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_3 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_not_4 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_not_5 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_not_6 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_not_7 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_and_8 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_and_9 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_or_10 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_or_11 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_nor_12 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_nor_13 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_14 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_15 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_and_16 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_and_17 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_or_18 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_or_19 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_nor_20 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_nor_21 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_22 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_23 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_24 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_25 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_26 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_27 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_28 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_29 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_30 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_31 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_32 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_33 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_34 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_35 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_36 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_37 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_38 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_2_40_node_39 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_2_40_0 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_2_40_1 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_2_40_2 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_2_40_3 = LOW;
// End IC: BIT 2
bool aux_level4_binary_counter_4bit_0_node_41 = LOW;
bool aux_level4_binary_counter_4bit_0_node_42 = LOW;
bool aux_level4_binary_counter_4bit_0_node_43 = LOW;
bool aux_level4_binary_counter_4bit_0_node_44 = LOW;
bool aux_level4_binary_counter_4bit_0_and_45 = LOW;
bool aux_level4_binary_counter_4bit_0_node_46 = LOW;
bool aux_level4_binary_counter_4bit_0_xor_47 = LOW;
bool aux_level4_binary_counter_4bit_0_node_48 = LOW;
// IC: LOAD
bool aux_level4_binary_counter_4bit_0_load_49_out = LOW;
bool aux_level4_binary_counter_4bit_0_load_49_node_0 = LOW;
bool aux_level4_binary_counter_4bit_0_load_49_node_1 = LOW;
bool aux_level4_binary_counter_4bit_0_load_49_mux_2 = LOW;
bool aux_level4_binary_counter_4bit_0_load_49_node_3 = LOW;
bool aux_level4_binary_counter_4bit_0_load_49_node_4 = LOW;
bool aux_level4_binary_counter_4bit_0_load_49_and_5 = LOW;
bool aux_level4_binary_counter_4bit_0_load_49_node_6 = LOW;
bool aux_level4_binary_counter_4bit_0_load_49_node_7 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_49_0 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_49_1 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_49_2 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_load_49_3 = LOW;
// End IC: LOAD
bool aux_level4_binary_counter_4bit_0_node_50 = LOW;
bool aux_level4_binary_counter_4bit_0_node_51 = LOW;
// IC: BIT 3
bool aux_level4_binary_counter_4bit_0_bit_3_52_q = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_q_bar_1 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_0 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_1 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_2 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_3 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_not_4 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_not_5 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_not_6 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_not_7 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_and_8 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_and_9 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_or_10 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_or_11 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_nor_12 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_nor_13 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_14 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_15 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_and_16 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_and_17 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_or_18 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_or_19 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_nor_20 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_nor_21 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_22 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_23 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_24 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_25 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_26 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_27 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_28 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_29 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_30 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_31 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_32 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_33 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_34 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_35 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_36 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_37 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_38 = LOW;
bool aux_level4_binary_counter_4bit_0_bit_3_52_node_39 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_3_52_0 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_3_52_1 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_3_52_2 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_bit_3_52_3 = LOW;
// End IC: BIT 3
bool aux_level4_binary_counter_4bit_0_node_53 = LOW;
bool aux_level4_binary_counter_4bit_0_node_54 = LOW;
bool aux_level4_binary_counter_4bit_0_node_55 = LOW;
bool aux_level4_binary_counter_4bit_0_node_56 = LOW;
bool aux_level4_binary_counter_4bit_0_node_57 = LOW;
bool aux_level4_binary_counter_4bit_0_node_58 = LOW;
bool aux_level4_binary_counter_4bit_0_node_59 = LOW;
bool aux_level4_binary_counter_4bit_0_node_60 = LOW;
bool aux_level4_binary_counter_4bit_0_node_61 = LOW;
bool aux_level4_binary_counter_4bit_0_node_62 = LOW;
bool aux_level4_binary_counter_4bit_0_node_63 = LOW;
bool aux_level4_binary_counter_4bit_0_node_64 = LOW;
bool aux_level4_binary_counter_4bit_0_node_65 = LOW;
bool aux_level4_binary_counter_4bit_0_node_66 = LOW;
bool aux_level4_binary_counter_4bit_0_node_67 = LOW;
bool aux_level4_binary_counter_4bit_0_node_68 = LOW;
bool aux_level4_binary_counter_4bit_0_node_69 = LOW;
bool aux_level4_binary_counter_4bit_0_node_70 = LOW;
bool aux_level4_binary_counter_4bit_0_node_71 = LOW;
bool aux_level4_binary_counter_4bit_0_node_72 = LOW;
bool aux_level4_binary_counter_4bit_0_node_73 = LOW;
bool aux_level4_binary_counter_4bit_0_node_74 = LOW;
bool aux_level4_binary_counter_4bit_0_node_75 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_0 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_1 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_2 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_3 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_4 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_5 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_6 = LOW;
bool aux_ic_input_level4_binary_counter_4bit_0_7 = LOW;
// End IC: LEVEL4_BINARY_COUNTER_4BIT

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(input_switch6, INPUT);
    pinMode(input_switch7, INPUT);
    pinMode(input_switch8, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL4_BINARY_COUNTER_4BIT
    aux_ic_input_level4_binary_counter_4bit_0_0 = input_switch1_val;
    aux_ic_input_level4_binary_counter_4bit_0_1 = input_switch2_val;
    aux_ic_input_level4_binary_counter_4bit_0_2 = input_switch3_val;
    aux_ic_input_level4_binary_counter_4bit_0_3 = input_switch4_val;
    aux_ic_input_level4_binary_counter_4bit_0_4 = input_switch5_val;
    aux_ic_input_level4_binary_counter_4bit_0_5 = input_switch6_val;
    aux_ic_input_level4_binary_counter_4bit_0_6 = input_switch7_val;
    aux_ic_input_level4_binary_counter_4bit_0_7 = input_switch8_val;
    aux_level4_binary_counter_4bit_0_node_3 = aux_ic_input_level4_binary_counter_4bit_0_3;
    aux_level4_binary_counter_4bit_0_node_0 = aux_ic_input_level4_binary_counter_4bit_0_0;
    aux_level4_binary_counter_4bit_0_node_1 = aux_ic_input_level4_binary_counter_4bit_0_1;
    aux_level4_binary_counter_4bit_0_node_2 = aux_ic_input_level4_binary_counter_4bit_0_2;
    aux_level4_binary_counter_4bit_0_node_4 = aux_ic_input_level4_binary_counter_4bit_0_4;
    aux_level4_binary_counter_4bit_0_node_5 = aux_ic_input_level4_binary_counter_4bit_0_5;
    aux_level4_binary_counter_4bit_0_node_6 = aux_ic_input_level4_binary_counter_4bit_0_6;
    aux_level4_binary_counter_4bit_0_node_7 = aux_ic_input_level4_binary_counter_4bit_0_7;
    aux_level4_binary_counter_4bit_0_not_8 = !aux_level4_binary_counter_4bit_0_node_3;
    aux_level4_binary_counter_4bit_0_node_57 = aux_level4_binary_counter_4bit_0_node_0;
    aux_level4_binary_counter_4bit_0_node_62 = aux_level4_binary_counter_4bit_0_not_8;
    aux_level4_binary_counter_4bit_0_node_58 = aux_level4_binary_counter_4bit_0_node_57;
    aux_level4_binary_counter_4bit_0_node_63 = aux_level4_binary_counter_4bit_0_node_62;
    aux_level4_binary_counter_4bit_0_node_59 = aux_level4_binary_counter_4bit_0_node_58;
    aux_level4_binary_counter_4bit_0_node_64 = aux_level4_binary_counter_4bit_0_node_63;
    aux_level4_binary_counter_4bit_0_node_60 = aux_level4_binary_counter_4bit_0_node_59;
    aux_level4_binary_counter_4bit_0_node_65 = aux_level4_binary_counter_4bit_0_node_64;
    aux_level4_binary_counter_4bit_0_node_61 = aux_level4_binary_counter_4bit_0_node_60;
    aux_level4_binary_counter_4bit_0_node_66 = aux_level4_binary_counter_4bit_0_node_65;
    // IC: BIT 0
    aux_ic_input_level4_binary_counter_4bit_0_bit_0_16_0 = aux_level4_binary_counter_4bit_0_load_13_out;
    aux_ic_input_level4_binary_counter_4bit_0_bit_0_16_1 = aux_level4_binary_counter_4bit_0_node_61;
    aux_ic_input_level4_binary_counter_4bit_0_bit_0_16_2 = HIGH;
    aux_ic_input_level4_binary_counter_4bit_0_bit_0_16_3 = aux_level4_binary_counter_4bit_0_node_66;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_1 = aux_ic_input_level4_binary_counter_4bit_0_bit_0_16_1;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_0 = aux_ic_input_level4_binary_counter_4bit_0_bit_0_16_0;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_3 = aux_ic_input_level4_binary_counter_4bit_0_bit_0_16_3;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_2 = aux_ic_input_level4_binary_counter_4bit_0_bit_0_16_2;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_24 = aux_level4_binary_counter_4bit_0_bit_0_16_node_1;
    aux_level4_binary_counter_4bit_0_bit_0_16_not_4 = !aux_level4_binary_counter_4bit_0_bit_0_16_node_24;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_14 = aux_level4_binary_counter_4bit_0_bit_0_16_node_0;
    aux_level4_binary_counter_4bit_0_bit_0_16_not_6 = !aux_level4_binary_counter_4bit_0_bit_0_16_node_3;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_15 = aux_level4_binary_counter_4bit_0_bit_0_16_node_14;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_25 = aux_level4_binary_counter_4bit_0_bit_0_16_not_4;
    aux_level4_binary_counter_4bit_0_bit_0_16_not_7 = !aux_level4_binary_counter_4bit_0_bit_0_16_node_15;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_27 = aux_level4_binary_counter_4bit_0_bit_0_16_node_25;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_36 = aux_level4_binary_counter_4bit_0_bit_0_16_not_6;
    aux_level4_binary_counter_4bit_0_bit_0_16_not_5 = !aux_level4_binary_counter_4bit_0_bit_0_16_node_2;
    aux_level4_binary_counter_4bit_0_bit_0_16_and_9 = aux_level4_binary_counter_4bit_0_bit_0_16_node_27 && aux_level4_binary_counter_4bit_0_bit_0_16_not_7;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_28 = aux_level4_binary_counter_4bit_0_bit_0_16_node_24;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_37 = aux_level4_binary_counter_4bit_0_bit_0_16_node_36;
    aux_level4_binary_counter_4bit_0_bit_0_16_or_11 = aux_level4_binary_counter_4bit_0_bit_0_16_and_9 || aux_level4_binary_counter_4bit_0_bit_0_16_node_37;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_29 = aux_level4_binary_counter_4bit_0_bit_0_16_node_28;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_32 = aux_level4_binary_counter_4bit_0_bit_0_16_not_5;
    aux_level4_binary_counter_4bit_0_bit_0_16_nor_13 = !(aux_level4_binary_counter_4bit_0_bit_0_16_nor_12 || aux_level4_binary_counter_4bit_0_bit_0_16_or_11);
    aux_level4_binary_counter_4bit_0_bit_0_16_node_30 = aux_level4_binary_counter_4bit_0_bit_0_16_node_29;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_34 = aux_level4_binary_counter_4bit_0_bit_0_16_node_32;
    aux_level4_binary_counter_4bit_0_bit_0_16_and_17 = aux_level4_binary_counter_4bit_0_bit_0_16_nor_13 && aux_level4_binary_counter_4bit_0_bit_0_16_node_30;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_26 = aux_level4_binary_counter_4bit_0_bit_0_16_node_25;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_35 = aux_level4_binary_counter_4bit_0_bit_0_16_node_34;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_38 = aux_level4_binary_counter_4bit_0_bit_0_16_node_36;
    aux_level4_binary_counter_4bit_0_bit_0_16_and_8 = aux_level4_binary_counter_4bit_0_bit_0_16_node_14 && aux_level4_binary_counter_4bit_0_bit_0_16_node_26;
    aux_level4_binary_counter_4bit_0_bit_0_16_and_16 = aux_level4_binary_counter_4bit_0_bit_0_16_nor_12 && aux_level4_binary_counter_4bit_0_bit_0_16_node_31;
    aux_level4_binary_counter_4bit_0_bit_0_16_or_18 = aux_level4_binary_counter_4bit_0_bit_0_16_and_17 || aux_level4_binary_counter_4bit_0_bit_0_16_node_35;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_33 = aux_level4_binary_counter_4bit_0_bit_0_16_node_32;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_39 = aux_level4_binary_counter_4bit_0_bit_0_16_node_38;
    aux_level4_binary_counter_4bit_0_bit_0_16_or_10 = aux_level4_binary_counter_4bit_0_bit_0_16_and_8 || aux_level4_binary_counter_4bit_0_bit_0_16_node_33;
    aux_level4_binary_counter_4bit_0_bit_0_16_or_19 = aux_level4_binary_counter_4bit_0_bit_0_16_and_16 || aux_level4_binary_counter_4bit_0_bit_0_16_node_39;
    aux_level4_binary_counter_4bit_0_bit_0_16_nor_21 = !(aux_level4_binary_counter_4bit_0_bit_0_16_nor_20 || aux_level4_binary_counter_4bit_0_bit_0_16_or_18);
    aux_level4_binary_counter_4bit_0_bit_0_16_nor_12 = !(aux_level4_binary_counter_4bit_0_bit_0_16_or_10 || aux_level4_binary_counter_4bit_0_bit_0_16_nor_13);
    aux_level4_binary_counter_4bit_0_bit_0_16_nor_20 = !(aux_level4_binary_counter_4bit_0_bit_0_16_or_19 || aux_level4_binary_counter_4bit_0_bit_0_16_nor_21);
    aux_level4_binary_counter_4bit_0_bit_0_16_node_22 = aux_level4_binary_counter_4bit_0_bit_0_16_nor_20;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_23 = aux_level4_binary_counter_4bit_0_bit_0_16_nor_21;
    aux_level4_binary_counter_4bit_0_bit_0_16_node_31 = aux_level4_binary_counter_4bit_0_bit_0_16_node_30;
    aux_level4_binary_counter_4bit_0_bit_0_16_q = aux_level4_binary_counter_4bit_0_bit_0_16_node_22;
    aux_level4_binary_counter_4bit_0_bit_0_16_q_bar_1 = aux_level4_binary_counter_4bit_0_bit_0_16_node_23;
    // End IC: BIT 0
    aux_level4_binary_counter_4bit_0_node_17 = aux_level4_binary_counter_4bit_0_bit_0_16_q;
    aux_level4_binary_counter_4bit_0_node_9 = aux_level4_binary_counter_4bit_0_node_1;
    aux_level4_binary_counter_4bit_0_node_18 = aux_level4_binary_counter_4bit_0_node_17;
    // IC: BIT 1
    aux_ic_input_level4_binary_counter_4bit_0_bit_1_28_0 = aux_level4_binary_counter_4bit_0_load_25_out;
    aux_ic_input_level4_binary_counter_4bit_0_bit_1_28_1 = aux_level4_binary_counter_4bit_0_node_60;
    aux_ic_input_level4_binary_counter_4bit_0_bit_1_28_2 = HIGH;
    aux_ic_input_level4_binary_counter_4bit_0_bit_1_28_3 = aux_level4_binary_counter_4bit_0_node_65;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_1 = aux_ic_input_level4_binary_counter_4bit_0_bit_1_28_1;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_0 = aux_ic_input_level4_binary_counter_4bit_0_bit_1_28_0;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_3 = aux_ic_input_level4_binary_counter_4bit_0_bit_1_28_3;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_2 = aux_ic_input_level4_binary_counter_4bit_0_bit_1_28_2;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_24 = aux_level4_binary_counter_4bit_0_bit_1_28_node_1;
    aux_level4_binary_counter_4bit_0_bit_1_28_not_4 = !aux_level4_binary_counter_4bit_0_bit_1_28_node_24;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_14 = aux_level4_binary_counter_4bit_0_bit_1_28_node_0;
    aux_level4_binary_counter_4bit_0_bit_1_28_not_6 = !aux_level4_binary_counter_4bit_0_bit_1_28_node_3;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_15 = aux_level4_binary_counter_4bit_0_bit_1_28_node_14;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_25 = aux_level4_binary_counter_4bit_0_bit_1_28_not_4;
    aux_level4_binary_counter_4bit_0_bit_1_28_not_7 = !aux_level4_binary_counter_4bit_0_bit_1_28_node_15;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_27 = aux_level4_binary_counter_4bit_0_bit_1_28_node_25;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_36 = aux_level4_binary_counter_4bit_0_bit_1_28_not_6;
    aux_level4_binary_counter_4bit_0_bit_1_28_not_5 = !aux_level4_binary_counter_4bit_0_bit_1_28_node_2;
    aux_level4_binary_counter_4bit_0_bit_1_28_and_9 = aux_level4_binary_counter_4bit_0_bit_1_28_node_27 && aux_level4_binary_counter_4bit_0_bit_1_28_not_7;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_28 = aux_level4_binary_counter_4bit_0_bit_1_28_node_24;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_37 = aux_level4_binary_counter_4bit_0_bit_1_28_node_36;
    aux_level4_binary_counter_4bit_0_bit_1_28_or_11 = aux_level4_binary_counter_4bit_0_bit_1_28_and_9 || aux_level4_binary_counter_4bit_0_bit_1_28_node_37;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_29 = aux_level4_binary_counter_4bit_0_bit_1_28_node_28;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_32 = aux_level4_binary_counter_4bit_0_bit_1_28_not_5;
    aux_level4_binary_counter_4bit_0_bit_1_28_nor_13 = !(aux_level4_binary_counter_4bit_0_bit_1_28_nor_12 || aux_level4_binary_counter_4bit_0_bit_1_28_or_11);
    aux_level4_binary_counter_4bit_0_bit_1_28_node_30 = aux_level4_binary_counter_4bit_0_bit_1_28_node_29;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_34 = aux_level4_binary_counter_4bit_0_bit_1_28_node_32;
    aux_level4_binary_counter_4bit_0_bit_1_28_and_17 = aux_level4_binary_counter_4bit_0_bit_1_28_nor_13 && aux_level4_binary_counter_4bit_0_bit_1_28_node_30;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_26 = aux_level4_binary_counter_4bit_0_bit_1_28_node_25;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_35 = aux_level4_binary_counter_4bit_0_bit_1_28_node_34;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_38 = aux_level4_binary_counter_4bit_0_bit_1_28_node_36;
    aux_level4_binary_counter_4bit_0_bit_1_28_and_8 = aux_level4_binary_counter_4bit_0_bit_1_28_node_14 && aux_level4_binary_counter_4bit_0_bit_1_28_node_26;
    aux_level4_binary_counter_4bit_0_bit_1_28_and_16 = aux_level4_binary_counter_4bit_0_bit_1_28_nor_12 && aux_level4_binary_counter_4bit_0_bit_1_28_node_31;
    aux_level4_binary_counter_4bit_0_bit_1_28_or_18 = aux_level4_binary_counter_4bit_0_bit_1_28_and_17 || aux_level4_binary_counter_4bit_0_bit_1_28_node_35;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_33 = aux_level4_binary_counter_4bit_0_bit_1_28_node_32;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_39 = aux_level4_binary_counter_4bit_0_bit_1_28_node_38;
    aux_level4_binary_counter_4bit_0_bit_1_28_or_10 = aux_level4_binary_counter_4bit_0_bit_1_28_and_8 || aux_level4_binary_counter_4bit_0_bit_1_28_node_33;
    aux_level4_binary_counter_4bit_0_bit_1_28_or_19 = aux_level4_binary_counter_4bit_0_bit_1_28_and_16 || aux_level4_binary_counter_4bit_0_bit_1_28_node_39;
    aux_level4_binary_counter_4bit_0_bit_1_28_nor_21 = !(aux_level4_binary_counter_4bit_0_bit_1_28_nor_20 || aux_level4_binary_counter_4bit_0_bit_1_28_or_18);
    aux_level4_binary_counter_4bit_0_bit_1_28_nor_12 = !(aux_level4_binary_counter_4bit_0_bit_1_28_or_10 || aux_level4_binary_counter_4bit_0_bit_1_28_nor_13);
    aux_level4_binary_counter_4bit_0_bit_1_28_nor_20 = !(aux_level4_binary_counter_4bit_0_bit_1_28_or_19 || aux_level4_binary_counter_4bit_0_bit_1_28_nor_21);
    aux_level4_binary_counter_4bit_0_bit_1_28_node_22 = aux_level4_binary_counter_4bit_0_bit_1_28_nor_20;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_23 = aux_level4_binary_counter_4bit_0_bit_1_28_nor_21;
    aux_level4_binary_counter_4bit_0_bit_1_28_node_31 = aux_level4_binary_counter_4bit_0_bit_1_28_node_30;
    aux_level4_binary_counter_4bit_0_bit_1_28_q = aux_level4_binary_counter_4bit_0_bit_1_28_node_22;
    aux_level4_binary_counter_4bit_0_bit_1_28_q_bar_1 = aux_level4_binary_counter_4bit_0_bit_1_28_node_23;
    // End IC: BIT 1
    aux_level4_binary_counter_4bit_0_node_10 = aux_level4_binary_counter_4bit_0_node_9;
    aux_level4_binary_counter_4bit_0_node_19 = aux_level4_binary_counter_4bit_0_node_18;
    aux_level4_binary_counter_4bit_0_node_29 = aux_level4_binary_counter_4bit_0_bit_1_28_q;
    aux_level4_binary_counter_4bit_0_node_12 = aux_level4_binary_counter_4bit_0_node_10;
    aux_level4_binary_counter_4bit_0_node_22 = aux_level4_binary_counter_4bit_0_node_19;
    aux_level4_binary_counter_4bit_0_node_30 = aux_level4_binary_counter_4bit_0_node_29;
    // IC: BIT 2
    aux_ic_input_level4_binary_counter_4bit_0_bit_2_40_0 = aux_level4_binary_counter_4bit_0_load_37_out;
    aux_ic_input_level4_binary_counter_4bit_0_bit_2_40_1 = aux_level4_binary_counter_4bit_0_node_59;
    aux_ic_input_level4_binary_counter_4bit_0_bit_2_40_2 = HIGH;
    aux_ic_input_level4_binary_counter_4bit_0_bit_2_40_3 = aux_level4_binary_counter_4bit_0_node_64;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_1 = aux_ic_input_level4_binary_counter_4bit_0_bit_2_40_1;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_0 = aux_ic_input_level4_binary_counter_4bit_0_bit_2_40_0;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_3 = aux_ic_input_level4_binary_counter_4bit_0_bit_2_40_3;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_2 = aux_ic_input_level4_binary_counter_4bit_0_bit_2_40_2;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_24 = aux_level4_binary_counter_4bit_0_bit_2_40_node_1;
    aux_level4_binary_counter_4bit_0_bit_2_40_not_4 = !aux_level4_binary_counter_4bit_0_bit_2_40_node_24;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_14 = aux_level4_binary_counter_4bit_0_bit_2_40_node_0;
    aux_level4_binary_counter_4bit_0_bit_2_40_not_6 = !aux_level4_binary_counter_4bit_0_bit_2_40_node_3;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_15 = aux_level4_binary_counter_4bit_0_bit_2_40_node_14;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_25 = aux_level4_binary_counter_4bit_0_bit_2_40_not_4;
    aux_level4_binary_counter_4bit_0_bit_2_40_not_7 = !aux_level4_binary_counter_4bit_0_bit_2_40_node_15;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_27 = aux_level4_binary_counter_4bit_0_bit_2_40_node_25;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_36 = aux_level4_binary_counter_4bit_0_bit_2_40_not_6;
    aux_level4_binary_counter_4bit_0_bit_2_40_not_5 = !aux_level4_binary_counter_4bit_0_bit_2_40_node_2;
    aux_level4_binary_counter_4bit_0_bit_2_40_and_9 = aux_level4_binary_counter_4bit_0_bit_2_40_node_27 && aux_level4_binary_counter_4bit_0_bit_2_40_not_7;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_28 = aux_level4_binary_counter_4bit_0_bit_2_40_node_24;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_37 = aux_level4_binary_counter_4bit_0_bit_2_40_node_36;
    aux_level4_binary_counter_4bit_0_bit_2_40_or_11 = aux_level4_binary_counter_4bit_0_bit_2_40_and_9 || aux_level4_binary_counter_4bit_0_bit_2_40_node_37;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_29 = aux_level4_binary_counter_4bit_0_bit_2_40_node_28;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_32 = aux_level4_binary_counter_4bit_0_bit_2_40_not_5;
    aux_level4_binary_counter_4bit_0_bit_2_40_nor_13 = !(aux_level4_binary_counter_4bit_0_bit_2_40_nor_12 || aux_level4_binary_counter_4bit_0_bit_2_40_or_11);
    aux_level4_binary_counter_4bit_0_bit_2_40_node_30 = aux_level4_binary_counter_4bit_0_bit_2_40_node_29;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_34 = aux_level4_binary_counter_4bit_0_bit_2_40_node_32;
    aux_level4_binary_counter_4bit_0_bit_2_40_and_17 = aux_level4_binary_counter_4bit_0_bit_2_40_nor_13 && aux_level4_binary_counter_4bit_0_bit_2_40_node_30;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_26 = aux_level4_binary_counter_4bit_0_bit_2_40_node_25;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_35 = aux_level4_binary_counter_4bit_0_bit_2_40_node_34;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_38 = aux_level4_binary_counter_4bit_0_bit_2_40_node_36;
    aux_level4_binary_counter_4bit_0_bit_2_40_and_8 = aux_level4_binary_counter_4bit_0_bit_2_40_node_14 && aux_level4_binary_counter_4bit_0_bit_2_40_node_26;
    aux_level4_binary_counter_4bit_0_bit_2_40_and_16 = aux_level4_binary_counter_4bit_0_bit_2_40_nor_12 && aux_level4_binary_counter_4bit_0_bit_2_40_node_31;
    aux_level4_binary_counter_4bit_0_bit_2_40_or_18 = aux_level4_binary_counter_4bit_0_bit_2_40_and_17 || aux_level4_binary_counter_4bit_0_bit_2_40_node_35;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_33 = aux_level4_binary_counter_4bit_0_bit_2_40_node_32;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_39 = aux_level4_binary_counter_4bit_0_bit_2_40_node_38;
    aux_level4_binary_counter_4bit_0_bit_2_40_or_10 = aux_level4_binary_counter_4bit_0_bit_2_40_and_8 || aux_level4_binary_counter_4bit_0_bit_2_40_node_33;
    aux_level4_binary_counter_4bit_0_bit_2_40_or_19 = aux_level4_binary_counter_4bit_0_bit_2_40_and_16 || aux_level4_binary_counter_4bit_0_bit_2_40_node_39;
    aux_level4_binary_counter_4bit_0_bit_2_40_nor_21 = !(aux_level4_binary_counter_4bit_0_bit_2_40_nor_20 || aux_level4_binary_counter_4bit_0_bit_2_40_or_18);
    aux_level4_binary_counter_4bit_0_bit_2_40_nor_12 = !(aux_level4_binary_counter_4bit_0_bit_2_40_or_10 || aux_level4_binary_counter_4bit_0_bit_2_40_nor_13);
    aux_level4_binary_counter_4bit_0_bit_2_40_nor_20 = !(aux_level4_binary_counter_4bit_0_bit_2_40_or_19 || aux_level4_binary_counter_4bit_0_bit_2_40_nor_21);
    aux_level4_binary_counter_4bit_0_bit_2_40_node_22 = aux_level4_binary_counter_4bit_0_bit_2_40_nor_20;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_23 = aux_level4_binary_counter_4bit_0_bit_2_40_nor_21;
    aux_level4_binary_counter_4bit_0_bit_2_40_node_31 = aux_level4_binary_counter_4bit_0_bit_2_40_node_30;
    aux_level4_binary_counter_4bit_0_bit_2_40_q = aux_level4_binary_counter_4bit_0_bit_2_40_node_22;
    aux_level4_binary_counter_4bit_0_bit_2_40_q_bar_1 = aux_level4_binary_counter_4bit_0_bit_2_40_node_23;
    // End IC: BIT 2
    aux_level4_binary_counter_4bit_0_and_21 = aux_level4_binary_counter_4bit_0_node_22 && aux_level4_binary_counter_4bit_0_node_12;
    aux_level4_binary_counter_4bit_0_node_31 = aux_level4_binary_counter_4bit_0_node_30;
    aux_level4_binary_counter_4bit_0_node_41 = aux_level4_binary_counter_4bit_0_bit_2_40_q;
    aux_level4_binary_counter_4bit_0_node_24 = aux_level4_binary_counter_4bit_0_and_21;
    aux_level4_binary_counter_4bit_0_node_34 = aux_level4_binary_counter_4bit_0_node_31;
    aux_level4_binary_counter_4bit_0_node_42 = aux_level4_binary_counter_4bit_0_node_41;
    // IC: BIT 3
    aux_ic_input_level4_binary_counter_4bit_0_bit_3_52_0 = aux_level4_binary_counter_4bit_0_load_49_out;
    aux_ic_input_level4_binary_counter_4bit_0_bit_3_52_1 = aux_level4_binary_counter_4bit_0_node_58;
    aux_ic_input_level4_binary_counter_4bit_0_bit_3_52_2 = HIGH;
    aux_ic_input_level4_binary_counter_4bit_0_bit_3_52_3 = aux_level4_binary_counter_4bit_0_node_63;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_1 = aux_ic_input_level4_binary_counter_4bit_0_bit_3_52_1;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_0 = aux_ic_input_level4_binary_counter_4bit_0_bit_3_52_0;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_3 = aux_ic_input_level4_binary_counter_4bit_0_bit_3_52_3;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_2 = aux_ic_input_level4_binary_counter_4bit_0_bit_3_52_2;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_24 = aux_level4_binary_counter_4bit_0_bit_3_52_node_1;
    aux_level4_binary_counter_4bit_0_bit_3_52_not_4 = !aux_level4_binary_counter_4bit_0_bit_3_52_node_24;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_14 = aux_level4_binary_counter_4bit_0_bit_3_52_node_0;
    aux_level4_binary_counter_4bit_0_bit_3_52_not_6 = !aux_level4_binary_counter_4bit_0_bit_3_52_node_3;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_15 = aux_level4_binary_counter_4bit_0_bit_3_52_node_14;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_25 = aux_level4_binary_counter_4bit_0_bit_3_52_not_4;
    aux_level4_binary_counter_4bit_0_bit_3_52_not_7 = !aux_level4_binary_counter_4bit_0_bit_3_52_node_15;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_27 = aux_level4_binary_counter_4bit_0_bit_3_52_node_25;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_36 = aux_level4_binary_counter_4bit_0_bit_3_52_not_6;
    aux_level4_binary_counter_4bit_0_bit_3_52_not_5 = !aux_level4_binary_counter_4bit_0_bit_3_52_node_2;
    aux_level4_binary_counter_4bit_0_bit_3_52_and_9 = aux_level4_binary_counter_4bit_0_bit_3_52_node_27 && aux_level4_binary_counter_4bit_0_bit_3_52_not_7;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_28 = aux_level4_binary_counter_4bit_0_bit_3_52_node_24;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_37 = aux_level4_binary_counter_4bit_0_bit_3_52_node_36;
    aux_level4_binary_counter_4bit_0_bit_3_52_or_11 = aux_level4_binary_counter_4bit_0_bit_3_52_and_9 || aux_level4_binary_counter_4bit_0_bit_3_52_node_37;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_29 = aux_level4_binary_counter_4bit_0_bit_3_52_node_28;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_32 = aux_level4_binary_counter_4bit_0_bit_3_52_not_5;
    aux_level4_binary_counter_4bit_0_bit_3_52_nor_13 = !(aux_level4_binary_counter_4bit_0_bit_3_52_nor_12 || aux_level4_binary_counter_4bit_0_bit_3_52_or_11);
    aux_level4_binary_counter_4bit_0_bit_3_52_node_30 = aux_level4_binary_counter_4bit_0_bit_3_52_node_29;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_34 = aux_level4_binary_counter_4bit_0_bit_3_52_node_32;
    aux_level4_binary_counter_4bit_0_bit_3_52_and_17 = aux_level4_binary_counter_4bit_0_bit_3_52_nor_13 && aux_level4_binary_counter_4bit_0_bit_3_52_node_30;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_26 = aux_level4_binary_counter_4bit_0_bit_3_52_node_25;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_35 = aux_level4_binary_counter_4bit_0_bit_3_52_node_34;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_38 = aux_level4_binary_counter_4bit_0_bit_3_52_node_36;
    aux_level4_binary_counter_4bit_0_bit_3_52_and_8 = aux_level4_binary_counter_4bit_0_bit_3_52_node_14 && aux_level4_binary_counter_4bit_0_bit_3_52_node_26;
    aux_level4_binary_counter_4bit_0_bit_3_52_and_16 = aux_level4_binary_counter_4bit_0_bit_3_52_nor_12 && aux_level4_binary_counter_4bit_0_bit_3_52_node_31;
    aux_level4_binary_counter_4bit_0_bit_3_52_or_18 = aux_level4_binary_counter_4bit_0_bit_3_52_and_17 || aux_level4_binary_counter_4bit_0_bit_3_52_node_35;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_33 = aux_level4_binary_counter_4bit_0_bit_3_52_node_32;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_39 = aux_level4_binary_counter_4bit_0_bit_3_52_node_38;
    aux_level4_binary_counter_4bit_0_bit_3_52_or_10 = aux_level4_binary_counter_4bit_0_bit_3_52_and_8 || aux_level4_binary_counter_4bit_0_bit_3_52_node_33;
    aux_level4_binary_counter_4bit_0_bit_3_52_or_19 = aux_level4_binary_counter_4bit_0_bit_3_52_and_16 || aux_level4_binary_counter_4bit_0_bit_3_52_node_39;
    aux_level4_binary_counter_4bit_0_bit_3_52_nor_21 = !(aux_level4_binary_counter_4bit_0_bit_3_52_nor_20 || aux_level4_binary_counter_4bit_0_bit_3_52_or_18);
    aux_level4_binary_counter_4bit_0_bit_3_52_nor_12 = !(aux_level4_binary_counter_4bit_0_bit_3_52_or_10 || aux_level4_binary_counter_4bit_0_bit_3_52_nor_13);
    aux_level4_binary_counter_4bit_0_bit_3_52_nor_20 = !(aux_level4_binary_counter_4bit_0_bit_3_52_or_19 || aux_level4_binary_counter_4bit_0_bit_3_52_nor_21);
    aux_level4_binary_counter_4bit_0_bit_3_52_node_22 = aux_level4_binary_counter_4bit_0_bit_3_52_nor_20;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_23 = aux_level4_binary_counter_4bit_0_bit_3_52_nor_21;
    aux_level4_binary_counter_4bit_0_bit_3_52_node_31 = aux_level4_binary_counter_4bit_0_bit_3_52_node_30;
    aux_level4_binary_counter_4bit_0_bit_3_52_q = aux_level4_binary_counter_4bit_0_bit_3_52_node_22;
    aux_level4_binary_counter_4bit_0_bit_3_52_q_bar_1 = aux_level4_binary_counter_4bit_0_bit_3_52_node_23;
    // End IC: BIT 3
    aux_level4_binary_counter_4bit_0_and_33 = aux_level4_binary_counter_4bit_0_node_34 && aux_level4_binary_counter_4bit_0_node_24;
    aux_level4_binary_counter_4bit_0_node_43 = aux_level4_binary_counter_4bit_0_node_42;
    aux_level4_binary_counter_4bit_0_node_53 = aux_level4_binary_counter_4bit_0_bit_3_52_q;
    aux_level4_binary_counter_4bit_0_node_67 = aux_level4_binary_counter_4bit_0_node_2;
    aux_level4_binary_counter_4bit_0_node_36 = aux_level4_binary_counter_4bit_0_and_33;
    aux_level4_binary_counter_4bit_0_node_46 = aux_level4_binary_counter_4bit_0_node_43;
    aux_level4_binary_counter_4bit_0_node_54 = aux_level4_binary_counter_4bit_0_node_53;
    aux_level4_binary_counter_4bit_0_node_68 = aux_level4_binary_counter_4bit_0_node_67;
    aux_level4_binary_counter_4bit_0_and_45 = aux_level4_binary_counter_4bit_0_node_46 && aux_level4_binary_counter_4bit_0_node_36;
    aux_level4_binary_counter_4bit_0_node_55 = aux_level4_binary_counter_4bit_0_node_54;
    aux_level4_binary_counter_4bit_0_node_69 = aux_level4_binary_counter_4bit_0_node_68;
    aux_level4_binary_counter_4bit_0_node_14 = aux_level4_binary_counter_4bit_0_node_4;
    aux_level4_binary_counter_4bit_0_node_20 = aux_level4_binary_counter_4bit_0_node_19;
    aux_level4_binary_counter_4bit_0_node_26 = aux_level4_binary_counter_4bit_0_node_5;
    aux_level4_binary_counter_4bit_0_node_32 = aux_level4_binary_counter_4bit_0_node_31;
    aux_level4_binary_counter_4bit_0_node_38 = aux_level4_binary_counter_4bit_0_node_6;
    aux_level4_binary_counter_4bit_0_node_44 = aux_level4_binary_counter_4bit_0_node_43;
    aux_level4_binary_counter_4bit_0_node_48 = aux_level4_binary_counter_4bit_0_and_45;
    aux_level4_binary_counter_4bit_0_node_50 = aux_level4_binary_counter_4bit_0_node_7;
    aux_level4_binary_counter_4bit_0_node_56 = aux_level4_binary_counter_4bit_0_node_55;
    aux_level4_binary_counter_4bit_0_node_70 = aux_level4_binary_counter_4bit_0_node_69;
    aux_level4_binary_counter_4bit_0_xor_11 = aux_level4_binary_counter_4bit_0_node_20 ^ aux_level4_binary_counter_4bit_0_node_12;
    aux_level4_binary_counter_4bit_0_node_15 = aux_level4_binary_counter_4bit_0_node_14;
    aux_level4_binary_counter_4bit_0_xor_23 = aux_level4_binary_counter_4bit_0_node_32 ^ aux_level4_binary_counter_4bit_0_node_24;
    aux_level4_binary_counter_4bit_0_node_27 = aux_level4_binary_counter_4bit_0_node_26;
    aux_level4_binary_counter_4bit_0_xor_35 = aux_level4_binary_counter_4bit_0_node_44 ^ aux_level4_binary_counter_4bit_0_node_36;
    aux_level4_binary_counter_4bit_0_node_39 = aux_level4_binary_counter_4bit_0_node_38;
    aux_level4_binary_counter_4bit_0_xor_47 = aux_level4_binary_counter_4bit_0_node_56 ^ aux_level4_binary_counter_4bit_0_node_48;
    aux_level4_binary_counter_4bit_0_node_51 = aux_level4_binary_counter_4bit_0_node_50;
    aux_level4_binary_counter_4bit_0_node_71 = aux_level4_binary_counter_4bit_0_node_70;
    // IC: LOAD
    aux_ic_input_level4_binary_counter_4bit_0_load_13_0 = aux_level4_binary_counter_4bit_0_xor_11;
    aux_ic_input_level4_binary_counter_4bit_0_load_13_1 = aux_level4_binary_counter_4bit_0_node_15;
    aux_ic_input_level4_binary_counter_4bit_0_load_13_2 = aux_level4_binary_counter_4bit_0_node_71;
    aux_ic_input_level4_binary_counter_4bit_0_load_13_3 = HIGH;
    aux_level4_binary_counter_4bit_0_load_13_node_0 = aux_ic_input_level4_binary_counter_4bit_0_load_13_0;
    aux_level4_binary_counter_4bit_0_load_13_node_1 = aux_ic_input_level4_binary_counter_4bit_0_load_13_1;
    aux_level4_binary_counter_4bit_0_load_13_node_3 = aux_ic_input_level4_binary_counter_4bit_0_load_13_2;
    aux_level4_binary_counter_4bit_0_load_13_node_4 = aux_ic_input_level4_binary_counter_4bit_0_load_13_3;
    //Multiplexer
    if ((aux_level4_binary_counter_4bit_0_load_13_node_3) == 0) {
        aux_level4_binary_counter_4bit_0_load_13_mux_2 = aux_level4_binary_counter_4bit_0_load_13_node_0;
    } else if ((aux_level4_binary_counter_4bit_0_load_13_node_3) == 1) {
        aux_level4_binary_counter_4bit_0_load_13_mux_2 = aux_level4_binary_counter_4bit_0_load_13_node_1;
    } else {
        aux_level4_binary_counter_4bit_0_load_13_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_binary_counter_4bit_0_load_13_node_6 = aux_level4_binary_counter_4bit_0_load_13_node_4;
    aux_level4_binary_counter_4bit_0_load_13_and_5 = aux_level4_binary_counter_4bit_0_load_13_mux_2 && aux_level4_binary_counter_4bit_0_load_13_node_6;
    aux_level4_binary_counter_4bit_0_load_13_node_7 = aux_level4_binary_counter_4bit_0_load_13_and_5;
    aux_level4_binary_counter_4bit_0_load_13_out = aux_level4_binary_counter_4bit_0_load_13_node_7;
    // End IC: LOAD
    // IC: LOAD
    aux_ic_input_level4_binary_counter_4bit_0_load_25_0 = aux_level4_binary_counter_4bit_0_xor_23;
    aux_ic_input_level4_binary_counter_4bit_0_load_25_1 = aux_level4_binary_counter_4bit_0_node_27;
    aux_ic_input_level4_binary_counter_4bit_0_load_25_2 = aux_level4_binary_counter_4bit_0_node_70;
    aux_ic_input_level4_binary_counter_4bit_0_load_25_3 = HIGH;
    aux_level4_binary_counter_4bit_0_load_25_node_0 = aux_ic_input_level4_binary_counter_4bit_0_load_25_0;
    aux_level4_binary_counter_4bit_0_load_25_node_1 = aux_ic_input_level4_binary_counter_4bit_0_load_25_1;
    aux_level4_binary_counter_4bit_0_load_25_node_3 = aux_ic_input_level4_binary_counter_4bit_0_load_25_2;
    aux_level4_binary_counter_4bit_0_load_25_node_4 = aux_ic_input_level4_binary_counter_4bit_0_load_25_3;
    //Multiplexer
    if ((aux_level4_binary_counter_4bit_0_load_25_node_3) == 0) {
        aux_level4_binary_counter_4bit_0_load_25_mux_2 = aux_level4_binary_counter_4bit_0_load_25_node_0;
    } else if ((aux_level4_binary_counter_4bit_0_load_25_node_3) == 1) {
        aux_level4_binary_counter_4bit_0_load_25_mux_2 = aux_level4_binary_counter_4bit_0_load_25_node_1;
    } else {
        aux_level4_binary_counter_4bit_0_load_25_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_binary_counter_4bit_0_load_25_node_6 = aux_level4_binary_counter_4bit_0_load_25_node_4;
    aux_level4_binary_counter_4bit_0_load_25_and_5 = aux_level4_binary_counter_4bit_0_load_25_mux_2 && aux_level4_binary_counter_4bit_0_load_25_node_6;
    aux_level4_binary_counter_4bit_0_load_25_node_7 = aux_level4_binary_counter_4bit_0_load_25_and_5;
    aux_level4_binary_counter_4bit_0_load_25_out = aux_level4_binary_counter_4bit_0_load_25_node_7;
    // End IC: LOAD
    // IC: LOAD
    aux_ic_input_level4_binary_counter_4bit_0_load_37_0 = aux_level4_binary_counter_4bit_0_xor_35;
    aux_ic_input_level4_binary_counter_4bit_0_load_37_1 = aux_level4_binary_counter_4bit_0_node_39;
    aux_ic_input_level4_binary_counter_4bit_0_load_37_2 = aux_level4_binary_counter_4bit_0_node_69;
    aux_ic_input_level4_binary_counter_4bit_0_load_37_3 = HIGH;
    aux_level4_binary_counter_4bit_0_load_37_node_0 = aux_ic_input_level4_binary_counter_4bit_0_load_37_0;
    aux_level4_binary_counter_4bit_0_load_37_node_1 = aux_ic_input_level4_binary_counter_4bit_0_load_37_1;
    aux_level4_binary_counter_4bit_0_load_37_node_3 = aux_ic_input_level4_binary_counter_4bit_0_load_37_2;
    aux_level4_binary_counter_4bit_0_load_37_node_4 = aux_ic_input_level4_binary_counter_4bit_0_load_37_3;
    //Multiplexer
    if ((aux_level4_binary_counter_4bit_0_load_37_node_3) == 0) {
        aux_level4_binary_counter_4bit_0_load_37_mux_2 = aux_level4_binary_counter_4bit_0_load_37_node_0;
    } else if ((aux_level4_binary_counter_4bit_0_load_37_node_3) == 1) {
        aux_level4_binary_counter_4bit_0_load_37_mux_2 = aux_level4_binary_counter_4bit_0_load_37_node_1;
    } else {
        aux_level4_binary_counter_4bit_0_load_37_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_binary_counter_4bit_0_load_37_node_6 = aux_level4_binary_counter_4bit_0_load_37_node_4;
    aux_level4_binary_counter_4bit_0_load_37_and_5 = aux_level4_binary_counter_4bit_0_load_37_mux_2 && aux_level4_binary_counter_4bit_0_load_37_node_6;
    aux_level4_binary_counter_4bit_0_load_37_node_7 = aux_level4_binary_counter_4bit_0_load_37_and_5;
    aux_level4_binary_counter_4bit_0_load_37_out = aux_level4_binary_counter_4bit_0_load_37_node_7;
    // End IC: LOAD
    // IC: LOAD
    aux_ic_input_level4_binary_counter_4bit_0_load_49_0 = aux_level4_binary_counter_4bit_0_xor_47;
    aux_ic_input_level4_binary_counter_4bit_0_load_49_1 = aux_level4_binary_counter_4bit_0_node_51;
    aux_ic_input_level4_binary_counter_4bit_0_load_49_2 = aux_level4_binary_counter_4bit_0_node_68;
    aux_ic_input_level4_binary_counter_4bit_0_load_49_3 = HIGH;
    aux_level4_binary_counter_4bit_0_load_49_node_0 = aux_ic_input_level4_binary_counter_4bit_0_load_49_0;
    aux_level4_binary_counter_4bit_0_load_49_node_1 = aux_ic_input_level4_binary_counter_4bit_0_load_49_1;
    aux_level4_binary_counter_4bit_0_load_49_node_3 = aux_ic_input_level4_binary_counter_4bit_0_load_49_2;
    aux_level4_binary_counter_4bit_0_load_49_node_4 = aux_ic_input_level4_binary_counter_4bit_0_load_49_3;
    //Multiplexer
    if ((aux_level4_binary_counter_4bit_0_load_49_node_3) == 0) {
        aux_level4_binary_counter_4bit_0_load_49_mux_2 = aux_level4_binary_counter_4bit_0_load_49_node_0;
    } else if ((aux_level4_binary_counter_4bit_0_load_49_node_3) == 1) {
        aux_level4_binary_counter_4bit_0_load_49_mux_2 = aux_level4_binary_counter_4bit_0_load_49_node_1;
    } else {
        aux_level4_binary_counter_4bit_0_load_49_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_binary_counter_4bit_0_load_49_node_6 = aux_level4_binary_counter_4bit_0_load_49_node_4;
    aux_level4_binary_counter_4bit_0_load_49_and_5 = aux_level4_binary_counter_4bit_0_load_49_mux_2 && aux_level4_binary_counter_4bit_0_load_49_node_6;
    aux_level4_binary_counter_4bit_0_load_49_node_7 = aux_level4_binary_counter_4bit_0_load_49_and_5;
    aux_level4_binary_counter_4bit_0_load_49_out = aux_level4_binary_counter_4bit_0_load_49_node_7;
    // End IC: LOAD
    aux_level4_binary_counter_4bit_0_node_72 = aux_level4_binary_counter_4bit_0_node_17;
    aux_level4_binary_counter_4bit_0_node_73 = aux_level4_binary_counter_4bit_0_node_29;
    aux_level4_binary_counter_4bit_0_node_74 = aux_level4_binary_counter_4bit_0_node_41;
    aux_level4_binary_counter_4bit_0_node_75 = aux_level4_binary_counter_4bit_0_node_53;
    aux_level4_binary_counter_4bit_0_q0 = aux_level4_binary_counter_4bit_0_node_72;
    aux_level4_binary_counter_4bit_0_q1_1 = aux_level4_binary_counter_4bit_0_node_73;
    aux_level4_binary_counter_4bit_0_q2_2 = aux_level4_binary_counter_4bit_0_node_74;
    aux_level4_binary_counter_4bit_0_q3_3 = aux_level4_binary_counter_4bit_0_node_75;
    // End IC: LEVEL4_BINARY_COUNTER_4BIT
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

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level4_binary_counter_4bit_0_q0);
    digitalWrite(led2_1, aux_level4_binary_counter_4bit_0_q1_1);
    digitalWrite(led3_1, aux_level4_binary_counter_4bit_0_q2_2);
    digitalWrite(led4_1, aux_level4_binary_counter_4bit_0_q3_3);
}
