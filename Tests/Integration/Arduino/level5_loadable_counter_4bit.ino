// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 10/18 pins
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
const int led2_1 = 3;
const int led3_1 = 4;
const int led4_1 = 5;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
// IC: LEVEL5_LOADABLE_COUNTER_4BIT
bool aux_level5_loadable_counter_4bit_0_q0 = LOW;
bool aux_level5_loadable_counter_4bit_0_q1_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_q2_2 = LOW;
bool aux_level5_loadable_counter_4bit_0_q3_3 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_0 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_2 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_3 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_4 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_5 = LOW;
bool aux_level5_loadable_counter_4bit_0_not_6 = LOW;
// IC: LOAD
bool aux_level5_loadable_counter_4bit_0_load_7_out = LOW;
bool aux_level5_loadable_counter_4bit_0_load_7_node_0 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_7_node_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_7_mux_2 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_7_node_3 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_7_node_4 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_7_and_5 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_7_node_6 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_7_node_7 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_7_0 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_7_1 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_7_2 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_7_3 = LOW;
// End IC: LOAD
bool aux_level5_loadable_counter_4bit_0_node_8 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_9 = LOW;
// IC: BIT 0
bool aux_level5_loadable_counter_4bit_0_bit_0_10_q = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_q_bar_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_0 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_2 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_3 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_not_4 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_not_5 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_not_6 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_not_7 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_and_8 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_and_9 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_or_10 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_or_11 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_nor_12 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_nor_13 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_14 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_15 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_and_16 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_and_17 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_or_18 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_or_19 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_nor_20 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_nor_21 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_22 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_23 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_24 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_25 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_26 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_27 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_28 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_29 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_30 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_31 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_32 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_33 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_34 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_35 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_36 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_37 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_38 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_0_10_node_39 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_0_10_0 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_0_10_1 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_0_10_2 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_0_10_3 = LOW;
// End IC: BIT 0
bool aux_level5_loadable_counter_4bit_0_node_11 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_12 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_13 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_14 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_15 = LOW;
bool aux_level5_loadable_counter_4bit_0_xor_16 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_17 = LOW;
// IC: LOAD
bool aux_level5_loadable_counter_4bit_0_load_18_out = LOW;
bool aux_level5_loadable_counter_4bit_0_load_18_node_0 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_18_node_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_18_mux_2 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_18_node_3 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_18_node_4 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_18_and_5 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_18_node_6 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_18_node_7 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_18_0 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_18_1 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_18_2 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_18_3 = LOW;
// End IC: LOAD
bool aux_level5_loadable_counter_4bit_0_node_19 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_20 = LOW;
// IC: BIT 1
bool aux_level5_loadable_counter_4bit_0_bit_1_21_q = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_q_bar_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_0 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_2 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_3 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_not_4 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_not_5 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_not_6 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_not_7 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_and_8 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_and_9 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_or_10 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_or_11 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_nor_12 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_nor_13 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_14 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_15 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_and_16 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_and_17 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_or_18 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_or_19 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_nor_20 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_nor_21 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_22 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_23 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_24 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_25 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_26 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_27 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_28 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_29 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_30 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_31 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_32 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_33 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_34 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_35 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_36 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_37 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_38 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_1_21_node_39 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_1_21_0 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_1_21_1 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_1_21_2 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_1_21_3 = LOW;
// End IC: BIT 1
bool aux_level5_loadable_counter_4bit_0_node_22 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_23 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_24 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_25 = LOW;
bool aux_level5_loadable_counter_4bit_0_and_26 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_27 = LOW;
bool aux_level5_loadable_counter_4bit_0_xor_28 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_29 = LOW;
// IC: LOAD
bool aux_level5_loadable_counter_4bit_0_load_30_out = LOW;
bool aux_level5_loadable_counter_4bit_0_load_30_node_0 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_30_node_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_30_mux_2 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_30_node_3 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_30_node_4 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_30_and_5 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_30_node_6 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_30_node_7 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_30_0 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_30_1 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_30_2 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_30_3 = LOW;
// End IC: LOAD
bool aux_level5_loadable_counter_4bit_0_node_31 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_32 = LOW;
// IC: BIT 2
bool aux_level5_loadable_counter_4bit_0_bit_2_33_q = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_q_bar_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_0 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_2 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_3 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_not_4 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_not_5 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_not_6 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_not_7 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_and_8 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_and_9 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_or_10 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_or_11 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_nor_12 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_nor_13 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_14 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_15 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_and_16 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_and_17 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_or_18 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_or_19 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_nor_20 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_nor_21 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_22 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_23 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_24 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_25 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_26 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_27 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_28 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_29 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_30 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_31 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_32 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_33 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_34 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_35 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_36 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_37 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_38 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_2_33_node_39 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_2_33_0 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_2_33_1 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_2_33_2 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_2_33_3 = LOW;
// End IC: BIT 2
bool aux_level5_loadable_counter_4bit_0_node_34 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_35 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_36 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_37 = LOW;
bool aux_level5_loadable_counter_4bit_0_and_38 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_39 = LOW;
bool aux_level5_loadable_counter_4bit_0_xor_40 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_41 = LOW;
// IC: LOAD
bool aux_level5_loadable_counter_4bit_0_load_42_out = LOW;
bool aux_level5_loadable_counter_4bit_0_load_42_node_0 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_42_node_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_42_mux_2 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_42_node_3 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_42_node_4 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_42_and_5 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_42_node_6 = LOW;
bool aux_level5_loadable_counter_4bit_0_load_42_node_7 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_42_0 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_42_1 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_42_2 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_load_42_3 = LOW;
// End IC: LOAD
bool aux_level5_loadable_counter_4bit_0_node_43 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_44 = LOW;
// IC: BIT 3
bool aux_level5_loadable_counter_4bit_0_bit_3_45_q = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_q_bar_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_0 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_1 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_2 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_3 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_not_4 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_not_5 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_not_6 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_not_7 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_and_8 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_and_9 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_or_10 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_or_11 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_nor_12 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_nor_13 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_14 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_15 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_and_16 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_and_17 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_or_18 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_or_19 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_nor_20 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_nor_21 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_22 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_23 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_24 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_25 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_26 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_27 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_28 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_29 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_30 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_31 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_32 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_33 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_34 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_35 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_36 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_37 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_38 = LOW;
bool aux_level5_loadable_counter_4bit_0_bit_3_45_node_39 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_3_45_0 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_3_45_1 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_3_45_2 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_bit_3_45_3 = LOW;
// End IC: BIT 3
bool aux_level5_loadable_counter_4bit_0_node_46 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_47 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_48 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_49 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_50 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_51 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_52 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_53 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_54 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_55 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_56 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_57 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_58 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_59 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_60 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_61 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_62 = LOW;
bool aux_level5_loadable_counter_4bit_0_node_63 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_0 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_1 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_2 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_3 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_4 = LOW;
bool aux_ic_input_level5_loadable_counter_4bit_0_5 = LOW;
// End IC: LEVEL5_LOADABLE_COUNTER_4BIT

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(input_switch6, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL5_LOADABLE_COUNTER_4BIT
    aux_ic_input_level5_loadable_counter_4bit_0_0 = input_switch1_val;
    aux_ic_input_level5_loadable_counter_4bit_0_1 = input_switch2_val;
    aux_ic_input_level5_loadable_counter_4bit_0_2 = input_switch3_val;
    aux_ic_input_level5_loadable_counter_4bit_0_3 = input_switch4_val;
    aux_ic_input_level5_loadable_counter_4bit_0_4 = input_switch5_val;
    aux_ic_input_level5_loadable_counter_4bit_0_5 = input_switch6_val;
    aux_level5_loadable_counter_4bit_0_node_0 = aux_ic_input_level5_loadable_counter_4bit_0_0;
    aux_level5_loadable_counter_4bit_0_node_1 = aux_ic_input_level5_loadable_counter_4bit_0_1;
    aux_level5_loadable_counter_4bit_0_node_2 = aux_ic_input_level5_loadable_counter_4bit_0_2;
    aux_level5_loadable_counter_4bit_0_node_3 = aux_ic_input_level5_loadable_counter_4bit_0_3;
    aux_level5_loadable_counter_4bit_0_node_4 = aux_ic_input_level5_loadable_counter_4bit_0_4;
    aux_level5_loadable_counter_4bit_0_node_5 = aux_ic_input_level5_loadable_counter_4bit_0_5;
    aux_level5_loadable_counter_4bit_0_node_50 = aux_level5_loadable_counter_4bit_0_node_0;
    aux_level5_loadable_counter_4bit_0_node_51 = aux_level5_loadable_counter_4bit_0_node_50;
    aux_level5_loadable_counter_4bit_0_node_52 = aux_level5_loadable_counter_4bit_0_node_51;
    aux_level5_loadable_counter_4bit_0_node_53 = aux_level5_loadable_counter_4bit_0_node_52;
    aux_level5_loadable_counter_4bit_0_node_54 = aux_level5_loadable_counter_4bit_0_node_53;
    // IC: BIT 0
    aux_ic_input_level5_loadable_counter_4bit_0_bit_0_10_0 = aux_level5_loadable_counter_4bit_0_load_7_out;
    aux_ic_input_level5_loadable_counter_4bit_0_bit_0_10_1 = aux_level5_loadable_counter_4bit_0_node_54;
    aux_ic_input_level5_loadable_counter_4bit_0_bit_0_10_2 = HIGH;
    aux_ic_input_level5_loadable_counter_4bit_0_bit_0_10_3 = HIGH;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_1 = aux_ic_input_level5_loadable_counter_4bit_0_bit_0_10_1;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_0 = aux_ic_input_level5_loadable_counter_4bit_0_bit_0_10_0;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_3 = aux_ic_input_level5_loadable_counter_4bit_0_bit_0_10_3;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_2 = aux_ic_input_level5_loadable_counter_4bit_0_bit_0_10_2;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_24 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_1;
    aux_level5_loadable_counter_4bit_0_bit_0_10_not_4 = !aux_level5_loadable_counter_4bit_0_bit_0_10_node_24;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_14 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_0;
    aux_level5_loadable_counter_4bit_0_bit_0_10_not_6 = !aux_level5_loadable_counter_4bit_0_bit_0_10_node_3;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_15 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_14;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_25 = aux_level5_loadable_counter_4bit_0_bit_0_10_not_4;
    aux_level5_loadable_counter_4bit_0_bit_0_10_not_7 = !aux_level5_loadable_counter_4bit_0_bit_0_10_node_15;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_27 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_25;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_36 = aux_level5_loadable_counter_4bit_0_bit_0_10_not_6;
    aux_level5_loadable_counter_4bit_0_bit_0_10_not_5 = !aux_level5_loadable_counter_4bit_0_bit_0_10_node_2;
    aux_level5_loadable_counter_4bit_0_bit_0_10_and_9 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_27 && aux_level5_loadable_counter_4bit_0_bit_0_10_not_7;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_28 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_24;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_37 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_36;
    aux_level5_loadable_counter_4bit_0_bit_0_10_or_11 = aux_level5_loadable_counter_4bit_0_bit_0_10_and_9 || aux_level5_loadable_counter_4bit_0_bit_0_10_node_37;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_29 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_28;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_32 = aux_level5_loadable_counter_4bit_0_bit_0_10_not_5;
    aux_level5_loadable_counter_4bit_0_bit_0_10_nor_13 = !(aux_level5_loadable_counter_4bit_0_bit_0_10_nor_12 || aux_level5_loadable_counter_4bit_0_bit_0_10_or_11);
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_30 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_29;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_34 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_32;
    aux_level5_loadable_counter_4bit_0_bit_0_10_and_17 = aux_level5_loadable_counter_4bit_0_bit_0_10_nor_13 && aux_level5_loadable_counter_4bit_0_bit_0_10_node_30;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_26 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_25;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_35 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_34;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_38 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_36;
    aux_level5_loadable_counter_4bit_0_bit_0_10_and_8 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_14 && aux_level5_loadable_counter_4bit_0_bit_0_10_node_26;
    aux_level5_loadable_counter_4bit_0_bit_0_10_and_16 = aux_level5_loadable_counter_4bit_0_bit_0_10_nor_12 && aux_level5_loadable_counter_4bit_0_bit_0_10_node_31;
    aux_level5_loadable_counter_4bit_0_bit_0_10_or_18 = aux_level5_loadable_counter_4bit_0_bit_0_10_and_17 || aux_level5_loadable_counter_4bit_0_bit_0_10_node_35;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_33 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_32;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_39 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_38;
    aux_level5_loadable_counter_4bit_0_bit_0_10_or_10 = aux_level5_loadable_counter_4bit_0_bit_0_10_and_8 || aux_level5_loadable_counter_4bit_0_bit_0_10_node_33;
    aux_level5_loadable_counter_4bit_0_bit_0_10_or_19 = aux_level5_loadable_counter_4bit_0_bit_0_10_and_16 || aux_level5_loadable_counter_4bit_0_bit_0_10_node_39;
    aux_level5_loadable_counter_4bit_0_bit_0_10_nor_21 = !(aux_level5_loadable_counter_4bit_0_bit_0_10_nor_20 || aux_level5_loadable_counter_4bit_0_bit_0_10_or_18);
    aux_level5_loadable_counter_4bit_0_bit_0_10_nor_12 = !(aux_level5_loadable_counter_4bit_0_bit_0_10_or_10 || aux_level5_loadable_counter_4bit_0_bit_0_10_nor_13);
    aux_level5_loadable_counter_4bit_0_bit_0_10_nor_20 = !(aux_level5_loadable_counter_4bit_0_bit_0_10_or_19 || aux_level5_loadable_counter_4bit_0_bit_0_10_nor_21);
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_22 = aux_level5_loadable_counter_4bit_0_bit_0_10_nor_20;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_23 = aux_level5_loadable_counter_4bit_0_bit_0_10_nor_21;
    aux_level5_loadable_counter_4bit_0_bit_0_10_node_31 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_30;
    aux_level5_loadable_counter_4bit_0_bit_0_10_q = aux_level5_loadable_counter_4bit_0_bit_0_10_node_22;
    aux_level5_loadable_counter_4bit_0_bit_0_10_q_bar_1 = aux_level5_loadable_counter_4bit_0_bit_0_10_node_23;
    // End IC: BIT 0
    aux_level5_loadable_counter_4bit_0_node_11 = aux_level5_loadable_counter_4bit_0_bit_0_10_q;
    // IC: BIT 1
    aux_ic_input_level5_loadable_counter_4bit_0_bit_1_21_0 = aux_level5_loadable_counter_4bit_0_load_18_out;
    aux_ic_input_level5_loadable_counter_4bit_0_bit_1_21_1 = aux_level5_loadable_counter_4bit_0_node_53;
    aux_ic_input_level5_loadable_counter_4bit_0_bit_1_21_2 = HIGH;
    aux_ic_input_level5_loadable_counter_4bit_0_bit_1_21_3 = HIGH;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_1 = aux_ic_input_level5_loadable_counter_4bit_0_bit_1_21_1;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_0 = aux_ic_input_level5_loadable_counter_4bit_0_bit_1_21_0;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_3 = aux_ic_input_level5_loadable_counter_4bit_0_bit_1_21_3;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_2 = aux_ic_input_level5_loadable_counter_4bit_0_bit_1_21_2;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_24 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_1;
    aux_level5_loadable_counter_4bit_0_bit_1_21_not_4 = !aux_level5_loadable_counter_4bit_0_bit_1_21_node_24;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_14 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_0;
    aux_level5_loadable_counter_4bit_0_bit_1_21_not_6 = !aux_level5_loadable_counter_4bit_0_bit_1_21_node_3;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_15 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_14;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_25 = aux_level5_loadable_counter_4bit_0_bit_1_21_not_4;
    aux_level5_loadable_counter_4bit_0_bit_1_21_not_7 = !aux_level5_loadable_counter_4bit_0_bit_1_21_node_15;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_27 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_25;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_36 = aux_level5_loadable_counter_4bit_0_bit_1_21_not_6;
    aux_level5_loadable_counter_4bit_0_bit_1_21_not_5 = !aux_level5_loadable_counter_4bit_0_bit_1_21_node_2;
    aux_level5_loadable_counter_4bit_0_bit_1_21_and_9 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_27 && aux_level5_loadable_counter_4bit_0_bit_1_21_not_7;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_28 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_24;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_37 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_36;
    aux_level5_loadable_counter_4bit_0_bit_1_21_or_11 = aux_level5_loadable_counter_4bit_0_bit_1_21_and_9 || aux_level5_loadable_counter_4bit_0_bit_1_21_node_37;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_29 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_28;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_32 = aux_level5_loadable_counter_4bit_0_bit_1_21_not_5;
    aux_level5_loadable_counter_4bit_0_bit_1_21_nor_13 = !(aux_level5_loadable_counter_4bit_0_bit_1_21_nor_12 || aux_level5_loadable_counter_4bit_0_bit_1_21_or_11);
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_30 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_29;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_34 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_32;
    aux_level5_loadable_counter_4bit_0_bit_1_21_and_17 = aux_level5_loadable_counter_4bit_0_bit_1_21_nor_13 && aux_level5_loadable_counter_4bit_0_bit_1_21_node_30;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_26 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_25;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_35 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_34;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_38 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_36;
    aux_level5_loadable_counter_4bit_0_bit_1_21_and_8 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_14 && aux_level5_loadable_counter_4bit_0_bit_1_21_node_26;
    aux_level5_loadable_counter_4bit_0_bit_1_21_and_16 = aux_level5_loadable_counter_4bit_0_bit_1_21_nor_12 && aux_level5_loadable_counter_4bit_0_bit_1_21_node_31;
    aux_level5_loadable_counter_4bit_0_bit_1_21_or_18 = aux_level5_loadable_counter_4bit_0_bit_1_21_and_17 || aux_level5_loadable_counter_4bit_0_bit_1_21_node_35;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_33 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_32;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_39 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_38;
    aux_level5_loadable_counter_4bit_0_bit_1_21_or_10 = aux_level5_loadable_counter_4bit_0_bit_1_21_and_8 || aux_level5_loadable_counter_4bit_0_bit_1_21_node_33;
    aux_level5_loadable_counter_4bit_0_bit_1_21_or_19 = aux_level5_loadable_counter_4bit_0_bit_1_21_and_16 || aux_level5_loadable_counter_4bit_0_bit_1_21_node_39;
    aux_level5_loadable_counter_4bit_0_bit_1_21_nor_21 = !(aux_level5_loadable_counter_4bit_0_bit_1_21_nor_20 || aux_level5_loadable_counter_4bit_0_bit_1_21_or_18);
    aux_level5_loadable_counter_4bit_0_bit_1_21_nor_12 = !(aux_level5_loadable_counter_4bit_0_bit_1_21_or_10 || aux_level5_loadable_counter_4bit_0_bit_1_21_nor_13);
    aux_level5_loadable_counter_4bit_0_bit_1_21_nor_20 = !(aux_level5_loadable_counter_4bit_0_bit_1_21_or_19 || aux_level5_loadable_counter_4bit_0_bit_1_21_nor_21);
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_22 = aux_level5_loadable_counter_4bit_0_bit_1_21_nor_20;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_23 = aux_level5_loadable_counter_4bit_0_bit_1_21_nor_21;
    aux_level5_loadable_counter_4bit_0_bit_1_21_node_31 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_30;
    aux_level5_loadable_counter_4bit_0_bit_1_21_q = aux_level5_loadable_counter_4bit_0_bit_1_21_node_22;
    aux_level5_loadable_counter_4bit_0_bit_1_21_q_bar_1 = aux_level5_loadable_counter_4bit_0_bit_1_21_node_23;
    // End IC: BIT 1
    aux_level5_loadable_counter_4bit_0_node_12 = aux_level5_loadable_counter_4bit_0_node_11;
    aux_level5_loadable_counter_4bit_0_node_22 = aux_level5_loadable_counter_4bit_0_bit_1_21_q;
    aux_level5_loadable_counter_4bit_0_node_13 = aux_level5_loadable_counter_4bit_0_node_12;
    aux_level5_loadable_counter_4bit_0_node_23 = aux_level5_loadable_counter_4bit_0_node_22;
    // IC: BIT 2
    aux_ic_input_level5_loadable_counter_4bit_0_bit_2_33_0 = aux_level5_loadable_counter_4bit_0_load_30_out;
    aux_ic_input_level5_loadable_counter_4bit_0_bit_2_33_1 = aux_level5_loadable_counter_4bit_0_node_52;
    aux_ic_input_level5_loadable_counter_4bit_0_bit_2_33_2 = HIGH;
    aux_ic_input_level5_loadable_counter_4bit_0_bit_2_33_3 = HIGH;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_1 = aux_ic_input_level5_loadable_counter_4bit_0_bit_2_33_1;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_0 = aux_ic_input_level5_loadable_counter_4bit_0_bit_2_33_0;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_3 = aux_ic_input_level5_loadable_counter_4bit_0_bit_2_33_3;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_2 = aux_ic_input_level5_loadable_counter_4bit_0_bit_2_33_2;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_24 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_1;
    aux_level5_loadable_counter_4bit_0_bit_2_33_not_4 = !aux_level5_loadable_counter_4bit_0_bit_2_33_node_24;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_14 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_0;
    aux_level5_loadable_counter_4bit_0_bit_2_33_not_6 = !aux_level5_loadable_counter_4bit_0_bit_2_33_node_3;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_15 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_14;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_25 = aux_level5_loadable_counter_4bit_0_bit_2_33_not_4;
    aux_level5_loadable_counter_4bit_0_bit_2_33_not_7 = !aux_level5_loadable_counter_4bit_0_bit_2_33_node_15;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_27 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_25;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_36 = aux_level5_loadable_counter_4bit_0_bit_2_33_not_6;
    aux_level5_loadable_counter_4bit_0_bit_2_33_not_5 = !aux_level5_loadable_counter_4bit_0_bit_2_33_node_2;
    aux_level5_loadable_counter_4bit_0_bit_2_33_and_9 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_27 && aux_level5_loadable_counter_4bit_0_bit_2_33_not_7;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_28 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_24;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_37 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_36;
    aux_level5_loadable_counter_4bit_0_bit_2_33_or_11 = aux_level5_loadable_counter_4bit_0_bit_2_33_and_9 || aux_level5_loadable_counter_4bit_0_bit_2_33_node_37;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_29 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_28;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_32 = aux_level5_loadable_counter_4bit_0_bit_2_33_not_5;
    aux_level5_loadable_counter_4bit_0_bit_2_33_nor_13 = !(aux_level5_loadable_counter_4bit_0_bit_2_33_nor_12 || aux_level5_loadable_counter_4bit_0_bit_2_33_or_11);
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_30 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_29;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_34 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_32;
    aux_level5_loadable_counter_4bit_0_bit_2_33_and_17 = aux_level5_loadable_counter_4bit_0_bit_2_33_nor_13 && aux_level5_loadable_counter_4bit_0_bit_2_33_node_30;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_26 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_25;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_35 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_34;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_38 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_36;
    aux_level5_loadable_counter_4bit_0_bit_2_33_and_8 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_14 && aux_level5_loadable_counter_4bit_0_bit_2_33_node_26;
    aux_level5_loadable_counter_4bit_0_bit_2_33_and_16 = aux_level5_loadable_counter_4bit_0_bit_2_33_nor_12 && aux_level5_loadable_counter_4bit_0_bit_2_33_node_31;
    aux_level5_loadable_counter_4bit_0_bit_2_33_or_18 = aux_level5_loadable_counter_4bit_0_bit_2_33_and_17 || aux_level5_loadable_counter_4bit_0_bit_2_33_node_35;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_33 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_32;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_39 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_38;
    aux_level5_loadable_counter_4bit_0_bit_2_33_or_10 = aux_level5_loadable_counter_4bit_0_bit_2_33_and_8 || aux_level5_loadable_counter_4bit_0_bit_2_33_node_33;
    aux_level5_loadable_counter_4bit_0_bit_2_33_or_19 = aux_level5_loadable_counter_4bit_0_bit_2_33_and_16 || aux_level5_loadable_counter_4bit_0_bit_2_33_node_39;
    aux_level5_loadable_counter_4bit_0_bit_2_33_nor_21 = !(aux_level5_loadable_counter_4bit_0_bit_2_33_nor_20 || aux_level5_loadable_counter_4bit_0_bit_2_33_or_18);
    aux_level5_loadable_counter_4bit_0_bit_2_33_nor_12 = !(aux_level5_loadable_counter_4bit_0_bit_2_33_or_10 || aux_level5_loadable_counter_4bit_0_bit_2_33_nor_13);
    aux_level5_loadable_counter_4bit_0_bit_2_33_nor_20 = !(aux_level5_loadable_counter_4bit_0_bit_2_33_or_19 || aux_level5_loadable_counter_4bit_0_bit_2_33_nor_21);
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_22 = aux_level5_loadable_counter_4bit_0_bit_2_33_nor_20;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_23 = aux_level5_loadable_counter_4bit_0_bit_2_33_nor_21;
    aux_level5_loadable_counter_4bit_0_bit_2_33_node_31 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_30;
    aux_level5_loadable_counter_4bit_0_bit_2_33_q = aux_level5_loadable_counter_4bit_0_bit_2_33_node_22;
    aux_level5_loadable_counter_4bit_0_bit_2_33_q_bar_1 = aux_level5_loadable_counter_4bit_0_bit_2_33_node_23;
    // End IC: BIT 2
    aux_level5_loadable_counter_4bit_0_node_15 = aux_level5_loadable_counter_4bit_0_node_13;
    aux_level5_loadable_counter_4bit_0_node_24 = aux_level5_loadable_counter_4bit_0_node_23;
    aux_level5_loadable_counter_4bit_0_node_34 = aux_level5_loadable_counter_4bit_0_bit_2_33_q;
    aux_level5_loadable_counter_4bit_0_node_17 = aux_level5_loadable_counter_4bit_0_node_15;
    aux_level5_loadable_counter_4bit_0_node_27 = aux_level5_loadable_counter_4bit_0_node_24;
    aux_level5_loadable_counter_4bit_0_node_35 = aux_level5_loadable_counter_4bit_0_node_34;
    // IC: BIT 3
    aux_ic_input_level5_loadable_counter_4bit_0_bit_3_45_0 = aux_level5_loadable_counter_4bit_0_load_42_out;
    aux_ic_input_level5_loadable_counter_4bit_0_bit_3_45_1 = aux_level5_loadable_counter_4bit_0_node_51;
    aux_ic_input_level5_loadable_counter_4bit_0_bit_3_45_2 = HIGH;
    aux_ic_input_level5_loadable_counter_4bit_0_bit_3_45_3 = HIGH;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_1 = aux_ic_input_level5_loadable_counter_4bit_0_bit_3_45_1;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_0 = aux_ic_input_level5_loadable_counter_4bit_0_bit_3_45_0;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_3 = aux_ic_input_level5_loadable_counter_4bit_0_bit_3_45_3;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_2 = aux_ic_input_level5_loadable_counter_4bit_0_bit_3_45_2;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_24 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_1;
    aux_level5_loadable_counter_4bit_0_bit_3_45_not_4 = !aux_level5_loadable_counter_4bit_0_bit_3_45_node_24;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_14 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_0;
    aux_level5_loadable_counter_4bit_0_bit_3_45_not_6 = !aux_level5_loadable_counter_4bit_0_bit_3_45_node_3;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_15 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_14;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_25 = aux_level5_loadable_counter_4bit_0_bit_3_45_not_4;
    aux_level5_loadable_counter_4bit_0_bit_3_45_not_7 = !aux_level5_loadable_counter_4bit_0_bit_3_45_node_15;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_27 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_25;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_36 = aux_level5_loadable_counter_4bit_0_bit_3_45_not_6;
    aux_level5_loadable_counter_4bit_0_bit_3_45_not_5 = !aux_level5_loadable_counter_4bit_0_bit_3_45_node_2;
    aux_level5_loadable_counter_4bit_0_bit_3_45_and_9 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_27 && aux_level5_loadable_counter_4bit_0_bit_3_45_not_7;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_28 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_24;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_37 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_36;
    aux_level5_loadable_counter_4bit_0_bit_3_45_or_11 = aux_level5_loadable_counter_4bit_0_bit_3_45_and_9 || aux_level5_loadable_counter_4bit_0_bit_3_45_node_37;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_29 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_28;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_32 = aux_level5_loadable_counter_4bit_0_bit_3_45_not_5;
    aux_level5_loadable_counter_4bit_0_bit_3_45_nor_13 = !(aux_level5_loadable_counter_4bit_0_bit_3_45_nor_12 || aux_level5_loadable_counter_4bit_0_bit_3_45_or_11);
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_30 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_29;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_34 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_32;
    aux_level5_loadable_counter_4bit_0_bit_3_45_and_17 = aux_level5_loadable_counter_4bit_0_bit_3_45_nor_13 && aux_level5_loadable_counter_4bit_0_bit_3_45_node_30;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_26 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_25;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_35 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_34;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_38 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_36;
    aux_level5_loadable_counter_4bit_0_bit_3_45_and_8 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_14 && aux_level5_loadable_counter_4bit_0_bit_3_45_node_26;
    aux_level5_loadable_counter_4bit_0_bit_3_45_and_16 = aux_level5_loadable_counter_4bit_0_bit_3_45_nor_12 && aux_level5_loadable_counter_4bit_0_bit_3_45_node_31;
    aux_level5_loadable_counter_4bit_0_bit_3_45_or_18 = aux_level5_loadable_counter_4bit_0_bit_3_45_and_17 || aux_level5_loadable_counter_4bit_0_bit_3_45_node_35;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_33 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_32;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_39 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_38;
    aux_level5_loadable_counter_4bit_0_bit_3_45_or_10 = aux_level5_loadable_counter_4bit_0_bit_3_45_and_8 || aux_level5_loadable_counter_4bit_0_bit_3_45_node_33;
    aux_level5_loadable_counter_4bit_0_bit_3_45_or_19 = aux_level5_loadable_counter_4bit_0_bit_3_45_and_16 || aux_level5_loadable_counter_4bit_0_bit_3_45_node_39;
    aux_level5_loadable_counter_4bit_0_bit_3_45_nor_21 = !(aux_level5_loadable_counter_4bit_0_bit_3_45_nor_20 || aux_level5_loadable_counter_4bit_0_bit_3_45_or_18);
    aux_level5_loadable_counter_4bit_0_bit_3_45_nor_12 = !(aux_level5_loadable_counter_4bit_0_bit_3_45_or_10 || aux_level5_loadable_counter_4bit_0_bit_3_45_nor_13);
    aux_level5_loadable_counter_4bit_0_bit_3_45_nor_20 = !(aux_level5_loadable_counter_4bit_0_bit_3_45_or_19 || aux_level5_loadable_counter_4bit_0_bit_3_45_nor_21);
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_22 = aux_level5_loadable_counter_4bit_0_bit_3_45_nor_20;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_23 = aux_level5_loadable_counter_4bit_0_bit_3_45_nor_21;
    aux_level5_loadable_counter_4bit_0_bit_3_45_node_31 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_30;
    aux_level5_loadable_counter_4bit_0_bit_3_45_q = aux_level5_loadable_counter_4bit_0_bit_3_45_node_22;
    aux_level5_loadable_counter_4bit_0_bit_3_45_q_bar_1 = aux_level5_loadable_counter_4bit_0_bit_3_45_node_23;
    // End IC: BIT 3
    aux_level5_loadable_counter_4bit_0_and_26 = aux_level5_loadable_counter_4bit_0_node_27 && aux_level5_loadable_counter_4bit_0_node_17;
    aux_level5_loadable_counter_4bit_0_node_36 = aux_level5_loadable_counter_4bit_0_node_35;
    aux_level5_loadable_counter_4bit_0_node_46 = aux_level5_loadable_counter_4bit_0_bit_3_45_q;
    aux_level5_loadable_counter_4bit_0_node_55 = aux_level5_loadable_counter_4bit_0_node_1;
    aux_level5_loadable_counter_4bit_0_node_29 = aux_level5_loadable_counter_4bit_0_and_26;
    aux_level5_loadable_counter_4bit_0_node_39 = aux_level5_loadable_counter_4bit_0_node_36;
    aux_level5_loadable_counter_4bit_0_node_47 = aux_level5_loadable_counter_4bit_0_node_46;
    aux_level5_loadable_counter_4bit_0_node_56 = aux_level5_loadable_counter_4bit_0_node_55;
    aux_level5_loadable_counter_4bit_0_and_38 = aux_level5_loadable_counter_4bit_0_node_39 && aux_level5_loadable_counter_4bit_0_node_29;
    aux_level5_loadable_counter_4bit_0_node_48 = aux_level5_loadable_counter_4bit_0_node_47;
    aux_level5_loadable_counter_4bit_0_node_57 = aux_level5_loadable_counter_4bit_0_node_56;
    aux_level5_loadable_counter_4bit_0_node_8 = aux_level5_loadable_counter_4bit_0_node_2;
    aux_level5_loadable_counter_4bit_0_node_14 = aux_level5_loadable_counter_4bit_0_node_13;
    aux_level5_loadable_counter_4bit_0_node_19 = aux_level5_loadable_counter_4bit_0_node_3;
    aux_level5_loadable_counter_4bit_0_node_25 = aux_level5_loadable_counter_4bit_0_node_24;
    aux_level5_loadable_counter_4bit_0_node_31 = aux_level5_loadable_counter_4bit_0_node_4;
    aux_level5_loadable_counter_4bit_0_node_37 = aux_level5_loadable_counter_4bit_0_node_36;
    aux_level5_loadable_counter_4bit_0_node_41 = aux_level5_loadable_counter_4bit_0_and_38;
    aux_level5_loadable_counter_4bit_0_node_43 = aux_level5_loadable_counter_4bit_0_node_5;
    aux_level5_loadable_counter_4bit_0_node_49 = aux_level5_loadable_counter_4bit_0_node_48;
    aux_level5_loadable_counter_4bit_0_node_58 = aux_level5_loadable_counter_4bit_0_node_57;
    aux_level5_loadable_counter_4bit_0_not_6 = !aux_level5_loadable_counter_4bit_0_node_14;
    aux_level5_loadable_counter_4bit_0_node_9 = aux_level5_loadable_counter_4bit_0_node_8;
    aux_level5_loadable_counter_4bit_0_xor_16 = aux_level5_loadable_counter_4bit_0_node_25 ^ aux_level5_loadable_counter_4bit_0_node_17;
    aux_level5_loadable_counter_4bit_0_node_20 = aux_level5_loadable_counter_4bit_0_node_19;
    aux_level5_loadable_counter_4bit_0_xor_28 = aux_level5_loadable_counter_4bit_0_node_37 ^ aux_level5_loadable_counter_4bit_0_node_29;
    aux_level5_loadable_counter_4bit_0_node_32 = aux_level5_loadable_counter_4bit_0_node_31;
    aux_level5_loadable_counter_4bit_0_xor_40 = aux_level5_loadable_counter_4bit_0_node_49 ^ aux_level5_loadable_counter_4bit_0_node_41;
    aux_level5_loadable_counter_4bit_0_node_44 = aux_level5_loadable_counter_4bit_0_node_43;
    aux_level5_loadable_counter_4bit_0_node_59 = aux_level5_loadable_counter_4bit_0_node_58;
    // IC: LOAD
    aux_ic_input_level5_loadable_counter_4bit_0_load_7_0 = aux_level5_loadable_counter_4bit_0_not_6;
    aux_ic_input_level5_loadable_counter_4bit_0_load_7_1 = aux_level5_loadable_counter_4bit_0_node_9;
    aux_ic_input_level5_loadable_counter_4bit_0_load_7_2 = aux_level5_loadable_counter_4bit_0_node_59;
    aux_ic_input_level5_loadable_counter_4bit_0_load_7_3 = HIGH;
    aux_level5_loadable_counter_4bit_0_load_7_node_0 = aux_ic_input_level5_loadable_counter_4bit_0_load_7_0;
    aux_level5_loadable_counter_4bit_0_load_7_node_1 = aux_ic_input_level5_loadable_counter_4bit_0_load_7_1;
    aux_level5_loadable_counter_4bit_0_load_7_node_3 = aux_ic_input_level5_loadable_counter_4bit_0_load_7_2;
    aux_level5_loadable_counter_4bit_0_load_7_node_4 = aux_ic_input_level5_loadable_counter_4bit_0_load_7_3;
    //Multiplexer
    if ((aux_level5_loadable_counter_4bit_0_load_7_node_3) == 0) {
        aux_level5_loadable_counter_4bit_0_load_7_mux_2 = aux_level5_loadable_counter_4bit_0_load_7_node_0;
    } else if ((aux_level5_loadable_counter_4bit_0_load_7_node_3) == 1) {
        aux_level5_loadable_counter_4bit_0_load_7_mux_2 = aux_level5_loadable_counter_4bit_0_load_7_node_1;
    } else {
        aux_level5_loadable_counter_4bit_0_load_7_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_loadable_counter_4bit_0_load_7_node_6 = aux_level5_loadable_counter_4bit_0_load_7_node_4;
    aux_level5_loadable_counter_4bit_0_load_7_and_5 = aux_level5_loadable_counter_4bit_0_load_7_mux_2 && aux_level5_loadable_counter_4bit_0_load_7_node_6;
    aux_level5_loadable_counter_4bit_0_load_7_node_7 = aux_level5_loadable_counter_4bit_0_load_7_and_5;
    aux_level5_loadable_counter_4bit_0_load_7_out = aux_level5_loadable_counter_4bit_0_load_7_node_7;
    // End IC: LOAD
    // IC: LOAD
    aux_ic_input_level5_loadable_counter_4bit_0_load_18_0 = aux_level5_loadable_counter_4bit_0_xor_16;
    aux_ic_input_level5_loadable_counter_4bit_0_load_18_1 = aux_level5_loadable_counter_4bit_0_node_20;
    aux_ic_input_level5_loadable_counter_4bit_0_load_18_2 = aux_level5_loadable_counter_4bit_0_node_58;
    aux_ic_input_level5_loadable_counter_4bit_0_load_18_3 = HIGH;
    aux_level5_loadable_counter_4bit_0_load_18_node_0 = aux_ic_input_level5_loadable_counter_4bit_0_load_18_0;
    aux_level5_loadable_counter_4bit_0_load_18_node_1 = aux_ic_input_level5_loadable_counter_4bit_0_load_18_1;
    aux_level5_loadable_counter_4bit_0_load_18_node_3 = aux_ic_input_level5_loadable_counter_4bit_0_load_18_2;
    aux_level5_loadable_counter_4bit_0_load_18_node_4 = aux_ic_input_level5_loadable_counter_4bit_0_load_18_3;
    //Multiplexer
    if ((aux_level5_loadable_counter_4bit_0_load_18_node_3) == 0) {
        aux_level5_loadable_counter_4bit_0_load_18_mux_2 = aux_level5_loadable_counter_4bit_0_load_18_node_0;
    } else if ((aux_level5_loadable_counter_4bit_0_load_18_node_3) == 1) {
        aux_level5_loadable_counter_4bit_0_load_18_mux_2 = aux_level5_loadable_counter_4bit_0_load_18_node_1;
    } else {
        aux_level5_loadable_counter_4bit_0_load_18_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_loadable_counter_4bit_0_load_18_node_6 = aux_level5_loadable_counter_4bit_0_load_18_node_4;
    aux_level5_loadable_counter_4bit_0_load_18_and_5 = aux_level5_loadable_counter_4bit_0_load_18_mux_2 && aux_level5_loadable_counter_4bit_0_load_18_node_6;
    aux_level5_loadable_counter_4bit_0_load_18_node_7 = aux_level5_loadable_counter_4bit_0_load_18_and_5;
    aux_level5_loadable_counter_4bit_0_load_18_out = aux_level5_loadable_counter_4bit_0_load_18_node_7;
    // End IC: LOAD
    // IC: LOAD
    aux_ic_input_level5_loadable_counter_4bit_0_load_30_0 = aux_level5_loadable_counter_4bit_0_xor_28;
    aux_ic_input_level5_loadable_counter_4bit_0_load_30_1 = aux_level5_loadable_counter_4bit_0_node_32;
    aux_ic_input_level5_loadable_counter_4bit_0_load_30_2 = aux_level5_loadable_counter_4bit_0_node_57;
    aux_ic_input_level5_loadable_counter_4bit_0_load_30_3 = HIGH;
    aux_level5_loadable_counter_4bit_0_load_30_node_0 = aux_ic_input_level5_loadable_counter_4bit_0_load_30_0;
    aux_level5_loadable_counter_4bit_0_load_30_node_1 = aux_ic_input_level5_loadable_counter_4bit_0_load_30_1;
    aux_level5_loadable_counter_4bit_0_load_30_node_3 = aux_ic_input_level5_loadable_counter_4bit_0_load_30_2;
    aux_level5_loadable_counter_4bit_0_load_30_node_4 = aux_ic_input_level5_loadable_counter_4bit_0_load_30_3;
    //Multiplexer
    if ((aux_level5_loadable_counter_4bit_0_load_30_node_3) == 0) {
        aux_level5_loadable_counter_4bit_0_load_30_mux_2 = aux_level5_loadable_counter_4bit_0_load_30_node_0;
    } else if ((aux_level5_loadable_counter_4bit_0_load_30_node_3) == 1) {
        aux_level5_loadable_counter_4bit_0_load_30_mux_2 = aux_level5_loadable_counter_4bit_0_load_30_node_1;
    } else {
        aux_level5_loadable_counter_4bit_0_load_30_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_loadable_counter_4bit_0_load_30_node_6 = aux_level5_loadable_counter_4bit_0_load_30_node_4;
    aux_level5_loadable_counter_4bit_0_load_30_and_5 = aux_level5_loadable_counter_4bit_0_load_30_mux_2 && aux_level5_loadable_counter_4bit_0_load_30_node_6;
    aux_level5_loadable_counter_4bit_0_load_30_node_7 = aux_level5_loadable_counter_4bit_0_load_30_and_5;
    aux_level5_loadable_counter_4bit_0_load_30_out = aux_level5_loadable_counter_4bit_0_load_30_node_7;
    // End IC: LOAD
    // IC: LOAD
    aux_ic_input_level5_loadable_counter_4bit_0_load_42_0 = aux_level5_loadable_counter_4bit_0_xor_40;
    aux_ic_input_level5_loadable_counter_4bit_0_load_42_1 = aux_level5_loadable_counter_4bit_0_node_44;
    aux_ic_input_level5_loadable_counter_4bit_0_load_42_2 = aux_level5_loadable_counter_4bit_0_node_56;
    aux_ic_input_level5_loadable_counter_4bit_0_load_42_3 = HIGH;
    aux_level5_loadable_counter_4bit_0_load_42_node_0 = aux_ic_input_level5_loadable_counter_4bit_0_load_42_0;
    aux_level5_loadable_counter_4bit_0_load_42_node_1 = aux_ic_input_level5_loadable_counter_4bit_0_load_42_1;
    aux_level5_loadable_counter_4bit_0_load_42_node_3 = aux_ic_input_level5_loadable_counter_4bit_0_load_42_2;
    aux_level5_loadable_counter_4bit_0_load_42_node_4 = aux_ic_input_level5_loadable_counter_4bit_0_load_42_3;
    //Multiplexer
    if ((aux_level5_loadable_counter_4bit_0_load_42_node_3) == 0) {
        aux_level5_loadable_counter_4bit_0_load_42_mux_2 = aux_level5_loadable_counter_4bit_0_load_42_node_0;
    } else if ((aux_level5_loadable_counter_4bit_0_load_42_node_3) == 1) {
        aux_level5_loadable_counter_4bit_0_load_42_mux_2 = aux_level5_loadable_counter_4bit_0_load_42_node_1;
    } else {
        aux_level5_loadable_counter_4bit_0_load_42_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_loadable_counter_4bit_0_load_42_node_6 = aux_level5_loadable_counter_4bit_0_load_42_node_4;
    aux_level5_loadable_counter_4bit_0_load_42_and_5 = aux_level5_loadable_counter_4bit_0_load_42_mux_2 && aux_level5_loadable_counter_4bit_0_load_42_node_6;
    aux_level5_loadable_counter_4bit_0_load_42_node_7 = aux_level5_loadable_counter_4bit_0_load_42_and_5;
    aux_level5_loadable_counter_4bit_0_load_42_out = aux_level5_loadable_counter_4bit_0_load_42_node_7;
    // End IC: LOAD
    aux_level5_loadable_counter_4bit_0_node_60 = aux_level5_loadable_counter_4bit_0_node_11;
    aux_level5_loadable_counter_4bit_0_node_61 = aux_level5_loadable_counter_4bit_0_node_22;
    aux_level5_loadable_counter_4bit_0_node_62 = aux_level5_loadable_counter_4bit_0_node_34;
    aux_level5_loadable_counter_4bit_0_node_63 = aux_level5_loadable_counter_4bit_0_node_46;
    aux_level5_loadable_counter_4bit_0_q0 = aux_level5_loadable_counter_4bit_0_node_60;
    aux_level5_loadable_counter_4bit_0_q1_1 = aux_level5_loadable_counter_4bit_0_node_61;
    aux_level5_loadable_counter_4bit_0_q2_2 = aux_level5_loadable_counter_4bit_0_node_62;
    aux_level5_loadable_counter_4bit_0_q3_3 = aux_level5_loadable_counter_4bit_0_node_63;
    // End IC: LEVEL5_LOADABLE_COUNTER_4BIT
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
    digitalWrite(led1_1, aux_level5_loadable_counter_4bit_0_q0);
    digitalWrite(led2_1, aux_level5_loadable_counter_4bit_0_q1_1);
    digitalWrite(led3_1, aux_level5_loadable_counter_4bit_0_q2_2);
    digitalWrite(led4_1, aux_level5_loadable_counter_4bit_0_q3_3);
}
