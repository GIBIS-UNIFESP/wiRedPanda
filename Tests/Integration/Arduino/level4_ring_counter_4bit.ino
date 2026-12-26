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
// IC: LEVEL4_RING_COUNTER_4BIT
bool aux_level4_ring_counter_4bit_0_q0 = LOW;
bool aux_level4_ring_counter_4bit_0_q1_1 = LOW;
bool aux_level4_ring_counter_4bit_0_q2_2 = LOW;
bool aux_level4_ring_counter_4bit_0_q3_3 = LOW;
bool aux_level4_ring_counter_4bit_0_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_node_2 = LOW;
bool aux_level4_ring_counter_4bit_0_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_not_4 = LOW;
bool aux_level4_ring_counter_4bit_0_node_5 = LOW;
bool aux_level4_ring_counter_4bit_0_node_6 = LOW;
bool aux_level4_ring_counter_4bit_0_node_7 = LOW;
bool aux_level4_ring_counter_4bit_0_node_8 = LOW;
bool aux_level4_ring_counter_4bit_0_nor_9 = LOW;
bool aux_level4_ring_counter_4bit_0_node_10 = LOW;
bool aux_level4_ring_counter_4bit_0_node_11 = LOW;
// IC: HOLD
bool aux_level4_ring_counter_4bit_0_hold_12_out = LOW;
bool aux_level4_ring_counter_4bit_0_hold_12_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_12_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_12_mux_2 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_12_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_12_node_4 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_12_and_5 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_12_node_6 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_12_node_7 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_12_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_12_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_12_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_12_3 = LOW;
// End IC: HOLD
// IC: LOAD
bool aux_level4_ring_counter_4bit_0_load_13_out = LOW;
bool aux_level4_ring_counter_4bit_0_load_13_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_load_13_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_load_13_mux_2 = LOW;
bool aux_level4_ring_counter_4bit_0_load_13_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_load_13_node_4 = LOW;
bool aux_level4_ring_counter_4bit_0_load_13_and_5 = LOW;
bool aux_level4_ring_counter_4bit_0_load_13_node_6 = LOW;
bool aux_level4_ring_counter_4bit_0_load_13_node_7 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_13_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_13_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_13_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_13_3 = LOW;
// End IC: LOAD
// IC: FF
bool aux_level4_ring_counter_4bit_0_ff_14_q = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_q_bar_1 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_2 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_not_4 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_not_5 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_not_6 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_not_7 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_and_8 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_and_9 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_or_10 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_or_11 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_nor_12 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_nor_13 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_14 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_15 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_and_16 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_and_17 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_or_18 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_or_19 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_nor_20 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_nor_21 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_22 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_23 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_24 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_25 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_26 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_27 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_28 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_29 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_30 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_31 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_32 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_33 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_34 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_35 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_36 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_37 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_38 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_14_node_39 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_14_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_14_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_14_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_14_3 = LOW;
// End IC: FF
bool aux_level4_ring_counter_4bit_0_node_15 = LOW;
bool aux_level4_ring_counter_4bit_0_node_16 = LOW;
bool aux_level4_ring_counter_4bit_0_node_17 = LOW;
bool aux_level4_ring_counter_4bit_0_node_18 = LOW;
bool aux_level4_ring_counter_4bit_0_node_19 = LOW;
bool aux_level4_ring_counter_4bit_0_node_20 = LOW;
bool aux_level4_ring_counter_4bit_0_node_21 = LOW;
bool aux_level4_ring_counter_4bit_0_node_22 = LOW;
bool aux_level4_ring_counter_4bit_0_node_23 = LOW;
bool aux_level4_ring_counter_4bit_0_node_24 = LOW;
bool aux_level4_ring_counter_4bit_0_node_25 = LOW;
bool aux_level4_ring_counter_4bit_0_node_26 = LOW;
bool aux_level4_ring_counter_4bit_0_node_27 = LOW;
bool aux_level4_ring_counter_4bit_0_node_28 = LOW;
bool aux_level4_ring_counter_4bit_0_node_29 = LOW;
bool aux_level4_ring_counter_4bit_0_node_30 = LOW;
bool aux_level4_ring_counter_4bit_0_node_31 = LOW;
// IC: HOLD
bool aux_level4_ring_counter_4bit_0_hold_32_out = LOW;
bool aux_level4_ring_counter_4bit_0_hold_32_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_32_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_32_mux_2 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_32_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_32_node_4 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_32_and_5 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_32_node_6 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_32_node_7 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_32_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_32_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_32_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_32_3 = LOW;
// End IC: HOLD
// IC: LOAD
bool aux_level4_ring_counter_4bit_0_load_33_out = LOW;
bool aux_level4_ring_counter_4bit_0_load_33_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_load_33_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_load_33_mux_2 = LOW;
bool aux_level4_ring_counter_4bit_0_load_33_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_load_33_node_4 = LOW;
bool aux_level4_ring_counter_4bit_0_load_33_and_5 = LOW;
bool aux_level4_ring_counter_4bit_0_load_33_node_6 = LOW;
bool aux_level4_ring_counter_4bit_0_load_33_node_7 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_33_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_33_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_33_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_33_3 = LOW;
// End IC: LOAD
// IC: FF
bool aux_level4_ring_counter_4bit_0_ff_34_q = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_q_bar_1 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_2 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_not_4 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_not_5 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_not_6 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_not_7 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_and_8 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_and_9 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_or_10 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_or_11 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_nor_12 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_nor_13 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_14 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_15 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_and_16 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_and_17 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_or_18 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_or_19 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_nor_20 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_nor_21 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_22 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_23 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_24 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_25 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_26 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_27 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_28 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_29 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_30 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_31 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_32 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_33 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_34 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_35 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_36 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_37 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_38 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_34_node_39 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_34_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_34_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_34_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_34_3 = LOW;
// End IC: FF
bool aux_level4_ring_counter_4bit_0_node_35 = LOW;
bool aux_level4_ring_counter_4bit_0_node_36 = LOW;
bool aux_level4_ring_counter_4bit_0_node_37 = LOW;
bool aux_level4_ring_counter_4bit_0_node_38 = LOW;
bool aux_level4_ring_counter_4bit_0_node_39 = LOW;
bool aux_level4_ring_counter_4bit_0_node_40 = LOW;
bool aux_level4_ring_counter_4bit_0_node_41 = LOW;
bool aux_level4_ring_counter_4bit_0_node_42 = LOW;
bool aux_level4_ring_counter_4bit_0_node_43 = LOW;
bool aux_level4_ring_counter_4bit_0_node_44 = LOW;
bool aux_level4_ring_counter_4bit_0_node_45 = LOW;
bool aux_level4_ring_counter_4bit_0_node_46 = LOW;
bool aux_level4_ring_counter_4bit_0_node_47 = LOW;
bool aux_level4_ring_counter_4bit_0_node_48 = LOW;
bool aux_level4_ring_counter_4bit_0_node_49 = LOW;
bool aux_level4_ring_counter_4bit_0_node_50 = LOW;
bool aux_level4_ring_counter_4bit_0_node_51 = LOW;
// IC: HOLD
bool aux_level4_ring_counter_4bit_0_hold_52_out = LOW;
bool aux_level4_ring_counter_4bit_0_hold_52_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_52_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_52_mux_2 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_52_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_52_node_4 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_52_and_5 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_52_node_6 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_52_node_7 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_52_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_52_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_52_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_52_3 = LOW;
// End IC: HOLD
// IC: LOAD
bool aux_level4_ring_counter_4bit_0_load_53_out = LOW;
bool aux_level4_ring_counter_4bit_0_load_53_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_load_53_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_load_53_mux_2 = LOW;
bool aux_level4_ring_counter_4bit_0_load_53_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_load_53_node_4 = LOW;
bool aux_level4_ring_counter_4bit_0_load_53_and_5 = LOW;
bool aux_level4_ring_counter_4bit_0_load_53_node_6 = LOW;
bool aux_level4_ring_counter_4bit_0_load_53_node_7 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_53_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_53_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_53_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_53_3 = LOW;
// End IC: LOAD
// IC: FF
bool aux_level4_ring_counter_4bit_0_ff_54_q = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_q_bar_1 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_2 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_not_4 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_not_5 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_not_6 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_not_7 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_and_8 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_and_9 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_or_10 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_or_11 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_nor_12 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_nor_13 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_14 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_15 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_and_16 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_and_17 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_or_18 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_or_19 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_nor_20 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_nor_21 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_22 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_23 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_24 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_25 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_26 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_27 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_28 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_29 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_30 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_31 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_32 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_33 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_34 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_35 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_36 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_37 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_38 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_54_node_39 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_54_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_54_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_54_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_54_3 = LOW;
// End IC: FF
bool aux_level4_ring_counter_4bit_0_node_55 = LOW;
bool aux_level4_ring_counter_4bit_0_node_56 = LOW;
bool aux_level4_ring_counter_4bit_0_node_57 = LOW;
bool aux_level4_ring_counter_4bit_0_node_58 = LOW;
bool aux_level4_ring_counter_4bit_0_node_59 = LOW;
bool aux_level4_ring_counter_4bit_0_node_60 = LOW;
bool aux_level4_ring_counter_4bit_0_node_61 = LOW;
bool aux_level4_ring_counter_4bit_0_node_62 = LOW;
bool aux_level4_ring_counter_4bit_0_node_63 = LOW;
bool aux_level4_ring_counter_4bit_0_node_64 = LOW;
bool aux_level4_ring_counter_4bit_0_node_65 = LOW;
bool aux_level4_ring_counter_4bit_0_node_66 = LOW;
bool aux_level4_ring_counter_4bit_0_node_67 = LOW;
bool aux_level4_ring_counter_4bit_0_node_68 = LOW;
bool aux_level4_ring_counter_4bit_0_node_69 = LOW;
bool aux_level4_ring_counter_4bit_0_node_70 = LOW;
bool aux_level4_ring_counter_4bit_0_node_71 = LOW;
// IC: HOLD
bool aux_level4_ring_counter_4bit_0_hold_72_out = LOW;
bool aux_level4_ring_counter_4bit_0_hold_72_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_72_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_72_mux_2 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_72_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_72_node_4 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_72_and_5 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_72_node_6 = LOW;
bool aux_level4_ring_counter_4bit_0_hold_72_node_7 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_72_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_72_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_72_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_hold_72_3 = LOW;
// End IC: HOLD
// IC: LOAD
bool aux_level4_ring_counter_4bit_0_load_73_out = LOW;
bool aux_level4_ring_counter_4bit_0_load_73_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_load_73_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_load_73_mux_2 = LOW;
bool aux_level4_ring_counter_4bit_0_load_73_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_load_73_node_4 = LOW;
bool aux_level4_ring_counter_4bit_0_load_73_and_5 = LOW;
bool aux_level4_ring_counter_4bit_0_load_73_node_6 = LOW;
bool aux_level4_ring_counter_4bit_0_load_73_node_7 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_73_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_73_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_73_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_load_73_3 = LOW;
// End IC: LOAD
// IC: FF
bool aux_level4_ring_counter_4bit_0_ff_74_q = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_q_bar_1 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_0 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_1 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_2 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_3 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_not_4 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_not_5 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_not_6 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_not_7 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_and_8 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_and_9 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_or_10 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_or_11 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_nor_12 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_nor_13 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_14 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_15 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_and_16 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_and_17 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_or_18 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_or_19 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_nor_20 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_nor_21 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_22 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_23 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_24 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_25 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_26 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_27 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_28 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_29 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_30 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_31 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_32 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_33 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_34 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_35 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_36 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_37 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_38 = LOW;
bool aux_level4_ring_counter_4bit_0_ff_74_node_39 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_74_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_74_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_74_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_ff_74_3 = LOW;
// End IC: FF
bool aux_level4_ring_counter_4bit_0_node_75 = LOW;
bool aux_level4_ring_counter_4bit_0_node_76 = LOW;
bool aux_level4_ring_counter_4bit_0_node_77 = LOW;
bool aux_level4_ring_counter_4bit_0_node_78 = LOW;
bool aux_level4_ring_counter_4bit_0_node_79 = LOW;
bool aux_level4_ring_counter_4bit_0_node_80 = LOW;
bool aux_level4_ring_counter_4bit_0_node_81 = LOW;
bool aux_level4_ring_counter_4bit_0_node_82 = LOW;
bool aux_level4_ring_counter_4bit_0_node_83 = LOW;
bool aux_level4_ring_counter_4bit_0_node_84 = LOW;
bool aux_level4_ring_counter_4bit_0_node_85 = LOW;
bool aux_level4_ring_counter_4bit_0_node_86 = LOW;
bool aux_level4_ring_counter_4bit_0_node_87 = LOW;
bool aux_level4_ring_counter_4bit_0_node_88 = LOW;
bool aux_level4_ring_counter_4bit_0_node_89 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_0 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_1 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_2 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_3 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_4 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_5 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_6 = LOW;
bool aux_ic_input_level4_ring_counter_4bit_0_7 = LOW;
// End IC: LEVEL4_RING_COUNTER_4BIT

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
    // IC: LEVEL4_RING_COUNTER_4BIT
    aux_ic_input_level4_ring_counter_4bit_0_0 = input_switch1_val;
    aux_ic_input_level4_ring_counter_4bit_0_1 = input_switch2_val;
    aux_ic_input_level4_ring_counter_4bit_0_2 = input_switch3_val;
    aux_ic_input_level4_ring_counter_4bit_0_3 = input_switch4_val;
    aux_ic_input_level4_ring_counter_4bit_0_4 = input_switch5_val;
    aux_ic_input_level4_ring_counter_4bit_0_5 = input_switch6_val;
    aux_ic_input_level4_ring_counter_4bit_0_6 = input_switch7_val;
    aux_ic_input_level4_ring_counter_4bit_0_7 = input_switch8_val;
    aux_level4_ring_counter_4bit_0_node_3 = aux_ic_input_level4_ring_counter_4bit_0_3;
    aux_level4_ring_counter_4bit_0_node_0 = aux_ic_input_level4_ring_counter_4bit_0_0;
    aux_level4_ring_counter_4bit_0_node_1 = aux_ic_input_level4_ring_counter_4bit_0_1;
    aux_level4_ring_counter_4bit_0_node_2 = aux_ic_input_level4_ring_counter_4bit_0_2;
    aux_level4_ring_counter_4bit_0_node_5 = aux_ic_input_level4_ring_counter_4bit_0_4;
    aux_level4_ring_counter_4bit_0_node_6 = aux_ic_input_level4_ring_counter_4bit_0_5;
    aux_level4_ring_counter_4bit_0_node_7 = aux_ic_input_level4_ring_counter_4bit_0_6;
    aux_level4_ring_counter_4bit_0_node_8 = aux_ic_input_level4_ring_counter_4bit_0_7;
    aux_level4_ring_counter_4bit_0_not_4 = !aux_level4_ring_counter_4bit_0_node_3;
    aux_level4_ring_counter_4bit_0_node_21 = aux_level4_ring_counter_4bit_0_node_0;
    aux_level4_ring_counter_4bit_0_node_23 = aux_level4_ring_counter_4bit_0_not_4;
    aux_level4_ring_counter_4bit_0_node_41 = aux_level4_ring_counter_4bit_0_node_21;
    aux_level4_ring_counter_4bit_0_node_43 = aux_level4_ring_counter_4bit_0_node_23;
    aux_level4_ring_counter_4bit_0_node_61 = aux_level4_ring_counter_4bit_0_node_41;
    aux_level4_ring_counter_4bit_0_node_63 = aux_level4_ring_counter_4bit_0_node_43;
    aux_level4_ring_counter_4bit_0_node_62 = aux_level4_ring_counter_4bit_0_node_61;
    aux_level4_ring_counter_4bit_0_node_64 = aux_level4_ring_counter_4bit_0_node_63;
    // IC: FF
    aux_ic_input_level4_ring_counter_4bit_0_ff_54_0 = aux_level4_ring_counter_4bit_0_load_53_out;
    aux_ic_input_level4_ring_counter_4bit_0_ff_54_1 = aux_level4_ring_counter_4bit_0_node_62;
    aux_ic_input_level4_ring_counter_4bit_0_ff_54_2 = HIGH;
    aux_ic_input_level4_ring_counter_4bit_0_ff_54_3 = aux_level4_ring_counter_4bit_0_node_64;
    aux_level4_ring_counter_4bit_0_ff_54_node_1 = aux_ic_input_level4_ring_counter_4bit_0_ff_54_1;
    aux_level4_ring_counter_4bit_0_ff_54_node_0 = aux_ic_input_level4_ring_counter_4bit_0_ff_54_0;
    aux_level4_ring_counter_4bit_0_ff_54_node_3 = aux_ic_input_level4_ring_counter_4bit_0_ff_54_3;
    aux_level4_ring_counter_4bit_0_ff_54_node_2 = aux_ic_input_level4_ring_counter_4bit_0_ff_54_2;
    aux_level4_ring_counter_4bit_0_ff_54_node_24 = aux_level4_ring_counter_4bit_0_ff_54_node_1;
    aux_level4_ring_counter_4bit_0_ff_54_not_4 = !aux_level4_ring_counter_4bit_0_ff_54_node_24;
    aux_level4_ring_counter_4bit_0_ff_54_node_14 = aux_level4_ring_counter_4bit_0_ff_54_node_0;
    aux_level4_ring_counter_4bit_0_ff_54_not_6 = !aux_level4_ring_counter_4bit_0_ff_54_node_3;
    aux_level4_ring_counter_4bit_0_ff_54_node_15 = aux_level4_ring_counter_4bit_0_ff_54_node_14;
    aux_level4_ring_counter_4bit_0_ff_54_node_25 = aux_level4_ring_counter_4bit_0_ff_54_not_4;
    aux_level4_ring_counter_4bit_0_ff_54_not_7 = !aux_level4_ring_counter_4bit_0_ff_54_node_15;
    aux_level4_ring_counter_4bit_0_ff_54_node_27 = aux_level4_ring_counter_4bit_0_ff_54_node_25;
    aux_level4_ring_counter_4bit_0_ff_54_node_36 = aux_level4_ring_counter_4bit_0_ff_54_not_6;
    aux_level4_ring_counter_4bit_0_ff_54_not_5 = !aux_level4_ring_counter_4bit_0_ff_54_node_2;
    aux_level4_ring_counter_4bit_0_ff_54_and_9 = aux_level4_ring_counter_4bit_0_ff_54_node_27 && aux_level4_ring_counter_4bit_0_ff_54_not_7;
    aux_level4_ring_counter_4bit_0_ff_54_node_28 = aux_level4_ring_counter_4bit_0_ff_54_node_24;
    aux_level4_ring_counter_4bit_0_ff_54_node_37 = aux_level4_ring_counter_4bit_0_ff_54_node_36;
    aux_level4_ring_counter_4bit_0_ff_54_or_11 = aux_level4_ring_counter_4bit_0_ff_54_and_9 || aux_level4_ring_counter_4bit_0_ff_54_node_37;
    aux_level4_ring_counter_4bit_0_ff_54_node_29 = aux_level4_ring_counter_4bit_0_ff_54_node_28;
    aux_level4_ring_counter_4bit_0_ff_54_node_32 = aux_level4_ring_counter_4bit_0_ff_54_not_5;
    aux_level4_ring_counter_4bit_0_ff_54_nor_13 = !(aux_level4_ring_counter_4bit_0_ff_54_nor_12 || aux_level4_ring_counter_4bit_0_ff_54_or_11);
    aux_level4_ring_counter_4bit_0_ff_54_node_30 = aux_level4_ring_counter_4bit_0_ff_54_node_29;
    aux_level4_ring_counter_4bit_0_ff_54_node_34 = aux_level4_ring_counter_4bit_0_ff_54_node_32;
    aux_level4_ring_counter_4bit_0_ff_54_and_17 = aux_level4_ring_counter_4bit_0_ff_54_nor_13 && aux_level4_ring_counter_4bit_0_ff_54_node_30;
    aux_level4_ring_counter_4bit_0_ff_54_node_26 = aux_level4_ring_counter_4bit_0_ff_54_node_25;
    aux_level4_ring_counter_4bit_0_ff_54_node_35 = aux_level4_ring_counter_4bit_0_ff_54_node_34;
    aux_level4_ring_counter_4bit_0_ff_54_node_38 = aux_level4_ring_counter_4bit_0_ff_54_node_36;
    aux_level4_ring_counter_4bit_0_ff_54_and_8 = aux_level4_ring_counter_4bit_0_ff_54_node_14 && aux_level4_ring_counter_4bit_0_ff_54_node_26;
    aux_level4_ring_counter_4bit_0_ff_54_and_16 = aux_level4_ring_counter_4bit_0_ff_54_nor_12 && aux_level4_ring_counter_4bit_0_ff_54_node_31;
    aux_level4_ring_counter_4bit_0_ff_54_or_18 = aux_level4_ring_counter_4bit_0_ff_54_and_17 || aux_level4_ring_counter_4bit_0_ff_54_node_35;
    aux_level4_ring_counter_4bit_0_ff_54_node_33 = aux_level4_ring_counter_4bit_0_ff_54_node_32;
    aux_level4_ring_counter_4bit_0_ff_54_node_39 = aux_level4_ring_counter_4bit_0_ff_54_node_38;
    aux_level4_ring_counter_4bit_0_ff_54_or_10 = aux_level4_ring_counter_4bit_0_ff_54_and_8 || aux_level4_ring_counter_4bit_0_ff_54_node_33;
    aux_level4_ring_counter_4bit_0_ff_54_or_19 = aux_level4_ring_counter_4bit_0_ff_54_and_16 || aux_level4_ring_counter_4bit_0_ff_54_node_39;
    aux_level4_ring_counter_4bit_0_ff_54_nor_21 = !(aux_level4_ring_counter_4bit_0_ff_54_nor_20 || aux_level4_ring_counter_4bit_0_ff_54_or_18);
    aux_level4_ring_counter_4bit_0_ff_54_nor_12 = !(aux_level4_ring_counter_4bit_0_ff_54_or_10 || aux_level4_ring_counter_4bit_0_ff_54_nor_13);
    aux_level4_ring_counter_4bit_0_ff_54_nor_20 = !(aux_level4_ring_counter_4bit_0_ff_54_or_19 || aux_level4_ring_counter_4bit_0_ff_54_nor_21);
    aux_level4_ring_counter_4bit_0_ff_54_node_22 = aux_level4_ring_counter_4bit_0_ff_54_nor_20;
    aux_level4_ring_counter_4bit_0_ff_54_node_23 = aux_level4_ring_counter_4bit_0_ff_54_nor_21;
    aux_level4_ring_counter_4bit_0_ff_54_node_31 = aux_level4_ring_counter_4bit_0_ff_54_node_30;
    aux_level4_ring_counter_4bit_0_ff_54_q = aux_level4_ring_counter_4bit_0_ff_54_node_22;
    aux_level4_ring_counter_4bit_0_ff_54_q_bar_1 = aux_level4_ring_counter_4bit_0_ff_54_node_23;
    // End IC: FF
    aux_level4_ring_counter_4bit_0_node_65 = aux_level4_ring_counter_4bit_0_ff_54_q;
    aux_level4_ring_counter_4bit_0_node_67 = aux_level4_ring_counter_4bit_0_node_65;
    aux_level4_ring_counter_4bit_0_node_68 = aux_level4_ring_counter_4bit_0_node_67;
    aux_level4_ring_counter_4bit_0_node_71 = aux_level4_ring_counter_4bit_0_node_68;
    aux_level4_ring_counter_4bit_0_nor_9 = !(aux_level4_ring_counter_4bit_0_node_31 || aux_level4_ring_counter_4bit_0_node_51 || aux_level4_ring_counter_4bit_0_node_71);
    aux_level4_ring_counter_4bit_0_node_10 = aux_level4_ring_counter_4bit_0_nor_9;
    aux_level4_ring_counter_4bit_0_node_15 = aux_level4_ring_counter_4bit_0_node_1;
    aux_level4_ring_counter_4bit_0_node_11 = aux_level4_ring_counter_4bit_0_node_10;
    aux_level4_ring_counter_4bit_0_node_16 = aux_level4_ring_counter_4bit_0_node_15;
    aux_level4_ring_counter_4bit_0_node_17 = aux_level4_ring_counter_4bit_0_node_5;
    aux_level4_ring_counter_4bit_0_node_19 = aux_level4_ring_counter_4bit_0_node_2;
    // IC: HOLD
    aux_ic_input_level4_ring_counter_4bit_0_hold_12_0 = aux_level4_ring_counter_4bit_0_node_30;
    aux_ic_input_level4_ring_counter_4bit_0_hold_12_1 = aux_level4_ring_counter_4bit_0_node_11;
    aux_ic_input_level4_ring_counter_4bit_0_hold_12_2 = aux_level4_ring_counter_4bit_0_node_16;
    aux_ic_input_level4_ring_counter_4bit_0_hold_12_3 = HIGH;
    aux_level4_ring_counter_4bit_0_hold_12_node_0 = aux_ic_input_level4_ring_counter_4bit_0_hold_12_0;
    aux_level4_ring_counter_4bit_0_hold_12_node_1 = aux_ic_input_level4_ring_counter_4bit_0_hold_12_1;
    aux_level4_ring_counter_4bit_0_hold_12_node_3 = aux_ic_input_level4_ring_counter_4bit_0_hold_12_2;
    aux_level4_ring_counter_4bit_0_hold_12_node_4 = aux_ic_input_level4_ring_counter_4bit_0_hold_12_3;
    //Multiplexer
    if ((aux_level4_ring_counter_4bit_0_hold_12_node_3) == 0) {
        aux_level4_ring_counter_4bit_0_hold_12_mux_2 = aux_level4_ring_counter_4bit_0_hold_12_node_0;
    } else if ((aux_level4_ring_counter_4bit_0_hold_12_node_3) == 1) {
        aux_level4_ring_counter_4bit_0_hold_12_mux_2 = aux_level4_ring_counter_4bit_0_hold_12_node_1;
    } else {
        aux_level4_ring_counter_4bit_0_hold_12_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_ring_counter_4bit_0_hold_12_node_6 = aux_level4_ring_counter_4bit_0_hold_12_node_4;
    aux_level4_ring_counter_4bit_0_hold_12_and_5 = aux_level4_ring_counter_4bit_0_hold_12_mux_2 && aux_level4_ring_counter_4bit_0_hold_12_node_6;
    aux_level4_ring_counter_4bit_0_hold_12_node_7 = aux_level4_ring_counter_4bit_0_hold_12_and_5;
    aux_level4_ring_counter_4bit_0_hold_12_out = aux_level4_ring_counter_4bit_0_hold_12_node_7;
    // End IC: HOLD
    aux_level4_ring_counter_4bit_0_node_18 = aux_level4_ring_counter_4bit_0_node_17;
    aux_level4_ring_counter_4bit_0_node_20 = aux_level4_ring_counter_4bit_0_node_19;
    // IC: LOAD
    aux_ic_input_level4_ring_counter_4bit_0_load_13_0 = aux_level4_ring_counter_4bit_0_hold_12_out;
    aux_ic_input_level4_ring_counter_4bit_0_load_13_1 = aux_level4_ring_counter_4bit_0_node_18;
    aux_ic_input_level4_ring_counter_4bit_0_load_13_2 = aux_level4_ring_counter_4bit_0_node_20;
    aux_ic_input_level4_ring_counter_4bit_0_load_13_3 = HIGH;
    aux_level4_ring_counter_4bit_0_load_13_node_0 = aux_ic_input_level4_ring_counter_4bit_0_load_13_0;
    aux_level4_ring_counter_4bit_0_load_13_node_1 = aux_ic_input_level4_ring_counter_4bit_0_load_13_1;
    aux_level4_ring_counter_4bit_0_load_13_node_3 = aux_ic_input_level4_ring_counter_4bit_0_load_13_2;
    aux_level4_ring_counter_4bit_0_load_13_node_4 = aux_ic_input_level4_ring_counter_4bit_0_load_13_3;
    //Multiplexer
    if ((aux_level4_ring_counter_4bit_0_load_13_node_3) == 0) {
        aux_level4_ring_counter_4bit_0_load_13_mux_2 = aux_level4_ring_counter_4bit_0_load_13_node_0;
    } else if ((aux_level4_ring_counter_4bit_0_load_13_node_3) == 1) {
        aux_level4_ring_counter_4bit_0_load_13_mux_2 = aux_level4_ring_counter_4bit_0_load_13_node_1;
    } else {
        aux_level4_ring_counter_4bit_0_load_13_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_ring_counter_4bit_0_load_13_node_6 = aux_level4_ring_counter_4bit_0_load_13_node_4;
    aux_level4_ring_counter_4bit_0_load_13_and_5 = aux_level4_ring_counter_4bit_0_load_13_mux_2 && aux_level4_ring_counter_4bit_0_load_13_node_6;
    aux_level4_ring_counter_4bit_0_load_13_node_7 = aux_level4_ring_counter_4bit_0_load_13_and_5;
    aux_level4_ring_counter_4bit_0_load_13_out = aux_level4_ring_counter_4bit_0_load_13_node_7;
    // End IC: LOAD
    aux_level4_ring_counter_4bit_0_node_22 = aux_level4_ring_counter_4bit_0_node_21;
    aux_level4_ring_counter_4bit_0_node_24 = aux_level4_ring_counter_4bit_0_node_23;
    // IC: FF
    aux_ic_input_level4_ring_counter_4bit_0_ff_14_0 = aux_level4_ring_counter_4bit_0_load_13_out;
    aux_ic_input_level4_ring_counter_4bit_0_ff_14_1 = aux_level4_ring_counter_4bit_0_node_22;
    aux_ic_input_level4_ring_counter_4bit_0_ff_14_2 = aux_level4_ring_counter_4bit_0_node_24;
    aux_ic_input_level4_ring_counter_4bit_0_ff_14_3 = HIGH;
    aux_level4_ring_counter_4bit_0_ff_14_node_1 = aux_ic_input_level4_ring_counter_4bit_0_ff_14_1;
    aux_level4_ring_counter_4bit_0_ff_14_node_0 = aux_ic_input_level4_ring_counter_4bit_0_ff_14_0;
    aux_level4_ring_counter_4bit_0_ff_14_node_3 = aux_ic_input_level4_ring_counter_4bit_0_ff_14_3;
    aux_level4_ring_counter_4bit_0_ff_14_node_2 = aux_ic_input_level4_ring_counter_4bit_0_ff_14_2;
    aux_level4_ring_counter_4bit_0_ff_14_node_24 = aux_level4_ring_counter_4bit_0_ff_14_node_1;
    aux_level4_ring_counter_4bit_0_ff_14_not_4 = !aux_level4_ring_counter_4bit_0_ff_14_node_24;
    aux_level4_ring_counter_4bit_0_ff_14_node_14 = aux_level4_ring_counter_4bit_0_ff_14_node_0;
    aux_level4_ring_counter_4bit_0_ff_14_not_6 = !aux_level4_ring_counter_4bit_0_ff_14_node_3;
    aux_level4_ring_counter_4bit_0_ff_14_node_15 = aux_level4_ring_counter_4bit_0_ff_14_node_14;
    aux_level4_ring_counter_4bit_0_ff_14_node_25 = aux_level4_ring_counter_4bit_0_ff_14_not_4;
    aux_level4_ring_counter_4bit_0_ff_14_not_7 = !aux_level4_ring_counter_4bit_0_ff_14_node_15;
    aux_level4_ring_counter_4bit_0_ff_14_node_27 = aux_level4_ring_counter_4bit_0_ff_14_node_25;
    aux_level4_ring_counter_4bit_0_ff_14_node_36 = aux_level4_ring_counter_4bit_0_ff_14_not_6;
    aux_level4_ring_counter_4bit_0_ff_14_not_5 = !aux_level4_ring_counter_4bit_0_ff_14_node_2;
    aux_level4_ring_counter_4bit_0_ff_14_and_9 = aux_level4_ring_counter_4bit_0_ff_14_node_27 && aux_level4_ring_counter_4bit_0_ff_14_not_7;
    aux_level4_ring_counter_4bit_0_ff_14_node_28 = aux_level4_ring_counter_4bit_0_ff_14_node_24;
    aux_level4_ring_counter_4bit_0_ff_14_node_37 = aux_level4_ring_counter_4bit_0_ff_14_node_36;
    aux_level4_ring_counter_4bit_0_ff_14_or_11 = aux_level4_ring_counter_4bit_0_ff_14_and_9 || aux_level4_ring_counter_4bit_0_ff_14_node_37;
    aux_level4_ring_counter_4bit_0_ff_14_node_29 = aux_level4_ring_counter_4bit_0_ff_14_node_28;
    aux_level4_ring_counter_4bit_0_ff_14_node_32 = aux_level4_ring_counter_4bit_0_ff_14_not_5;
    aux_level4_ring_counter_4bit_0_ff_14_nor_13 = !(aux_level4_ring_counter_4bit_0_ff_14_nor_12 || aux_level4_ring_counter_4bit_0_ff_14_or_11);
    aux_level4_ring_counter_4bit_0_ff_14_node_30 = aux_level4_ring_counter_4bit_0_ff_14_node_29;
    aux_level4_ring_counter_4bit_0_ff_14_node_34 = aux_level4_ring_counter_4bit_0_ff_14_node_32;
    aux_level4_ring_counter_4bit_0_ff_14_and_17 = aux_level4_ring_counter_4bit_0_ff_14_nor_13 && aux_level4_ring_counter_4bit_0_ff_14_node_30;
    aux_level4_ring_counter_4bit_0_ff_14_node_26 = aux_level4_ring_counter_4bit_0_ff_14_node_25;
    aux_level4_ring_counter_4bit_0_ff_14_node_35 = aux_level4_ring_counter_4bit_0_ff_14_node_34;
    aux_level4_ring_counter_4bit_0_ff_14_node_38 = aux_level4_ring_counter_4bit_0_ff_14_node_36;
    aux_level4_ring_counter_4bit_0_ff_14_and_8 = aux_level4_ring_counter_4bit_0_ff_14_node_14 && aux_level4_ring_counter_4bit_0_ff_14_node_26;
    aux_level4_ring_counter_4bit_0_ff_14_and_16 = aux_level4_ring_counter_4bit_0_ff_14_nor_12 && aux_level4_ring_counter_4bit_0_ff_14_node_31;
    aux_level4_ring_counter_4bit_0_ff_14_or_18 = aux_level4_ring_counter_4bit_0_ff_14_and_17 || aux_level4_ring_counter_4bit_0_ff_14_node_35;
    aux_level4_ring_counter_4bit_0_ff_14_node_33 = aux_level4_ring_counter_4bit_0_ff_14_node_32;
    aux_level4_ring_counter_4bit_0_ff_14_node_39 = aux_level4_ring_counter_4bit_0_ff_14_node_38;
    aux_level4_ring_counter_4bit_0_ff_14_or_10 = aux_level4_ring_counter_4bit_0_ff_14_and_8 || aux_level4_ring_counter_4bit_0_ff_14_node_33;
    aux_level4_ring_counter_4bit_0_ff_14_or_19 = aux_level4_ring_counter_4bit_0_ff_14_and_16 || aux_level4_ring_counter_4bit_0_ff_14_node_39;
    aux_level4_ring_counter_4bit_0_ff_14_nor_21 = !(aux_level4_ring_counter_4bit_0_ff_14_nor_20 || aux_level4_ring_counter_4bit_0_ff_14_or_18);
    aux_level4_ring_counter_4bit_0_ff_14_nor_12 = !(aux_level4_ring_counter_4bit_0_ff_14_or_10 || aux_level4_ring_counter_4bit_0_ff_14_nor_13);
    aux_level4_ring_counter_4bit_0_ff_14_nor_20 = !(aux_level4_ring_counter_4bit_0_ff_14_or_19 || aux_level4_ring_counter_4bit_0_ff_14_nor_21);
    aux_level4_ring_counter_4bit_0_ff_14_node_22 = aux_level4_ring_counter_4bit_0_ff_14_nor_20;
    aux_level4_ring_counter_4bit_0_ff_14_node_23 = aux_level4_ring_counter_4bit_0_ff_14_nor_21;
    aux_level4_ring_counter_4bit_0_ff_14_node_31 = aux_level4_ring_counter_4bit_0_ff_14_node_30;
    aux_level4_ring_counter_4bit_0_ff_14_q = aux_level4_ring_counter_4bit_0_ff_14_node_22;
    aux_level4_ring_counter_4bit_0_ff_14_q_bar_1 = aux_level4_ring_counter_4bit_0_ff_14_node_23;
    // End IC: FF
    aux_level4_ring_counter_4bit_0_node_25 = aux_level4_ring_counter_4bit_0_ff_14_q;
    aux_level4_ring_counter_4bit_0_node_35 = aux_level4_ring_counter_4bit_0_node_15;
    aux_level4_ring_counter_4bit_0_node_27 = aux_level4_ring_counter_4bit_0_node_25;
    aux_level4_ring_counter_4bit_0_node_36 = aux_level4_ring_counter_4bit_0_node_35;
    aux_level4_ring_counter_4bit_0_node_37 = aux_level4_ring_counter_4bit_0_node_6;
    aux_level4_ring_counter_4bit_0_node_39 = aux_level4_ring_counter_4bit_0_node_19;
    aux_level4_ring_counter_4bit_0_node_81 = aux_level4_ring_counter_4bit_0_node_61;
    aux_level4_ring_counter_4bit_0_node_83 = aux_level4_ring_counter_4bit_0_node_63;
    // IC: HOLD
    aux_ic_input_level4_ring_counter_4bit_0_hold_32_0 = aux_level4_ring_counter_4bit_0_node_50;
    aux_ic_input_level4_ring_counter_4bit_0_hold_32_1 = aux_level4_ring_counter_4bit_0_node_27;
    aux_ic_input_level4_ring_counter_4bit_0_hold_32_2 = aux_level4_ring_counter_4bit_0_node_36;
    aux_ic_input_level4_ring_counter_4bit_0_hold_32_3 = HIGH;
    aux_level4_ring_counter_4bit_0_hold_32_node_0 = aux_ic_input_level4_ring_counter_4bit_0_hold_32_0;
    aux_level4_ring_counter_4bit_0_hold_32_node_1 = aux_ic_input_level4_ring_counter_4bit_0_hold_32_1;
    aux_level4_ring_counter_4bit_0_hold_32_node_3 = aux_ic_input_level4_ring_counter_4bit_0_hold_32_2;
    aux_level4_ring_counter_4bit_0_hold_32_node_4 = aux_ic_input_level4_ring_counter_4bit_0_hold_32_3;
    //Multiplexer
    if ((aux_level4_ring_counter_4bit_0_hold_32_node_3) == 0) {
        aux_level4_ring_counter_4bit_0_hold_32_mux_2 = aux_level4_ring_counter_4bit_0_hold_32_node_0;
    } else if ((aux_level4_ring_counter_4bit_0_hold_32_node_3) == 1) {
        aux_level4_ring_counter_4bit_0_hold_32_mux_2 = aux_level4_ring_counter_4bit_0_hold_32_node_1;
    } else {
        aux_level4_ring_counter_4bit_0_hold_32_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_ring_counter_4bit_0_hold_32_node_6 = aux_level4_ring_counter_4bit_0_hold_32_node_4;
    aux_level4_ring_counter_4bit_0_hold_32_and_5 = aux_level4_ring_counter_4bit_0_hold_32_mux_2 && aux_level4_ring_counter_4bit_0_hold_32_node_6;
    aux_level4_ring_counter_4bit_0_hold_32_node_7 = aux_level4_ring_counter_4bit_0_hold_32_and_5;
    aux_level4_ring_counter_4bit_0_hold_32_out = aux_level4_ring_counter_4bit_0_hold_32_node_7;
    // End IC: HOLD
    aux_level4_ring_counter_4bit_0_node_38 = aux_level4_ring_counter_4bit_0_node_37;
    aux_level4_ring_counter_4bit_0_node_40 = aux_level4_ring_counter_4bit_0_node_39;
    aux_level4_ring_counter_4bit_0_node_82 = aux_level4_ring_counter_4bit_0_node_81;
    aux_level4_ring_counter_4bit_0_node_84 = aux_level4_ring_counter_4bit_0_node_83;
    // IC: LOAD
    aux_ic_input_level4_ring_counter_4bit_0_load_33_0 = aux_level4_ring_counter_4bit_0_hold_32_out;
    aux_ic_input_level4_ring_counter_4bit_0_load_33_1 = aux_level4_ring_counter_4bit_0_node_38;
    aux_ic_input_level4_ring_counter_4bit_0_load_33_2 = aux_level4_ring_counter_4bit_0_node_40;
    aux_ic_input_level4_ring_counter_4bit_0_load_33_3 = HIGH;
    aux_level4_ring_counter_4bit_0_load_33_node_0 = aux_ic_input_level4_ring_counter_4bit_0_load_33_0;
    aux_level4_ring_counter_4bit_0_load_33_node_1 = aux_ic_input_level4_ring_counter_4bit_0_load_33_1;
    aux_level4_ring_counter_4bit_0_load_33_node_3 = aux_ic_input_level4_ring_counter_4bit_0_load_33_2;
    aux_level4_ring_counter_4bit_0_load_33_node_4 = aux_ic_input_level4_ring_counter_4bit_0_load_33_3;
    //Multiplexer
    if ((aux_level4_ring_counter_4bit_0_load_33_node_3) == 0) {
        aux_level4_ring_counter_4bit_0_load_33_mux_2 = aux_level4_ring_counter_4bit_0_load_33_node_0;
    } else if ((aux_level4_ring_counter_4bit_0_load_33_node_3) == 1) {
        aux_level4_ring_counter_4bit_0_load_33_mux_2 = aux_level4_ring_counter_4bit_0_load_33_node_1;
    } else {
        aux_level4_ring_counter_4bit_0_load_33_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_ring_counter_4bit_0_load_33_node_6 = aux_level4_ring_counter_4bit_0_load_33_node_4;
    aux_level4_ring_counter_4bit_0_load_33_and_5 = aux_level4_ring_counter_4bit_0_load_33_mux_2 && aux_level4_ring_counter_4bit_0_load_33_node_6;
    aux_level4_ring_counter_4bit_0_load_33_node_7 = aux_level4_ring_counter_4bit_0_load_33_and_5;
    aux_level4_ring_counter_4bit_0_load_33_out = aux_level4_ring_counter_4bit_0_load_33_node_7;
    // End IC: LOAD
    aux_level4_ring_counter_4bit_0_node_42 = aux_level4_ring_counter_4bit_0_node_41;
    aux_level4_ring_counter_4bit_0_node_44 = aux_level4_ring_counter_4bit_0_node_43;
    // IC: FF
    aux_ic_input_level4_ring_counter_4bit_0_ff_74_0 = aux_level4_ring_counter_4bit_0_load_73_out;
    aux_ic_input_level4_ring_counter_4bit_0_ff_74_1 = aux_level4_ring_counter_4bit_0_node_82;
    aux_ic_input_level4_ring_counter_4bit_0_ff_74_2 = HIGH;
    aux_ic_input_level4_ring_counter_4bit_0_ff_74_3 = aux_level4_ring_counter_4bit_0_node_84;
    aux_level4_ring_counter_4bit_0_ff_74_node_1 = aux_ic_input_level4_ring_counter_4bit_0_ff_74_1;
    aux_level4_ring_counter_4bit_0_ff_74_node_0 = aux_ic_input_level4_ring_counter_4bit_0_ff_74_0;
    aux_level4_ring_counter_4bit_0_ff_74_node_3 = aux_ic_input_level4_ring_counter_4bit_0_ff_74_3;
    aux_level4_ring_counter_4bit_0_ff_74_node_2 = aux_ic_input_level4_ring_counter_4bit_0_ff_74_2;
    aux_level4_ring_counter_4bit_0_ff_74_node_24 = aux_level4_ring_counter_4bit_0_ff_74_node_1;
    aux_level4_ring_counter_4bit_0_ff_74_not_4 = !aux_level4_ring_counter_4bit_0_ff_74_node_24;
    aux_level4_ring_counter_4bit_0_ff_74_node_14 = aux_level4_ring_counter_4bit_0_ff_74_node_0;
    aux_level4_ring_counter_4bit_0_ff_74_not_6 = !aux_level4_ring_counter_4bit_0_ff_74_node_3;
    aux_level4_ring_counter_4bit_0_ff_74_node_15 = aux_level4_ring_counter_4bit_0_ff_74_node_14;
    aux_level4_ring_counter_4bit_0_ff_74_node_25 = aux_level4_ring_counter_4bit_0_ff_74_not_4;
    aux_level4_ring_counter_4bit_0_ff_74_not_7 = !aux_level4_ring_counter_4bit_0_ff_74_node_15;
    aux_level4_ring_counter_4bit_0_ff_74_node_27 = aux_level4_ring_counter_4bit_0_ff_74_node_25;
    aux_level4_ring_counter_4bit_0_ff_74_node_36 = aux_level4_ring_counter_4bit_0_ff_74_not_6;
    aux_level4_ring_counter_4bit_0_ff_74_not_5 = !aux_level4_ring_counter_4bit_0_ff_74_node_2;
    aux_level4_ring_counter_4bit_0_ff_74_and_9 = aux_level4_ring_counter_4bit_0_ff_74_node_27 && aux_level4_ring_counter_4bit_0_ff_74_not_7;
    aux_level4_ring_counter_4bit_0_ff_74_node_28 = aux_level4_ring_counter_4bit_0_ff_74_node_24;
    aux_level4_ring_counter_4bit_0_ff_74_node_37 = aux_level4_ring_counter_4bit_0_ff_74_node_36;
    aux_level4_ring_counter_4bit_0_ff_74_or_11 = aux_level4_ring_counter_4bit_0_ff_74_and_9 || aux_level4_ring_counter_4bit_0_ff_74_node_37;
    aux_level4_ring_counter_4bit_0_ff_74_node_29 = aux_level4_ring_counter_4bit_0_ff_74_node_28;
    aux_level4_ring_counter_4bit_0_ff_74_node_32 = aux_level4_ring_counter_4bit_0_ff_74_not_5;
    aux_level4_ring_counter_4bit_0_ff_74_nor_13 = !(aux_level4_ring_counter_4bit_0_ff_74_nor_12 || aux_level4_ring_counter_4bit_0_ff_74_or_11);
    aux_level4_ring_counter_4bit_0_ff_74_node_30 = aux_level4_ring_counter_4bit_0_ff_74_node_29;
    aux_level4_ring_counter_4bit_0_ff_74_node_34 = aux_level4_ring_counter_4bit_0_ff_74_node_32;
    aux_level4_ring_counter_4bit_0_ff_74_and_17 = aux_level4_ring_counter_4bit_0_ff_74_nor_13 && aux_level4_ring_counter_4bit_0_ff_74_node_30;
    aux_level4_ring_counter_4bit_0_ff_74_node_26 = aux_level4_ring_counter_4bit_0_ff_74_node_25;
    aux_level4_ring_counter_4bit_0_ff_74_node_35 = aux_level4_ring_counter_4bit_0_ff_74_node_34;
    aux_level4_ring_counter_4bit_0_ff_74_node_38 = aux_level4_ring_counter_4bit_0_ff_74_node_36;
    aux_level4_ring_counter_4bit_0_ff_74_and_8 = aux_level4_ring_counter_4bit_0_ff_74_node_14 && aux_level4_ring_counter_4bit_0_ff_74_node_26;
    aux_level4_ring_counter_4bit_0_ff_74_and_16 = aux_level4_ring_counter_4bit_0_ff_74_nor_12 && aux_level4_ring_counter_4bit_0_ff_74_node_31;
    aux_level4_ring_counter_4bit_0_ff_74_or_18 = aux_level4_ring_counter_4bit_0_ff_74_and_17 || aux_level4_ring_counter_4bit_0_ff_74_node_35;
    aux_level4_ring_counter_4bit_0_ff_74_node_33 = aux_level4_ring_counter_4bit_0_ff_74_node_32;
    aux_level4_ring_counter_4bit_0_ff_74_node_39 = aux_level4_ring_counter_4bit_0_ff_74_node_38;
    aux_level4_ring_counter_4bit_0_ff_74_or_10 = aux_level4_ring_counter_4bit_0_ff_74_and_8 || aux_level4_ring_counter_4bit_0_ff_74_node_33;
    aux_level4_ring_counter_4bit_0_ff_74_or_19 = aux_level4_ring_counter_4bit_0_ff_74_and_16 || aux_level4_ring_counter_4bit_0_ff_74_node_39;
    aux_level4_ring_counter_4bit_0_ff_74_nor_21 = !(aux_level4_ring_counter_4bit_0_ff_74_nor_20 || aux_level4_ring_counter_4bit_0_ff_74_or_18);
    aux_level4_ring_counter_4bit_0_ff_74_nor_12 = !(aux_level4_ring_counter_4bit_0_ff_74_or_10 || aux_level4_ring_counter_4bit_0_ff_74_nor_13);
    aux_level4_ring_counter_4bit_0_ff_74_nor_20 = !(aux_level4_ring_counter_4bit_0_ff_74_or_19 || aux_level4_ring_counter_4bit_0_ff_74_nor_21);
    aux_level4_ring_counter_4bit_0_ff_74_node_22 = aux_level4_ring_counter_4bit_0_ff_74_nor_20;
    aux_level4_ring_counter_4bit_0_ff_74_node_23 = aux_level4_ring_counter_4bit_0_ff_74_nor_21;
    aux_level4_ring_counter_4bit_0_ff_74_node_31 = aux_level4_ring_counter_4bit_0_ff_74_node_30;
    aux_level4_ring_counter_4bit_0_ff_74_q = aux_level4_ring_counter_4bit_0_ff_74_node_22;
    aux_level4_ring_counter_4bit_0_ff_74_q_bar_1 = aux_level4_ring_counter_4bit_0_ff_74_node_23;
    // End IC: FF
    // IC: FF
    aux_ic_input_level4_ring_counter_4bit_0_ff_34_0 = aux_level4_ring_counter_4bit_0_load_33_out;
    aux_ic_input_level4_ring_counter_4bit_0_ff_34_1 = aux_level4_ring_counter_4bit_0_node_42;
    aux_ic_input_level4_ring_counter_4bit_0_ff_34_2 = HIGH;
    aux_ic_input_level4_ring_counter_4bit_0_ff_34_3 = aux_level4_ring_counter_4bit_0_node_44;
    aux_level4_ring_counter_4bit_0_ff_34_node_1 = aux_ic_input_level4_ring_counter_4bit_0_ff_34_1;
    aux_level4_ring_counter_4bit_0_ff_34_node_0 = aux_ic_input_level4_ring_counter_4bit_0_ff_34_0;
    aux_level4_ring_counter_4bit_0_ff_34_node_3 = aux_ic_input_level4_ring_counter_4bit_0_ff_34_3;
    aux_level4_ring_counter_4bit_0_ff_34_node_2 = aux_ic_input_level4_ring_counter_4bit_0_ff_34_2;
    aux_level4_ring_counter_4bit_0_ff_34_node_24 = aux_level4_ring_counter_4bit_0_ff_34_node_1;
    aux_level4_ring_counter_4bit_0_ff_34_not_4 = !aux_level4_ring_counter_4bit_0_ff_34_node_24;
    aux_level4_ring_counter_4bit_0_ff_34_node_14 = aux_level4_ring_counter_4bit_0_ff_34_node_0;
    aux_level4_ring_counter_4bit_0_ff_34_not_6 = !aux_level4_ring_counter_4bit_0_ff_34_node_3;
    aux_level4_ring_counter_4bit_0_ff_34_node_15 = aux_level4_ring_counter_4bit_0_ff_34_node_14;
    aux_level4_ring_counter_4bit_0_ff_34_node_25 = aux_level4_ring_counter_4bit_0_ff_34_not_4;
    aux_level4_ring_counter_4bit_0_ff_34_not_7 = !aux_level4_ring_counter_4bit_0_ff_34_node_15;
    aux_level4_ring_counter_4bit_0_ff_34_node_27 = aux_level4_ring_counter_4bit_0_ff_34_node_25;
    aux_level4_ring_counter_4bit_0_ff_34_node_36 = aux_level4_ring_counter_4bit_0_ff_34_not_6;
    aux_level4_ring_counter_4bit_0_ff_34_not_5 = !aux_level4_ring_counter_4bit_0_ff_34_node_2;
    aux_level4_ring_counter_4bit_0_ff_34_and_9 = aux_level4_ring_counter_4bit_0_ff_34_node_27 && aux_level4_ring_counter_4bit_0_ff_34_not_7;
    aux_level4_ring_counter_4bit_0_ff_34_node_28 = aux_level4_ring_counter_4bit_0_ff_34_node_24;
    aux_level4_ring_counter_4bit_0_ff_34_node_37 = aux_level4_ring_counter_4bit_0_ff_34_node_36;
    aux_level4_ring_counter_4bit_0_ff_34_or_11 = aux_level4_ring_counter_4bit_0_ff_34_and_9 || aux_level4_ring_counter_4bit_0_ff_34_node_37;
    aux_level4_ring_counter_4bit_0_ff_34_node_29 = aux_level4_ring_counter_4bit_0_ff_34_node_28;
    aux_level4_ring_counter_4bit_0_ff_34_node_32 = aux_level4_ring_counter_4bit_0_ff_34_not_5;
    aux_level4_ring_counter_4bit_0_ff_34_nor_13 = !(aux_level4_ring_counter_4bit_0_ff_34_nor_12 || aux_level4_ring_counter_4bit_0_ff_34_or_11);
    aux_level4_ring_counter_4bit_0_ff_34_node_30 = aux_level4_ring_counter_4bit_0_ff_34_node_29;
    aux_level4_ring_counter_4bit_0_ff_34_node_34 = aux_level4_ring_counter_4bit_0_ff_34_node_32;
    aux_level4_ring_counter_4bit_0_ff_34_and_17 = aux_level4_ring_counter_4bit_0_ff_34_nor_13 && aux_level4_ring_counter_4bit_0_ff_34_node_30;
    aux_level4_ring_counter_4bit_0_ff_34_node_26 = aux_level4_ring_counter_4bit_0_ff_34_node_25;
    aux_level4_ring_counter_4bit_0_ff_34_node_35 = aux_level4_ring_counter_4bit_0_ff_34_node_34;
    aux_level4_ring_counter_4bit_0_ff_34_node_38 = aux_level4_ring_counter_4bit_0_ff_34_node_36;
    aux_level4_ring_counter_4bit_0_ff_34_and_8 = aux_level4_ring_counter_4bit_0_ff_34_node_14 && aux_level4_ring_counter_4bit_0_ff_34_node_26;
    aux_level4_ring_counter_4bit_0_ff_34_and_16 = aux_level4_ring_counter_4bit_0_ff_34_nor_12 && aux_level4_ring_counter_4bit_0_ff_34_node_31;
    aux_level4_ring_counter_4bit_0_ff_34_or_18 = aux_level4_ring_counter_4bit_0_ff_34_and_17 || aux_level4_ring_counter_4bit_0_ff_34_node_35;
    aux_level4_ring_counter_4bit_0_ff_34_node_33 = aux_level4_ring_counter_4bit_0_ff_34_node_32;
    aux_level4_ring_counter_4bit_0_ff_34_node_39 = aux_level4_ring_counter_4bit_0_ff_34_node_38;
    aux_level4_ring_counter_4bit_0_ff_34_or_10 = aux_level4_ring_counter_4bit_0_ff_34_and_8 || aux_level4_ring_counter_4bit_0_ff_34_node_33;
    aux_level4_ring_counter_4bit_0_ff_34_or_19 = aux_level4_ring_counter_4bit_0_ff_34_and_16 || aux_level4_ring_counter_4bit_0_ff_34_node_39;
    aux_level4_ring_counter_4bit_0_ff_34_nor_21 = !(aux_level4_ring_counter_4bit_0_ff_34_nor_20 || aux_level4_ring_counter_4bit_0_ff_34_or_18);
    aux_level4_ring_counter_4bit_0_ff_34_nor_12 = !(aux_level4_ring_counter_4bit_0_ff_34_or_10 || aux_level4_ring_counter_4bit_0_ff_34_nor_13);
    aux_level4_ring_counter_4bit_0_ff_34_nor_20 = !(aux_level4_ring_counter_4bit_0_ff_34_or_19 || aux_level4_ring_counter_4bit_0_ff_34_nor_21);
    aux_level4_ring_counter_4bit_0_ff_34_node_22 = aux_level4_ring_counter_4bit_0_ff_34_nor_20;
    aux_level4_ring_counter_4bit_0_ff_34_node_23 = aux_level4_ring_counter_4bit_0_ff_34_nor_21;
    aux_level4_ring_counter_4bit_0_ff_34_node_31 = aux_level4_ring_counter_4bit_0_ff_34_node_30;
    aux_level4_ring_counter_4bit_0_ff_34_q = aux_level4_ring_counter_4bit_0_ff_34_node_22;
    aux_level4_ring_counter_4bit_0_ff_34_q_bar_1 = aux_level4_ring_counter_4bit_0_ff_34_node_23;
    // End IC: FF
    aux_level4_ring_counter_4bit_0_node_85 = aux_level4_ring_counter_4bit_0_ff_74_q;
    aux_level4_ring_counter_4bit_0_node_45 = aux_level4_ring_counter_4bit_0_ff_34_q;
    aux_level4_ring_counter_4bit_0_node_55 = aux_level4_ring_counter_4bit_0_node_35;
    aux_level4_ring_counter_4bit_0_node_87 = aux_level4_ring_counter_4bit_0_node_85;
    aux_level4_ring_counter_4bit_0_node_47 = aux_level4_ring_counter_4bit_0_node_45;
    aux_level4_ring_counter_4bit_0_node_59 = aux_level4_ring_counter_4bit_0_node_39;
    aux_level4_ring_counter_4bit_0_node_69 = aux_level4_ring_counter_4bit_0_node_68;
    aux_level4_ring_counter_4bit_0_node_75 = aux_level4_ring_counter_4bit_0_node_55;
    aux_level4_ring_counter_4bit_0_node_88 = aux_level4_ring_counter_4bit_0_node_87;
    aux_level4_ring_counter_4bit_0_node_28 = aux_level4_ring_counter_4bit_0_node_27;
    aux_level4_ring_counter_4bit_0_node_48 = aux_level4_ring_counter_4bit_0_node_47;
    aux_level4_ring_counter_4bit_0_node_56 = aux_level4_ring_counter_4bit_0_node_55;
    aux_level4_ring_counter_4bit_0_node_57 = aux_level4_ring_counter_4bit_0_node_7;
    aux_level4_ring_counter_4bit_0_node_70 = aux_level4_ring_counter_4bit_0_node_69;
    aux_level4_ring_counter_4bit_0_node_76 = aux_level4_ring_counter_4bit_0_node_75;
    aux_level4_ring_counter_4bit_0_node_77 = aux_level4_ring_counter_4bit_0_node_8;
    aux_level4_ring_counter_4bit_0_node_79 = aux_level4_ring_counter_4bit_0_node_59;
    aux_level4_ring_counter_4bit_0_node_89 = aux_level4_ring_counter_4bit_0_node_88;
    aux_level4_ring_counter_4bit_0_node_29 = aux_level4_ring_counter_4bit_0_node_28;
    aux_level4_ring_counter_4bit_0_node_49 = aux_level4_ring_counter_4bit_0_node_48;
    // IC: HOLD
    aux_ic_input_level4_ring_counter_4bit_0_hold_52_0 = aux_level4_ring_counter_4bit_0_node_70;
    aux_ic_input_level4_ring_counter_4bit_0_hold_52_1 = aux_level4_ring_counter_4bit_0_node_47;
    aux_ic_input_level4_ring_counter_4bit_0_hold_52_2 = aux_level4_ring_counter_4bit_0_node_56;
    aux_ic_input_level4_ring_counter_4bit_0_hold_52_3 = HIGH;
    aux_level4_ring_counter_4bit_0_hold_52_node_0 = aux_ic_input_level4_ring_counter_4bit_0_hold_52_0;
    aux_level4_ring_counter_4bit_0_hold_52_node_1 = aux_ic_input_level4_ring_counter_4bit_0_hold_52_1;
    aux_level4_ring_counter_4bit_0_hold_52_node_3 = aux_ic_input_level4_ring_counter_4bit_0_hold_52_2;
    aux_level4_ring_counter_4bit_0_hold_52_node_4 = aux_ic_input_level4_ring_counter_4bit_0_hold_52_3;
    //Multiplexer
    if ((aux_level4_ring_counter_4bit_0_hold_52_node_3) == 0) {
        aux_level4_ring_counter_4bit_0_hold_52_mux_2 = aux_level4_ring_counter_4bit_0_hold_52_node_0;
    } else if ((aux_level4_ring_counter_4bit_0_hold_52_node_3) == 1) {
        aux_level4_ring_counter_4bit_0_hold_52_mux_2 = aux_level4_ring_counter_4bit_0_hold_52_node_1;
    } else {
        aux_level4_ring_counter_4bit_0_hold_52_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_ring_counter_4bit_0_hold_52_node_6 = aux_level4_ring_counter_4bit_0_hold_52_node_4;
    aux_level4_ring_counter_4bit_0_hold_52_and_5 = aux_level4_ring_counter_4bit_0_hold_52_mux_2 && aux_level4_ring_counter_4bit_0_hold_52_node_6;
    aux_level4_ring_counter_4bit_0_hold_52_node_7 = aux_level4_ring_counter_4bit_0_hold_52_and_5;
    aux_level4_ring_counter_4bit_0_hold_52_out = aux_level4_ring_counter_4bit_0_hold_52_node_7;
    // End IC: HOLD
    aux_level4_ring_counter_4bit_0_node_58 = aux_level4_ring_counter_4bit_0_node_57;
    aux_level4_ring_counter_4bit_0_node_60 = aux_level4_ring_counter_4bit_0_node_59;
    // IC: HOLD
    aux_ic_input_level4_ring_counter_4bit_0_hold_72_0 = aux_level4_ring_counter_4bit_0_node_89;
    aux_ic_input_level4_ring_counter_4bit_0_hold_72_1 = aux_level4_ring_counter_4bit_0_node_67;
    aux_ic_input_level4_ring_counter_4bit_0_hold_72_2 = aux_level4_ring_counter_4bit_0_node_76;
    aux_ic_input_level4_ring_counter_4bit_0_hold_72_3 = HIGH;
    aux_level4_ring_counter_4bit_0_hold_72_node_0 = aux_ic_input_level4_ring_counter_4bit_0_hold_72_0;
    aux_level4_ring_counter_4bit_0_hold_72_node_1 = aux_ic_input_level4_ring_counter_4bit_0_hold_72_1;
    aux_level4_ring_counter_4bit_0_hold_72_node_3 = aux_ic_input_level4_ring_counter_4bit_0_hold_72_2;
    aux_level4_ring_counter_4bit_0_hold_72_node_4 = aux_ic_input_level4_ring_counter_4bit_0_hold_72_3;
    //Multiplexer
    if ((aux_level4_ring_counter_4bit_0_hold_72_node_3) == 0) {
        aux_level4_ring_counter_4bit_0_hold_72_mux_2 = aux_level4_ring_counter_4bit_0_hold_72_node_0;
    } else if ((aux_level4_ring_counter_4bit_0_hold_72_node_3) == 1) {
        aux_level4_ring_counter_4bit_0_hold_72_mux_2 = aux_level4_ring_counter_4bit_0_hold_72_node_1;
    } else {
        aux_level4_ring_counter_4bit_0_hold_72_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_ring_counter_4bit_0_hold_72_node_6 = aux_level4_ring_counter_4bit_0_hold_72_node_4;
    aux_level4_ring_counter_4bit_0_hold_72_and_5 = aux_level4_ring_counter_4bit_0_hold_72_mux_2 && aux_level4_ring_counter_4bit_0_hold_72_node_6;
    aux_level4_ring_counter_4bit_0_hold_72_node_7 = aux_level4_ring_counter_4bit_0_hold_72_and_5;
    aux_level4_ring_counter_4bit_0_hold_72_out = aux_level4_ring_counter_4bit_0_hold_72_node_7;
    // End IC: HOLD
    aux_level4_ring_counter_4bit_0_node_78 = aux_level4_ring_counter_4bit_0_node_77;
    aux_level4_ring_counter_4bit_0_node_80 = aux_level4_ring_counter_4bit_0_node_79;
    aux_level4_ring_counter_4bit_0_node_26 = aux_level4_ring_counter_4bit_0_node_25;
    aux_level4_ring_counter_4bit_0_node_30 = aux_level4_ring_counter_4bit_0_node_29;
    aux_level4_ring_counter_4bit_0_node_31 = aux_level4_ring_counter_4bit_0_node_28;
    aux_level4_ring_counter_4bit_0_node_46 = aux_level4_ring_counter_4bit_0_node_45;
    aux_level4_ring_counter_4bit_0_node_50 = aux_level4_ring_counter_4bit_0_node_49;
    aux_level4_ring_counter_4bit_0_node_51 = aux_level4_ring_counter_4bit_0_node_48;
    // IC: LOAD
    aux_ic_input_level4_ring_counter_4bit_0_load_53_0 = aux_level4_ring_counter_4bit_0_hold_52_out;
    aux_ic_input_level4_ring_counter_4bit_0_load_53_1 = aux_level4_ring_counter_4bit_0_node_58;
    aux_ic_input_level4_ring_counter_4bit_0_load_53_2 = aux_level4_ring_counter_4bit_0_node_60;
    aux_ic_input_level4_ring_counter_4bit_0_load_53_3 = HIGH;
    aux_level4_ring_counter_4bit_0_load_53_node_0 = aux_ic_input_level4_ring_counter_4bit_0_load_53_0;
    aux_level4_ring_counter_4bit_0_load_53_node_1 = aux_ic_input_level4_ring_counter_4bit_0_load_53_1;
    aux_level4_ring_counter_4bit_0_load_53_node_3 = aux_ic_input_level4_ring_counter_4bit_0_load_53_2;
    aux_level4_ring_counter_4bit_0_load_53_node_4 = aux_ic_input_level4_ring_counter_4bit_0_load_53_3;
    //Multiplexer
    if ((aux_level4_ring_counter_4bit_0_load_53_node_3) == 0) {
        aux_level4_ring_counter_4bit_0_load_53_mux_2 = aux_level4_ring_counter_4bit_0_load_53_node_0;
    } else if ((aux_level4_ring_counter_4bit_0_load_53_node_3) == 1) {
        aux_level4_ring_counter_4bit_0_load_53_mux_2 = aux_level4_ring_counter_4bit_0_load_53_node_1;
    } else {
        aux_level4_ring_counter_4bit_0_load_53_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_ring_counter_4bit_0_load_53_node_6 = aux_level4_ring_counter_4bit_0_load_53_node_4;
    aux_level4_ring_counter_4bit_0_load_53_and_5 = aux_level4_ring_counter_4bit_0_load_53_mux_2 && aux_level4_ring_counter_4bit_0_load_53_node_6;
    aux_level4_ring_counter_4bit_0_load_53_node_7 = aux_level4_ring_counter_4bit_0_load_53_and_5;
    aux_level4_ring_counter_4bit_0_load_53_out = aux_level4_ring_counter_4bit_0_load_53_node_7;
    // End IC: LOAD
    aux_level4_ring_counter_4bit_0_node_66 = aux_level4_ring_counter_4bit_0_node_65;
    // IC: LOAD
    aux_ic_input_level4_ring_counter_4bit_0_load_73_0 = aux_level4_ring_counter_4bit_0_hold_72_out;
    aux_ic_input_level4_ring_counter_4bit_0_load_73_1 = aux_level4_ring_counter_4bit_0_node_78;
    aux_ic_input_level4_ring_counter_4bit_0_load_73_2 = aux_level4_ring_counter_4bit_0_node_80;
    aux_ic_input_level4_ring_counter_4bit_0_load_73_3 = HIGH;
    aux_level4_ring_counter_4bit_0_load_73_node_0 = aux_ic_input_level4_ring_counter_4bit_0_load_73_0;
    aux_level4_ring_counter_4bit_0_load_73_node_1 = aux_ic_input_level4_ring_counter_4bit_0_load_73_1;
    aux_level4_ring_counter_4bit_0_load_73_node_3 = aux_ic_input_level4_ring_counter_4bit_0_load_73_2;
    aux_level4_ring_counter_4bit_0_load_73_node_4 = aux_ic_input_level4_ring_counter_4bit_0_load_73_3;
    //Multiplexer
    if ((aux_level4_ring_counter_4bit_0_load_73_node_3) == 0) {
        aux_level4_ring_counter_4bit_0_load_73_mux_2 = aux_level4_ring_counter_4bit_0_load_73_node_0;
    } else if ((aux_level4_ring_counter_4bit_0_load_73_node_3) == 1) {
        aux_level4_ring_counter_4bit_0_load_73_mux_2 = aux_level4_ring_counter_4bit_0_load_73_node_1;
    } else {
        aux_level4_ring_counter_4bit_0_load_73_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level4_ring_counter_4bit_0_load_73_node_6 = aux_level4_ring_counter_4bit_0_load_73_node_4;
    aux_level4_ring_counter_4bit_0_load_73_and_5 = aux_level4_ring_counter_4bit_0_load_73_mux_2 && aux_level4_ring_counter_4bit_0_load_73_node_6;
    aux_level4_ring_counter_4bit_0_load_73_node_7 = aux_level4_ring_counter_4bit_0_load_73_and_5;
    aux_level4_ring_counter_4bit_0_load_73_out = aux_level4_ring_counter_4bit_0_load_73_node_7;
    // End IC: LOAD
    aux_level4_ring_counter_4bit_0_node_86 = aux_level4_ring_counter_4bit_0_node_85;
    aux_level4_ring_counter_4bit_0_q0 = aux_level4_ring_counter_4bit_0_node_26;
    aux_level4_ring_counter_4bit_0_q1_1 = aux_level4_ring_counter_4bit_0_node_46;
    aux_level4_ring_counter_4bit_0_q2_2 = aux_level4_ring_counter_4bit_0_node_66;
    aux_level4_ring_counter_4bit_0_q3_3 = aux_level4_ring_counter_4bit_0_node_86;
    // End IC: LEVEL4_RING_COUNTER_4BIT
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
    digitalWrite(led1_1, aux_level4_ring_counter_4bit_0_q0);
    digitalWrite(led2_1, aux_level4_ring_counter_4bit_0_q1_1);
    digitalWrite(led3_1, aux_level4_ring_counter_4bit_0_q2_2);
    digitalWrite(led4_1, aux_level4_ring_counter_4bit_0_q3_3);
}
