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
// IC: LEVEL4_JOHNSON_COUNTER_4BIT
bool aux_level4_johnson_counter_4bit_0_q0 = LOW;
bool aux_level4_johnson_counter_4bit_0_q1_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_q2_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_q3_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_not_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_7 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_8 = LOW;
// IC: HOLD
bool aux_level4_johnson_counter_4bit_0_hold_9_out = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_9_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_9_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_9_mux_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_9_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_9_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_9_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_9_node_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_9_node_7 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_9_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_9_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_9_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_9_3 = LOW;
// End IC: HOLD
// IC: LOAD
bool aux_level4_johnson_counter_4bit_0_load_10_out = LOW;
bool aux_level4_johnson_counter_4bit_0_load_10_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_10_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_10_mux_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_10_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_10_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_10_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_10_node_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_10_node_7 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_10_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_10_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_10_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_10_3 = LOW;
// End IC: LOAD
// IC: FF
bool aux_level4_johnson_counter_4bit_0_ff_11_q = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_q_bar_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_not_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_not_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_not_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_not_7 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_and_8 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_and_9 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_or_10 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_or_11 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_nor_12 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_nor_13 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_14 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_15 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_and_16 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_and_17 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_or_18 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_or_19 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_nor_20 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_nor_21 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_22 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_23 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_24 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_25 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_26 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_27 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_28 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_29 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_30 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_31 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_32 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_33 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_34 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_35 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_36 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_37 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_38 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_11_node_39 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_11_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_11_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_11_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_11_3 = LOW;
// End IC: FF
bool aux_level4_johnson_counter_4bit_0_node_12 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_13 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_14 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_15 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_16 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_17 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_18 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_19 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_20 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_21 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_22 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_23 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_24 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_25 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_26 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_27 = LOW;
// IC: HOLD
bool aux_level4_johnson_counter_4bit_0_hold_28_out = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_28_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_28_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_28_mux_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_28_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_28_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_28_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_28_node_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_28_node_7 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_28_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_28_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_28_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_28_3 = LOW;
// End IC: HOLD
// IC: LOAD
bool aux_level4_johnson_counter_4bit_0_load_29_out = LOW;
bool aux_level4_johnson_counter_4bit_0_load_29_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_29_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_29_mux_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_29_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_29_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_29_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_29_node_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_29_node_7 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_29_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_29_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_29_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_29_3 = LOW;
// End IC: LOAD
// IC: FF
bool aux_level4_johnson_counter_4bit_0_ff_30_q = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_q_bar_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_not_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_not_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_not_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_not_7 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_and_8 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_and_9 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_or_10 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_or_11 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_nor_12 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_nor_13 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_14 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_15 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_and_16 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_and_17 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_or_18 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_or_19 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_nor_20 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_nor_21 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_22 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_23 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_24 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_25 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_26 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_27 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_28 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_29 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_30 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_31 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_32 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_33 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_34 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_35 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_36 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_37 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_38 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_30_node_39 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_30_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_30_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_30_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_30_3 = LOW;
// End IC: FF
bool aux_level4_johnson_counter_4bit_0_node_31 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_32 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_33 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_34 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_35 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_36 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_37 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_38 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_39 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_40 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_41 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_42 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_43 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_44 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_45 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_46 = LOW;
// IC: HOLD
bool aux_level4_johnson_counter_4bit_0_hold_47_out = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_47_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_47_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_47_mux_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_47_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_47_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_47_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_47_node_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_47_node_7 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_47_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_47_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_47_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_47_3 = LOW;
// End IC: HOLD
// IC: LOAD
bool aux_level4_johnson_counter_4bit_0_load_48_out = LOW;
bool aux_level4_johnson_counter_4bit_0_load_48_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_48_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_48_mux_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_48_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_48_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_48_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_48_node_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_48_node_7 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_48_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_48_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_48_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_48_3 = LOW;
// End IC: LOAD
// IC: FF
bool aux_level4_johnson_counter_4bit_0_ff_49_q = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_q_bar_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_not_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_not_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_not_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_not_7 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_and_8 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_and_9 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_or_10 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_or_11 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_nor_12 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_nor_13 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_14 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_15 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_and_16 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_and_17 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_or_18 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_or_19 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_nor_20 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_nor_21 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_22 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_23 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_24 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_25 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_26 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_27 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_28 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_29 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_30 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_31 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_32 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_33 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_34 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_35 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_36 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_37 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_38 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_49_node_39 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_49_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_49_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_49_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_49_3 = LOW;
// End IC: FF
bool aux_level4_johnson_counter_4bit_0_node_50 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_51 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_52 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_53 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_54 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_55 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_56 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_57 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_58 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_59 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_60 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_61 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_62 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_63 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_64 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_65 = LOW;
// IC: HOLD
bool aux_level4_johnson_counter_4bit_0_hold_66_out = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_66_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_66_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_66_mux_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_66_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_66_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_66_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_66_node_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_66_node_7 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_66_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_66_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_66_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_66_3 = LOW;
// End IC: HOLD
// IC: LOAD
bool aux_level4_johnson_counter_4bit_0_load_67_out = LOW;
bool aux_level4_johnson_counter_4bit_0_load_67_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_67_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_67_mux_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_67_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_67_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_67_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_67_node_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_67_node_7 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_67_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_67_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_67_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_67_3 = LOW;
// End IC: LOAD
// IC: FF
bool aux_level4_johnson_counter_4bit_0_ff_68_q = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_q_bar_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_not_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_not_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_not_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_not_7 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_and_8 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_and_9 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_or_10 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_or_11 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_nor_12 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_nor_13 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_14 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_15 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_and_16 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_and_17 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_or_18 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_or_19 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_nor_20 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_nor_21 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_22 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_23 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_24 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_25 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_26 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_27 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_28 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_29 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_30 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_31 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_32 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_33 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_34 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_35 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_36 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_37 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_38 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff_68_node_39 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_68_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_68_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_68_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff_68_3 = LOW;
// End IC: FF
bool aux_level4_johnson_counter_4bit_0_node_69 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_70 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_71 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_72 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_73 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_74 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_75 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_76 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_77 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_78 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_79 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_80 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_81 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_82 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_83 = LOW;
bool aux_level4_johnson_counter_4bit_0_not_84 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_85 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_86 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_87 = LOW;
bool aux_level4_johnson_counter_4bit_0_or_88 = LOW;
bool aux_level4_johnson_counter_4bit_0_and_89 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_90 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_91 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_92 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_93 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_94 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_95 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_96 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_3 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_4 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_5 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_6 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_7 = LOW;
// End IC: LEVEL4_JOHNSON_COUNTER_4BIT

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
    // IC: LEVEL4_JOHNSON_COUNTER_4BIT
    aux_ic_input_level4_johnson_counter_4bit_0_0 = input_switch1_val;
    aux_ic_input_level4_johnson_counter_4bit_0_1 = input_switch2_val;
    aux_ic_input_level4_johnson_counter_4bit_0_2 = input_switch3_val;
    aux_ic_input_level4_johnson_counter_4bit_0_3 = input_switch4_val;
    aux_ic_input_level4_johnson_counter_4bit_0_4 = input_switch5_val;
    aux_ic_input_level4_johnson_counter_4bit_0_5 = input_switch6_val;
    aux_ic_input_level4_johnson_counter_4bit_0_6 = input_switch7_val;
    aux_ic_input_level4_johnson_counter_4bit_0_7 = input_switch8_val;
    aux_level4_johnson_counter_4bit_0_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_3;
    aux_level4_johnson_counter_4bit_0_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_0;
    aux_level4_johnson_counter_4bit_0_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_1;
    aux_level4_johnson_counter_4bit_0_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_2;
    aux_level4_johnson_counter_4bit_0_node_5 = aux_ic_input_level4_johnson_counter_4bit_0_4;
    aux_level4_johnson_counter_4bit_0_node_6 = aux_ic_input_level4_johnson_counter_4bit_0_5;
    aux_level4_johnson_counter_4bit_0_node_7 = aux_ic_input_level4_johnson_counter_4bit_0_6;
    aux_level4_johnson_counter_4bit_0_node_8 = aux_ic_input_level4_johnson_counter_4bit_0_7;
    aux_level4_johnson_counter_4bit_0_not_4 = !aux_level4_johnson_counter_4bit_0_node_3;
    aux_level4_johnson_counter_4bit_0_node_18 = aux_level4_johnson_counter_4bit_0_node_0;
    aux_level4_johnson_counter_4bit_0_node_20 = aux_level4_johnson_counter_4bit_0_not_4;
    aux_level4_johnson_counter_4bit_0_node_37 = aux_level4_johnson_counter_4bit_0_node_18;
    aux_level4_johnson_counter_4bit_0_node_39 = aux_level4_johnson_counter_4bit_0_node_20;
    aux_level4_johnson_counter_4bit_0_node_56 = aux_level4_johnson_counter_4bit_0_node_37;
    aux_level4_johnson_counter_4bit_0_node_58 = aux_level4_johnson_counter_4bit_0_node_39;
    aux_level4_johnson_counter_4bit_0_node_75 = aux_level4_johnson_counter_4bit_0_node_56;
    aux_level4_johnson_counter_4bit_0_node_77 = aux_level4_johnson_counter_4bit_0_node_58;
    aux_level4_johnson_counter_4bit_0_node_76 = aux_level4_johnson_counter_4bit_0_node_75;
    aux_level4_johnson_counter_4bit_0_node_78 = aux_level4_johnson_counter_4bit_0_node_77;
    // IC: FF
    aux_ic_input_level4_johnson_counter_4bit_0_ff_68_0 = aux_level4_johnson_counter_4bit_0_load_67_out;
    aux_ic_input_level4_johnson_counter_4bit_0_ff_68_1 = aux_level4_johnson_counter_4bit_0_node_76;
    aux_ic_input_level4_johnson_counter_4bit_0_ff_68_2 = HIGH;
    aux_ic_input_level4_johnson_counter_4bit_0_ff_68_3 = aux_level4_johnson_counter_4bit_0_node_78;
    aux_level4_johnson_counter_4bit_0_ff_68_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_ff_68_1;
    aux_level4_johnson_counter_4bit_0_ff_68_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_ff_68_0;
    aux_level4_johnson_counter_4bit_0_ff_68_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_ff_68_3;
    aux_level4_johnson_counter_4bit_0_ff_68_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_ff_68_2;
    aux_level4_johnson_counter_4bit_0_ff_68_node_24 = aux_level4_johnson_counter_4bit_0_ff_68_node_1;
    aux_level4_johnson_counter_4bit_0_ff_68_not_4 = !aux_level4_johnson_counter_4bit_0_ff_68_node_24;
    aux_level4_johnson_counter_4bit_0_ff_68_node_14 = aux_level4_johnson_counter_4bit_0_ff_68_node_0;
    aux_level4_johnson_counter_4bit_0_ff_68_not_6 = !aux_level4_johnson_counter_4bit_0_ff_68_node_3;
    aux_level4_johnson_counter_4bit_0_ff_68_node_15 = aux_level4_johnson_counter_4bit_0_ff_68_node_14;
    aux_level4_johnson_counter_4bit_0_ff_68_node_25 = aux_level4_johnson_counter_4bit_0_ff_68_not_4;
    aux_level4_johnson_counter_4bit_0_ff_68_not_7 = !aux_level4_johnson_counter_4bit_0_ff_68_node_15;
    aux_level4_johnson_counter_4bit_0_ff_68_node_27 = aux_level4_johnson_counter_4bit_0_ff_68_node_25;
    aux_level4_johnson_counter_4bit_0_ff_68_node_36 = aux_level4_johnson_counter_4bit_0_ff_68_not_6;
    aux_level4_johnson_counter_4bit_0_ff_68_not_5 = !aux_level4_johnson_counter_4bit_0_ff_68_node_2;
    aux_level4_johnson_counter_4bit_0_ff_68_and_9 = aux_level4_johnson_counter_4bit_0_ff_68_node_27 && aux_level4_johnson_counter_4bit_0_ff_68_not_7;
    aux_level4_johnson_counter_4bit_0_ff_68_node_28 = aux_level4_johnson_counter_4bit_0_ff_68_node_24;
    aux_level4_johnson_counter_4bit_0_ff_68_node_37 = aux_level4_johnson_counter_4bit_0_ff_68_node_36;
    aux_level4_johnson_counter_4bit_0_ff_68_or_11 = aux_level4_johnson_counter_4bit_0_ff_68_and_9 || aux_level4_johnson_counter_4bit_0_ff_68_node_37;
    aux_level4_johnson_counter_4bit_0_ff_68_node_29 = aux_level4_johnson_counter_4bit_0_ff_68_node_28;
    aux_level4_johnson_counter_4bit_0_ff_68_node_32 = aux_level4_johnson_counter_4bit_0_ff_68_not_5;
    aux_level4_johnson_counter_4bit_0_ff_68_nor_13 = !(aux_level4_johnson_counter_4bit_0_ff_68_nor_12 || aux_level4_johnson_counter_4bit_0_ff_68_or_11);
    aux_level4_johnson_counter_4bit_0_ff_68_node_30 = aux_level4_johnson_counter_4bit_0_ff_68_node_29;
    aux_level4_johnson_counter_4bit_0_ff_68_node_34 = aux_level4_johnson_counter_4bit_0_ff_68_node_32;
    aux_level4_johnson_counter_4bit_0_ff_68_and_17 = aux_level4_johnson_counter_4bit_0_ff_68_nor_13 && aux_level4_johnson_counter_4bit_0_ff_68_node_30;
    aux_level4_johnson_counter_4bit_0_ff_68_node_26 = aux_level4_johnson_counter_4bit_0_ff_68_node_25;
    aux_level4_johnson_counter_4bit_0_ff_68_node_35 = aux_level4_johnson_counter_4bit_0_ff_68_node_34;
    aux_level4_johnson_counter_4bit_0_ff_68_node_38 = aux_level4_johnson_counter_4bit_0_ff_68_node_36;
    aux_level4_johnson_counter_4bit_0_ff_68_and_8 = aux_level4_johnson_counter_4bit_0_ff_68_node_14 && aux_level4_johnson_counter_4bit_0_ff_68_node_26;
    aux_level4_johnson_counter_4bit_0_ff_68_and_16 = aux_level4_johnson_counter_4bit_0_ff_68_nor_12 && aux_level4_johnson_counter_4bit_0_ff_68_node_31;
    aux_level4_johnson_counter_4bit_0_ff_68_or_18 = aux_level4_johnson_counter_4bit_0_ff_68_and_17 || aux_level4_johnson_counter_4bit_0_ff_68_node_35;
    aux_level4_johnson_counter_4bit_0_ff_68_node_33 = aux_level4_johnson_counter_4bit_0_ff_68_node_32;
    aux_level4_johnson_counter_4bit_0_ff_68_node_39 = aux_level4_johnson_counter_4bit_0_ff_68_node_38;
    aux_level4_johnson_counter_4bit_0_ff_68_or_10 = aux_level4_johnson_counter_4bit_0_ff_68_and_8 || aux_level4_johnson_counter_4bit_0_ff_68_node_33;
    aux_level4_johnson_counter_4bit_0_ff_68_or_19 = aux_level4_johnson_counter_4bit_0_ff_68_and_16 || aux_level4_johnson_counter_4bit_0_ff_68_node_39;
    aux_level4_johnson_counter_4bit_0_ff_68_nor_21 = !(aux_level4_johnson_counter_4bit_0_ff_68_nor_20 || aux_level4_johnson_counter_4bit_0_ff_68_or_18);
    aux_level4_johnson_counter_4bit_0_ff_68_nor_12 = !(aux_level4_johnson_counter_4bit_0_ff_68_or_10 || aux_level4_johnson_counter_4bit_0_ff_68_nor_13);
    aux_level4_johnson_counter_4bit_0_ff_68_nor_20 = !(aux_level4_johnson_counter_4bit_0_ff_68_or_19 || aux_level4_johnson_counter_4bit_0_ff_68_nor_21);
    aux_level4_johnson_counter_4bit_0_ff_68_node_22 = aux_level4_johnson_counter_4bit_0_ff_68_nor_20;
    aux_level4_johnson_counter_4bit_0_ff_68_node_23 = aux_level4_johnson_counter_4bit_0_ff_68_nor_21;
    aux_level4_johnson_counter_4bit_0_ff_68_node_31 = aux_level4_johnson_counter_4bit_0_ff_68_node_30;
    aux_level4_johnson_counter_4bit_0_ff_68_q = aux_level4_johnson_counter_4bit_0_ff_68_node_22;
    aux_level4_johnson_counter_4bit_0_ff_68_q_bar_1 = aux_level4_johnson_counter_4bit_0_ff_68_node_23;
    // End IC: FF
    aux_level4_johnson_counter_4bit_0_node_79 = aux_level4_johnson_counter_4bit_0_ff_68_q;
    aux_level4_johnson_counter_4bit_0_node_81 = aux_level4_johnson_counter_4bit_0_node_79;
    aux_level4_johnson_counter_4bit_0_node_85 = aux_level4_johnson_counter_4bit_0_node_81;
    aux_level4_johnson_counter_4bit_0_not_84 = !aux_level4_johnson_counter_4bit_0_node_85;
    aux_level4_johnson_counter_4bit_0_node_12 = aux_level4_johnson_counter_4bit_0_node_1;
    aux_level4_johnson_counter_4bit_0_node_86 = aux_level4_johnson_counter_4bit_0_not_84;
    aux_level4_johnson_counter_4bit_0_node_13 = aux_level4_johnson_counter_4bit_0_node_12;
    aux_level4_johnson_counter_4bit_0_node_14 = aux_level4_johnson_counter_4bit_0_node_5;
    aux_level4_johnson_counter_4bit_0_node_16 = aux_level4_johnson_counter_4bit_0_node_2;
    aux_level4_johnson_counter_4bit_0_node_87 = aux_level4_johnson_counter_4bit_0_node_86;
    // IC: HOLD
    aux_ic_input_level4_johnson_counter_4bit_0_hold_9_0 = aux_level4_johnson_counter_4bit_0_node_27;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_9_1 = aux_level4_johnson_counter_4bit_0_node_87;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_9_2 = aux_level4_johnson_counter_4bit_0_node_13;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_9_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_hold_9_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_hold_9_0;
    aux_level4_johnson_counter_4bit_0_hold_9_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_hold_9_1;
    aux_level4_johnson_counter_4bit_0_hold_9_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_hold_9_2;
    aux_level4_johnson_counter_4bit_0_hold_9_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_hold_9_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_hold_9_node_3) == 0) {
        aux_level4_johnson_counter_4bit_0_hold_9_mux_2 = aux_level4_johnson_counter_4bit_0_hold_9_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_hold_9_node_3) == 1) {
        aux_level4_johnson_counter_4bit_0_hold_9_mux_2 = aux_level4_johnson_counter_4bit_0_hold_9_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_hold_9_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_hold_9_node_6 = aux_level4_johnson_counter_4bit_0_hold_9_node_4;
    aux_level4_johnson_counter_4bit_0_hold_9_and_5 = aux_level4_johnson_counter_4bit_0_hold_9_mux_2 && aux_level4_johnson_counter_4bit_0_hold_9_node_6;
    aux_level4_johnson_counter_4bit_0_hold_9_node_7 = aux_level4_johnson_counter_4bit_0_hold_9_and_5;
    aux_level4_johnson_counter_4bit_0_hold_9_out = aux_level4_johnson_counter_4bit_0_hold_9_node_7;
    // End IC: HOLD
    aux_level4_johnson_counter_4bit_0_node_15 = aux_level4_johnson_counter_4bit_0_node_14;
    aux_level4_johnson_counter_4bit_0_node_17 = aux_level4_johnson_counter_4bit_0_node_16;
    // IC: LOAD
    aux_ic_input_level4_johnson_counter_4bit_0_load_10_0 = aux_level4_johnson_counter_4bit_0_hold_9_out;
    aux_ic_input_level4_johnson_counter_4bit_0_load_10_1 = aux_level4_johnson_counter_4bit_0_node_15;
    aux_ic_input_level4_johnson_counter_4bit_0_load_10_2 = aux_level4_johnson_counter_4bit_0_node_17;
    aux_ic_input_level4_johnson_counter_4bit_0_load_10_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_load_10_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_load_10_0;
    aux_level4_johnson_counter_4bit_0_load_10_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_load_10_1;
    aux_level4_johnson_counter_4bit_0_load_10_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_load_10_2;
    aux_level4_johnson_counter_4bit_0_load_10_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_load_10_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_load_10_node_3) == 0) {
        aux_level4_johnson_counter_4bit_0_load_10_mux_2 = aux_level4_johnson_counter_4bit_0_load_10_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_load_10_node_3) == 1) {
        aux_level4_johnson_counter_4bit_0_load_10_mux_2 = aux_level4_johnson_counter_4bit_0_load_10_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_load_10_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_load_10_node_6 = aux_level4_johnson_counter_4bit_0_load_10_node_4;
    aux_level4_johnson_counter_4bit_0_load_10_and_5 = aux_level4_johnson_counter_4bit_0_load_10_mux_2 && aux_level4_johnson_counter_4bit_0_load_10_node_6;
    aux_level4_johnson_counter_4bit_0_load_10_node_7 = aux_level4_johnson_counter_4bit_0_load_10_and_5;
    aux_level4_johnson_counter_4bit_0_load_10_out = aux_level4_johnson_counter_4bit_0_load_10_node_7;
    // End IC: LOAD
    aux_level4_johnson_counter_4bit_0_node_19 = aux_level4_johnson_counter_4bit_0_node_18;
    aux_level4_johnson_counter_4bit_0_node_21 = aux_level4_johnson_counter_4bit_0_node_20;
    // IC: FF
    aux_ic_input_level4_johnson_counter_4bit_0_ff_11_0 = aux_level4_johnson_counter_4bit_0_load_10_out;
    aux_ic_input_level4_johnson_counter_4bit_0_ff_11_1 = aux_level4_johnson_counter_4bit_0_node_19;
    aux_ic_input_level4_johnson_counter_4bit_0_ff_11_2 = aux_level4_johnson_counter_4bit_0_node_21;
    aux_ic_input_level4_johnson_counter_4bit_0_ff_11_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_ff_11_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_ff_11_1;
    aux_level4_johnson_counter_4bit_0_ff_11_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_ff_11_0;
    aux_level4_johnson_counter_4bit_0_ff_11_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_ff_11_3;
    aux_level4_johnson_counter_4bit_0_ff_11_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_ff_11_2;
    aux_level4_johnson_counter_4bit_0_ff_11_node_24 = aux_level4_johnson_counter_4bit_0_ff_11_node_1;
    aux_level4_johnson_counter_4bit_0_ff_11_not_4 = !aux_level4_johnson_counter_4bit_0_ff_11_node_24;
    aux_level4_johnson_counter_4bit_0_ff_11_node_14 = aux_level4_johnson_counter_4bit_0_ff_11_node_0;
    aux_level4_johnson_counter_4bit_0_ff_11_not_6 = !aux_level4_johnson_counter_4bit_0_ff_11_node_3;
    aux_level4_johnson_counter_4bit_0_ff_11_node_15 = aux_level4_johnson_counter_4bit_0_ff_11_node_14;
    aux_level4_johnson_counter_4bit_0_ff_11_node_25 = aux_level4_johnson_counter_4bit_0_ff_11_not_4;
    aux_level4_johnson_counter_4bit_0_ff_11_not_7 = !aux_level4_johnson_counter_4bit_0_ff_11_node_15;
    aux_level4_johnson_counter_4bit_0_ff_11_node_27 = aux_level4_johnson_counter_4bit_0_ff_11_node_25;
    aux_level4_johnson_counter_4bit_0_ff_11_node_36 = aux_level4_johnson_counter_4bit_0_ff_11_not_6;
    aux_level4_johnson_counter_4bit_0_ff_11_not_5 = !aux_level4_johnson_counter_4bit_0_ff_11_node_2;
    aux_level4_johnson_counter_4bit_0_ff_11_and_9 = aux_level4_johnson_counter_4bit_0_ff_11_node_27 && aux_level4_johnson_counter_4bit_0_ff_11_not_7;
    aux_level4_johnson_counter_4bit_0_ff_11_node_28 = aux_level4_johnson_counter_4bit_0_ff_11_node_24;
    aux_level4_johnson_counter_4bit_0_ff_11_node_37 = aux_level4_johnson_counter_4bit_0_ff_11_node_36;
    aux_level4_johnson_counter_4bit_0_ff_11_or_11 = aux_level4_johnson_counter_4bit_0_ff_11_and_9 || aux_level4_johnson_counter_4bit_0_ff_11_node_37;
    aux_level4_johnson_counter_4bit_0_ff_11_node_29 = aux_level4_johnson_counter_4bit_0_ff_11_node_28;
    aux_level4_johnson_counter_4bit_0_ff_11_node_32 = aux_level4_johnson_counter_4bit_0_ff_11_not_5;
    aux_level4_johnson_counter_4bit_0_ff_11_nor_13 = !(aux_level4_johnson_counter_4bit_0_ff_11_nor_12 || aux_level4_johnson_counter_4bit_0_ff_11_or_11);
    aux_level4_johnson_counter_4bit_0_ff_11_node_30 = aux_level4_johnson_counter_4bit_0_ff_11_node_29;
    aux_level4_johnson_counter_4bit_0_ff_11_node_34 = aux_level4_johnson_counter_4bit_0_ff_11_node_32;
    aux_level4_johnson_counter_4bit_0_ff_11_and_17 = aux_level4_johnson_counter_4bit_0_ff_11_nor_13 && aux_level4_johnson_counter_4bit_0_ff_11_node_30;
    aux_level4_johnson_counter_4bit_0_ff_11_node_26 = aux_level4_johnson_counter_4bit_0_ff_11_node_25;
    aux_level4_johnson_counter_4bit_0_ff_11_node_35 = aux_level4_johnson_counter_4bit_0_ff_11_node_34;
    aux_level4_johnson_counter_4bit_0_ff_11_node_38 = aux_level4_johnson_counter_4bit_0_ff_11_node_36;
    aux_level4_johnson_counter_4bit_0_ff_11_and_8 = aux_level4_johnson_counter_4bit_0_ff_11_node_14 && aux_level4_johnson_counter_4bit_0_ff_11_node_26;
    aux_level4_johnson_counter_4bit_0_ff_11_and_16 = aux_level4_johnson_counter_4bit_0_ff_11_nor_12 && aux_level4_johnson_counter_4bit_0_ff_11_node_31;
    aux_level4_johnson_counter_4bit_0_ff_11_or_18 = aux_level4_johnson_counter_4bit_0_ff_11_and_17 || aux_level4_johnson_counter_4bit_0_ff_11_node_35;
    aux_level4_johnson_counter_4bit_0_ff_11_node_33 = aux_level4_johnson_counter_4bit_0_ff_11_node_32;
    aux_level4_johnson_counter_4bit_0_ff_11_node_39 = aux_level4_johnson_counter_4bit_0_ff_11_node_38;
    aux_level4_johnson_counter_4bit_0_ff_11_or_10 = aux_level4_johnson_counter_4bit_0_ff_11_and_8 || aux_level4_johnson_counter_4bit_0_ff_11_node_33;
    aux_level4_johnson_counter_4bit_0_ff_11_or_19 = aux_level4_johnson_counter_4bit_0_ff_11_and_16 || aux_level4_johnson_counter_4bit_0_ff_11_node_39;
    aux_level4_johnson_counter_4bit_0_ff_11_nor_21 = !(aux_level4_johnson_counter_4bit_0_ff_11_nor_20 || aux_level4_johnson_counter_4bit_0_ff_11_or_18);
    aux_level4_johnson_counter_4bit_0_ff_11_nor_12 = !(aux_level4_johnson_counter_4bit_0_ff_11_or_10 || aux_level4_johnson_counter_4bit_0_ff_11_nor_13);
    aux_level4_johnson_counter_4bit_0_ff_11_nor_20 = !(aux_level4_johnson_counter_4bit_0_ff_11_or_19 || aux_level4_johnson_counter_4bit_0_ff_11_nor_21);
    aux_level4_johnson_counter_4bit_0_ff_11_node_22 = aux_level4_johnson_counter_4bit_0_ff_11_nor_20;
    aux_level4_johnson_counter_4bit_0_ff_11_node_23 = aux_level4_johnson_counter_4bit_0_ff_11_nor_21;
    aux_level4_johnson_counter_4bit_0_ff_11_node_31 = aux_level4_johnson_counter_4bit_0_ff_11_node_30;
    aux_level4_johnson_counter_4bit_0_ff_11_q = aux_level4_johnson_counter_4bit_0_ff_11_node_22;
    aux_level4_johnson_counter_4bit_0_ff_11_q_bar_1 = aux_level4_johnson_counter_4bit_0_ff_11_node_23;
    // End IC: FF
    aux_level4_johnson_counter_4bit_0_node_22 = aux_level4_johnson_counter_4bit_0_ff_11_q;
    aux_level4_johnson_counter_4bit_0_node_31 = aux_level4_johnson_counter_4bit_0_node_12;
    aux_level4_johnson_counter_4bit_0_node_24 = aux_level4_johnson_counter_4bit_0_node_22;
    aux_level4_johnson_counter_4bit_0_node_32 = aux_level4_johnson_counter_4bit_0_node_31;
    aux_level4_johnson_counter_4bit_0_node_33 = aux_level4_johnson_counter_4bit_0_node_6;
    aux_level4_johnson_counter_4bit_0_node_35 = aux_level4_johnson_counter_4bit_0_node_16;
    // IC: HOLD
    aux_ic_input_level4_johnson_counter_4bit_0_hold_28_0 = aux_level4_johnson_counter_4bit_0_node_46;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_28_1 = aux_level4_johnson_counter_4bit_0_node_24;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_28_2 = aux_level4_johnson_counter_4bit_0_node_32;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_28_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_hold_28_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_hold_28_0;
    aux_level4_johnson_counter_4bit_0_hold_28_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_hold_28_1;
    aux_level4_johnson_counter_4bit_0_hold_28_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_hold_28_2;
    aux_level4_johnson_counter_4bit_0_hold_28_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_hold_28_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_hold_28_node_3) == 0) {
        aux_level4_johnson_counter_4bit_0_hold_28_mux_2 = aux_level4_johnson_counter_4bit_0_hold_28_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_hold_28_node_3) == 1) {
        aux_level4_johnson_counter_4bit_0_hold_28_mux_2 = aux_level4_johnson_counter_4bit_0_hold_28_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_hold_28_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_hold_28_node_6 = aux_level4_johnson_counter_4bit_0_hold_28_node_4;
    aux_level4_johnson_counter_4bit_0_hold_28_and_5 = aux_level4_johnson_counter_4bit_0_hold_28_mux_2 && aux_level4_johnson_counter_4bit_0_hold_28_node_6;
    aux_level4_johnson_counter_4bit_0_hold_28_node_7 = aux_level4_johnson_counter_4bit_0_hold_28_and_5;
    aux_level4_johnson_counter_4bit_0_hold_28_out = aux_level4_johnson_counter_4bit_0_hold_28_node_7;
    // End IC: HOLD
    aux_level4_johnson_counter_4bit_0_node_34 = aux_level4_johnson_counter_4bit_0_node_33;
    aux_level4_johnson_counter_4bit_0_node_36 = aux_level4_johnson_counter_4bit_0_node_35;
    // IC: LOAD
    aux_ic_input_level4_johnson_counter_4bit_0_load_29_0 = aux_level4_johnson_counter_4bit_0_hold_28_out;
    aux_ic_input_level4_johnson_counter_4bit_0_load_29_1 = aux_level4_johnson_counter_4bit_0_node_34;
    aux_ic_input_level4_johnson_counter_4bit_0_load_29_2 = aux_level4_johnson_counter_4bit_0_node_36;
    aux_ic_input_level4_johnson_counter_4bit_0_load_29_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_load_29_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_load_29_0;
    aux_level4_johnson_counter_4bit_0_load_29_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_load_29_1;
    aux_level4_johnson_counter_4bit_0_load_29_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_load_29_2;
    aux_level4_johnson_counter_4bit_0_load_29_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_load_29_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_load_29_node_3) == 0) {
        aux_level4_johnson_counter_4bit_0_load_29_mux_2 = aux_level4_johnson_counter_4bit_0_load_29_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_load_29_node_3) == 1) {
        aux_level4_johnson_counter_4bit_0_load_29_mux_2 = aux_level4_johnson_counter_4bit_0_load_29_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_load_29_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_load_29_node_6 = aux_level4_johnson_counter_4bit_0_load_29_node_4;
    aux_level4_johnson_counter_4bit_0_load_29_and_5 = aux_level4_johnson_counter_4bit_0_load_29_mux_2 && aux_level4_johnson_counter_4bit_0_load_29_node_6;
    aux_level4_johnson_counter_4bit_0_load_29_node_7 = aux_level4_johnson_counter_4bit_0_load_29_and_5;
    aux_level4_johnson_counter_4bit_0_load_29_out = aux_level4_johnson_counter_4bit_0_load_29_node_7;
    // End IC: LOAD
    aux_level4_johnson_counter_4bit_0_node_38 = aux_level4_johnson_counter_4bit_0_node_37;
    aux_level4_johnson_counter_4bit_0_node_40 = aux_level4_johnson_counter_4bit_0_node_39;
    // IC: FF
    aux_ic_input_level4_johnson_counter_4bit_0_ff_30_0 = aux_level4_johnson_counter_4bit_0_load_29_out;
    aux_ic_input_level4_johnson_counter_4bit_0_ff_30_1 = aux_level4_johnson_counter_4bit_0_node_38;
    aux_ic_input_level4_johnson_counter_4bit_0_ff_30_2 = HIGH;
    aux_ic_input_level4_johnson_counter_4bit_0_ff_30_3 = aux_level4_johnson_counter_4bit_0_node_40;
    aux_level4_johnson_counter_4bit_0_ff_30_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_ff_30_1;
    aux_level4_johnson_counter_4bit_0_ff_30_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_ff_30_0;
    aux_level4_johnson_counter_4bit_0_ff_30_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_ff_30_3;
    aux_level4_johnson_counter_4bit_0_ff_30_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_ff_30_2;
    aux_level4_johnson_counter_4bit_0_ff_30_node_24 = aux_level4_johnson_counter_4bit_0_ff_30_node_1;
    aux_level4_johnson_counter_4bit_0_ff_30_not_4 = !aux_level4_johnson_counter_4bit_0_ff_30_node_24;
    aux_level4_johnson_counter_4bit_0_ff_30_node_14 = aux_level4_johnson_counter_4bit_0_ff_30_node_0;
    aux_level4_johnson_counter_4bit_0_ff_30_not_6 = !aux_level4_johnson_counter_4bit_0_ff_30_node_3;
    aux_level4_johnson_counter_4bit_0_ff_30_node_15 = aux_level4_johnson_counter_4bit_0_ff_30_node_14;
    aux_level4_johnson_counter_4bit_0_ff_30_node_25 = aux_level4_johnson_counter_4bit_0_ff_30_not_4;
    aux_level4_johnson_counter_4bit_0_ff_30_not_7 = !aux_level4_johnson_counter_4bit_0_ff_30_node_15;
    aux_level4_johnson_counter_4bit_0_ff_30_node_27 = aux_level4_johnson_counter_4bit_0_ff_30_node_25;
    aux_level4_johnson_counter_4bit_0_ff_30_node_36 = aux_level4_johnson_counter_4bit_0_ff_30_not_6;
    aux_level4_johnson_counter_4bit_0_ff_30_not_5 = !aux_level4_johnson_counter_4bit_0_ff_30_node_2;
    aux_level4_johnson_counter_4bit_0_ff_30_and_9 = aux_level4_johnson_counter_4bit_0_ff_30_node_27 && aux_level4_johnson_counter_4bit_0_ff_30_not_7;
    aux_level4_johnson_counter_4bit_0_ff_30_node_28 = aux_level4_johnson_counter_4bit_0_ff_30_node_24;
    aux_level4_johnson_counter_4bit_0_ff_30_node_37 = aux_level4_johnson_counter_4bit_0_ff_30_node_36;
    aux_level4_johnson_counter_4bit_0_ff_30_or_11 = aux_level4_johnson_counter_4bit_0_ff_30_and_9 || aux_level4_johnson_counter_4bit_0_ff_30_node_37;
    aux_level4_johnson_counter_4bit_0_ff_30_node_29 = aux_level4_johnson_counter_4bit_0_ff_30_node_28;
    aux_level4_johnson_counter_4bit_0_ff_30_node_32 = aux_level4_johnson_counter_4bit_0_ff_30_not_5;
    aux_level4_johnson_counter_4bit_0_ff_30_nor_13 = !(aux_level4_johnson_counter_4bit_0_ff_30_nor_12 || aux_level4_johnson_counter_4bit_0_ff_30_or_11);
    aux_level4_johnson_counter_4bit_0_ff_30_node_30 = aux_level4_johnson_counter_4bit_0_ff_30_node_29;
    aux_level4_johnson_counter_4bit_0_ff_30_node_34 = aux_level4_johnson_counter_4bit_0_ff_30_node_32;
    aux_level4_johnson_counter_4bit_0_ff_30_and_17 = aux_level4_johnson_counter_4bit_0_ff_30_nor_13 && aux_level4_johnson_counter_4bit_0_ff_30_node_30;
    aux_level4_johnson_counter_4bit_0_ff_30_node_26 = aux_level4_johnson_counter_4bit_0_ff_30_node_25;
    aux_level4_johnson_counter_4bit_0_ff_30_node_35 = aux_level4_johnson_counter_4bit_0_ff_30_node_34;
    aux_level4_johnson_counter_4bit_0_ff_30_node_38 = aux_level4_johnson_counter_4bit_0_ff_30_node_36;
    aux_level4_johnson_counter_4bit_0_ff_30_and_8 = aux_level4_johnson_counter_4bit_0_ff_30_node_14 && aux_level4_johnson_counter_4bit_0_ff_30_node_26;
    aux_level4_johnson_counter_4bit_0_ff_30_and_16 = aux_level4_johnson_counter_4bit_0_ff_30_nor_12 && aux_level4_johnson_counter_4bit_0_ff_30_node_31;
    aux_level4_johnson_counter_4bit_0_ff_30_or_18 = aux_level4_johnson_counter_4bit_0_ff_30_and_17 || aux_level4_johnson_counter_4bit_0_ff_30_node_35;
    aux_level4_johnson_counter_4bit_0_ff_30_node_33 = aux_level4_johnson_counter_4bit_0_ff_30_node_32;
    aux_level4_johnson_counter_4bit_0_ff_30_node_39 = aux_level4_johnson_counter_4bit_0_ff_30_node_38;
    aux_level4_johnson_counter_4bit_0_ff_30_or_10 = aux_level4_johnson_counter_4bit_0_ff_30_and_8 || aux_level4_johnson_counter_4bit_0_ff_30_node_33;
    aux_level4_johnson_counter_4bit_0_ff_30_or_19 = aux_level4_johnson_counter_4bit_0_ff_30_and_16 || aux_level4_johnson_counter_4bit_0_ff_30_node_39;
    aux_level4_johnson_counter_4bit_0_ff_30_nor_21 = !(aux_level4_johnson_counter_4bit_0_ff_30_nor_20 || aux_level4_johnson_counter_4bit_0_ff_30_or_18);
    aux_level4_johnson_counter_4bit_0_ff_30_nor_12 = !(aux_level4_johnson_counter_4bit_0_ff_30_or_10 || aux_level4_johnson_counter_4bit_0_ff_30_nor_13);
    aux_level4_johnson_counter_4bit_0_ff_30_nor_20 = !(aux_level4_johnson_counter_4bit_0_ff_30_or_19 || aux_level4_johnson_counter_4bit_0_ff_30_nor_21);
    aux_level4_johnson_counter_4bit_0_ff_30_node_22 = aux_level4_johnson_counter_4bit_0_ff_30_nor_20;
    aux_level4_johnson_counter_4bit_0_ff_30_node_23 = aux_level4_johnson_counter_4bit_0_ff_30_nor_21;
    aux_level4_johnson_counter_4bit_0_ff_30_node_31 = aux_level4_johnson_counter_4bit_0_ff_30_node_30;
    aux_level4_johnson_counter_4bit_0_ff_30_q = aux_level4_johnson_counter_4bit_0_ff_30_node_22;
    aux_level4_johnson_counter_4bit_0_ff_30_q_bar_1 = aux_level4_johnson_counter_4bit_0_ff_30_node_23;
    // End IC: FF
    aux_level4_johnson_counter_4bit_0_node_41 = aux_level4_johnson_counter_4bit_0_ff_30_q;
    aux_level4_johnson_counter_4bit_0_node_43 = aux_level4_johnson_counter_4bit_0_node_41;
    aux_level4_johnson_counter_4bit_0_node_50 = aux_level4_johnson_counter_4bit_0_node_31;
    aux_level4_johnson_counter_4bit_0_node_51 = aux_level4_johnson_counter_4bit_0_node_50;
    aux_level4_johnson_counter_4bit_0_node_52 = aux_level4_johnson_counter_4bit_0_node_7;
    aux_level4_johnson_counter_4bit_0_node_54 = aux_level4_johnson_counter_4bit_0_node_35;
    aux_level4_johnson_counter_4bit_0_and_89 = aux_level4_johnson_counter_4bit_0_node_43 && aux_level4_johnson_counter_4bit_0_node_96;
    // IC: HOLD
    aux_ic_input_level4_johnson_counter_4bit_0_hold_47_0 = aux_level4_johnson_counter_4bit_0_node_65;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_47_1 = aux_level4_johnson_counter_4bit_0_and_89;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_47_2 = aux_level4_johnson_counter_4bit_0_node_51;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_47_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_hold_47_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_hold_47_0;
    aux_level4_johnson_counter_4bit_0_hold_47_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_hold_47_1;
    aux_level4_johnson_counter_4bit_0_hold_47_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_hold_47_2;
    aux_level4_johnson_counter_4bit_0_hold_47_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_hold_47_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_hold_47_node_3) == 0) {
        aux_level4_johnson_counter_4bit_0_hold_47_mux_2 = aux_level4_johnson_counter_4bit_0_hold_47_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_hold_47_node_3) == 1) {
        aux_level4_johnson_counter_4bit_0_hold_47_mux_2 = aux_level4_johnson_counter_4bit_0_hold_47_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_hold_47_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_hold_47_node_6 = aux_level4_johnson_counter_4bit_0_hold_47_node_4;
    aux_level4_johnson_counter_4bit_0_hold_47_and_5 = aux_level4_johnson_counter_4bit_0_hold_47_mux_2 && aux_level4_johnson_counter_4bit_0_hold_47_node_6;
    aux_level4_johnson_counter_4bit_0_hold_47_node_7 = aux_level4_johnson_counter_4bit_0_hold_47_and_5;
    aux_level4_johnson_counter_4bit_0_hold_47_out = aux_level4_johnson_counter_4bit_0_hold_47_node_7;
    // End IC: HOLD
    aux_level4_johnson_counter_4bit_0_node_53 = aux_level4_johnson_counter_4bit_0_node_52;
    aux_level4_johnson_counter_4bit_0_node_55 = aux_level4_johnson_counter_4bit_0_node_54;
    // IC: LOAD
    aux_ic_input_level4_johnson_counter_4bit_0_load_48_0 = aux_level4_johnson_counter_4bit_0_hold_47_out;
    aux_ic_input_level4_johnson_counter_4bit_0_load_48_1 = aux_level4_johnson_counter_4bit_0_node_53;
    aux_ic_input_level4_johnson_counter_4bit_0_load_48_2 = aux_level4_johnson_counter_4bit_0_node_55;
    aux_ic_input_level4_johnson_counter_4bit_0_load_48_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_load_48_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_load_48_0;
    aux_level4_johnson_counter_4bit_0_load_48_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_load_48_1;
    aux_level4_johnson_counter_4bit_0_load_48_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_load_48_2;
    aux_level4_johnson_counter_4bit_0_load_48_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_load_48_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_load_48_node_3) == 0) {
        aux_level4_johnson_counter_4bit_0_load_48_mux_2 = aux_level4_johnson_counter_4bit_0_load_48_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_load_48_node_3) == 1) {
        aux_level4_johnson_counter_4bit_0_load_48_mux_2 = aux_level4_johnson_counter_4bit_0_load_48_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_load_48_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_load_48_node_6 = aux_level4_johnson_counter_4bit_0_load_48_node_4;
    aux_level4_johnson_counter_4bit_0_load_48_and_5 = aux_level4_johnson_counter_4bit_0_load_48_mux_2 && aux_level4_johnson_counter_4bit_0_load_48_node_6;
    aux_level4_johnson_counter_4bit_0_load_48_node_7 = aux_level4_johnson_counter_4bit_0_load_48_and_5;
    aux_level4_johnson_counter_4bit_0_load_48_out = aux_level4_johnson_counter_4bit_0_load_48_node_7;
    // End IC: LOAD
    aux_level4_johnson_counter_4bit_0_node_57 = aux_level4_johnson_counter_4bit_0_node_56;
    aux_level4_johnson_counter_4bit_0_node_59 = aux_level4_johnson_counter_4bit_0_node_58;
    // IC: FF
    aux_ic_input_level4_johnson_counter_4bit_0_ff_49_0 = aux_level4_johnson_counter_4bit_0_load_48_out;
    aux_ic_input_level4_johnson_counter_4bit_0_ff_49_1 = aux_level4_johnson_counter_4bit_0_node_57;
    aux_ic_input_level4_johnson_counter_4bit_0_ff_49_2 = HIGH;
    aux_ic_input_level4_johnson_counter_4bit_0_ff_49_3 = aux_level4_johnson_counter_4bit_0_node_59;
    aux_level4_johnson_counter_4bit_0_ff_49_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_ff_49_1;
    aux_level4_johnson_counter_4bit_0_ff_49_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_ff_49_0;
    aux_level4_johnson_counter_4bit_0_ff_49_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_ff_49_3;
    aux_level4_johnson_counter_4bit_0_ff_49_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_ff_49_2;
    aux_level4_johnson_counter_4bit_0_ff_49_node_24 = aux_level4_johnson_counter_4bit_0_ff_49_node_1;
    aux_level4_johnson_counter_4bit_0_ff_49_not_4 = !aux_level4_johnson_counter_4bit_0_ff_49_node_24;
    aux_level4_johnson_counter_4bit_0_ff_49_node_14 = aux_level4_johnson_counter_4bit_0_ff_49_node_0;
    aux_level4_johnson_counter_4bit_0_ff_49_not_6 = !aux_level4_johnson_counter_4bit_0_ff_49_node_3;
    aux_level4_johnson_counter_4bit_0_ff_49_node_15 = aux_level4_johnson_counter_4bit_0_ff_49_node_14;
    aux_level4_johnson_counter_4bit_0_ff_49_node_25 = aux_level4_johnson_counter_4bit_0_ff_49_not_4;
    aux_level4_johnson_counter_4bit_0_ff_49_not_7 = !aux_level4_johnson_counter_4bit_0_ff_49_node_15;
    aux_level4_johnson_counter_4bit_0_ff_49_node_27 = aux_level4_johnson_counter_4bit_0_ff_49_node_25;
    aux_level4_johnson_counter_4bit_0_ff_49_node_36 = aux_level4_johnson_counter_4bit_0_ff_49_not_6;
    aux_level4_johnson_counter_4bit_0_ff_49_not_5 = !aux_level4_johnson_counter_4bit_0_ff_49_node_2;
    aux_level4_johnson_counter_4bit_0_ff_49_and_9 = aux_level4_johnson_counter_4bit_0_ff_49_node_27 && aux_level4_johnson_counter_4bit_0_ff_49_not_7;
    aux_level4_johnson_counter_4bit_0_ff_49_node_28 = aux_level4_johnson_counter_4bit_0_ff_49_node_24;
    aux_level4_johnson_counter_4bit_0_ff_49_node_37 = aux_level4_johnson_counter_4bit_0_ff_49_node_36;
    aux_level4_johnson_counter_4bit_0_ff_49_or_11 = aux_level4_johnson_counter_4bit_0_ff_49_and_9 || aux_level4_johnson_counter_4bit_0_ff_49_node_37;
    aux_level4_johnson_counter_4bit_0_ff_49_node_29 = aux_level4_johnson_counter_4bit_0_ff_49_node_28;
    aux_level4_johnson_counter_4bit_0_ff_49_node_32 = aux_level4_johnson_counter_4bit_0_ff_49_not_5;
    aux_level4_johnson_counter_4bit_0_ff_49_nor_13 = !(aux_level4_johnson_counter_4bit_0_ff_49_nor_12 || aux_level4_johnson_counter_4bit_0_ff_49_or_11);
    aux_level4_johnson_counter_4bit_0_ff_49_node_30 = aux_level4_johnson_counter_4bit_0_ff_49_node_29;
    aux_level4_johnson_counter_4bit_0_ff_49_node_34 = aux_level4_johnson_counter_4bit_0_ff_49_node_32;
    aux_level4_johnson_counter_4bit_0_ff_49_and_17 = aux_level4_johnson_counter_4bit_0_ff_49_nor_13 && aux_level4_johnson_counter_4bit_0_ff_49_node_30;
    aux_level4_johnson_counter_4bit_0_ff_49_node_26 = aux_level4_johnson_counter_4bit_0_ff_49_node_25;
    aux_level4_johnson_counter_4bit_0_ff_49_node_35 = aux_level4_johnson_counter_4bit_0_ff_49_node_34;
    aux_level4_johnson_counter_4bit_0_ff_49_node_38 = aux_level4_johnson_counter_4bit_0_ff_49_node_36;
    aux_level4_johnson_counter_4bit_0_ff_49_and_8 = aux_level4_johnson_counter_4bit_0_ff_49_node_14 && aux_level4_johnson_counter_4bit_0_ff_49_node_26;
    aux_level4_johnson_counter_4bit_0_ff_49_and_16 = aux_level4_johnson_counter_4bit_0_ff_49_nor_12 && aux_level4_johnson_counter_4bit_0_ff_49_node_31;
    aux_level4_johnson_counter_4bit_0_ff_49_or_18 = aux_level4_johnson_counter_4bit_0_ff_49_and_17 || aux_level4_johnson_counter_4bit_0_ff_49_node_35;
    aux_level4_johnson_counter_4bit_0_ff_49_node_33 = aux_level4_johnson_counter_4bit_0_ff_49_node_32;
    aux_level4_johnson_counter_4bit_0_ff_49_node_39 = aux_level4_johnson_counter_4bit_0_ff_49_node_38;
    aux_level4_johnson_counter_4bit_0_ff_49_or_10 = aux_level4_johnson_counter_4bit_0_ff_49_and_8 || aux_level4_johnson_counter_4bit_0_ff_49_node_33;
    aux_level4_johnson_counter_4bit_0_ff_49_or_19 = aux_level4_johnson_counter_4bit_0_ff_49_and_16 || aux_level4_johnson_counter_4bit_0_ff_49_node_39;
    aux_level4_johnson_counter_4bit_0_ff_49_nor_21 = !(aux_level4_johnson_counter_4bit_0_ff_49_nor_20 || aux_level4_johnson_counter_4bit_0_ff_49_or_18);
    aux_level4_johnson_counter_4bit_0_ff_49_nor_12 = !(aux_level4_johnson_counter_4bit_0_ff_49_or_10 || aux_level4_johnson_counter_4bit_0_ff_49_nor_13);
    aux_level4_johnson_counter_4bit_0_ff_49_nor_20 = !(aux_level4_johnson_counter_4bit_0_ff_49_or_19 || aux_level4_johnson_counter_4bit_0_ff_49_nor_21);
    aux_level4_johnson_counter_4bit_0_ff_49_node_22 = aux_level4_johnson_counter_4bit_0_ff_49_nor_20;
    aux_level4_johnson_counter_4bit_0_ff_49_node_23 = aux_level4_johnson_counter_4bit_0_ff_49_nor_21;
    aux_level4_johnson_counter_4bit_0_ff_49_node_31 = aux_level4_johnson_counter_4bit_0_ff_49_node_30;
    aux_level4_johnson_counter_4bit_0_ff_49_q = aux_level4_johnson_counter_4bit_0_ff_49_node_22;
    aux_level4_johnson_counter_4bit_0_ff_49_q_bar_1 = aux_level4_johnson_counter_4bit_0_ff_49_node_23;
    // End IC: FF
    aux_level4_johnson_counter_4bit_0_node_60 = aux_level4_johnson_counter_4bit_0_ff_49_q;
    aux_level4_johnson_counter_4bit_0_node_62 = aux_level4_johnson_counter_4bit_0_node_60;
    aux_level4_johnson_counter_4bit_0_node_25 = aux_level4_johnson_counter_4bit_0_node_24;
    aux_level4_johnson_counter_4bit_0_node_63 = aux_level4_johnson_counter_4bit_0_node_62;
    aux_level4_johnson_counter_4bit_0_node_64 = aux_level4_johnson_counter_4bit_0_node_63;
    aux_level4_johnson_counter_4bit_0_node_92 = aux_level4_johnson_counter_4bit_0_node_25;
    aux_level4_johnson_counter_4bit_0_node_90 = aux_level4_johnson_counter_4bit_0_node_64;
    aux_level4_johnson_counter_4bit_0_node_93 = aux_level4_johnson_counter_4bit_0_node_92;
    aux_level4_johnson_counter_4bit_0_node_69 = aux_level4_johnson_counter_4bit_0_node_50;
    aux_level4_johnson_counter_4bit_0_node_82 = aux_level4_johnson_counter_4bit_0_node_81;
    aux_level4_johnson_counter_4bit_0_node_91 = aux_level4_johnson_counter_4bit_0_node_90;
    aux_level4_johnson_counter_4bit_0_node_94 = aux_level4_johnson_counter_4bit_0_node_93;
    aux_level4_johnson_counter_4bit_0_node_44 = aux_level4_johnson_counter_4bit_0_node_43;
    aux_level4_johnson_counter_4bit_0_node_70 = aux_level4_johnson_counter_4bit_0_node_69;
    aux_level4_johnson_counter_4bit_0_node_71 = aux_level4_johnson_counter_4bit_0_node_8;
    aux_level4_johnson_counter_4bit_0_node_73 = aux_level4_johnson_counter_4bit_0_node_54;
    aux_level4_johnson_counter_4bit_0_node_83 = aux_level4_johnson_counter_4bit_0_node_82;
    aux_level4_johnson_counter_4bit_0_or_88 = aux_level4_johnson_counter_4bit_0_node_91 || aux_level4_johnson_counter_4bit_0_node_94;
    aux_level4_johnson_counter_4bit_0_node_26 = aux_level4_johnson_counter_4bit_0_node_25;
    aux_level4_johnson_counter_4bit_0_node_45 = aux_level4_johnson_counter_4bit_0_node_44;
    // IC: HOLD
    aux_ic_input_level4_johnson_counter_4bit_0_hold_66_0 = aux_level4_johnson_counter_4bit_0_node_83;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_66_1 = aux_level4_johnson_counter_4bit_0_node_62;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_66_2 = aux_level4_johnson_counter_4bit_0_node_70;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_66_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_hold_66_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_hold_66_0;
    aux_level4_johnson_counter_4bit_0_hold_66_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_hold_66_1;
    aux_level4_johnson_counter_4bit_0_hold_66_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_hold_66_2;
    aux_level4_johnson_counter_4bit_0_hold_66_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_hold_66_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_hold_66_node_3) == 0) {
        aux_level4_johnson_counter_4bit_0_hold_66_mux_2 = aux_level4_johnson_counter_4bit_0_hold_66_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_hold_66_node_3) == 1) {
        aux_level4_johnson_counter_4bit_0_hold_66_mux_2 = aux_level4_johnson_counter_4bit_0_hold_66_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_hold_66_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_hold_66_node_6 = aux_level4_johnson_counter_4bit_0_hold_66_node_4;
    aux_level4_johnson_counter_4bit_0_hold_66_and_5 = aux_level4_johnson_counter_4bit_0_hold_66_mux_2 && aux_level4_johnson_counter_4bit_0_hold_66_node_6;
    aux_level4_johnson_counter_4bit_0_hold_66_node_7 = aux_level4_johnson_counter_4bit_0_hold_66_and_5;
    aux_level4_johnson_counter_4bit_0_hold_66_out = aux_level4_johnson_counter_4bit_0_hold_66_node_7;
    // End IC: HOLD
    aux_level4_johnson_counter_4bit_0_node_72 = aux_level4_johnson_counter_4bit_0_node_71;
    aux_level4_johnson_counter_4bit_0_node_74 = aux_level4_johnson_counter_4bit_0_node_73;
    aux_level4_johnson_counter_4bit_0_node_95 = aux_level4_johnson_counter_4bit_0_or_88;
    aux_level4_johnson_counter_4bit_0_node_23 = aux_level4_johnson_counter_4bit_0_node_22;
    aux_level4_johnson_counter_4bit_0_node_27 = aux_level4_johnson_counter_4bit_0_node_26;
    aux_level4_johnson_counter_4bit_0_node_42 = aux_level4_johnson_counter_4bit_0_node_41;
    aux_level4_johnson_counter_4bit_0_node_46 = aux_level4_johnson_counter_4bit_0_node_45;
    aux_level4_johnson_counter_4bit_0_node_61 = aux_level4_johnson_counter_4bit_0_node_60;
    aux_level4_johnson_counter_4bit_0_node_65 = aux_level4_johnson_counter_4bit_0_node_64;
    // IC: LOAD
    aux_ic_input_level4_johnson_counter_4bit_0_load_67_0 = aux_level4_johnson_counter_4bit_0_hold_66_out;
    aux_ic_input_level4_johnson_counter_4bit_0_load_67_1 = aux_level4_johnson_counter_4bit_0_node_72;
    aux_ic_input_level4_johnson_counter_4bit_0_load_67_2 = aux_level4_johnson_counter_4bit_0_node_74;
    aux_ic_input_level4_johnson_counter_4bit_0_load_67_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_load_67_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_load_67_0;
    aux_level4_johnson_counter_4bit_0_load_67_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_load_67_1;
    aux_level4_johnson_counter_4bit_0_load_67_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_load_67_2;
    aux_level4_johnson_counter_4bit_0_load_67_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_load_67_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_load_67_node_3) == 0) {
        aux_level4_johnson_counter_4bit_0_load_67_mux_2 = aux_level4_johnson_counter_4bit_0_load_67_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_load_67_node_3) == 1) {
        aux_level4_johnson_counter_4bit_0_load_67_mux_2 = aux_level4_johnson_counter_4bit_0_load_67_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_load_67_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_load_67_node_6 = aux_level4_johnson_counter_4bit_0_load_67_node_4;
    aux_level4_johnson_counter_4bit_0_load_67_and_5 = aux_level4_johnson_counter_4bit_0_load_67_mux_2 && aux_level4_johnson_counter_4bit_0_load_67_node_6;
    aux_level4_johnson_counter_4bit_0_load_67_node_7 = aux_level4_johnson_counter_4bit_0_load_67_and_5;
    aux_level4_johnson_counter_4bit_0_load_67_out = aux_level4_johnson_counter_4bit_0_load_67_node_7;
    // End IC: LOAD
    aux_level4_johnson_counter_4bit_0_node_80 = aux_level4_johnson_counter_4bit_0_node_79;
    aux_level4_johnson_counter_4bit_0_node_96 = aux_level4_johnson_counter_4bit_0_node_95;
    aux_level4_johnson_counter_4bit_0_q0 = aux_level4_johnson_counter_4bit_0_node_23;
    aux_level4_johnson_counter_4bit_0_q1_1 = aux_level4_johnson_counter_4bit_0_node_42;
    aux_level4_johnson_counter_4bit_0_q2_2 = aux_level4_johnson_counter_4bit_0_node_61;
    aux_level4_johnson_counter_4bit_0_q3_3 = aux_level4_johnson_counter_4bit_0_node_80;
    // End IC: LEVEL4_JOHNSON_COUNTER_4BIT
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
    digitalWrite(led1_1, aux_level4_johnson_counter_4bit_0_q0);
    digitalWrite(led2_1, aux_level4_johnson_counter_4bit_0_q1_1);
    digitalWrite(led3_1, aux_level4_johnson_counter_4bit_0_q2_2);
    digitalWrite(led4_1, aux_level4_johnson_counter_4bit_0_q3_3);
}
