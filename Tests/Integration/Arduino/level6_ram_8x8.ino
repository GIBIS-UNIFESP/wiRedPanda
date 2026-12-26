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
bool aux_level6_ram_8x8_0_node_0 = LOW;
bool aux_level6_ram_8x8_0_node_1 = LOW;
bool aux_level6_ram_8x8_0_node_2 = LOW;
bool aux_level6_ram_8x8_0_node_3 = LOW;
bool aux_level6_ram_8x8_0_node_4 = LOW;
bool aux_level6_ram_8x8_0_node_5 = LOW;
bool aux_level6_ram_8x8_0_node_6 = LOW;
bool aux_level6_ram_8x8_0_node_7 = LOW;
bool aux_level6_ram_8x8_0_node_8 = LOW;
bool aux_level6_ram_8x8_0_node_9 = LOW;
bool aux_level6_ram_8x8_0_node_10 = LOW;
bool aux_level6_ram_8x8_0_node_11 = LOW;
bool aux_level6_ram_8x8_0_node_12 = LOW;
bool aux_level6_ram_8x8_0_node_13 = LOW;
// IC: BIT 0
bool aux_level6_ram_8x8_0_bit_0_14_dataout = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_6 = LOW;
// IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_4 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_5 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_6 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_8 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_10 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_not_13 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_15 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_17 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_not_23 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_28 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_29 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_not_33 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_39 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_40 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_50 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_51 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_58 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_which_word_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_which_word_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_which_word_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_which_word_7_3 = LOW;
// End IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_0_14_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_13 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_15 = LOW;
// IC: READ
bool aux_level6_ram_8x8_0_bit_0_14_read_16_out = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_mux_8 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_read_16_node_15 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_11 = LOW;
// End IC: READ
bool aux_level6_ram_8x8_0_bit_0_14_mux_17 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_23 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_mux_28 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_33 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_mux_39 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_mux_50 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_58 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_59 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_60 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_mux_61 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_63 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_64 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_65 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_66 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_67 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_68 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_69 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_70 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_71 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_mux_72 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_74 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_75 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_76 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_77 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_78 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_79 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_80 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_81 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_82 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_mux_83 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_85 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_86 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_87 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_88 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_89 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_90 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_91 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_92 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_93 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_mux_94 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_96 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_97 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_98 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_99 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_100 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_101 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_102 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_103 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_104 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_105 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_106 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_107 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_108 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_109 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_110 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_111 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_112 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_113 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_114 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_115 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_116 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_117 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_118 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_119 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_120 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_121 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_122 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_not_123 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_124 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_125 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_126 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_127 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_128 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_129 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_130 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_131 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_132 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_133 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_134 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_135 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_136 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_137 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_138 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_139 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_140 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_141 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_142 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_143 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_144 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_145 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_146 = LOW;
bool aux_level6_ram_8x8_0_bit_0_14_node_147 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_0_14_6 = LOW;
// End IC: BIT 0
// IC: BIT 1
bool aux_level6_ram_8x8_0_bit_1_15_dataout = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_6 = LOW;
// IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_4 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_5 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_6 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_8 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_10 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_not_13 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_15 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_17 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_not_23 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_28 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_29 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_not_33 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_39 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_40 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_50 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_51 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_58 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_which_word_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_which_word_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_which_word_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_which_word_7_3 = LOW;
// End IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_1_15_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_13 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_15 = LOW;
// IC: READ
bool aux_level6_ram_8x8_0_bit_1_15_read_16_out = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_mux_8 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_read_16_node_15 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_11 = LOW;
// End IC: READ
bool aux_level6_ram_8x8_0_bit_1_15_mux_17 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_23 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_mux_28 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_33 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_mux_39 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_mux_50 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_58 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_59 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_60 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_mux_61 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_63 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_64 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_65 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_66 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_67 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_68 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_69 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_70 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_71 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_mux_72 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_74 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_75 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_76 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_77 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_78 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_79 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_80 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_81 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_82 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_mux_83 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_85 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_86 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_87 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_88 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_89 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_90 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_91 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_92 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_93 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_mux_94 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_96 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_97 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_98 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_99 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_100 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_101 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_102 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_103 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_104 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_105 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_106 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_107 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_108 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_109 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_110 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_111 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_112 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_113 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_114 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_115 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_116 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_117 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_118 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_119 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_120 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_121 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_122 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_not_123 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_124 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_125 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_126 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_127 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_128 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_129 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_130 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_131 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_132 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_133 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_134 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_135 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_136 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_137 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_138 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_139 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_140 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_141 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_142 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_143 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_144 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_145 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_146 = LOW;
bool aux_level6_ram_8x8_0_bit_1_15_node_147 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_1_15_6 = LOW;
// End IC: BIT 1
// IC: BIT 2
bool aux_level6_ram_8x8_0_bit_2_16_dataout = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_6 = LOW;
// IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_4 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_5 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_6 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_8 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_10 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_not_13 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_15 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_17 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_not_23 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_28 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_29 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_not_33 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_39 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_40 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_50 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_51 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_58 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_which_word_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_which_word_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_which_word_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_which_word_7_3 = LOW;
// End IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_2_16_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_13 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_15 = LOW;
// IC: READ
bool aux_level6_ram_8x8_0_bit_2_16_read_16_out = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_mux_8 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_read_16_node_15 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_11 = LOW;
// End IC: READ
bool aux_level6_ram_8x8_0_bit_2_16_mux_17 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_23 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_mux_28 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_33 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_mux_39 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_mux_50 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_58 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_59 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_60 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_mux_61 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_63 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_64 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_65 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_66 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_67 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_68 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_69 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_70 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_71 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_mux_72 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_74 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_75 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_76 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_77 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_78 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_79 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_80 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_81 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_82 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_mux_83 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_85 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_86 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_87 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_88 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_89 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_90 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_91 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_92 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_93 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_mux_94 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_96 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_97 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_98 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_99 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_100 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_101 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_102 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_103 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_104 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_105 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_106 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_107 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_108 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_109 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_110 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_111 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_112 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_113 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_114 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_115 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_116 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_117 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_118 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_119 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_120 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_121 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_122 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_not_123 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_124 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_125 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_126 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_127 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_128 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_129 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_130 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_131 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_132 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_133 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_134 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_135 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_136 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_137 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_138 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_139 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_140 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_141 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_142 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_143 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_144 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_145 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_146 = LOW;
bool aux_level6_ram_8x8_0_bit_2_16_node_147 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_2_16_6 = LOW;
// End IC: BIT 2
// IC: BIT 3
bool aux_level6_ram_8x8_0_bit_3_17_dataout = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_6 = LOW;
// IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_4 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_5 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_6 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_8 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_10 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_not_13 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_15 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_17 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_not_23 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_28 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_29 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_not_33 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_39 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_40 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_50 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_51 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_58 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_which_word_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_which_word_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_which_word_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_which_word_7_3 = LOW;
// End IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_3_17_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_13 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_15 = LOW;
// IC: READ
bool aux_level6_ram_8x8_0_bit_3_17_read_16_out = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_mux_8 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_read_16_node_15 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_11 = LOW;
// End IC: READ
bool aux_level6_ram_8x8_0_bit_3_17_mux_17 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_23 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_mux_28 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_33 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_mux_39 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_mux_50 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_58 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_59 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_60 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_mux_61 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_63 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_64 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_65 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_66 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_67 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_68 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_69 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_70 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_71 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_mux_72 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_74 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_75 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_76 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_77 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_78 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_79 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_80 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_81 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_82 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_mux_83 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_85 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_86 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_87 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_88 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_89 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_90 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_91 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_92 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_93 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_mux_94 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_96 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_97 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_98 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_99 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_100 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_101 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_102 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_103 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_104 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_105 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_106 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_107 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_108 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_109 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_110 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_111 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_112 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_113 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_114 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_115 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_116 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_117 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_118 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_119 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_120 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_121 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_122 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_not_123 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_124 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_125 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_126 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_127 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_128 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_129 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_130 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_131 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_132 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_133 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_134 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_135 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_136 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_137 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_138 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_139 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_140 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_141 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_142 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_143 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_144 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_145 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_146 = LOW;
bool aux_level6_ram_8x8_0_bit_3_17_node_147 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_3_17_6 = LOW;
// End IC: BIT 3
// IC: BIT 4
bool aux_level6_ram_8x8_0_bit_4_18_dataout = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_6 = LOW;
// IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_4 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_5 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_6 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_8 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_10 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_not_13 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_15 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_17 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_not_23 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_28 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_29 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_not_33 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_39 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_40 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_50 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_51 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_58 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_which_word_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_which_word_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_which_word_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_which_word_7_3 = LOW;
// End IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_4_18_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_13 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_15 = LOW;
// IC: READ
bool aux_level6_ram_8x8_0_bit_4_18_read_16_out = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_mux_8 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_read_16_node_15 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_11 = LOW;
// End IC: READ
bool aux_level6_ram_8x8_0_bit_4_18_mux_17 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_23 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_mux_28 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_33 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_mux_39 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_mux_50 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_58 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_59 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_60 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_mux_61 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_63 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_64 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_65 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_66 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_67 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_68 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_69 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_70 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_71 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_mux_72 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_74 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_75 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_76 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_77 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_78 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_79 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_80 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_81 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_82 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_mux_83 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_85 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_86 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_87 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_88 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_89 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_90 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_91 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_92 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_93 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_mux_94 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_96 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_97 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_98 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_99 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_100 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_101 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_102 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_103 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_104 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_105 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_106 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_107 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_108 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_109 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_110 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_111 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_112 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_113 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_114 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_115 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_116 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_117 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_118 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_119 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_120 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_121 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_122 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_not_123 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_124 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_125 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_126 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_127 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_128 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_129 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_130 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_131 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_132 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_133 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_134 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_135 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_136 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_137 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_138 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_139 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_140 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_141 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_142 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_143 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_144 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_145 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_146 = LOW;
bool aux_level6_ram_8x8_0_bit_4_18_node_147 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_4_18_6 = LOW;
// End IC: BIT 4
// IC: BIT 5
bool aux_level6_ram_8x8_0_bit_5_19_dataout = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_6 = LOW;
// IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_4 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_5 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_6 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_8 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_10 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_not_13 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_15 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_17 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_not_23 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_28 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_29 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_not_33 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_39 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_40 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_50 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_51 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_58 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_which_word_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_which_word_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_which_word_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_which_word_7_3 = LOW;
// End IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_5_19_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_13 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_15 = LOW;
// IC: READ
bool aux_level6_ram_8x8_0_bit_5_19_read_16_out = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_mux_8 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_read_16_node_15 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_11 = LOW;
// End IC: READ
bool aux_level6_ram_8x8_0_bit_5_19_mux_17 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_23 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_mux_28 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_33 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_mux_39 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_mux_50 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_58 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_59 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_60 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_mux_61 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_63 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_64 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_65 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_66 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_67 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_68 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_69 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_70 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_71 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_mux_72 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_74 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_75 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_76 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_77 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_78 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_79 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_80 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_81 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_82 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_mux_83 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_85 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_86 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_87 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_88 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_89 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_90 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_91 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_92 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_93 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_mux_94 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_96 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_97 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_98 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_99 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_100 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_101 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_102 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_103 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_104 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_105 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_106 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_107 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_108 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_109 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_110 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_111 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_112 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_113 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_114 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_115 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_116 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_117 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_118 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_119 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_120 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_121 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_122 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_not_123 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_124 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_125 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_126 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_127 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_128 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_129 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_130 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_131 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_132 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_133 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_134 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_135 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_136 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_137 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_138 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_139 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_140 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_141 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_142 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_143 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_144 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_145 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_146 = LOW;
bool aux_level6_ram_8x8_0_bit_5_19_node_147 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_5_19_6 = LOW;
// End IC: BIT 5
// IC: BIT 6
bool aux_level6_ram_8x8_0_bit_6_20_dataout = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_6 = LOW;
// IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_4 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_5 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_6 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_8 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_10 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_not_13 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_15 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_17 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_not_23 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_28 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_29 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_not_33 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_39 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_40 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_50 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_51 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_58 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_which_word_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_which_word_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_which_word_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_which_word_7_3 = LOW;
// End IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_6_20_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_13 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_15 = LOW;
// IC: READ
bool aux_level6_ram_8x8_0_bit_6_20_read_16_out = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_mux_8 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_read_16_node_15 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_11 = LOW;
// End IC: READ
bool aux_level6_ram_8x8_0_bit_6_20_mux_17 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_23 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_mux_28 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_33 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_mux_39 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_mux_50 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_58 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_59 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_60 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_mux_61 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_63 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_64 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_65 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_66 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_67 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_68 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_69 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_70 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_71 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_mux_72 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_74 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_75 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_76 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_77 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_78 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_79 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_80 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_81 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_82 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_mux_83 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_85 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_86 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_87 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_88 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_89 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_90 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_91 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_92 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_93 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_mux_94 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_96 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_97 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_98 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_99 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_100 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_101 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_102 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_103 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_104 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_105 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_106 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_107 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_108 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_109 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_110 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_111 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_112 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_113 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_114 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_115 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_116 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_117 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_118 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_119 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_120 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_121 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_122 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_not_123 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_124 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_125 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_126 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_127 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_128 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_129 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_130 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_131 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_132 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_133 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_134 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_135 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_136 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_137 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_138 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_139 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_140 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_141 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_142 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_143 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_144 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_145 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_146 = LOW;
bool aux_level6_ram_8x8_0_bit_6_20_node_147 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_6_20_6 = LOW;
// End IC: BIT 6
// IC: BIT 7
bool aux_level6_ram_8x8_0_bit_7_21_dataout = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_6 = LOW;
// IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_out0 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_out1_1 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_out2_2 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_out3_3 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_out4_4 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_out5_5 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_out6_6 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_out7_7 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_4 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_5 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_6 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_7 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_8 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_9 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_10 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_11 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_not_13 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_15 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_16 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_17 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_18 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_not_23 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_28 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_29 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_not_33 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_39 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_40 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_50 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_51 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_58 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_which_word_7_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_which_word_7_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_which_word_7_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_which_word_7_3 = LOW;
// End IC: WHICH WORD
bool aux_level6_ram_8x8_0_bit_7_21_node_8 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_13 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_15 = LOW;
// IC: READ
bool aux_level6_ram_8x8_0_bit_7_21_read_16_out = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_0 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_1 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_2 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_3 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_4 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_5 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_6 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_7 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_mux_8 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_9 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_10 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_11 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_12 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_and_13 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_14 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_read_16_node_15 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_6 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_7 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_8 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_9 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_10 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_11 = LOW;
// End IC: READ
bool aux_level6_ram_8x8_0_bit_7_21_mux_17 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_19 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_20 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_21 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_22 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_23 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_24 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_25 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_26 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_27 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_mux_28 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_30 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_31 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_32 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_33 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_34 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_35 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_36 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_37 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_38 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_mux_39 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_41 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_42 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_43 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_44 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_45 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_46 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_47 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_48 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_49 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_mux_50 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_52 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_53 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_54 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_55 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_56 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_57 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_58 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_59 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_60 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_mux_61 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_63 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_64 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_65 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_66 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_67 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_68 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_69 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_70 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_71 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_mux_72 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_74 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_75 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_76 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_77 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_78 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_79 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_80 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_81 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_82 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_mux_83 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_85 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_86 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_87 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_88 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_89 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_90 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_91 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_92 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_93 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_mux_94 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q_next = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_1_q = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_1_q_next = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q_inclk = HIGH;
bool aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q_last = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_96 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_97 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_98 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_99 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_100 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_101 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_102 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_103 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_104 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_105 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_106 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_107 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_108 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_109 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_110 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_111 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_112 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_113 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_114 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_115 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_116 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_117 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_118 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_119 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_120 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_121 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_122 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_not_123 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_124 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_125 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_126 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_127 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_128 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_129 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_130 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_131 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_132 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_133 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_134 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_135 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_136 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_137 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_138 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_139 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_140 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_141 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_142 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_143 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_144 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_145 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_146 = LOW;
bool aux_level6_ram_8x8_0_bit_7_21_node_147 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_0 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_1 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_2 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_3 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_4 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_5 = LOW;
bool aux_ic_input_level6_ram_8x8_0_bit_7_21_6 = LOW;
// End IC: BIT 7
bool aux_level6_ram_8x8_0_node_22 = LOW;
bool aux_level6_ram_8x8_0_node_23 = LOW;
bool aux_level6_ram_8x8_0_node_24 = LOW;
bool aux_level6_ram_8x8_0_node_25 = LOW;
bool aux_level6_ram_8x8_0_node_26 = LOW;
bool aux_level6_ram_8x8_0_node_27 = LOW;
bool aux_level6_ram_8x8_0_node_28 = LOW;
bool aux_level6_ram_8x8_0_node_29 = LOW;
bool aux_level6_ram_8x8_0_node_30 = LOW;
bool aux_level6_ram_8x8_0_node_31 = LOW;
bool aux_level6_ram_8x8_0_node_32 = LOW;
bool aux_level6_ram_8x8_0_node_33 = LOW;
bool aux_level6_ram_8x8_0_node_34 = LOW;
bool aux_level6_ram_8x8_0_node_35 = LOW;
bool aux_level6_ram_8x8_0_node_36 = LOW;
bool aux_level6_ram_8x8_0_node_37 = LOW;
bool aux_level6_ram_8x8_0_node_38 = LOW;
bool aux_level6_ram_8x8_0_node_39 = LOW;
bool aux_level6_ram_8x8_0_node_40 = LOW;
bool aux_level6_ram_8x8_0_node_41 = LOW;
bool aux_level6_ram_8x8_0_node_42 = LOW;
bool aux_level6_ram_8x8_0_node_43 = LOW;
bool aux_level6_ram_8x8_0_node_44 = LOW;
bool aux_level6_ram_8x8_0_node_45 = LOW;
bool aux_level6_ram_8x8_0_node_46 = LOW;
bool aux_level6_ram_8x8_0_node_47 = LOW;
bool aux_level6_ram_8x8_0_node_48 = LOW;
bool aux_level6_ram_8x8_0_node_49 = LOW;
bool aux_level6_ram_8x8_0_node_50 = LOW;
bool aux_level6_ram_8x8_0_node_51 = LOW;
bool aux_level6_ram_8x8_0_node_52 = LOW;
bool aux_level6_ram_8x8_0_node_53 = LOW;
bool aux_level6_ram_8x8_0_node_54 = LOW;
bool aux_level6_ram_8x8_0_node_55 = LOW;
bool aux_level6_ram_8x8_0_node_56 = LOW;
bool aux_level6_ram_8x8_0_node_57 = LOW;
bool aux_level6_ram_8x8_0_node_58 = LOW;
bool aux_level6_ram_8x8_0_node_59 = LOW;
bool aux_level6_ram_8x8_0_node_60 = LOW;
bool aux_level6_ram_8x8_0_node_61 = LOW;
bool aux_level6_ram_8x8_0_node_62 = LOW;
bool aux_level6_ram_8x8_0_node_63 = LOW;
bool aux_level6_ram_8x8_0_node_64 = LOW;
bool aux_level6_ram_8x8_0_node_65 = LOW;
bool aux_level6_ram_8x8_0_node_66 = LOW;
bool aux_level6_ram_8x8_0_node_67 = LOW;
bool aux_level6_ram_8x8_0_node_68 = LOW;
bool aux_level6_ram_8x8_0_node_69 = LOW;
bool aux_level6_ram_8x8_0_node_70 = LOW;
bool aux_level6_ram_8x8_0_node_71 = LOW;
bool aux_level6_ram_8x8_0_node_72 = LOW;
bool aux_level6_ram_8x8_0_node_73 = LOW;
bool aux_level6_ram_8x8_0_node_74 = LOW;
bool aux_level6_ram_8x8_0_node_75 = LOW;
bool aux_level6_ram_8x8_0_node_76 = LOW;
bool aux_level6_ram_8x8_0_node_77 = LOW;
bool aux_level6_ram_8x8_0_node_78 = LOW;
bool aux_level6_ram_8x8_0_node_79 = LOW;
bool aux_level6_ram_8x8_0_node_80 = LOW;
bool aux_level6_ram_8x8_0_node_81 = LOW;
bool aux_level6_ram_8x8_0_node_82 = LOW;
bool aux_level6_ram_8x8_0_node_83 = LOW;
bool aux_level6_ram_8x8_0_node_84 = LOW;
bool aux_level6_ram_8x8_0_node_85 = LOW;
bool aux_level6_ram_8x8_0_node_86 = LOW;
bool aux_level6_ram_8x8_0_node_87 = LOW;
bool aux_level6_ram_8x8_0_node_88 = LOW;
bool aux_level6_ram_8x8_0_node_89 = LOW;
bool aux_level6_ram_8x8_0_node_90 = LOW;
bool aux_level6_ram_8x8_0_node_91 = LOW;
bool aux_level6_ram_8x8_0_node_92 = LOW;
bool aux_level6_ram_8x8_0_node_93 = LOW;
bool aux_level6_ram_8x8_0_node_94 = LOW;
bool aux_level6_ram_8x8_0_node_95 = LOW;
bool aux_level6_ram_8x8_0_node_96 = LOW;
bool aux_level6_ram_8x8_0_node_97 = LOW;
bool aux_level6_ram_8x8_0_node_98 = LOW;
bool aux_level6_ram_8x8_0_node_99 = LOW;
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
    aux_level6_ram_8x8_0_node_0 = aux_ic_input_level6_ram_8x8_0_0;
    aux_level6_ram_8x8_0_node_1 = aux_ic_input_level6_ram_8x8_0_1;
    aux_level6_ram_8x8_0_node_2 = aux_ic_input_level6_ram_8x8_0_2;
    aux_level6_ram_8x8_0_node_11 = aux_ic_input_level6_ram_8x8_0_11;
    aux_level6_ram_8x8_0_node_12 = aux_ic_input_level6_ram_8x8_0_12;
    aux_level6_ram_8x8_0_node_13 = aux_ic_input_level6_ram_8x8_0_13;
    aux_level6_ram_8x8_0_node_3 = aux_ic_input_level6_ram_8x8_0_3;
    aux_level6_ram_8x8_0_node_4 = aux_ic_input_level6_ram_8x8_0_4;
    aux_level6_ram_8x8_0_node_5 = aux_ic_input_level6_ram_8x8_0_5;
    aux_level6_ram_8x8_0_node_6 = aux_ic_input_level6_ram_8x8_0_6;
    aux_level6_ram_8x8_0_node_7 = aux_ic_input_level6_ram_8x8_0_7;
    aux_level6_ram_8x8_0_node_8 = aux_ic_input_level6_ram_8x8_0_8;
    aux_level6_ram_8x8_0_node_9 = aux_ic_input_level6_ram_8x8_0_9;
    aux_level6_ram_8x8_0_node_10 = aux_ic_input_level6_ram_8x8_0_10;
    aux_level6_ram_8x8_0_node_22 = aux_level6_ram_8x8_0_node_0;
    aux_level6_ram_8x8_0_node_31 = aux_level6_ram_8x8_0_node_1;
    aux_level6_ram_8x8_0_node_40 = aux_level6_ram_8x8_0_node_2;
    aux_level6_ram_8x8_0_node_65 = aux_level6_ram_8x8_0_node_11;
    aux_level6_ram_8x8_0_node_74 = aux_level6_ram_8x8_0_node_12;
    aux_level6_ram_8x8_0_node_83 = aux_level6_ram_8x8_0_node_13;
    aux_level6_ram_8x8_0_node_23 = aux_level6_ram_8x8_0_node_22;
    aux_level6_ram_8x8_0_node_32 = aux_level6_ram_8x8_0_node_31;
    aux_level6_ram_8x8_0_node_41 = aux_level6_ram_8x8_0_node_40;
    aux_level6_ram_8x8_0_node_66 = aux_level6_ram_8x8_0_node_65;
    aux_level6_ram_8x8_0_node_75 = aux_level6_ram_8x8_0_node_74;
    aux_level6_ram_8x8_0_node_84 = aux_level6_ram_8x8_0_node_83;
    aux_level6_ram_8x8_0_node_24 = aux_level6_ram_8x8_0_node_23;
    aux_level6_ram_8x8_0_node_33 = aux_level6_ram_8x8_0_node_32;
    aux_level6_ram_8x8_0_node_42 = aux_level6_ram_8x8_0_node_41;
    aux_level6_ram_8x8_0_node_67 = aux_level6_ram_8x8_0_node_66;
    aux_level6_ram_8x8_0_node_76 = aux_level6_ram_8x8_0_node_75;
    aux_level6_ram_8x8_0_node_85 = aux_level6_ram_8x8_0_node_84;
    aux_level6_ram_8x8_0_node_25 = aux_level6_ram_8x8_0_node_24;
    aux_level6_ram_8x8_0_node_34 = aux_level6_ram_8x8_0_node_33;
    aux_level6_ram_8x8_0_node_43 = aux_level6_ram_8x8_0_node_42;
    aux_level6_ram_8x8_0_node_68 = aux_level6_ram_8x8_0_node_67;
    aux_level6_ram_8x8_0_node_77 = aux_level6_ram_8x8_0_node_76;
    aux_level6_ram_8x8_0_node_86 = aux_level6_ram_8x8_0_node_85;
    aux_level6_ram_8x8_0_node_26 = aux_level6_ram_8x8_0_node_25;
    aux_level6_ram_8x8_0_node_35 = aux_level6_ram_8x8_0_node_34;
    aux_level6_ram_8x8_0_node_44 = aux_level6_ram_8x8_0_node_43;
    aux_level6_ram_8x8_0_node_69 = aux_level6_ram_8x8_0_node_68;
    aux_level6_ram_8x8_0_node_78 = aux_level6_ram_8x8_0_node_77;
    aux_level6_ram_8x8_0_node_87 = aux_level6_ram_8x8_0_node_86;
    aux_level6_ram_8x8_0_node_27 = aux_level6_ram_8x8_0_node_26;
    aux_level6_ram_8x8_0_node_36 = aux_level6_ram_8x8_0_node_35;
    aux_level6_ram_8x8_0_node_45 = aux_level6_ram_8x8_0_node_44;
    aux_level6_ram_8x8_0_node_70 = aux_level6_ram_8x8_0_node_69;
    aux_level6_ram_8x8_0_node_79 = aux_level6_ram_8x8_0_node_78;
    aux_level6_ram_8x8_0_node_88 = aux_level6_ram_8x8_0_node_87;
    aux_level6_ram_8x8_0_node_28 = aux_level6_ram_8x8_0_node_27;
    aux_level6_ram_8x8_0_node_37 = aux_level6_ram_8x8_0_node_36;
    aux_level6_ram_8x8_0_node_46 = aux_level6_ram_8x8_0_node_45;
    aux_level6_ram_8x8_0_node_71 = aux_level6_ram_8x8_0_node_70;
    aux_level6_ram_8x8_0_node_80 = aux_level6_ram_8x8_0_node_79;
    aux_level6_ram_8x8_0_node_89 = aux_level6_ram_8x8_0_node_88;
    aux_level6_ram_8x8_0_node_29 = aux_level6_ram_8x8_0_node_28;
    aux_level6_ram_8x8_0_node_38 = aux_level6_ram_8x8_0_node_37;
    aux_level6_ram_8x8_0_node_47 = aux_level6_ram_8x8_0_node_46;
    aux_level6_ram_8x8_0_node_49 = aux_level6_ram_8x8_0_node_3;
    aux_level6_ram_8x8_0_node_51 = aux_level6_ram_8x8_0_node_4;
    aux_level6_ram_8x8_0_node_53 = aux_level6_ram_8x8_0_node_5;
    aux_level6_ram_8x8_0_node_55 = aux_level6_ram_8x8_0_node_6;
    aux_level6_ram_8x8_0_node_57 = aux_level6_ram_8x8_0_node_7;
    aux_level6_ram_8x8_0_node_59 = aux_level6_ram_8x8_0_node_8;
    aux_level6_ram_8x8_0_node_61 = aux_level6_ram_8x8_0_node_9;
    aux_level6_ram_8x8_0_node_63 = aux_level6_ram_8x8_0_node_10;
    aux_level6_ram_8x8_0_node_72 = aux_level6_ram_8x8_0_node_71;
    aux_level6_ram_8x8_0_node_81 = aux_level6_ram_8x8_0_node_80;
    aux_level6_ram_8x8_0_node_90 = aux_level6_ram_8x8_0_node_89;
    aux_level6_ram_8x8_0_node_30 = aux_level6_ram_8x8_0_node_29;
    aux_level6_ram_8x8_0_node_39 = aux_level6_ram_8x8_0_node_38;
    aux_level6_ram_8x8_0_node_48 = aux_level6_ram_8x8_0_node_47;
    aux_level6_ram_8x8_0_node_50 = aux_level6_ram_8x8_0_node_49;
    aux_level6_ram_8x8_0_node_52 = aux_level6_ram_8x8_0_node_51;
    aux_level6_ram_8x8_0_node_54 = aux_level6_ram_8x8_0_node_53;
    aux_level6_ram_8x8_0_node_56 = aux_level6_ram_8x8_0_node_55;
    aux_level6_ram_8x8_0_node_58 = aux_level6_ram_8x8_0_node_57;
    aux_level6_ram_8x8_0_node_60 = aux_level6_ram_8x8_0_node_59;
    aux_level6_ram_8x8_0_node_62 = aux_level6_ram_8x8_0_node_61;
    aux_level6_ram_8x8_0_node_64 = aux_level6_ram_8x8_0_node_63;
    aux_level6_ram_8x8_0_node_73 = aux_level6_ram_8x8_0_node_72;
    aux_level6_ram_8x8_0_node_82 = aux_level6_ram_8x8_0_node_81;
    aux_level6_ram_8x8_0_node_91 = aux_level6_ram_8x8_0_node_90;
    // IC: BIT 0
    aux_ic_input_level6_ram_8x8_0_bit_0_14_0 = aux_level6_ram_8x8_0_node_30;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_1 = aux_level6_ram_8x8_0_node_39;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_2 = aux_level6_ram_8x8_0_node_48;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_3 = aux_level6_ram_8x8_0_node_50;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_4 = aux_level6_ram_8x8_0_node_73;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_5 = aux_level6_ram_8x8_0_node_82;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_6 = aux_level6_ram_8x8_0_node_91;
    aux_level6_ram_8x8_0_bit_0_14_node_6 = aux_ic_input_level6_ram_8x8_0_bit_0_14_6;
    aux_level6_ram_8x8_0_bit_0_14_node_3 = aux_ic_input_level6_ram_8x8_0_bit_0_14_3;
    aux_level6_ram_8x8_0_bit_0_14_node_5 = aux_ic_input_level6_ram_8x8_0_bit_0_14_5;
    aux_level6_ram_8x8_0_bit_0_14_node_0 = aux_ic_input_level6_ram_8x8_0_bit_0_14_0;
    aux_level6_ram_8x8_0_bit_0_14_node_1 = aux_ic_input_level6_ram_8x8_0_bit_0_14_1;
    aux_level6_ram_8x8_0_bit_0_14_node_2 = aux_ic_input_level6_ram_8x8_0_bit_0_14_2;
    aux_level6_ram_8x8_0_bit_0_14_node_4 = aux_ic_input_level6_ram_8x8_0_bit_0_14_4;
    aux_level6_ram_8x8_0_bit_0_14_not_123 = !aux_level6_ram_8x8_0_bit_0_14_node_6;
    aux_level6_ram_8x8_0_bit_0_14_node_105 = aux_level6_ram_8x8_0_bit_0_14_node_3;
    aux_level6_ram_8x8_0_bit_0_14_node_124 = aux_level6_ram_8x8_0_bit_0_14_not_123;
    aux_level6_ram_8x8_0_bit_0_14_node_106 = aux_level6_ram_8x8_0_bit_0_14_node_105;
    aux_level6_ram_8x8_0_bit_0_14_node_114 = aux_level6_ram_8x8_0_bit_0_14_node_5;
    aux_level6_ram_8x8_0_bit_0_14_node_125 = aux_level6_ram_8x8_0_bit_0_14_node_124;
    aux_level6_ram_8x8_0_bit_0_14_node_107 = aux_level6_ram_8x8_0_bit_0_14_node_106;
    aux_level6_ram_8x8_0_bit_0_14_node_115 = aux_level6_ram_8x8_0_bit_0_14_node_114;
    aux_level6_ram_8x8_0_bit_0_14_node_127 = aux_level6_ram_8x8_0_bit_0_14_node_125;
    aux_level6_ram_8x8_0_bit_0_14_node_8 = aux_level6_ram_8x8_0_bit_0_14_node_0;
    aux_level6_ram_8x8_0_bit_0_14_node_10 = aux_level6_ram_8x8_0_bit_0_14_node_1;
    aux_level6_ram_8x8_0_bit_0_14_node_12 = aux_level6_ram_8x8_0_bit_0_14_node_2;
    aux_level6_ram_8x8_0_bit_0_14_node_14 = aux_level6_ram_8x8_0_bit_0_14_node_4;
    aux_level6_ram_8x8_0_bit_0_14_node_108 = aux_level6_ram_8x8_0_bit_0_14_node_107;
    aux_level6_ram_8x8_0_bit_0_14_node_116 = aux_level6_ram_8x8_0_bit_0_14_node_115;
    aux_level6_ram_8x8_0_bit_0_14_node_129 = aux_level6_ram_8x8_0_bit_0_14_node_127;
    aux_level6_ram_8x8_0_bit_0_14_node_9 = aux_level6_ram_8x8_0_bit_0_14_node_8;
    aux_level6_ram_8x8_0_bit_0_14_node_11 = aux_level6_ram_8x8_0_bit_0_14_node_10;
    aux_level6_ram_8x8_0_bit_0_14_node_13 = aux_level6_ram_8x8_0_bit_0_14_node_12;
    aux_level6_ram_8x8_0_bit_0_14_node_15 = aux_level6_ram_8x8_0_bit_0_14_node_14;
    aux_level6_ram_8x8_0_bit_0_14_node_109 = aux_level6_ram_8x8_0_bit_0_14_node_108;
    aux_level6_ram_8x8_0_bit_0_14_node_117 = aux_level6_ram_8x8_0_bit_0_14_node_116;
    aux_level6_ram_8x8_0_bit_0_14_node_131 = aux_level6_ram_8x8_0_bit_0_14_node_129;
    // IC: WHICH WORD
    aux_ic_input_level6_ram_8x8_0_bit_0_14_which_word_7_0 = aux_level6_ram_8x8_0_bit_0_14_node_9;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_which_word_7_1 = aux_level6_ram_8x8_0_bit_0_14_node_11;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_which_word_7_2 = aux_level6_ram_8x8_0_bit_0_14_node_13;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_which_word_7_3 = aux_level6_ram_8x8_0_bit_0_14_node_15;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_3 = aux_ic_input_level6_ram_8x8_0_bit_0_14_which_word_7_3;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit_0_14_which_word_7_0;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit_0_14_which_word_7_1;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit_0_14_which_word_7_2;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_42 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_3;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_43 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_42;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_44 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_12 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_0;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_22 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_1;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_32 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_2;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_45 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_not_13 = !aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_not_23 = !aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_not_33 = !aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_46 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_14 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_not_13;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_18 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_24 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_not_23;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_28 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_34 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_not_33;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_38 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_47 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_15 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_14;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_19 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_18;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_25 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_24;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_29 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_28;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_35 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_34;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_39 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_38;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_48 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_16 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_15;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_20 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_19;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_26 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_25;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_30 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_29;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_36 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_35;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_40 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_39;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_49 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_17 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_16;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_21 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_20;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_27 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_26;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_31 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_30;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_37 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_36;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_41 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_40;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_50 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_4 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_14 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_24 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_34 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_5 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_18 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_25 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_35 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_6 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_15 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_28 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_36 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_7 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_19 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_29 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_37 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_8 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_16 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_26 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_38 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_9 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_20 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_27 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_39 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_10 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_17 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_30 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_40 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_11 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_21 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_31 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_41 && aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_50;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_51 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_4;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_52 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_5;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_53 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_6;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_54 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_7;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_55 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_8;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_56 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_9;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_57 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_10;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_58 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_and_11;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_out0 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_51;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_out1_1 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_52;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_out2_2 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_53;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_out3_3 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_54;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_out4_4 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_55;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_out5_5 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_56;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_out6_6 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_57;
    aux_level6_ram_8x8_0_bit_0_14_which_word_7_out7_7 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_node_58;
    // End IC: WHICH WORD
    aux_level6_ram_8x8_0_bit_0_14_node_110 = aux_level6_ram_8x8_0_bit_0_14_node_109;
    aux_level6_ram_8x8_0_bit_0_14_node_118 = aux_level6_ram_8x8_0_bit_0_14_node_117;
    aux_level6_ram_8x8_0_bit_0_14_node_133 = aux_level6_ram_8x8_0_bit_0_14_node_131;
    aux_level6_ram_8x8_0_bit_0_14_node_19 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_out0;
    aux_level6_ram_8x8_0_bit_0_14_node_30 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_out1_1;
    aux_level6_ram_8x8_0_bit_0_14_node_41 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_out2_2;
    aux_level6_ram_8x8_0_bit_0_14_node_52 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_out3_3;
    aux_level6_ram_8x8_0_bit_0_14_node_63 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_out4_4;
    aux_level6_ram_8x8_0_bit_0_14_node_74 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_out5_5;
    aux_level6_ram_8x8_0_bit_0_14_node_85 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_out6_6;
    aux_level6_ram_8x8_0_bit_0_14_node_96 = aux_level6_ram_8x8_0_bit_0_14_which_word_7_out7_7;
    aux_level6_ram_8x8_0_bit_0_14_node_111 = aux_level6_ram_8x8_0_bit_0_14_node_110;
    aux_level6_ram_8x8_0_bit_0_14_node_119 = aux_level6_ram_8x8_0_bit_0_14_node_118;
    aux_level6_ram_8x8_0_bit_0_14_node_135 = aux_level6_ram_8x8_0_bit_0_14_node_133;
    aux_level6_ram_8x8_0_bit_0_14_node_20 = aux_level6_ram_8x8_0_bit_0_14_node_19;
    aux_level6_ram_8x8_0_bit_0_14_node_31 = aux_level6_ram_8x8_0_bit_0_14_node_30;
    aux_level6_ram_8x8_0_bit_0_14_node_42 = aux_level6_ram_8x8_0_bit_0_14_node_41;
    aux_level6_ram_8x8_0_bit_0_14_node_53 = aux_level6_ram_8x8_0_bit_0_14_node_52;
    aux_level6_ram_8x8_0_bit_0_14_node_64 = aux_level6_ram_8x8_0_bit_0_14_node_63;
    aux_level6_ram_8x8_0_bit_0_14_node_75 = aux_level6_ram_8x8_0_bit_0_14_node_74;
    aux_level6_ram_8x8_0_bit_0_14_node_86 = aux_level6_ram_8x8_0_bit_0_14_node_85;
    aux_level6_ram_8x8_0_bit_0_14_node_97 = aux_level6_ram_8x8_0_bit_0_14_node_96;
    aux_level6_ram_8x8_0_bit_0_14_node_112 = aux_level6_ram_8x8_0_bit_0_14_node_111;
    aux_level6_ram_8x8_0_bit_0_14_node_120 = aux_level6_ram_8x8_0_bit_0_14_node_119;
    aux_level6_ram_8x8_0_bit_0_14_node_137 = aux_level6_ram_8x8_0_bit_0_14_node_135;
    aux_level6_ram_8x8_0_bit_0_14_node_21 = aux_level6_ram_8x8_0_bit_0_14_node_20;
    aux_level6_ram_8x8_0_bit_0_14_node_32 = aux_level6_ram_8x8_0_bit_0_14_node_31;
    aux_level6_ram_8x8_0_bit_0_14_node_43 = aux_level6_ram_8x8_0_bit_0_14_node_42;
    aux_level6_ram_8x8_0_bit_0_14_node_54 = aux_level6_ram_8x8_0_bit_0_14_node_53;
    aux_level6_ram_8x8_0_bit_0_14_node_65 = aux_level6_ram_8x8_0_bit_0_14_node_64;
    aux_level6_ram_8x8_0_bit_0_14_node_76 = aux_level6_ram_8x8_0_bit_0_14_node_75;
    aux_level6_ram_8x8_0_bit_0_14_node_87 = aux_level6_ram_8x8_0_bit_0_14_node_86;
    aux_level6_ram_8x8_0_bit_0_14_node_98 = aux_level6_ram_8x8_0_bit_0_14_node_97;
    aux_level6_ram_8x8_0_bit_0_14_node_113 = aux_level6_ram_8x8_0_bit_0_14_node_112;
    aux_level6_ram_8x8_0_bit_0_14_node_121 = aux_level6_ram_8x8_0_bit_0_14_node_120;
    aux_level6_ram_8x8_0_bit_0_14_node_139 = aux_level6_ram_8x8_0_bit_0_14_node_137;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_0_14_node_21) == 0) {
        aux_level6_ram_8x8_0_bit_0_14_mux_17 = aux_level6_ram_8x8_0_bit_0_14_node_25;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_node_21) == 1) {
        aux_level6_ram_8x8_0_bit_0_14_mux_17 = aux_level6_ram_8x8_0_bit_0_14_node_113;
    } else {
        aux_level6_ram_8x8_0_bit_0_14_mux_17 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_0_14_node_32) == 0) {
        aux_level6_ram_8x8_0_bit_0_14_mux_28 = aux_level6_ram_8x8_0_bit_0_14_node_36;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_node_32) == 1) {
        aux_level6_ram_8x8_0_bit_0_14_mux_28 = aux_level6_ram_8x8_0_bit_0_14_node_112;
    } else {
        aux_level6_ram_8x8_0_bit_0_14_mux_28 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_0_14_node_43) == 0) {
        aux_level6_ram_8x8_0_bit_0_14_mux_39 = aux_level6_ram_8x8_0_bit_0_14_node_47;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_node_43) == 1) {
        aux_level6_ram_8x8_0_bit_0_14_mux_39 = aux_level6_ram_8x8_0_bit_0_14_node_111;
    } else {
        aux_level6_ram_8x8_0_bit_0_14_mux_39 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_0_14_node_54) == 0) {
        aux_level6_ram_8x8_0_bit_0_14_mux_50 = aux_level6_ram_8x8_0_bit_0_14_node_58;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_node_54) == 1) {
        aux_level6_ram_8x8_0_bit_0_14_mux_50 = aux_level6_ram_8x8_0_bit_0_14_node_110;
    } else {
        aux_level6_ram_8x8_0_bit_0_14_mux_50 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_0_14_node_65) == 0) {
        aux_level6_ram_8x8_0_bit_0_14_mux_61 = aux_level6_ram_8x8_0_bit_0_14_node_69;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_node_65) == 1) {
        aux_level6_ram_8x8_0_bit_0_14_mux_61 = aux_level6_ram_8x8_0_bit_0_14_node_109;
    } else {
        aux_level6_ram_8x8_0_bit_0_14_mux_61 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_0_14_node_76) == 0) {
        aux_level6_ram_8x8_0_bit_0_14_mux_72 = aux_level6_ram_8x8_0_bit_0_14_node_80;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_node_76) == 1) {
        aux_level6_ram_8x8_0_bit_0_14_mux_72 = aux_level6_ram_8x8_0_bit_0_14_node_108;
    } else {
        aux_level6_ram_8x8_0_bit_0_14_mux_72 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_0_14_node_87) == 0) {
        aux_level6_ram_8x8_0_bit_0_14_mux_83 = aux_level6_ram_8x8_0_bit_0_14_node_91;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_node_87) == 1) {
        aux_level6_ram_8x8_0_bit_0_14_mux_83 = aux_level6_ram_8x8_0_bit_0_14_node_107;
    } else {
        aux_level6_ram_8x8_0_bit_0_14_mux_83 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_0_14_node_98) == 0) {
        aux_level6_ram_8x8_0_bit_0_14_mux_94 = aux_level6_ram_8x8_0_bit_0_14_node_102;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_node_98) == 1) {
        aux_level6_ram_8x8_0_bit_0_14_mux_94 = aux_level6_ram_8x8_0_bit_0_14_node_106;
    } else {
        aux_level6_ram_8x8_0_bit_0_14_mux_94 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_0_14_node_122 = aux_level6_ram_8x8_0_bit_0_14_node_121;
    aux_level6_ram_8x8_0_bit_0_14_node_126 = aux_level6_ram_8x8_0_bit_0_14_node_125;
    aux_level6_ram_8x8_0_bit_0_14_node_128 = aux_level6_ram_8x8_0_bit_0_14_node_127;
    aux_level6_ram_8x8_0_bit_0_14_node_130 = aux_level6_ram_8x8_0_bit_0_14_node_129;
    aux_level6_ram_8x8_0_bit_0_14_node_132 = aux_level6_ram_8x8_0_bit_0_14_node_131;
    aux_level6_ram_8x8_0_bit_0_14_node_134 = aux_level6_ram_8x8_0_bit_0_14_node_133;
    aux_level6_ram_8x8_0_bit_0_14_node_136 = aux_level6_ram_8x8_0_bit_0_14_node_135;
    aux_level6_ram_8x8_0_bit_0_14_node_138 = aux_level6_ram_8x8_0_bit_0_14_node_137;
    aux_level6_ram_8x8_0_bit_0_14_node_140 = aux_level6_ram_8x8_0_bit_0_14_node_139;
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit_0_14_node_122 && !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_0_14_node_140) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_node_140; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_1_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_1_q;
    if (aux_level6_ram_8x8_0_bit_0_14_node_121 && !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q_last;
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_0_14_node_138) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_node_138; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_1_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_1_q;
    if (aux_level6_ram_8x8_0_bit_0_14_node_120 && !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q_last;
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_0_14_node_136) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_node_136; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_1_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_1_q;
    if (aux_level6_ram_8x8_0_bit_0_14_node_119 && !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q_last;
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_0_14_node_134) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_node_134; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_1_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_1_q;
    if (aux_level6_ram_8x8_0_bit_0_14_node_118 && !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q_last;
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_0_14_node_132) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_node_132; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_1_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_1_q;
    if (aux_level6_ram_8x8_0_bit_0_14_node_117 && !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q_last;
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_0_14_node_130) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_node_130; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_1_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_1_q;
    if (aux_level6_ram_8x8_0_bit_0_14_node_116 && !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q_last;
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_0_14_node_128) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_node_128; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_1_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_1_q;
    if (aux_level6_ram_8x8_0_bit_0_14_node_115 && !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q_last;
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_0_14_node_126) { 
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_0_14_node_126; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_ram_8x8_0_bit_0_14_node_22 = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_0_14_node_33 = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_0_14_node_44 = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_0_14_node_55 = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_0_14_node_66 = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_0_14_node_77 = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_0_14_node_88 = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_0_14_node_99 = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_0_14_node_26 = aux_level6_ram_8x8_0_bit_0_14_node_22;
    aux_level6_ram_8x8_0_bit_0_14_node_37 = aux_level6_ram_8x8_0_bit_0_14_node_33;
    aux_level6_ram_8x8_0_bit_0_14_node_48 = aux_level6_ram_8x8_0_bit_0_14_node_44;
    aux_level6_ram_8x8_0_bit_0_14_node_59 = aux_level6_ram_8x8_0_bit_0_14_node_55;
    aux_level6_ram_8x8_0_bit_0_14_node_70 = aux_level6_ram_8x8_0_bit_0_14_node_66;
    aux_level6_ram_8x8_0_bit_0_14_node_81 = aux_level6_ram_8x8_0_bit_0_14_node_77;
    aux_level6_ram_8x8_0_bit_0_14_node_92 = aux_level6_ram_8x8_0_bit_0_14_node_88;
    aux_level6_ram_8x8_0_bit_0_14_node_103 = aux_level6_ram_8x8_0_bit_0_14_node_99;
    aux_level6_ram_8x8_0_bit_0_14_node_141 = aux_level6_ram_8x8_0_bit_0_14_node_8;
    aux_level6_ram_8x8_0_bit_0_14_node_143 = aux_level6_ram_8x8_0_bit_0_14_node_10;
    aux_level6_ram_8x8_0_bit_0_14_node_145 = aux_level6_ram_8x8_0_bit_0_14_node_12;
    aux_level6_ram_8x8_0_bit_0_14_node_23 = aux_level6_ram_8x8_0_bit_0_14_node_22;
    aux_level6_ram_8x8_0_bit_0_14_node_27 = aux_level6_ram_8x8_0_bit_0_14_node_26;
    aux_level6_ram_8x8_0_bit_0_14_node_34 = aux_level6_ram_8x8_0_bit_0_14_node_33;
    aux_level6_ram_8x8_0_bit_0_14_node_38 = aux_level6_ram_8x8_0_bit_0_14_node_37;
    aux_level6_ram_8x8_0_bit_0_14_node_45 = aux_level6_ram_8x8_0_bit_0_14_node_44;
    aux_level6_ram_8x8_0_bit_0_14_node_49 = aux_level6_ram_8x8_0_bit_0_14_node_48;
    aux_level6_ram_8x8_0_bit_0_14_node_56 = aux_level6_ram_8x8_0_bit_0_14_node_55;
    aux_level6_ram_8x8_0_bit_0_14_node_60 = aux_level6_ram_8x8_0_bit_0_14_node_59;
    aux_level6_ram_8x8_0_bit_0_14_node_67 = aux_level6_ram_8x8_0_bit_0_14_node_66;
    aux_level6_ram_8x8_0_bit_0_14_node_71 = aux_level6_ram_8x8_0_bit_0_14_node_70;
    aux_level6_ram_8x8_0_bit_0_14_node_78 = aux_level6_ram_8x8_0_bit_0_14_node_77;
    aux_level6_ram_8x8_0_bit_0_14_node_82 = aux_level6_ram_8x8_0_bit_0_14_node_81;
    aux_level6_ram_8x8_0_bit_0_14_node_89 = aux_level6_ram_8x8_0_bit_0_14_node_88;
    aux_level6_ram_8x8_0_bit_0_14_node_93 = aux_level6_ram_8x8_0_bit_0_14_node_92;
    aux_level6_ram_8x8_0_bit_0_14_node_100 = aux_level6_ram_8x8_0_bit_0_14_node_99;
    aux_level6_ram_8x8_0_bit_0_14_node_104 = aux_level6_ram_8x8_0_bit_0_14_node_103;
    aux_level6_ram_8x8_0_bit_0_14_node_142 = aux_level6_ram_8x8_0_bit_0_14_node_141;
    aux_level6_ram_8x8_0_bit_0_14_node_144 = aux_level6_ram_8x8_0_bit_0_14_node_143;
    aux_level6_ram_8x8_0_bit_0_14_node_146 = aux_level6_ram_8x8_0_bit_0_14_node_145;
    // IC: READ
    aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_0 = aux_level6_ram_8x8_0_bit_0_14_node_27;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_1 = aux_level6_ram_8x8_0_bit_0_14_node_38;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_2 = aux_level6_ram_8x8_0_bit_0_14_node_49;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_3 = aux_level6_ram_8x8_0_bit_0_14_node_60;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_4 = aux_level6_ram_8x8_0_bit_0_14_node_71;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_5 = aux_level6_ram_8x8_0_bit_0_14_node_82;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_6 = aux_level6_ram_8x8_0_bit_0_14_node_93;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_7 = aux_level6_ram_8x8_0_bit_0_14_node_104;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_8 = aux_level6_ram_8x8_0_bit_0_14_node_142;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_9 = aux_level6_ram_8x8_0_bit_0_14_node_144;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_10 = aux_level6_ram_8x8_0_bit_0_14_node_146;
    aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_11 = HIGH;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_0 = aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_0;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_1 = aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_1;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_2 = aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_2;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_3 = aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_3;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_4 = aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_4;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_5 = aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_5;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_6 = aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_6;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_7 = aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_7;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_9 = aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_8;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_10 = aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_9;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_11 = aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_10;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_12 = aux_ic_input_level6_ram_8x8_0_bit_0_14_read_16_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_0_14_read_16_node_9 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_10 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_11 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit_0_14_read_16_mux_8 = aux_level6_ram_8x8_0_bit_0_14_read_16_node_0;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_read_16_node_9 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_10 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_11 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit_0_14_read_16_mux_8 = aux_level6_ram_8x8_0_bit_0_14_read_16_node_1;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_read_16_node_9 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_10 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_11 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit_0_14_read_16_mux_8 = aux_level6_ram_8x8_0_bit_0_14_read_16_node_2;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_read_16_node_9 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_10 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_11 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit_0_14_read_16_mux_8 = aux_level6_ram_8x8_0_bit_0_14_read_16_node_3;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_read_16_node_9 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_10 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_11 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit_0_14_read_16_mux_8 = aux_level6_ram_8x8_0_bit_0_14_read_16_node_4;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_read_16_node_9 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_10 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_11 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit_0_14_read_16_mux_8 = aux_level6_ram_8x8_0_bit_0_14_read_16_node_5;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_read_16_node_9 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_10 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_11 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit_0_14_read_16_mux_8 = aux_level6_ram_8x8_0_bit_0_14_read_16_node_6;
    } else if ((aux_level6_ram_8x8_0_bit_0_14_read_16_node_9 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_10 + (aux_level6_ram_8x8_0_bit_0_14_read_16_node_11 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit_0_14_read_16_mux_8 = aux_level6_ram_8x8_0_bit_0_14_read_16_node_7;
    } else {
        aux_level6_ram_8x8_0_bit_0_14_read_16_mux_8 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_14 = aux_level6_ram_8x8_0_bit_0_14_read_16_node_12;
    aux_level6_ram_8x8_0_bit_0_14_read_16_and_13 = aux_level6_ram_8x8_0_bit_0_14_read_16_mux_8 && aux_level6_ram_8x8_0_bit_0_14_read_16_node_14;
    aux_level6_ram_8x8_0_bit_0_14_read_16_node_15 = aux_level6_ram_8x8_0_bit_0_14_read_16_and_13;
    aux_level6_ram_8x8_0_bit_0_14_read_16_out = aux_level6_ram_8x8_0_bit_0_14_read_16_node_15;
    // End IC: READ
    aux_level6_ram_8x8_0_bit_0_14_node_24 = aux_level6_ram_8x8_0_bit_0_14_node_23;
    aux_level6_ram_8x8_0_bit_0_14_node_35 = aux_level6_ram_8x8_0_bit_0_14_node_34;
    aux_level6_ram_8x8_0_bit_0_14_node_46 = aux_level6_ram_8x8_0_bit_0_14_node_45;
    aux_level6_ram_8x8_0_bit_0_14_node_57 = aux_level6_ram_8x8_0_bit_0_14_node_56;
    aux_level6_ram_8x8_0_bit_0_14_node_68 = aux_level6_ram_8x8_0_bit_0_14_node_67;
    aux_level6_ram_8x8_0_bit_0_14_node_79 = aux_level6_ram_8x8_0_bit_0_14_node_78;
    aux_level6_ram_8x8_0_bit_0_14_node_90 = aux_level6_ram_8x8_0_bit_0_14_node_89;
    aux_level6_ram_8x8_0_bit_0_14_node_101 = aux_level6_ram_8x8_0_bit_0_14_node_100;
    aux_level6_ram_8x8_0_bit_0_14_node_25 = aux_level6_ram_8x8_0_bit_0_14_node_24;
    aux_level6_ram_8x8_0_bit_0_14_node_36 = aux_level6_ram_8x8_0_bit_0_14_node_35;
    aux_level6_ram_8x8_0_bit_0_14_node_47 = aux_level6_ram_8x8_0_bit_0_14_node_46;
    aux_level6_ram_8x8_0_bit_0_14_node_58 = aux_level6_ram_8x8_0_bit_0_14_node_57;
    aux_level6_ram_8x8_0_bit_0_14_node_69 = aux_level6_ram_8x8_0_bit_0_14_node_68;
    aux_level6_ram_8x8_0_bit_0_14_node_80 = aux_level6_ram_8x8_0_bit_0_14_node_79;
    aux_level6_ram_8x8_0_bit_0_14_node_91 = aux_level6_ram_8x8_0_bit_0_14_node_90;
    aux_level6_ram_8x8_0_bit_0_14_node_102 = aux_level6_ram_8x8_0_bit_0_14_node_101;
    aux_level6_ram_8x8_0_bit_0_14_node_147 = aux_level6_ram_8x8_0_bit_0_14_read_16_out;
    aux_level6_ram_8x8_0_bit_0_14_dataout = aux_level6_ram_8x8_0_bit_0_14_node_147;
    // End IC: BIT 0
    // IC: BIT 1
    aux_ic_input_level6_ram_8x8_0_bit_1_15_0 = aux_level6_ram_8x8_0_node_29;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_1 = aux_level6_ram_8x8_0_node_38;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_2 = aux_level6_ram_8x8_0_node_47;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_3 = aux_level6_ram_8x8_0_node_52;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_4 = aux_level6_ram_8x8_0_node_72;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_5 = aux_level6_ram_8x8_0_node_81;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_6 = aux_level6_ram_8x8_0_node_90;
    aux_level6_ram_8x8_0_bit_1_15_node_6 = aux_ic_input_level6_ram_8x8_0_bit_1_15_6;
    aux_level6_ram_8x8_0_bit_1_15_node_3 = aux_ic_input_level6_ram_8x8_0_bit_1_15_3;
    aux_level6_ram_8x8_0_bit_1_15_node_5 = aux_ic_input_level6_ram_8x8_0_bit_1_15_5;
    aux_level6_ram_8x8_0_bit_1_15_node_0 = aux_ic_input_level6_ram_8x8_0_bit_1_15_0;
    aux_level6_ram_8x8_0_bit_1_15_node_1 = aux_ic_input_level6_ram_8x8_0_bit_1_15_1;
    aux_level6_ram_8x8_0_bit_1_15_node_2 = aux_ic_input_level6_ram_8x8_0_bit_1_15_2;
    aux_level6_ram_8x8_0_bit_1_15_node_4 = aux_ic_input_level6_ram_8x8_0_bit_1_15_4;
    aux_level6_ram_8x8_0_bit_1_15_not_123 = !aux_level6_ram_8x8_0_bit_1_15_node_6;
    aux_level6_ram_8x8_0_bit_1_15_node_105 = aux_level6_ram_8x8_0_bit_1_15_node_3;
    aux_level6_ram_8x8_0_bit_1_15_node_124 = aux_level6_ram_8x8_0_bit_1_15_not_123;
    aux_level6_ram_8x8_0_bit_1_15_node_106 = aux_level6_ram_8x8_0_bit_1_15_node_105;
    aux_level6_ram_8x8_0_bit_1_15_node_114 = aux_level6_ram_8x8_0_bit_1_15_node_5;
    aux_level6_ram_8x8_0_bit_1_15_node_125 = aux_level6_ram_8x8_0_bit_1_15_node_124;
    aux_level6_ram_8x8_0_bit_1_15_node_107 = aux_level6_ram_8x8_0_bit_1_15_node_106;
    aux_level6_ram_8x8_0_bit_1_15_node_115 = aux_level6_ram_8x8_0_bit_1_15_node_114;
    aux_level6_ram_8x8_0_bit_1_15_node_127 = aux_level6_ram_8x8_0_bit_1_15_node_125;
    aux_level6_ram_8x8_0_bit_1_15_node_8 = aux_level6_ram_8x8_0_bit_1_15_node_0;
    aux_level6_ram_8x8_0_bit_1_15_node_10 = aux_level6_ram_8x8_0_bit_1_15_node_1;
    aux_level6_ram_8x8_0_bit_1_15_node_12 = aux_level6_ram_8x8_0_bit_1_15_node_2;
    aux_level6_ram_8x8_0_bit_1_15_node_14 = aux_level6_ram_8x8_0_bit_1_15_node_4;
    aux_level6_ram_8x8_0_bit_1_15_node_108 = aux_level6_ram_8x8_0_bit_1_15_node_107;
    aux_level6_ram_8x8_0_bit_1_15_node_116 = aux_level6_ram_8x8_0_bit_1_15_node_115;
    aux_level6_ram_8x8_0_bit_1_15_node_129 = aux_level6_ram_8x8_0_bit_1_15_node_127;
    aux_level6_ram_8x8_0_bit_1_15_node_9 = aux_level6_ram_8x8_0_bit_1_15_node_8;
    aux_level6_ram_8x8_0_bit_1_15_node_11 = aux_level6_ram_8x8_0_bit_1_15_node_10;
    aux_level6_ram_8x8_0_bit_1_15_node_13 = aux_level6_ram_8x8_0_bit_1_15_node_12;
    aux_level6_ram_8x8_0_bit_1_15_node_15 = aux_level6_ram_8x8_0_bit_1_15_node_14;
    aux_level6_ram_8x8_0_bit_1_15_node_109 = aux_level6_ram_8x8_0_bit_1_15_node_108;
    aux_level6_ram_8x8_0_bit_1_15_node_117 = aux_level6_ram_8x8_0_bit_1_15_node_116;
    aux_level6_ram_8x8_0_bit_1_15_node_131 = aux_level6_ram_8x8_0_bit_1_15_node_129;
    // IC: WHICH WORD
    aux_ic_input_level6_ram_8x8_0_bit_1_15_which_word_7_0 = aux_level6_ram_8x8_0_bit_1_15_node_9;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_which_word_7_1 = aux_level6_ram_8x8_0_bit_1_15_node_11;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_which_word_7_2 = aux_level6_ram_8x8_0_bit_1_15_node_13;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_which_word_7_3 = aux_level6_ram_8x8_0_bit_1_15_node_15;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_3 = aux_ic_input_level6_ram_8x8_0_bit_1_15_which_word_7_3;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit_1_15_which_word_7_0;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit_1_15_which_word_7_1;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit_1_15_which_word_7_2;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_42 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_3;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_43 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_42;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_44 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_12 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_0;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_22 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_1;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_32 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_2;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_45 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_not_13 = !aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_not_23 = !aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_not_33 = !aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_46 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_14 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_not_13;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_18 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_24 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_not_23;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_28 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_34 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_not_33;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_38 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_47 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_15 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_14;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_19 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_18;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_25 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_24;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_29 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_28;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_35 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_34;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_39 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_38;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_48 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_16 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_15;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_20 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_19;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_26 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_25;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_30 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_29;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_36 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_35;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_40 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_39;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_49 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_17 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_16;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_21 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_20;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_27 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_26;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_31 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_30;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_37 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_36;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_41 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_40;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_50 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_4 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_14 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_24 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_34 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_5 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_18 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_25 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_35 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_6 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_15 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_28 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_36 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_7 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_19 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_29 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_37 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_8 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_16 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_26 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_38 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_9 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_20 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_27 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_39 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_10 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_17 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_30 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_40 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_11 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_21 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_31 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_41 && aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_50;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_51 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_4;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_52 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_5;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_53 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_6;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_54 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_7;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_55 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_8;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_56 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_9;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_57 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_10;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_58 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_and_11;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_out0 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_51;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_out1_1 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_52;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_out2_2 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_53;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_out3_3 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_54;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_out4_4 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_55;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_out5_5 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_56;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_out6_6 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_57;
    aux_level6_ram_8x8_0_bit_1_15_which_word_7_out7_7 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_node_58;
    // End IC: WHICH WORD
    aux_level6_ram_8x8_0_bit_1_15_node_110 = aux_level6_ram_8x8_0_bit_1_15_node_109;
    aux_level6_ram_8x8_0_bit_1_15_node_118 = aux_level6_ram_8x8_0_bit_1_15_node_117;
    aux_level6_ram_8x8_0_bit_1_15_node_133 = aux_level6_ram_8x8_0_bit_1_15_node_131;
    aux_level6_ram_8x8_0_bit_1_15_node_19 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_out0;
    aux_level6_ram_8x8_0_bit_1_15_node_30 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_out1_1;
    aux_level6_ram_8x8_0_bit_1_15_node_41 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_out2_2;
    aux_level6_ram_8x8_0_bit_1_15_node_52 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_out3_3;
    aux_level6_ram_8x8_0_bit_1_15_node_63 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_out4_4;
    aux_level6_ram_8x8_0_bit_1_15_node_74 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_out5_5;
    aux_level6_ram_8x8_0_bit_1_15_node_85 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_out6_6;
    aux_level6_ram_8x8_0_bit_1_15_node_96 = aux_level6_ram_8x8_0_bit_1_15_which_word_7_out7_7;
    aux_level6_ram_8x8_0_bit_1_15_node_111 = aux_level6_ram_8x8_0_bit_1_15_node_110;
    aux_level6_ram_8x8_0_bit_1_15_node_119 = aux_level6_ram_8x8_0_bit_1_15_node_118;
    aux_level6_ram_8x8_0_bit_1_15_node_135 = aux_level6_ram_8x8_0_bit_1_15_node_133;
    aux_level6_ram_8x8_0_bit_1_15_node_20 = aux_level6_ram_8x8_0_bit_1_15_node_19;
    aux_level6_ram_8x8_0_bit_1_15_node_31 = aux_level6_ram_8x8_0_bit_1_15_node_30;
    aux_level6_ram_8x8_0_bit_1_15_node_42 = aux_level6_ram_8x8_0_bit_1_15_node_41;
    aux_level6_ram_8x8_0_bit_1_15_node_53 = aux_level6_ram_8x8_0_bit_1_15_node_52;
    aux_level6_ram_8x8_0_bit_1_15_node_64 = aux_level6_ram_8x8_0_bit_1_15_node_63;
    aux_level6_ram_8x8_0_bit_1_15_node_75 = aux_level6_ram_8x8_0_bit_1_15_node_74;
    aux_level6_ram_8x8_0_bit_1_15_node_86 = aux_level6_ram_8x8_0_bit_1_15_node_85;
    aux_level6_ram_8x8_0_bit_1_15_node_97 = aux_level6_ram_8x8_0_bit_1_15_node_96;
    aux_level6_ram_8x8_0_bit_1_15_node_112 = aux_level6_ram_8x8_0_bit_1_15_node_111;
    aux_level6_ram_8x8_0_bit_1_15_node_120 = aux_level6_ram_8x8_0_bit_1_15_node_119;
    aux_level6_ram_8x8_0_bit_1_15_node_137 = aux_level6_ram_8x8_0_bit_1_15_node_135;
    aux_level6_ram_8x8_0_bit_1_15_node_21 = aux_level6_ram_8x8_0_bit_1_15_node_20;
    aux_level6_ram_8x8_0_bit_1_15_node_32 = aux_level6_ram_8x8_0_bit_1_15_node_31;
    aux_level6_ram_8x8_0_bit_1_15_node_43 = aux_level6_ram_8x8_0_bit_1_15_node_42;
    aux_level6_ram_8x8_0_bit_1_15_node_54 = aux_level6_ram_8x8_0_bit_1_15_node_53;
    aux_level6_ram_8x8_0_bit_1_15_node_65 = aux_level6_ram_8x8_0_bit_1_15_node_64;
    aux_level6_ram_8x8_0_bit_1_15_node_76 = aux_level6_ram_8x8_0_bit_1_15_node_75;
    aux_level6_ram_8x8_0_bit_1_15_node_87 = aux_level6_ram_8x8_0_bit_1_15_node_86;
    aux_level6_ram_8x8_0_bit_1_15_node_98 = aux_level6_ram_8x8_0_bit_1_15_node_97;
    aux_level6_ram_8x8_0_bit_1_15_node_113 = aux_level6_ram_8x8_0_bit_1_15_node_112;
    aux_level6_ram_8x8_0_bit_1_15_node_121 = aux_level6_ram_8x8_0_bit_1_15_node_120;
    aux_level6_ram_8x8_0_bit_1_15_node_139 = aux_level6_ram_8x8_0_bit_1_15_node_137;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_1_15_node_21) == 0) {
        aux_level6_ram_8x8_0_bit_1_15_mux_17 = aux_level6_ram_8x8_0_bit_1_15_node_25;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_node_21) == 1) {
        aux_level6_ram_8x8_0_bit_1_15_mux_17 = aux_level6_ram_8x8_0_bit_1_15_node_113;
    } else {
        aux_level6_ram_8x8_0_bit_1_15_mux_17 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_1_15_node_32) == 0) {
        aux_level6_ram_8x8_0_bit_1_15_mux_28 = aux_level6_ram_8x8_0_bit_1_15_node_36;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_node_32) == 1) {
        aux_level6_ram_8x8_0_bit_1_15_mux_28 = aux_level6_ram_8x8_0_bit_1_15_node_112;
    } else {
        aux_level6_ram_8x8_0_bit_1_15_mux_28 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_1_15_node_43) == 0) {
        aux_level6_ram_8x8_0_bit_1_15_mux_39 = aux_level6_ram_8x8_0_bit_1_15_node_47;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_node_43) == 1) {
        aux_level6_ram_8x8_0_bit_1_15_mux_39 = aux_level6_ram_8x8_0_bit_1_15_node_111;
    } else {
        aux_level6_ram_8x8_0_bit_1_15_mux_39 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_1_15_node_54) == 0) {
        aux_level6_ram_8x8_0_bit_1_15_mux_50 = aux_level6_ram_8x8_0_bit_1_15_node_58;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_node_54) == 1) {
        aux_level6_ram_8x8_0_bit_1_15_mux_50 = aux_level6_ram_8x8_0_bit_1_15_node_110;
    } else {
        aux_level6_ram_8x8_0_bit_1_15_mux_50 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_1_15_node_65) == 0) {
        aux_level6_ram_8x8_0_bit_1_15_mux_61 = aux_level6_ram_8x8_0_bit_1_15_node_69;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_node_65) == 1) {
        aux_level6_ram_8x8_0_bit_1_15_mux_61 = aux_level6_ram_8x8_0_bit_1_15_node_109;
    } else {
        aux_level6_ram_8x8_0_bit_1_15_mux_61 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_1_15_node_76) == 0) {
        aux_level6_ram_8x8_0_bit_1_15_mux_72 = aux_level6_ram_8x8_0_bit_1_15_node_80;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_node_76) == 1) {
        aux_level6_ram_8x8_0_bit_1_15_mux_72 = aux_level6_ram_8x8_0_bit_1_15_node_108;
    } else {
        aux_level6_ram_8x8_0_bit_1_15_mux_72 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_1_15_node_87) == 0) {
        aux_level6_ram_8x8_0_bit_1_15_mux_83 = aux_level6_ram_8x8_0_bit_1_15_node_91;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_node_87) == 1) {
        aux_level6_ram_8x8_0_bit_1_15_mux_83 = aux_level6_ram_8x8_0_bit_1_15_node_107;
    } else {
        aux_level6_ram_8x8_0_bit_1_15_mux_83 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_1_15_node_98) == 0) {
        aux_level6_ram_8x8_0_bit_1_15_mux_94 = aux_level6_ram_8x8_0_bit_1_15_node_102;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_node_98) == 1) {
        aux_level6_ram_8x8_0_bit_1_15_mux_94 = aux_level6_ram_8x8_0_bit_1_15_node_106;
    } else {
        aux_level6_ram_8x8_0_bit_1_15_mux_94 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_1_15_node_122 = aux_level6_ram_8x8_0_bit_1_15_node_121;
    aux_level6_ram_8x8_0_bit_1_15_node_126 = aux_level6_ram_8x8_0_bit_1_15_node_125;
    aux_level6_ram_8x8_0_bit_1_15_node_128 = aux_level6_ram_8x8_0_bit_1_15_node_127;
    aux_level6_ram_8x8_0_bit_1_15_node_130 = aux_level6_ram_8x8_0_bit_1_15_node_129;
    aux_level6_ram_8x8_0_bit_1_15_node_132 = aux_level6_ram_8x8_0_bit_1_15_node_131;
    aux_level6_ram_8x8_0_bit_1_15_node_134 = aux_level6_ram_8x8_0_bit_1_15_node_133;
    aux_level6_ram_8x8_0_bit_1_15_node_136 = aux_level6_ram_8x8_0_bit_1_15_node_135;
    aux_level6_ram_8x8_0_bit_1_15_node_138 = aux_level6_ram_8x8_0_bit_1_15_node_137;
    aux_level6_ram_8x8_0_bit_1_15_node_140 = aux_level6_ram_8x8_0_bit_1_15_node_139;
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit_1_15_node_122 && !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_1_15_node_140) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_node_140; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_1_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_1_q;
    if (aux_level6_ram_8x8_0_bit_1_15_node_121 && !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q_last;
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_1_15_node_138) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_node_138; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_1_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_1_q;
    if (aux_level6_ram_8x8_0_bit_1_15_node_120 && !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q_last;
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_1_15_node_136) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_node_136; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_1_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_1_q;
    if (aux_level6_ram_8x8_0_bit_1_15_node_119 && !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q_last;
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_1_15_node_134) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_node_134; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_1_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_1_q;
    if (aux_level6_ram_8x8_0_bit_1_15_node_118 && !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q_last;
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_1_15_node_132) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_node_132; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_1_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_1_q;
    if (aux_level6_ram_8x8_0_bit_1_15_node_117 && !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q_last;
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_1_15_node_130) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_node_130; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_1_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_1_q;
    if (aux_level6_ram_8x8_0_bit_1_15_node_116 && !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q_last;
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_1_15_node_128) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_node_128; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_1_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_1_q;
    if (aux_level6_ram_8x8_0_bit_1_15_node_115 && !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q_last;
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_1_15_node_126) { 
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_1_15_node_126; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_ram_8x8_0_bit_1_15_node_22 = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_1_15_node_33 = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_1_15_node_44 = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_1_15_node_55 = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_1_15_node_66 = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_1_15_node_77 = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_1_15_node_88 = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_1_15_node_99 = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_1_15_node_26 = aux_level6_ram_8x8_0_bit_1_15_node_22;
    aux_level6_ram_8x8_0_bit_1_15_node_37 = aux_level6_ram_8x8_0_bit_1_15_node_33;
    aux_level6_ram_8x8_0_bit_1_15_node_48 = aux_level6_ram_8x8_0_bit_1_15_node_44;
    aux_level6_ram_8x8_0_bit_1_15_node_59 = aux_level6_ram_8x8_0_bit_1_15_node_55;
    aux_level6_ram_8x8_0_bit_1_15_node_70 = aux_level6_ram_8x8_0_bit_1_15_node_66;
    aux_level6_ram_8x8_0_bit_1_15_node_81 = aux_level6_ram_8x8_0_bit_1_15_node_77;
    aux_level6_ram_8x8_0_bit_1_15_node_92 = aux_level6_ram_8x8_0_bit_1_15_node_88;
    aux_level6_ram_8x8_0_bit_1_15_node_103 = aux_level6_ram_8x8_0_bit_1_15_node_99;
    aux_level6_ram_8x8_0_bit_1_15_node_141 = aux_level6_ram_8x8_0_bit_1_15_node_8;
    aux_level6_ram_8x8_0_bit_1_15_node_143 = aux_level6_ram_8x8_0_bit_1_15_node_10;
    aux_level6_ram_8x8_0_bit_1_15_node_145 = aux_level6_ram_8x8_0_bit_1_15_node_12;
    aux_level6_ram_8x8_0_bit_1_15_node_23 = aux_level6_ram_8x8_0_bit_1_15_node_22;
    aux_level6_ram_8x8_0_bit_1_15_node_27 = aux_level6_ram_8x8_0_bit_1_15_node_26;
    aux_level6_ram_8x8_0_bit_1_15_node_34 = aux_level6_ram_8x8_0_bit_1_15_node_33;
    aux_level6_ram_8x8_0_bit_1_15_node_38 = aux_level6_ram_8x8_0_bit_1_15_node_37;
    aux_level6_ram_8x8_0_bit_1_15_node_45 = aux_level6_ram_8x8_0_bit_1_15_node_44;
    aux_level6_ram_8x8_0_bit_1_15_node_49 = aux_level6_ram_8x8_0_bit_1_15_node_48;
    aux_level6_ram_8x8_0_bit_1_15_node_56 = aux_level6_ram_8x8_0_bit_1_15_node_55;
    aux_level6_ram_8x8_0_bit_1_15_node_60 = aux_level6_ram_8x8_0_bit_1_15_node_59;
    aux_level6_ram_8x8_0_bit_1_15_node_67 = aux_level6_ram_8x8_0_bit_1_15_node_66;
    aux_level6_ram_8x8_0_bit_1_15_node_71 = aux_level6_ram_8x8_0_bit_1_15_node_70;
    aux_level6_ram_8x8_0_bit_1_15_node_78 = aux_level6_ram_8x8_0_bit_1_15_node_77;
    aux_level6_ram_8x8_0_bit_1_15_node_82 = aux_level6_ram_8x8_0_bit_1_15_node_81;
    aux_level6_ram_8x8_0_bit_1_15_node_89 = aux_level6_ram_8x8_0_bit_1_15_node_88;
    aux_level6_ram_8x8_0_bit_1_15_node_93 = aux_level6_ram_8x8_0_bit_1_15_node_92;
    aux_level6_ram_8x8_0_bit_1_15_node_100 = aux_level6_ram_8x8_0_bit_1_15_node_99;
    aux_level6_ram_8x8_0_bit_1_15_node_104 = aux_level6_ram_8x8_0_bit_1_15_node_103;
    aux_level6_ram_8x8_0_bit_1_15_node_142 = aux_level6_ram_8x8_0_bit_1_15_node_141;
    aux_level6_ram_8x8_0_bit_1_15_node_144 = aux_level6_ram_8x8_0_bit_1_15_node_143;
    aux_level6_ram_8x8_0_bit_1_15_node_146 = aux_level6_ram_8x8_0_bit_1_15_node_145;
    // IC: READ
    aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_0 = aux_level6_ram_8x8_0_bit_1_15_node_27;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_1 = aux_level6_ram_8x8_0_bit_1_15_node_38;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_2 = aux_level6_ram_8x8_0_bit_1_15_node_49;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_3 = aux_level6_ram_8x8_0_bit_1_15_node_60;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_4 = aux_level6_ram_8x8_0_bit_1_15_node_71;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_5 = aux_level6_ram_8x8_0_bit_1_15_node_82;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_6 = aux_level6_ram_8x8_0_bit_1_15_node_93;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_7 = aux_level6_ram_8x8_0_bit_1_15_node_104;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_8 = aux_level6_ram_8x8_0_bit_1_15_node_142;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_9 = aux_level6_ram_8x8_0_bit_1_15_node_144;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_10 = aux_level6_ram_8x8_0_bit_1_15_node_146;
    aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_11 = HIGH;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_0 = aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_0;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_1 = aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_1;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_2 = aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_2;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_3 = aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_3;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_4 = aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_4;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_5 = aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_5;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_6 = aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_6;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_7 = aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_7;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_9 = aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_8;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_10 = aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_9;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_11 = aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_10;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_12 = aux_ic_input_level6_ram_8x8_0_bit_1_15_read_16_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_1_15_read_16_node_9 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_10 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_11 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit_1_15_read_16_mux_8 = aux_level6_ram_8x8_0_bit_1_15_read_16_node_0;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_read_16_node_9 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_10 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_11 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit_1_15_read_16_mux_8 = aux_level6_ram_8x8_0_bit_1_15_read_16_node_1;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_read_16_node_9 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_10 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_11 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit_1_15_read_16_mux_8 = aux_level6_ram_8x8_0_bit_1_15_read_16_node_2;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_read_16_node_9 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_10 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_11 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit_1_15_read_16_mux_8 = aux_level6_ram_8x8_0_bit_1_15_read_16_node_3;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_read_16_node_9 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_10 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_11 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit_1_15_read_16_mux_8 = aux_level6_ram_8x8_0_bit_1_15_read_16_node_4;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_read_16_node_9 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_10 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_11 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit_1_15_read_16_mux_8 = aux_level6_ram_8x8_0_bit_1_15_read_16_node_5;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_read_16_node_9 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_10 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_11 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit_1_15_read_16_mux_8 = aux_level6_ram_8x8_0_bit_1_15_read_16_node_6;
    } else if ((aux_level6_ram_8x8_0_bit_1_15_read_16_node_9 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_10 + (aux_level6_ram_8x8_0_bit_1_15_read_16_node_11 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit_1_15_read_16_mux_8 = aux_level6_ram_8x8_0_bit_1_15_read_16_node_7;
    } else {
        aux_level6_ram_8x8_0_bit_1_15_read_16_mux_8 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_14 = aux_level6_ram_8x8_0_bit_1_15_read_16_node_12;
    aux_level6_ram_8x8_0_bit_1_15_read_16_and_13 = aux_level6_ram_8x8_0_bit_1_15_read_16_mux_8 && aux_level6_ram_8x8_0_bit_1_15_read_16_node_14;
    aux_level6_ram_8x8_0_bit_1_15_read_16_node_15 = aux_level6_ram_8x8_0_bit_1_15_read_16_and_13;
    aux_level6_ram_8x8_0_bit_1_15_read_16_out = aux_level6_ram_8x8_0_bit_1_15_read_16_node_15;
    // End IC: READ
    aux_level6_ram_8x8_0_bit_1_15_node_24 = aux_level6_ram_8x8_0_bit_1_15_node_23;
    aux_level6_ram_8x8_0_bit_1_15_node_35 = aux_level6_ram_8x8_0_bit_1_15_node_34;
    aux_level6_ram_8x8_0_bit_1_15_node_46 = aux_level6_ram_8x8_0_bit_1_15_node_45;
    aux_level6_ram_8x8_0_bit_1_15_node_57 = aux_level6_ram_8x8_0_bit_1_15_node_56;
    aux_level6_ram_8x8_0_bit_1_15_node_68 = aux_level6_ram_8x8_0_bit_1_15_node_67;
    aux_level6_ram_8x8_0_bit_1_15_node_79 = aux_level6_ram_8x8_0_bit_1_15_node_78;
    aux_level6_ram_8x8_0_bit_1_15_node_90 = aux_level6_ram_8x8_0_bit_1_15_node_89;
    aux_level6_ram_8x8_0_bit_1_15_node_101 = aux_level6_ram_8x8_0_bit_1_15_node_100;
    aux_level6_ram_8x8_0_bit_1_15_node_25 = aux_level6_ram_8x8_0_bit_1_15_node_24;
    aux_level6_ram_8x8_0_bit_1_15_node_36 = aux_level6_ram_8x8_0_bit_1_15_node_35;
    aux_level6_ram_8x8_0_bit_1_15_node_47 = aux_level6_ram_8x8_0_bit_1_15_node_46;
    aux_level6_ram_8x8_0_bit_1_15_node_58 = aux_level6_ram_8x8_0_bit_1_15_node_57;
    aux_level6_ram_8x8_0_bit_1_15_node_69 = aux_level6_ram_8x8_0_bit_1_15_node_68;
    aux_level6_ram_8x8_0_bit_1_15_node_80 = aux_level6_ram_8x8_0_bit_1_15_node_79;
    aux_level6_ram_8x8_0_bit_1_15_node_91 = aux_level6_ram_8x8_0_bit_1_15_node_90;
    aux_level6_ram_8x8_0_bit_1_15_node_102 = aux_level6_ram_8x8_0_bit_1_15_node_101;
    aux_level6_ram_8x8_0_bit_1_15_node_147 = aux_level6_ram_8x8_0_bit_1_15_read_16_out;
    aux_level6_ram_8x8_0_bit_1_15_dataout = aux_level6_ram_8x8_0_bit_1_15_node_147;
    // End IC: BIT 1
    // IC: BIT 2
    aux_ic_input_level6_ram_8x8_0_bit_2_16_0 = aux_level6_ram_8x8_0_node_28;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_1 = aux_level6_ram_8x8_0_node_37;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_2 = aux_level6_ram_8x8_0_node_46;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_3 = aux_level6_ram_8x8_0_node_54;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_4 = aux_level6_ram_8x8_0_node_71;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_5 = aux_level6_ram_8x8_0_node_80;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_6 = aux_level6_ram_8x8_0_node_89;
    aux_level6_ram_8x8_0_bit_2_16_node_6 = aux_ic_input_level6_ram_8x8_0_bit_2_16_6;
    aux_level6_ram_8x8_0_bit_2_16_node_3 = aux_ic_input_level6_ram_8x8_0_bit_2_16_3;
    aux_level6_ram_8x8_0_bit_2_16_node_5 = aux_ic_input_level6_ram_8x8_0_bit_2_16_5;
    aux_level6_ram_8x8_0_bit_2_16_node_0 = aux_ic_input_level6_ram_8x8_0_bit_2_16_0;
    aux_level6_ram_8x8_0_bit_2_16_node_1 = aux_ic_input_level6_ram_8x8_0_bit_2_16_1;
    aux_level6_ram_8x8_0_bit_2_16_node_2 = aux_ic_input_level6_ram_8x8_0_bit_2_16_2;
    aux_level6_ram_8x8_0_bit_2_16_node_4 = aux_ic_input_level6_ram_8x8_0_bit_2_16_4;
    aux_level6_ram_8x8_0_bit_2_16_not_123 = !aux_level6_ram_8x8_0_bit_2_16_node_6;
    aux_level6_ram_8x8_0_bit_2_16_node_105 = aux_level6_ram_8x8_0_bit_2_16_node_3;
    aux_level6_ram_8x8_0_bit_2_16_node_124 = aux_level6_ram_8x8_0_bit_2_16_not_123;
    aux_level6_ram_8x8_0_bit_2_16_node_106 = aux_level6_ram_8x8_0_bit_2_16_node_105;
    aux_level6_ram_8x8_0_bit_2_16_node_114 = aux_level6_ram_8x8_0_bit_2_16_node_5;
    aux_level6_ram_8x8_0_bit_2_16_node_125 = aux_level6_ram_8x8_0_bit_2_16_node_124;
    aux_level6_ram_8x8_0_bit_2_16_node_107 = aux_level6_ram_8x8_0_bit_2_16_node_106;
    aux_level6_ram_8x8_0_bit_2_16_node_115 = aux_level6_ram_8x8_0_bit_2_16_node_114;
    aux_level6_ram_8x8_0_bit_2_16_node_127 = aux_level6_ram_8x8_0_bit_2_16_node_125;
    aux_level6_ram_8x8_0_bit_2_16_node_8 = aux_level6_ram_8x8_0_bit_2_16_node_0;
    aux_level6_ram_8x8_0_bit_2_16_node_10 = aux_level6_ram_8x8_0_bit_2_16_node_1;
    aux_level6_ram_8x8_0_bit_2_16_node_12 = aux_level6_ram_8x8_0_bit_2_16_node_2;
    aux_level6_ram_8x8_0_bit_2_16_node_14 = aux_level6_ram_8x8_0_bit_2_16_node_4;
    aux_level6_ram_8x8_0_bit_2_16_node_108 = aux_level6_ram_8x8_0_bit_2_16_node_107;
    aux_level6_ram_8x8_0_bit_2_16_node_116 = aux_level6_ram_8x8_0_bit_2_16_node_115;
    aux_level6_ram_8x8_0_bit_2_16_node_129 = aux_level6_ram_8x8_0_bit_2_16_node_127;
    aux_level6_ram_8x8_0_bit_2_16_node_9 = aux_level6_ram_8x8_0_bit_2_16_node_8;
    aux_level6_ram_8x8_0_bit_2_16_node_11 = aux_level6_ram_8x8_0_bit_2_16_node_10;
    aux_level6_ram_8x8_0_bit_2_16_node_13 = aux_level6_ram_8x8_0_bit_2_16_node_12;
    aux_level6_ram_8x8_0_bit_2_16_node_15 = aux_level6_ram_8x8_0_bit_2_16_node_14;
    aux_level6_ram_8x8_0_bit_2_16_node_109 = aux_level6_ram_8x8_0_bit_2_16_node_108;
    aux_level6_ram_8x8_0_bit_2_16_node_117 = aux_level6_ram_8x8_0_bit_2_16_node_116;
    aux_level6_ram_8x8_0_bit_2_16_node_131 = aux_level6_ram_8x8_0_bit_2_16_node_129;
    // IC: WHICH WORD
    aux_ic_input_level6_ram_8x8_0_bit_2_16_which_word_7_0 = aux_level6_ram_8x8_0_bit_2_16_node_9;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_which_word_7_1 = aux_level6_ram_8x8_0_bit_2_16_node_11;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_which_word_7_2 = aux_level6_ram_8x8_0_bit_2_16_node_13;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_which_word_7_3 = aux_level6_ram_8x8_0_bit_2_16_node_15;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_3 = aux_ic_input_level6_ram_8x8_0_bit_2_16_which_word_7_3;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit_2_16_which_word_7_0;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit_2_16_which_word_7_1;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit_2_16_which_word_7_2;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_42 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_3;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_43 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_42;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_44 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_12 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_0;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_22 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_1;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_32 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_2;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_45 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_not_13 = !aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_not_23 = !aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_not_33 = !aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_46 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_14 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_not_13;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_18 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_24 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_not_23;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_28 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_34 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_not_33;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_38 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_47 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_15 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_14;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_19 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_18;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_25 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_24;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_29 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_28;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_35 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_34;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_39 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_38;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_48 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_16 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_15;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_20 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_19;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_26 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_25;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_30 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_29;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_36 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_35;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_40 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_39;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_49 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_17 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_16;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_21 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_20;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_27 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_26;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_31 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_30;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_37 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_36;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_41 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_40;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_50 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_4 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_14 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_24 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_34 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_5 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_18 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_25 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_35 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_6 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_15 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_28 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_36 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_7 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_19 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_29 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_37 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_8 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_16 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_26 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_38 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_9 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_20 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_27 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_39 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_10 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_17 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_30 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_40 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_11 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_21 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_31 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_41 && aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_50;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_51 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_4;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_52 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_5;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_53 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_6;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_54 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_7;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_55 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_8;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_56 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_9;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_57 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_10;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_58 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_and_11;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_out0 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_51;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_out1_1 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_52;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_out2_2 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_53;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_out3_3 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_54;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_out4_4 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_55;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_out5_5 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_56;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_out6_6 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_57;
    aux_level6_ram_8x8_0_bit_2_16_which_word_7_out7_7 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_node_58;
    // End IC: WHICH WORD
    aux_level6_ram_8x8_0_bit_2_16_node_110 = aux_level6_ram_8x8_0_bit_2_16_node_109;
    aux_level6_ram_8x8_0_bit_2_16_node_118 = aux_level6_ram_8x8_0_bit_2_16_node_117;
    aux_level6_ram_8x8_0_bit_2_16_node_133 = aux_level6_ram_8x8_0_bit_2_16_node_131;
    aux_level6_ram_8x8_0_bit_2_16_node_19 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_out0;
    aux_level6_ram_8x8_0_bit_2_16_node_30 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_out1_1;
    aux_level6_ram_8x8_0_bit_2_16_node_41 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_out2_2;
    aux_level6_ram_8x8_0_bit_2_16_node_52 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_out3_3;
    aux_level6_ram_8x8_0_bit_2_16_node_63 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_out4_4;
    aux_level6_ram_8x8_0_bit_2_16_node_74 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_out5_5;
    aux_level6_ram_8x8_0_bit_2_16_node_85 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_out6_6;
    aux_level6_ram_8x8_0_bit_2_16_node_96 = aux_level6_ram_8x8_0_bit_2_16_which_word_7_out7_7;
    aux_level6_ram_8x8_0_bit_2_16_node_111 = aux_level6_ram_8x8_0_bit_2_16_node_110;
    aux_level6_ram_8x8_0_bit_2_16_node_119 = aux_level6_ram_8x8_0_bit_2_16_node_118;
    aux_level6_ram_8x8_0_bit_2_16_node_135 = aux_level6_ram_8x8_0_bit_2_16_node_133;
    aux_level6_ram_8x8_0_bit_2_16_node_20 = aux_level6_ram_8x8_0_bit_2_16_node_19;
    aux_level6_ram_8x8_0_bit_2_16_node_31 = aux_level6_ram_8x8_0_bit_2_16_node_30;
    aux_level6_ram_8x8_0_bit_2_16_node_42 = aux_level6_ram_8x8_0_bit_2_16_node_41;
    aux_level6_ram_8x8_0_bit_2_16_node_53 = aux_level6_ram_8x8_0_bit_2_16_node_52;
    aux_level6_ram_8x8_0_bit_2_16_node_64 = aux_level6_ram_8x8_0_bit_2_16_node_63;
    aux_level6_ram_8x8_0_bit_2_16_node_75 = aux_level6_ram_8x8_0_bit_2_16_node_74;
    aux_level6_ram_8x8_0_bit_2_16_node_86 = aux_level6_ram_8x8_0_bit_2_16_node_85;
    aux_level6_ram_8x8_0_bit_2_16_node_97 = aux_level6_ram_8x8_0_bit_2_16_node_96;
    aux_level6_ram_8x8_0_bit_2_16_node_112 = aux_level6_ram_8x8_0_bit_2_16_node_111;
    aux_level6_ram_8x8_0_bit_2_16_node_120 = aux_level6_ram_8x8_0_bit_2_16_node_119;
    aux_level6_ram_8x8_0_bit_2_16_node_137 = aux_level6_ram_8x8_0_bit_2_16_node_135;
    aux_level6_ram_8x8_0_bit_2_16_node_21 = aux_level6_ram_8x8_0_bit_2_16_node_20;
    aux_level6_ram_8x8_0_bit_2_16_node_32 = aux_level6_ram_8x8_0_bit_2_16_node_31;
    aux_level6_ram_8x8_0_bit_2_16_node_43 = aux_level6_ram_8x8_0_bit_2_16_node_42;
    aux_level6_ram_8x8_0_bit_2_16_node_54 = aux_level6_ram_8x8_0_bit_2_16_node_53;
    aux_level6_ram_8x8_0_bit_2_16_node_65 = aux_level6_ram_8x8_0_bit_2_16_node_64;
    aux_level6_ram_8x8_0_bit_2_16_node_76 = aux_level6_ram_8x8_0_bit_2_16_node_75;
    aux_level6_ram_8x8_0_bit_2_16_node_87 = aux_level6_ram_8x8_0_bit_2_16_node_86;
    aux_level6_ram_8x8_0_bit_2_16_node_98 = aux_level6_ram_8x8_0_bit_2_16_node_97;
    aux_level6_ram_8x8_0_bit_2_16_node_113 = aux_level6_ram_8x8_0_bit_2_16_node_112;
    aux_level6_ram_8x8_0_bit_2_16_node_121 = aux_level6_ram_8x8_0_bit_2_16_node_120;
    aux_level6_ram_8x8_0_bit_2_16_node_139 = aux_level6_ram_8x8_0_bit_2_16_node_137;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_2_16_node_21) == 0) {
        aux_level6_ram_8x8_0_bit_2_16_mux_17 = aux_level6_ram_8x8_0_bit_2_16_node_25;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_node_21) == 1) {
        aux_level6_ram_8x8_0_bit_2_16_mux_17 = aux_level6_ram_8x8_0_bit_2_16_node_113;
    } else {
        aux_level6_ram_8x8_0_bit_2_16_mux_17 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_2_16_node_32) == 0) {
        aux_level6_ram_8x8_0_bit_2_16_mux_28 = aux_level6_ram_8x8_0_bit_2_16_node_36;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_node_32) == 1) {
        aux_level6_ram_8x8_0_bit_2_16_mux_28 = aux_level6_ram_8x8_0_bit_2_16_node_112;
    } else {
        aux_level6_ram_8x8_0_bit_2_16_mux_28 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_2_16_node_43) == 0) {
        aux_level6_ram_8x8_0_bit_2_16_mux_39 = aux_level6_ram_8x8_0_bit_2_16_node_47;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_node_43) == 1) {
        aux_level6_ram_8x8_0_bit_2_16_mux_39 = aux_level6_ram_8x8_0_bit_2_16_node_111;
    } else {
        aux_level6_ram_8x8_0_bit_2_16_mux_39 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_2_16_node_54) == 0) {
        aux_level6_ram_8x8_0_bit_2_16_mux_50 = aux_level6_ram_8x8_0_bit_2_16_node_58;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_node_54) == 1) {
        aux_level6_ram_8x8_0_bit_2_16_mux_50 = aux_level6_ram_8x8_0_bit_2_16_node_110;
    } else {
        aux_level6_ram_8x8_0_bit_2_16_mux_50 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_2_16_node_65) == 0) {
        aux_level6_ram_8x8_0_bit_2_16_mux_61 = aux_level6_ram_8x8_0_bit_2_16_node_69;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_node_65) == 1) {
        aux_level6_ram_8x8_0_bit_2_16_mux_61 = aux_level6_ram_8x8_0_bit_2_16_node_109;
    } else {
        aux_level6_ram_8x8_0_bit_2_16_mux_61 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_2_16_node_76) == 0) {
        aux_level6_ram_8x8_0_bit_2_16_mux_72 = aux_level6_ram_8x8_0_bit_2_16_node_80;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_node_76) == 1) {
        aux_level6_ram_8x8_0_bit_2_16_mux_72 = aux_level6_ram_8x8_0_bit_2_16_node_108;
    } else {
        aux_level6_ram_8x8_0_bit_2_16_mux_72 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_2_16_node_87) == 0) {
        aux_level6_ram_8x8_0_bit_2_16_mux_83 = aux_level6_ram_8x8_0_bit_2_16_node_91;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_node_87) == 1) {
        aux_level6_ram_8x8_0_bit_2_16_mux_83 = aux_level6_ram_8x8_0_bit_2_16_node_107;
    } else {
        aux_level6_ram_8x8_0_bit_2_16_mux_83 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_2_16_node_98) == 0) {
        aux_level6_ram_8x8_0_bit_2_16_mux_94 = aux_level6_ram_8x8_0_bit_2_16_node_102;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_node_98) == 1) {
        aux_level6_ram_8x8_0_bit_2_16_mux_94 = aux_level6_ram_8x8_0_bit_2_16_node_106;
    } else {
        aux_level6_ram_8x8_0_bit_2_16_mux_94 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_2_16_node_122 = aux_level6_ram_8x8_0_bit_2_16_node_121;
    aux_level6_ram_8x8_0_bit_2_16_node_126 = aux_level6_ram_8x8_0_bit_2_16_node_125;
    aux_level6_ram_8x8_0_bit_2_16_node_128 = aux_level6_ram_8x8_0_bit_2_16_node_127;
    aux_level6_ram_8x8_0_bit_2_16_node_130 = aux_level6_ram_8x8_0_bit_2_16_node_129;
    aux_level6_ram_8x8_0_bit_2_16_node_132 = aux_level6_ram_8x8_0_bit_2_16_node_131;
    aux_level6_ram_8x8_0_bit_2_16_node_134 = aux_level6_ram_8x8_0_bit_2_16_node_133;
    aux_level6_ram_8x8_0_bit_2_16_node_136 = aux_level6_ram_8x8_0_bit_2_16_node_135;
    aux_level6_ram_8x8_0_bit_2_16_node_138 = aux_level6_ram_8x8_0_bit_2_16_node_137;
    aux_level6_ram_8x8_0_bit_2_16_node_140 = aux_level6_ram_8x8_0_bit_2_16_node_139;
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit_2_16_node_122 && !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_2_16_node_140) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_node_140; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_1_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_1_q;
    if (aux_level6_ram_8x8_0_bit_2_16_node_121 && !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q_last;
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_2_16_node_138) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_node_138; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_1_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_1_q;
    if (aux_level6_ram_8x8_0_bit_2_16_node_120 && !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q_last;
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_2_16_node_136) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_node_136; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_1_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_1_q;
    if (aux_level6_ram_8x8_0_bit_2_16_node_119 && !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q_last;
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_2_16_node_134) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_node_134; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_1_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_1_q;
    if (aux_level6_ram_8x8_0_bit_2_16_node_118 && !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q_last;
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_2_16_node_132) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_node_132; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_1_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_1_q;
    if (aux_level6_ram_8x8_0_bit_2_16_node_117 && !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q_last;
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_2_16_node_130) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_node_130; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_1_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_1_q;
    if (aux_level6_ram_8x8_0_bit_2_16_node_116 && !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q_last;
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_2_16_node_128) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_node_128; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_1_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_1_q;
    if (aux_level6_ram_8x8_0_bit_2_16_node_115 && !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q_last;
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_2_16_node_126) { 
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_2_16_node_126; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_ram_8x8_0_bit_2_16_node_22 = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_2_16_node_33 = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_2_16_node_44 = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_2_16_node_55 = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_2_16_node_66 = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_2_16_node_77 = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_2_16_node_88 = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_2_16_node_99 = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_2_16_node_26 = aux_level6_ram_8x8_0_bit_2_16_node_22;
    aux_level6_ram_8x8_0_bit_2_16_node_37 = aux_level6_ram_8x8_0_bit_2_16_node_33;
    aux_level6_ram_8x8_0_bit_2_16_node_48 = aux_level6_ram_8x8_0_bit_2_16_node_44;
    aux_level6_ram_8x8_0_bit_2_16_node_59 = aux_level6_ram_8x8_0_bit_2_16_node_55;
    aux_level6_ram_8x8_0_bit_2_16_node_70 = aux_level6_ram_8x8_0_bit_2_16_node_66;
    aux_level6_ram_8x8_0_bit_2_16_node_81 = aux_level6_ram_8x8_0_bit_2_16_node_77;
    aux_level6_ram_8x8_0_bit_2_16_node_92 = aux_level6_ram_8x8_0_bit_2_16_node_88;
    aux_level6_ram_8x8_0_bit_2_16_node_103 = aux_level6_ram_8x8_0_bit_2_16_node_99;
    aux_level6_ram_8x8_0_bit_2_16_node_141 = aux_level6_ram_8x8_0_bit_2_16_node_8;
    aux_level6_ram_8x8_0_bit_2_16_node_143 = aux_level6_ram_8x8_0_bit_2_16_node_10;
    aux_level6_ram_8x8_0_bit_2_16_node_145 = aux_level6_ram_8x8_0_bit_2_16_node_12;
    aux_level6_ram_8x8_0_bit_2_16_node_23 = aux_level6_ram_8x8_0_bit_2_16_node_22;
    aux_level6_ram_8x8_0_bit_2_16_node_27 = aux_level6_ram_8x8_0_bit_2_16_node_26;
    aux_level6_ram_8x8_0_bit_2_16_node_34 = aux_level6_ram_8x8_0_bit_2_16_node_33;
    aux_level6_ram_8x8_0_bit_2_16_node_38 = aux_level6_ram_8x8_0_bit_2_16_node_37;
    aux_level6_ram_8x8_0_bit_2_16_node_45 = aux_level6_ram_8x8_0_bit_2_16_node_44;
    aux_level6_ram_8x8_0_bit_2_16_node_49 = aux_level6_ram_8x8_0_bit_2_16_node_48;
    aux_level6_ram_8x8_0_bit_2_16_node_56 = aux_level6_ram_8x8_0_bit_2_16_node_55;
    aux_level6_ram_8x8_0_bit_2_16_node_60 = aux_level6_ram_8x8_0_bit_2_16_node_59;
    aux_level6_ram_8x8_0_bit_2_16_node_67 = aux_level6_ram_8x8_0_bit_2_16_node_66;
    aux_level6_ram_8x8_0_bit_2_16_node_71 = aux_level6_ram_8x8_0_bit_2_16_node_70;
    aux_level6_ram_8x8_0_bit_2_16_node_78 = aux_level6_ram_8x8_0_bit_2_16_node_77;
    aux_level6_ram_8x8_0_bit_2_16_node_82 = aux_level6_ram_8x8_0_bit_2_16_node_81;
    aux_level6_ram_8x8_0_bit_2_16_node_89 = aux_level6_ram_8x8_0_bit_2_16_node_88;
    aux_level6_ram_8x8_0_bit_2_16_node_93 = aux_level6_ram_8x8_0_bit_2_16_node_92;
    aux_level6_ram_8x8_0_bit_2_16_node_100 = aux_level6_ram_8x8_0_bit_2_16_node_99;
    aux_level6_ram_8x8_0_bit_2_16_node_104 = aux_level6_ram_8x8_0_bit_2_16_node_103;
    aux_level6_ram_8x8_0_bit_2_16_node_142 = aux_level6_ram_8x8_0_bit_2_16_node_141;
    aux_level6_ram_8x8_0_bit_2_16_node_144 = aux_level6_ram_8x8_0_bit_2_16_node_143;
    aux_level6_ram_8x8_0_bit_2_16_node_146 = aux_level6_ram_8x8_0_bit_2_16_node_145;
    // IC: READ
    aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_0 = aux_level6_ram_8x8_0_bit_2_16_node_27;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_1 = aux_level6_ram_8x8_0_bit_2_16_node_38;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_2 = aux_level6_ram_8x8_0_bit_2_16_node_49;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_3 = aux_level6_ram_8x8_0_bit_2_16_node_60;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_4 = aux_level6_ram_8x8_0_bit_2_16_node_71;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_5 = aux_level6_ram_8x8_0_bit_2_16_node_82;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_6 = aux_level6_ram_8x8_0_bit_2_16_node_93;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_7 = aux_level6_ram_8x8_0_bit_2_16_node_104;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_8 = aux_level6_ram_8x8_0_bit_2_16_node_142;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_9 = aux_level6_ram_8x8_0_bit_2_16_node_144;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_10 = aux_level6_ram_8x8_0_bit_2_16_node_146;
    aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_11 = HIGH;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_0 = aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_0;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_1 = aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_1;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_2 = aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_2;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_3 = aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_3;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_4 = aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_4;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_5 = aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_5;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_6 = aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_6;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_7 = aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_7;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_9 = aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_8;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_10 = aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_9;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_11 = aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_10;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_12 = aux_ic_input_level6_ram_8x8_0_bit_2_16_read_16_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_2_16_read_16_node_9 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_10 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_11 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit_2_16_read_16_mux_8 = aux_level6_ram_8x8_0_bit_2_16_read_16_node_0;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_read_16_node_9 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_10 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_11 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit_2_16_read_16_mux_8 = aux_level6_ram_8x8_0_bit_2_16_read_16_node_1;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_read_16_node_9 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_10 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_11 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit_2_16_read_16_mux_8 = aux_level6_ram_8x8_0_bit_2_16_read_16_node_2;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_read_16_node_9 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_10 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_11 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit_2_16_read_16_mux_8 = aux_level6_ram_8x8_0_bit_2_16_read_16_node_3;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_read_16_node_9 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_10 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_11 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit_2_16_read_16_mux_8 = aux_level6_ram_8x8_0_bit_2_16_read_16_node_4;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_read_16_node_9 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_10 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_11 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit_2_16_read_16_mux_8 = aux_level6_ram_8x8_0_bit_2_16_read_16_node_5;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_read_16_node_9 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_10 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_11 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit_2_16_read_16_mux_8 = aux_level6_ram_8x8_0_bit_2_16_read_16_node_6;
    } else if ((aux_level6_ram_8x8_0_bit_2_16_read_16_node_9 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_10 + (aux_level6_ram_8x8_0_bit_2_16_read_16_node_11 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit_2_16_read_16_mux_8 = aux_level6_ram_8x8_0_bit_2_16_read_16_node_7;
    } else {
        aux_level6_ram_8x8_0_bit_2_16_read_16_mux_8 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_14 = aux_level6_ram_8x8_0_bit_2_16_read_16_node_12;
    aux_level6_ram_8x8_0_bit_2_16_read_16_and_13 = aux_level6_ram_8x8_0_bit_2_16_read_16_mux_8 && aux_level6_ram_8x8_0_bit_2_16_read_16_node_14;
    aux_level6_ram_8x8_0_bit_2_16_read_16_node_15 = aux_level6_ram_8x8_0_bit_2_16_read_16_and_13;
    aux_level6_ram_8x8_0_bit_2_16_read_16_out = aux_level6_ram_8x8_0_bit_2_16_read_16_node_15;
    // End IC: READ
    aux_level6_ram_8x8_0_bit_2_16_node_24 = aux_level6_ram_8x8_0_bit_2_16_node_23;
    aux_level6_ram_8x8_0_bit_2_16_node_35 = aux_level6_ram_8x8_0_bit_2_16_node_34;
    aux_level6_ram_8x8_0_bit_2_16_node_46 = aux_level6_ram_8x8_0_bit_2_16_node_45;
    aux_level6_ram_8x8_0_bit_2_16_node_57 = aux_level6_ram_8x8_0_bit_2_16_node_56;
    aux_level6_ram_8x8_0_bit_2_16_node_68 = aux_level6_ram_8x8_0_bit_2_16_node_67;
    aux_level6_ram_8x8_0_bit_2_16_node_79 = aux_level6_ram_8x8_0_bit_2_16_node_78;
    aux_level6_ram_8x8_0_bit_2_16_node_90 = aux_level6_ram_8x8_0_bit_2_16_node_89;
    aux_level6_ram_8x8_0_bit_2_16_node_101 = aux_level6_ram_8x8_0_bit_2_16_node_100;
    aux_level6_ram_8x8_0_bit_2_16_node_25 = aux_level6_ram_8x8_0_bit_2_16_node_24;
    aux_level6_ram_8x8_0_bit_2_16_node_36 = aux_level6_ram_8x8_0_bit_2_16_node_35;
    aux_level6_ram_8x8_0_bit_2_16_node_47 = aux_level6_ram_8x8_0_bit_2_16_node_46;
    aux_level6_ram_8x8_0_bit_2_16_node_58 = aux_level6_ram_8x8_0_bit_2_16_node_57;
    aux_level6_ram_8x8_0_bit_2_16_node_69 = aux_level6_ram_8x8_0_bit_2_16_node_68;
    aux_level6_ram_8x8_0_bit_2_16_node_80 = aux_level6_ram_8x8_0_bit_2_16_node_79;
    aux_level6_ram_8x8_0_bit_2_16_node_91 = aux_level6_ram_8x8_0_bit_2_16_node_90;
    aux_level6_ram_8x8_0_bit_2_16_node_102 = aux_level6_ram_8x8_0_bit_2_16_node_101;
    aux_level6_ram_8x8_0_bit_2_16_node_147 = aux_level6_ram_8x8_0_bit_2_16_read_16_out;
    aux_level6_ram_8x8_0_bit_2_16_dataout = aux_level6_ram_8x8_0_bit_2_16_node_147;
    // End IC: BIT 2
    // IC: BIT 3
    aux_ic_input_level6_ram_8x8_0_bit_3_17_0 = aux_level6_ram_8x8_0_node_27;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_1 = aux_level6_ram_8x8_0_node_36;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_2 = aux_level6_ram_8x8_0_node_45;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_3 = aux_level6_ram_8x8_0_node_56;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_4 = aux_level6_ram_8x8_0_node_70;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_5 = aux_level6_ram_8x8_0_node_79;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_6 = aux_level6_ram_8x8_0_node_88;
    aux_level6_ram_8x8_0_bit_3_17_node_6 = aux_ic_input_level6_ram_8x8_0_bit_3_17_6;
    aux_level6_ram_8x8_0_bit_3_17_node_3 = aux_ic_input_level6_ram_8x8_0_bit_3_17_3;
    aux_level6_ram_8x8_0_bit_3_17_node_5 = aux_ic_input_level6_ram_8x8_0_bit_3_17_5;
    aux_level6_ram_8x8_0_bit_3_17_node_0 = aux_ic_input_level6_ram_8x8_0_bit_3_17_0;
    aux_level6_ram_8x8_0_bit_3_17_node_1 = aux_ic_input_level6_ram_8x8_0_bit_3_17_1;
    aux_level6_ram_8x8_0_bit_3_17_node_2 = aux_ic_input_level6_ram_8x8_0_bit_3_17_2;
    aux_level6_ram_8x8_0_bit_3_17_node_4 = aux_ic_input_level6_ram_8x8_0_bit_3_17_4;
    aux_level6_ram_8x8_0_bit_3_17_not_123 = !aux_level6_ram_8x8_0_bit_3_17_node_6;
    aux_level6_ram_8x8_0_bit_3_17_node_105 = aux_level6_ram_8x8_0_bit_3_17_node_3;
    aux_level6_ram_8x8_0_bit_3_17_node_124 = aux_level6_ram_8x8_0_bit_3_17_not_123;
    aux_level6_ram_8x8_0_bit_3_17_node_106 = aux_level6_ram_8x8_0_bit_3_17_node_105;
    aux_level6_ram_8x8_0_bit_3_17_node_114 = aux_level6_ram_8x8_0_bit_3_17_node_5;
    aux_level6_ram_8x8_0_bit_3_17_node_125 = aux_level6_ram_8x8_0_bit_3_17_node_124;
    aux_level6_ram_8x8_0_bit_3_17_node_107 = aux_level6_ram_8x8_0_bit_3_17_node_106;
    aux_level6_ram_8x8_0_bit_3_17_node_115 = aux_level6_ram_8x8_0_bit_3_17_node_114;
    aux_level6_ram_8x8_0_bit_3_17_node_127 = aux_level6_ram_8x8_0_bit_3_17_node_125;
    aux_level6_ram_8x8_0_bit_3_17_node_8 = aux_level6_ram_8x8_0_bit_3_17_node_0;
    aux_level6_ram_8x8_0_bit_3_17_node_10 = aux_level6_ram_8x8_0_bit_3_17_node_1;
    aux_level6_ram_8x8_0_bit_3_17_node_12 = aux_level6_ram_8x8_0_bit_3_17_node_2;
    aux_level6_ram_8x8_0_bit_3_17_node_14 = aux_level6_ram_8x8_0_bit_3_17_node_4;
    aux_level6_ram_8x8_0_bit_3_17_node_108 = aux_level6_ram_8x8_0_bit_3_17_node_107;
    aux_level6_ram_8x8_0_bit_3_17_node_116 = aux_level6_ram_8x8_0_bit_3_17_node_115;
    aux_level6_ram_8x8_0_bit_3_17_node_129 = aux_level6_ram_8x8_0_bit_3_17_node_127;
    aux_level6_ram_8x8_0_bit_3_17_node_9 = aux_level6_ram_8x8_0_bit_3_17_node_8;
    aux_level6_ram_8x8_0_bit_3_17_node_11 = aux_level6_ram_8x8_0_bit_3_17_node_10;
    aux_level6_ram_8x8_0_bit_3_17_node_13 = aux_level6_ram_8x8_0_bit_3_17_node_12;
    aux_level6_ram_8x8_0_bit_3_17_node_15 = aux_level6_ram_8x8_0_bit_3_17_node_14;
    aux_level6_ram_8x8_0_bit_3_17_node_109 = aux_level6_ram_8x8_0_bit_3_17_node_108;
    aux_level6_ram_8x8_0_bit_3_17_node_117 = aux_level6_ram_8x8_0_bit_3_17_node_116;
    aux_level6_ram_8x8_0_bit_3_17_node_131 = aux_level6_ram_8x8_0_bit_3_17_node_129;
    // IC: WHICH WORD
    aux_ic_input_level6_ram_8x8_0_bit_3_17_which_word_7_0 = aux_level6_ram_8x8_0_bit_3_17_node_9;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_which_word_7_1 = aux_level6_ram_8x8_0_bit_3_17_node_11;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_which_word_7_2 = aux_level6_ram_8x8_0_bit_3_17_node_13;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_which_word_7_3 = aux_level6_ram_8x8_0_bit_3_17_node_15;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_3 = aux_ic_input_level6_ram_8x8_0_bit_3_17_which_word_7_3;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit_3_17_which_word_7_0;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit_3_17_which_word_7_1;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit_3_17_which_word_7_2;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_42 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_3;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_43 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_42;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_44 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_12 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_0;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_22 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_1;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_32 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_2;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_45 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_not_13 = !aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_not_23 = !aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_not_33 = !aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_46 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_14 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_not_13;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_18 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_24 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_not_23;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_28 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_34 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_not_33;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_38 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_47 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_15 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_14;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_19 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_18;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_25 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_24;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_29 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_28;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_35 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_34;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_39 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_38;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_48 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_16 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_15;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_20 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_19;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_26 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_25;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_30 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_29;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_36 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_35;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_40 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_39;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_49 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_17 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_16;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_21 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_20;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_27 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_26;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_31 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_30;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_37 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_36;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_41 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_40;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_50 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_4 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_14 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_24 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_34 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_5 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_18 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_25 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_35 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_6 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_15 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_28 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_36 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_7 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_19 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_29 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_37 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_8 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_16 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_26 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_38 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_9 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_20 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_27 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_39 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_10 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_17 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_30 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_40 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_11 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_21 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_31 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_41 && aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_50;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_51 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_4;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_52 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_5;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_53 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_6;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_54 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_7;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_55 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_8;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_56 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_9;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_57 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_10;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_58 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_and_11;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_out0 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_51;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_out1_1 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_52;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_out2_2 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_53;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_out3_3 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_54;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_out4_4 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_55;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_out5_5 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_56;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_out6_6 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_57;
    aux_level6_ram_8x8_0_bit_3_17_which_word_7_out7_7 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_node_58;
    // End IC: WHICH WORD
    aux_level6_ram_8x8_0_bit_3_17_node_110 = aux_level6_ram_8x8_0_bit_3_17_node_109;
    aux_level6_ram_8x8_0_bit_3_17_node_118 = aux_level6_ram_8x8_0_bit_3_17_node_117;
    aux_level6_ram_8x8_0_bit_3_17_node_133 = aux_level6_ram_8x8_0_bit_3_17_node_131;
    aux_level6_ram_8x8_0_bit_3_17_node_19 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_out0;
    aux_level6_ram_8x8_0_bit_3_17_node_30 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_out1_1;
    aux_level6_ram_8x8_0_bit_3_17_node_41 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_out2_2;
    aux_level6_ram_8x8_0_bit_3_17_node_52 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_out3_3;
    aux_level6_ram_8x8_0_bit_3_17_node_63 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_out4_4;
    aux_level6_ram_8x8_0_bit_3_17_node_74 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_out5_5;
    aux_level6_ram_8x8_0_bit_3_17_node_85 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_out6_6;
    aux_level6_ram_8x8_0_bit_3_17_node_96 = aux_level6_ram_8x8_0_bit_3_17_which_word_7_out7_7;
    aux_level6_ram_8x8_0_bit_3_17_node_111 = aux_level6_ram_8x8_0_bit_3_17_node_110;
    aux_level6_ram_8x8_0_bit_3_17_node_119 = aux_level6_ram_8x8_0_bit_3_17_node_118;
    aux_level6_ram_8x8_0_bit_3_17_node_135 = aux_level6_ram_8x8_0_bit_3_17_node_133;
    aux_level6_ram_8x8_0_bit_3_17_node_20 = aux_level6_ram_8x8_0_bit_3_17_node_19;
    aux_level6_ram_8x8_0_bit_3_17_node_31 = aux_level6_ram_8x8_0_bit_3_17_node_30;
    aux_level6_ram_8x8_0_bit_3_17_node_42 = aux_level6_ram_8x8_0_bit_3_17_node_41;
    aux_level6_ram_8x8_0_bit_3_17_node_53 = aux_level6_ram_8x8_0_bit_3_17_node_52;
    aux_level6_ram_8x8_0_bit_3_17_node_64 = aux_level6_ram_8x8_0_bit_3_17_node_63;
    aux_level6_ram_8x8_0_bit_3_17_node_75 = aux_level6_ram_8x8_0_bit_3_17_node_74;
    aux_level6_ram_8x8_0_bit_3_17_node_86 = aux_level6_ram_8x8_0_bit_3_17_node_85;
    aux_level6_ram_8x8_0_bit_3_17_node_97 = aux_level6_ram_8x8_0_bit_3_17_node_96;
    aux_level6_ram_8x8_0_bit_3_17_node_112 = aux_level6_ram_8x8_0_bit_3_17_node_111;
    aux_level6_ram_8x8_0_bit_3_17_node_120 = aux_level6_ram_8x8_0_bit_3_17_node_119;
    aux_level6_ram_8x8_0_bit_3_17_node_137 = aux_level6_ram_8x8_0_bit_3_17_node_135;
    aux_level6_ram_8x8_0_bit_3_17_node_21 = aux_level6_ram_8x8_0_bit_3_17_node_20;
    aux_level6_ram_8x8_0_bit_3_17_node_32 = aux_level6_ram_8x8_0_bit_3_17_node_31;
    aux_level6_ram_8x8_0_bit_3_17_node_43 = aux_level6_ram_8x8_0_bit_3_17_node_42;
    aux_level6_ram_8x8_0_bit_3_17_node_54 = aux_level6_ram_8x8_0_bit_3_17_node_53;
    aux_level6_ram_8x8_0_bit_3_17_node_65 = aux_level6_ram_8x8_0_bit_3_17_node_64;
    aux_level6_ram_8x8_0_bit_3_17_node_76 = aux_level6_ram_8x8_0_bit_3_17_node_75;
    aux_level6_ram_8x8_0_bit_3_17_node_87 = aux_level6_ram_8x8_0_bit_3_17_node_86;
    aux_level6_ram_8x8_0_bit_3_17_node_98 = aux_level6_ram_8x8_0_bit_3_17_node_97;
    aux_level6_ram_8x8_0_bit_3_17_node_113 = aux_level6_ram_8x8_0_bit_3_17_node_112;
    aux_level6_ram_8x8_0_bit_3_17_node_121 = aux_level6_ram_8x8_0_bit_3_17_node_120;
    aux_level6_ram_8x8_0_bit_3_17_node_139 = aux_level6_ram_8x8_0_bit_3_17_node_137;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_3_17_node_21) == 0) {
        aux_level6_ram_8x8_0_bit_3_17_mux_17 = aux_level6_ram_8x8_0_bit_3_17_node_25;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_node_21) == 1) {
        aux_level6_ram_8x8_0_bit_3_17_mux_17 = aux_level6_ram_8x8_0_bit_3_17_node_113;
    } else {
        aux_level6_ram_8x8_0_bit_3_17_mux_17 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_3_17_node_32) == 0) {
        aux_level6_ram_8x8_0_bit_3_17_mux_28 = aux_level6_ram_8x8_0_bit_3_17_node_36;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_node_32) == 1) {
        aux_level6_ram_8x8_0_bit_3_17_mux_28 = aux_level6_ram_8x8_0_bit_3_17_node_112;
    } else {
        aux_level6_ram_8x8_0_bit_3_17_mux_28 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_3_17_node_43) == 0) {
        aux_level6_ram_8x8_0_bit_3_17_mux_39 = aux_level6_ram_8x8_0_bit_3_17_node_47;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_node_43) == 1) {
        aux_level6_ram_8x8_0_bit_3_17_mux_39 = aux_level6_ram_8x8_0_bit_3_17_node_111;
    } else {
        aux_level6_ram_8x8_0_bit_3_17_mux_39 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_3_17_node_54) == 0) {
        aux_level6_ram_8x8_0_bit_3_17_mux_50 = aux_level6_ram_8x8_0_bit_3_17_node_58;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_node_54) == 1) {
        aux_level6_ram_8x8_0_bit_3_17_mux_50 = aux_level6_ram_8x8_0_bit_3_17_node_110;
    } else {
        aux_level6_ram_8x8_0_bit_3_17_mux_50 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_3_17_node_65) == 0) {
        aux_level6_ram_8x8_0_bit_3_17_mux_61 = aux_level6_ram_8x8_0_bit_3_17_node_69;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_node_65) == 1) {
        aux_level6_ram_8x8_0_bit_3_17_mux_61 = aux_level6_ram_8x8_0_bit_3_17_node_109;
    } else {
        aux_level6_ram_8x8_0_bit_3_17_mux_61 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_3_17_node_76) == 0) {
        aux_level6_ram_8x8_0_bit_3_17_mux_72 = aux_level6_ram_8x8_0_bit_3_17_node_80;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_node_76) == 1) {
        aux_level6_ram_8x8_0_bit_3_17_mux_72 = aux_level6_ram_8x8_0_bit_3_17_node_108;
    } else {
        aux_level6_ram_8x8_0_bit_3_17_mux_72 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_3_17_node_87) == 0) {
        aux_level6_ram_8x8_0_bit_3_17_mux_83 = aux_level6_ram_8x8_0_bit_3_17_node_91;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_node_87) == 1) {
        aux_level6_ram_8x8_0_bit_3_17_mux_83 = aux_level6_ram_8x8_0_bit_3_17_node_107;
    } else {
        aux_level6_ram_8x8_0_bit_3_17_mux_83 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_3_17_node_98) == 0) {
        aux_level6_ram_8x8_0_bit_3_17_mux_94 = aux_level6_ram_8x8_0_bit_3_17_node_102;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_node_98) == 1) {
        aux_level6_ram_8x8_0_bit_3_17_mux_94 = aux_level6_ram_8x8_0_bit_3_17_node_106;
    } else {
        aux_level6_ram_8x8_0_bit_3_17_mux_94 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_3_17_node_122 = aux_level6_ram_8x8_0_bit_3_17_node_121;
    aux_level6_ram_8x8_0_bit_3_17_node_126 = aux_level6_ram_8x8_0_bit_3_17_node_125;
    aux_level6_ram_8x8_0_bit_3_17_node_128 = aux_level6_ram_8x8_0_bit_3_17_node_127;
    aux_level6_ram_8x8_0_bit_3_17_node_130 = aux_level6_ram_8x8_0_bit_3_17_node_129;
    aux_level6_ram_8x8_0_bit_3_17_node_132 = aux_level6_ram_8x8_0_bit_3_17_node_131;
    aux_level6_ram_8x8_0_bit_3_17_node_134 = aux_level6_ram_8x8_0_bit_3_17_node_133;
    aux_level6_ram_8x8_0_bit_3_17_node_136 = aux_level6_ram_8x8_0_bit_3_17_node_135;
    aux_level6_ram_8x8_0_bit_3_17_node_138 = aux_level6_ram_8x8_0_bit_3_17_node_137;
    aux_level6_ram_8x8_0_bit_3_17_node_140 = aux_level6_ram_8x8_0_bit_3_17_node_139;
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit_3_17_node_122 && !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_3_17_node_140) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_node_140; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_1_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_1_q;
    if (aux_level6_ram_8x8_0_bit_3_17_node_121 && !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q_last;
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_3_17_node_138) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_node_138; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_1_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_1_q;
    if (aux_level6_ram_8x8_0_bit_3_17_node_120 && !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q_last;
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_3_17_node_136) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_node_136; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_1_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_1_q;
    if (aux_level6_ram_8x8_0_bit_3_17_node_119 && !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q_last;
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_3_17_node_134) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_node_134; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_1_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_1_q;
    if (aux_level6_ram_8x8_0_bit_3_17_node_118 && !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q_last;
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_3_17_node_132) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_node_132; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_1_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_1_q;
    if (aux_level6_ram_8x8_0_bit_3_17_node_117 && !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q_last;
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_3_17_node_130) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_node_130; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_1_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_1_q;
    if (aux_level6_ram_8x8_0_bit_3_17_node_116 && !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q_last;
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_3_17_node_128) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_node_128; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_1_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_1_q;
    if (aux_level6_ram_8x8_0_bit_3_17_node_115 && !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q_last;
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_3_17_node_126) { 
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_3_17_node_126; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_ram_8x8_0_bit_3_17_node_22 = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_3_17_node_33 = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_3_17_node_44 = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_3_17_node_55 = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_3_17_node_66 = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_3_17_node_77 = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_3_17_node_88 = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_3_17_node_99 = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_3_17_node_26 = aux_level6_ram_8x8_0_bit_3_17_node_22;
    aux_level6_ram_8x8_0_bit_3_17_node_37 = aux_level6_ram_8x8_0_bit_3_17_node_33;
    aux_level6_ram_8x8_0_bit_3_17_node_48 = aux_level6_ram_8x8_0_bit_3_17_node_44;
    aux_level6_ram_8x8_0_bit_3_17_node_59 = aux_level6_ram_8x8_0_bit_3_17_node_55;
    aux_level6_ram_8x8_0_bit_3_17_node_70 = aux_level6_ram_8x8_0_bit_3_17_node_66;
    aux_level6_ram_8x8_0_bit_3_17_node_81 = aux_level6_ram_8x8_0_bit_3_17_node_77;
    aux_level6_ram_8x8_0_bit_3_17_node_92 = aux_level6_ram_8x8_0_bit_3_17_node_88;
    aux_level6_ram_8x8_0_bit_3_17_node_103 = aux_level6_ram_8x8_0_bit_3_17_node_99;
    aux_level6_ram_8x8_0_bit_3_17_node_141 = aux_level6_ram_8x8_0_bit_3_17_node_8;
    aux_level6_ram_8x8_0_bit_3_17_node_143 = aux_level6_ram_8x8_0_bit_3_17_node_10;
    aux_level6_ram_8x8_0_bit_3_17_node_145 = aux_level6_ram_8x8_0_bit_3_17_node_12;
    aux_level6_ram_8x8_0_bit_3_17_node_23 = aux_level6_ram_8x8_0_bit_3_17_node_22;
    aux_level6_ram_8x8_0_bit_3_17_node_27 = aux_level6_ram_8x8_0_bit_3_17_node_26;
    aux_level6_ram_8x8_0_bit_3_17_node_34 = aux_level6_ram_8x8_0_bit_3_17_node_33;
    aux_level6_ram_8x8_0_bit_3_17_node_38 = aux_level6_ram_8x8_0_bit_3_17_node_37;
    aux_level6_ram_8x8_0_bit_3_17_node_45 = aux_level6_ram_8x8_0_bit_3_17_node_44;
    aux_level6_ram_8x8_0_bit_3_17_node_49 = aux_level6_ram_8x8_0_bit_3_17_node_48;
    aux_level6_ram_8x8_0_bit_3_17_node_56 = aux_level6_ram_8x8_0_bit_3_17_node_55;
    aux_level6_ram_8x8_0_bit_3_17_node_60 = aux_level6_ram_8x8_0_bit_3_17_node_59;
    aux_level6_ram_8x8_0_bit_3_17_node_67 = aux_level6_ram_8x8_0_bit_3_17_node_66;
    aux_level6_ram_8x8_0_bit_3_17_node_71 = aux_level6_ram_8x8_0_bit_3_17_node_70;
    aux_level6_ram_8x8_0_bit_3_17_node_78 = aux_level6_ram_8x8_0_bit_3_17_node_77;
    aux_level6_ram_8x8_0_bit_3_17_node_82 = aux_level6_ram_8x8_0_bit_3_17_node_81;
    aux_level6_ram_8x8_0_bit_3_17_node_89 = aux_level6_ram_8x8_0_bit_3_17_node_88;
    aux_level6_ram_8x8_0_bit_3_17_node_93 = aux_level6_ram_8x8_0_bit_3_17_node_92;
    aux_level6_ram_8x8_0_bit_3_17_node_100 = aux_level6_ram_8x8_0_bit_3_17_node_99;
    aux_level6_ram_8x8_0_bit_3_17_node_104 = aux_level6_ram_8x8_0_bit_3_17_node_103;
    aux_level6_ram_8x8_0_bit_3_17_node_142 = aux_level6_ram_8x8_0_bit_3_17_node_141;
    aux_level6_ram_8x8_0_bit_3_17_node_144 = aux_level6_ram_8x8_0_bit_3_17_node_143;
    aux_level6_ram_8x8_0_bit_3_17_node_146 = aux_level6_ram_8x8_0_bit_3_17_node_145;
    // IC: READ
    aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_0 = aux_level6_ram_8x8_0_bit_3_17_node_27;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_1 = aux_level6_ram_8x8_0_bit_3_17_node_38;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_2 = aux_level6_ram_8x8_0_bit_3_17_node_49;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_3 = aux_level6_ram_8x8_0_bit_3_17_node_60;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_4 = aux_level6_ram_8x8_0_bit_3_17_node_71;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_5 = aux_level6_ram_8x8_0_bit_3_17_node_82;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_6 = aux_level6_ram_8x8_0_bit_3_17_node_93;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_7 = aux_level6_ram_8x8_0_bit_3_17_node_104;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_8 = aux_level6_ram_8x8_0_bit_3_17_node_142;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_9 = aux_level6_ram_8x8_0_bit_3_17_node_144;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_10 = aux_level6_ram_8x8_0_bit_3_17_node_146;
    aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_11 = HIGH;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_0 = aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_0;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_1 = aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_1;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_2 = aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_2;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_3 = aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_3;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_4 = aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_4;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_5 = aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_5;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_6 = aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_6;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_7 = aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_7;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_9 = aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_8;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_10 = aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_9;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_11 = aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_10;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_12 = aux_ic_input_level6_ram_8x8_0_bit_3_17_read_16_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_3_17_read_16_node_9 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_10 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_11 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit_3_17_read_16_mux_8 = aux_level6_ram_8x8_0_bit_3_17_read_16_node_0;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_read_16_node_9 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_10 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_11 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit_3_17_read_16_mux_8 = aux_level6_ram_8x8_0_bit_3_17_read_16_node_1;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_read_16_node_9 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_10 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_11 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit_3_17_read_16_mux_8 = aux_level6_ram_8x8_0_bit_3_17_read_16_node_2;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_read_16_node_9 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_10 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_11 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit_3_17_read_16_mux_8 = aux_level6_ram_8x8_0_bit_3_17_read_16_node_3;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_read_16_node_9 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_10 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_11 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit_3_17_read_16_mux_8 = aux_level6_ram_8x8_0_bit_3_17_read_16_node_4;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_read_16_node_9 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_10 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_11 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit_3_17_read_16_mux_8 = aux_level6_ram_8x8_0_bit_3_17_read_16_node_5;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_read_16_node_9 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_10 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_11 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit_3_17_read_16_mux_8 = aux_level6_ram_8x8_0_bit_3_17_read_16_node_6;
    } else if ((aux_level6_ram_8x8_0_bit_3_17_read_16_node_9 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_10 + (aux_level6_ram_8x8_0_bit_3_17_read_16_node_11 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit_3_17_read_16_mux_8 = aux_level6_ram_8x8_0_bit_3_17_read_16_node_7;
    } else {
        aux_level6_ram_8x8_0_bit_3_17_read_16_mux_8 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_14 = aux_level6_ram_8x8_0_bit_3_17_read_16_node_12;
    aux_level6_ram_8x8_0_bit_3_17_read_16_and_13 = aux_level6_ram_8x8_0_bit_3_17_read_16_mux_8 && aux_level6_ram_8x8_0_bit_3_17_read_16_node_14;
    aux_level6_ram_8x8_0_bit_3_17_read_16_node_15 = aux_level6_ram_8x8_0_bit_3_17_read_16_and_13;
    aux_level6_ram_8x8_0_bit_3_17_read_16_out = aux_level6_ram_8x8_0_bit_3_17_read_16_node_15;
    // End IC: READ
    aux_level6_ram_8x8_0_bit_3_17_node_24 = aux_level6_ram_8x8_0_bit_3_17_node_23;
    aux_level6_ram_8x8_0_bit_3_17_node_35 = aux_level6_ram_8x8_0_bit_3_17_node_34;
    aux_level6_ram_8x8_0_bit_3_17_node_46 = aux_level6_ram_8x8_0_bit_3_17_node_45;
    aux_level6_ram_8x8_0_bit_3_17_node_57 = aux_level6_ram_8x8_0_bit_3_17_node_56;
    aux_level6_ram_8x8_0_bit_3_17_node_68 = aux_level6_ram_8x8_0_bit_3_17_node_67;
    aux_level6_ram_8x8_0_bit_3_17_node_79 = aux_level6_ram_8x8_0_bit_3_17_node_78;
    aux_level6_ram_8x8_0_bit_3_17_node_90 = aux_level6_ram_8x8_0_bit_3_17_node_89;
    aux_level6_ram_8x8_0_bit_3_17_node_101 = aux_level6_ram_8x8_0_bit_3_17_node_100;
    aux_level6_ram_8x8_0_bit_3_17_node_25 = aux_level6_ram_8x8_0_bit_3_17_node_24;
    aux_level6_ram_8x8_0_bit_3_17_node_36 = aux_level6_ram_8x8_0_bit_3_17_node_35;
    aux_level6_ram_8x8_0_bit_3_17_node_47 = aux_level6_ram_8x8_0_bit_3_17_node_46;
    aux_level6_ram_8x8_0_bit_3_17_node_58 = aux_level6_ram_8x8_0_bit_3_17_node_57;
    aux_level6_ram_8x8_0_bit_3_17_node_69 = aux_level6_ram_8x8_0_bit_3_17_node_68;
    aux_level6_ram_8x8_0_bit_3_17_node_80 = aux_level6_ram_8x8_0_bit_3_17_node_79;
    aux_level6_ram_8x8_0_bit_3_17_node_91 = aux_level6_ram_8x8_0_bit_3_17_node_90;
    aux_level6_ram_8x8_0_bit_3_17_node_102 = aux_level6_ram_8x8_0_bit_3_17_node_101;
    aux_level6_ram_8x8_0_bit_3_17_node_147 = aux_level6_ram_8x8_0_bit_3_17_read_16_out;
    aux_level6_ram_8x8_0_bit_3_17_dataout = aux_level6_ram_8x8_0_bit_3_17_node_147;
    // End IC: BIT 3
    // IC: BIT 4
    aux_ic_input_level6_ram_8x8_0_bit_4_18_0 = aux_level6_ram_8x8_0_node_26;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_1 = aux_level6_ram_8x8_0_node_35;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_2 = aux_level6_ram_8x8_0_node_44;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_3 = aux_level6_ram_8x8_0_node_58;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_4 = aux_level6_ram_8x8_0_node_69;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_5 = aux_level6_ram_8x8_0_node_78;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_6 = aux_level6_ram_8x8_0_node_87;
    aux_level6_ram_8x8_0_bit_4_18_node_6 = aux_ic_input_level6_ram_8x8_0_bit_4_18_6;
    aux_level6_ram_8x8_0_bit_4_18_node_3 = aux_ic_input_level6_ram_8x8_0_bit_4_18_3;
    aux_level6_ram_8x8_0_bit_4_18_node_5 = aux_ic_input_level6_ram_8x8_0_bit_4_18_5;
    aux_level6_ram_8x8_0_bit_4_18_node_0 = aux_ic_input_level6_ram_8x8_0_bit_4_18_0;
    aux_level6_ram_8x8_0_bit_4_18_node_1 = aux_ic_input_level6_ram_8x8_0_bit_4_18_1;
    aux_level6_ram_8x8_0_bit_4_18_node_2 = aux_ic_input_level6_ram_8x8_0_bit_4_18_2;
    aux_level6_ram_8x8_0_bit_4_18_node_4 = aux_ic_input_level6_ram_8x8_0_bit_4_18_4;
    aux_level6_ram_8x8_0_bit_4_18_not_123 = !aux_level6_ram_8x8_0_bit_4_18_node_6;
    aux_level6_ram_8x8_0_bit_4_18_node_105 = aux_level6_ram_8x8_0_bit_4_18_node_3;
    aux_level6_ram_8x8_0_bit_4_18_node_124 = aux_level6_ram_8x8_0_bit_4_18_not_123;
    aux_level6_ram_8x8_0_bit_4_18_node_106 = aux_level6_ram_8x8_0_bit_4_18_node_105;
    aux_level6_ram_8x8_0_bit_4_18_node_114 = aux_level6_ram_8x8_0_bit_4_18_node_5;
    aux_level6_ram_8x8_0_bit_4_18_node_125 = aux_level6_ram_8x8_0_bit_4_18_node_124;
    aux_level6_ram_8x8_0_bit_4_18_node_107 = aux_level6_ram_8x8_0_bit_4_18_node_106;
    aux_level6_ram_8x8_0_bit_4_18_node_115 = aux_level6_ram_8x8_0_bit_4_18_node_114;
    aux_level6_ram_8x8_0_bit_4_18_node_127 = aux_level6_ram_8x8_0_bit_4_18_node_125;
    aux_level6_ram_8x8_0_bit_4_18_node_8 = aux_level6_ram_8x8_0_bit_4_18_node_0;
    aux_level6_ram_8x8_0_bit_4_18_node_10 = aux_level6_ram_8x8_0_bit_4_18_node_1;
    aux_level6_ram_8x8_0_bit_4_18_node_12 = aux_level6_ram_8x8_0_bit_4_18_node_2;
    aux_level6_ram_8x8_0_bit_4_18_node_14 = aux_level6_ram_8x8_0_bit_4_18_node_4;
    aux_level6_ram_8x8_0_bit_4_18_node_108 = aux_level6_ram_8x8_0_bit_4_18_node_107;
    aux_level6_ram_8x8_0_bit_4_18_node_116 = aux_level6_ram_8x8_0_bit_4_18_node_115;
    aux_level6_ram_8x8_0_bit_4_18_node_129 = aux_level6_ram_8x8_0_bit_4_18_node_127;
    aux_level6_ram_8x8_0_bit_4_18_node_9 = aux_level6_ram_8x8_0_bit_4_18_node_8;
    aux_level6_ram_8x8_0_bit_4_18_node_11 = aux_level6_ram_8x8_0_bit_4_18_node_10;
    aux_level6_ram_8x8_0_bit_4_18_node_13 = aux_level6_ram_8x8_0_bit_4_18_node_12;
    aux_level6_ram_8x8_0_bit_4_18_node_15 = aux_level6_ram_8x8_0_bit_4_18_node_14;
    aux_level6_ram_8x8_0_bit_4_18_node_109 = aux_level6_ram_8x8_0_bit_4_18_node_108;
    aux_level6_ram_8x8_0_bit_4_18_node_117 = aux_level6_ram_8x8_0_bit_4_18_node_116;
    aux_level6_ram_8x8_0_bit_4_18_node_131 = aux_level6_ram_8x8_0_bit_4_18_node_129;
    // IC: WHICH WORD
    aux_ic_input_level6_ram_8x8_0_bit_4_18_which_word_7_0 = aux_level6_ram_8x8_0_bit_4_18_node_9;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_which_word_7_1 = aux_level6_ram_8x8_0_bit_4_18_node_11;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_which_word_7_2 = aux_level6_ram_8x8_0_bit_4_18_node_13;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_which_word_7_3 = aux_level6_ram_8x8_0_bit_4_18_node_15;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_3 = aux_ic_input_level6_ram_8x8_0_bit_4_18_which_word_7_3;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit_4_18_which_word_7_0;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit_4_18_which_word_7_1;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit_4_18_which_word_7_2;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_42 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_3;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_43 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_42;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_44 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_12 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_0;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_22 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_1;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_32 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_2;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_45 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_not_13 = !aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_not_23 = !aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_not_33 = !aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_46 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_14 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_not_13;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_18 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_24 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_not_23;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_28 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_34 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_not_33;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_38 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_47 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_15 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_14;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_19 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_18;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_25 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_24;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_29 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_28;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_35 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_34;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_39 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_38;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_48 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_16 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_15;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_20 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_19;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_26 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_25;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_30 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_29;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_36 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_35;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_40 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_39;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_49 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_17 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_16;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_21 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_20;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_27 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_26;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_31 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_30;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_37 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_36;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_41 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_40;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_50 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_4 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_14 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_24 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_34 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_5 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_18 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_25 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_35 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_6 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_15 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_28 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_36 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_7 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_19 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_29 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_37 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_8 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_16 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_26 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_38 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_9 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_20 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_27 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_39 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_10 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_17 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_30 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_40 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_11 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_21 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_31 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_41 && aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_50;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_51 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_4;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_52 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_5;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_53 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_6;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_54 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_7;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_55 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_8;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_56 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_9;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_57 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_10;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_58 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_and_11;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_out0 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_51;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_out1_1 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_52;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_out2_2 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_53;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_out3_3 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_54;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_out4_4 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_55;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_out5_5 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_56;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_out6_6 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_57;
    aux_level6_ram_8x8_0_bit_4_18_which_word_7_out7_7 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_node_58;
    // End IC: WHICH WORD
    aux_level6_ram_8x8_0_bit_4_18_node_110 = aux_level6_ram_8x8_0_bit_4_18_node_109;
    aux_level6_ram_8x8_0_bit_4_18_node_118 = aux_level6_ram_8x8_0_bit_4_18_node_117;
    aux_level6_ram_8x8_0_bit_4_18_node_133 = aux_level6_ram_8x8_0_bit_4_18_node_131;
    aux_level6_ram_8x8_0_bit_4_18_node_19 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_out0;
    aux_level6_ram_8x8_0_bit_4_18_node_30 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_out1_1;
    aux_level6_ram_8x8_0_bit_4_18_node_41 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_out2_2;
    aux_level6_ram_8x8_0_bit_4_18_node_52 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_out3_3;
    aux_level6_ram_8x8_0_bit_4_18_node_63 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_out4_4;
    aux_level6_ram_8x8_0_bit_4_18_node_74 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_out5_5;
    aux_level6_ram_8x8_0_bit_4_18_node_85 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_out6_6;
    aux_level6_ram_8x8_0_bit_4_18_node_96 = aux_level6_ram_8x8_0_bit_4_18_which_word_7_out7_7;
    aux_level6_ram_8x8_0_bit_4_18_node_111 = aux_level6_ram_8x8_0_bit_4_18_node_110;
    aux_level6_ram_8x8_0_bit_4_18_node_119 = aux_level6_ram_8x8_0_bit_4_18_node_118;
    aux_level6_ram_8x8_0_bit_4_18_node_135 = aux_level6_ram_8x8_0_bit_4_18_node_133;
    aux_level6_ram_8x8_0_bit_4_18_node_20 = aux_level6_ram_8x8_0_bit_4_18_node_19;
    aux_level6_ram_8x8_0_bit_4_18_node_31 = aux_level6_ram_8x8_0_bit_4_18_node_30;
    aux_level6_ram_8x8_0_bit_4_18_node_42 = aux_level6_ram_8x8_0_bit_4_18_node_41;
    aux_level6_ram_8x8_0_bit_4_18_node_53 = aux_level6_ram_8x8_0_bit_4_18_node_52;
    aux_level6_ram_8x8_0_bit_4_18_node_64 = aux_level6_ram_8x8_0_bit_4_18_node_63;
    aux_level6_ram_8x8_0_bit_4_18_node_75 = aux_level6_ram_8x8_0_bit_4_18_node_74;
    aux_level6_ram_8x8_0_bit_4_18_node_86 = aux_level6_ram_8x8_0_bit_4_18_node_85;
    aux_level6_ram_8x8_0_bit_4_18_node_97 = aux_level6_ram_8x8_0_bit_4_18_node_96;
    aux_level6_ram_8x8_0_bit_4_18_node_112 = aux_level6_ram_8x8_0_bit_4_18_node_111;
    aux_level6_ram_8x8_0_bit_4_18_node_120 = aux_level6_ram_8x8_0_bit_4_18_node_119;
    aux_level6_ram_8x8_0_bit_4_18_node_137 = aux_level6_ram_8x8_0_bit_4_18_node_135;
    aux_level6_ram_8x8_0_bit_4_18_node_21 = aux_level6_ram_8x8_0_bit_4_18_node_20;
    aux_level6_ram_8x8_0_bit_4_18_node_32 = aux_level6_ram_8x8_0_bit_4_18_node_31;
    aux_level6_ram_8x8_0_bit_4_18_node_43 = aux_level6_ram_8x8_0_bit_4_18_node_42;
    aux_level6_ram_8x8_0_bit_4_18_node_54 = aux_level6_ram_8x8_0_bit_4_18_node_53;
    aux_level6_ram_8x8_0_bit_4_18_node_65 = aux_level6_ram_8x8_0_bit_4_18_node_64;
    aux_level6_ram_8x8_0_bit_4_18_node_76 = aux_level6_ram_8x8_0_bit_4_18_node_75;
    aux_level6_ram_8x8_0_bit_4_18_node_87 = aux_level6_ram_8x8_0_bit_4_18_node_86;
    aux_level6_ram_8x8_0_bit_4_18_node_98 = aux_level6_ram_8x8_0_bit_4_18_node_97;
    aux_level6_ram_8x8_0_bit_4_18_node_113 = aux_level6_ram_8x8_0_bit_4_18_node_112;
    aux_level6_ram_8x8_0_bit_4_18_node_121 = aux_level6_ram_8x8_0_bit_4_18_node_120;
    aux_level6_ram_8x8_0_bit_4_18_node_139 = aux_level6_ram_8x8_0_bit_4_18_node_137;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_4_18_node_21) == 0) {
        aux_level6_ram_8x8_0_bit_4_18_mux_17 = aux_level6_ram_8x8_0_bit_4_18_node_25;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_node_21) == 1) {
        aux_level6_ram_8x8_0_bit_4_18_mux_17 = aux_level6_ram_8x8_0_bit_4_18_node_113;
    } else {
        aux_level6_ram_8x8_0_bit_4_18_mux_17 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_4_18_node_32) == 0) {
        aux_level6_ram_8x8_0_bit_4_18_mux_28 = aux_level6_ram_8x8_0_bit_4_18_node_36;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_node_32) == 1) {
        aux_level6_ram_8x8_0_bit_4_18_mux_28 = aux_level6_ram_8x8_0_bit_4_18_node_112;
    } else {
        aux_level6_ram_8x8_0_bit_4_18_mux_28 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_4_18_node_43) == 0) {
        aux_level6_ram_8x8_0_bit_4_18_mux_39 = aux_level6_ram_8x8_0_bit_4_18_node_47;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_node_43) == 1) {
        aux_level6_ram_8x8_0_bit_4_18_mux_39 = aux_level6_ram_8x8_0_bit_4_18_node_111;
    } else {
        aux_level6_ram_8x8_0_bit_4_18_mux_39 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_4_18_node_54) == 0) {
        aux_level6_ram_8x8_0_bit_4_18_mux_50 = aux_level6_ram_8x8_0_bit_4_18_node_58;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_node_54) == 1) {
        aux_level6_ram_8x8_0_bit_4_18_mux_50 = aux_level6_ram_8x8_0_bit_4_18_node_110;
    } else {
        aux_level6_ram_8x8_0_bit_4_18_mux_50 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_4_18_node_65) == 0) {
        aux_level6_ram_8x8_0_bit_4_18_mux_61 = aux_level6_ram_8x8_0_bit_4_18_node_69;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_node_65) == 1) {
        aux_level6_ram_8x8_0_bit_4_18_mux_61 = aux_level6_ram_8x8_0_bit_4_18_node_109;
    } else {
        aux_level6_ram_8x8_0_bit_4_18_mux_61 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_4_18_node_76) == 0) {
        aux_level6_ram_8x8_0_bit_4_18_mux_72 = aux_level6_ram_8x8_0_bit_4_18_node_80;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_node_76) == 1) {
        aux_level6_ram_8x8_0_bit_4_18_mux_72 = aux_level6_ram_8x8_0_bit_4_18_node_108;
    } else {
        aux_level6_ram_8x8_0_bit_4_18_mux_72 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_4_18_node_87) == 0) {
        aux_level6_ram_8x8_0_bit_4_18_mux_83 = aux_level6_ram_8x8_0_bit_4_18_node_91;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_node_87) == 1) {
        aux_level6_ram_8x8_0_bit_4_18_mux_83 = aux_level6_ram_8x8_0_bit_4_18_node_107;
    } else {
        aux_level6_ram_8x8_0_bit_4_18_mux_83 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_4_18_node_98) == 0) {
        aux_level6_ram_8x8_0_bit_4_18_mux_94 = aux_level6_ram_8x8_0_bit_4_18_node_102;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_node_98) == 1) {
        aux_level6_ram_8x8_0_bit_4_18_mux_94 = aux_level6_ram_8x8_0_bit_4_18_node_106;
    } else {
        aux_level6_ram_8x8_0_bit_4_18_mux_94 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_4_18_node_122 = aux_level6_ram_8x8_0_bit_4_18_node_121;
    aux_level6_ram_8x8_0_bit_4_18_node_126 = aux_level6_ram_8x8_0_bit_4_18_node_125;
    aux_level6_ram_8x8_0_bit_4_18_node_128 = aux_level6_ram_8x8_0_bit_4_18_node_127;
    aux_level6_ram_8x8_0_bit_4_18_node_130 = aux_level6_ram_8x8_0_bit_4_18_node_129;
    aux_level6_ram_8x8_0_bit_4_18_node_132 = aux_level6_ram_8x8_0_bit_4_18_node_131;
    aux_level6_ram_8x8_0_bit_4_18_node_134 = aux_level6_ram_8x8_0_bit_4_18_node_133;
    aux_level6_ram_8x8_0_bit_4_18_node_136 = aux_level6_ram_8x8_0_bit_4_18_node_135;
    aux_level6_ram_8x8_0_bit_4_18_node_138 = aux_level6_ram_8x8_0_bit_4_18_node_137;
    aux_level6_ram_8x8_0_bit_4_18_node_140 = aux_level6_ram_8x8_0_bit_4_18_node_139;
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit_4_18_node_122 && !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_4_18_node_140) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_node_140; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_1_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_1_q;
    if (aux_level6_ram_8x8_0_bit_4_18_node_121 && !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q_last;
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_4_18_node_138) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_node_138; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_1_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_1_q;
    if (aux_level6_ram_8x8_0_bit_4_18_node_120 && !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q_last;
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_4_18_node_136) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_node_136; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_1_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_1_q;
    if (aux_level6_ram_8x8_0_bit_4_18_node_119 && !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q_last;
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_4_18_node_134) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_node_134; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_1_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_1_q;
    if (aux_level6_ram_8x8_0_bit_4_18_node_118 && !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q_last;
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_4_18_node_132) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_node_132; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_1_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_1_q;
    if (aux_level6_ram_8x8_0_bit_4_18_node_117 && !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q_last;
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_4_18_node_130) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_node_130; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_1_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_1_q;
    if (aux_level6_ram_8x8_0_bit_4_18_node_116 && !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q_last;
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_4_18_node_128) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_node_128; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_1_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_1_q;
    if (aux_level6_ram_8x8_0_bit_4_18_node_115 && !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q_last;
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_4_18_node_126) { 
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_4_18_node_126; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_ram_8x8_0_bit_4_18_node_22 = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_4_18_node_33 = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_4_18_node_44 = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_4_18_node_55 = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_4_18_node_66 = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_4_18_node_77 = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_4_18_node_88 = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_4_18_node_99 = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_4_18_node_26 = aux_level6_ram_8x8_0_bit_4_18_node_22;
    aux_level6_ram_8x8_0_bit_4_18_node_37 = aux_level6_ram_8x8_0_bit_4_18_node_33;
    aux_level6_ram_8x8_0_bit_4_18_node_48 = aux_level6_ram_8x8_0_bit_4_18_node_44;
    aux_level6_ram_8x8_0_bit_4_18_node_59 = aux_level6_ram_8x8_0_bit_4_18_node_55;
    aux_level6_ram_8x8_0_bit_4_18_node_70 = aux_level6_ram_8x8_0_bit_4_18_node_66;
    aux_level6_ram_8x8_0_bit_4_18_node_81 = aux_level6_ram_8x8_0_bit_4_18_node_77;
    aux_level6_ram_8x8_0_bit_4_18_node_92 = aux_level6_ram_8x8_0_bit_4_18_node_88;
    aux_level6_ram_8x8_0_bit_4_18_node_103 = aux_level6_ram_8x8_0_bit_4_18_node_99;
    aux_level6_ram_8x8_0_bit_4_18_node_141 = aux_level6_ram_8x8_0_bit_4_18_node_8;
    aux_level6_ram_8x8_0_bit_4_18_node_143 = aux_level6_ram_8x8_0_bit_4_18_node_10;
    aux_level6_ram_8x8_0_bit_4_18_node_145 = aux_level6_ram_8x8_0_bit_4_18_node_12;
    aux_level6_ram_8x8_0_bit_4_18_node_23 = aux_level6_ram_8x8_0_bit_4_18_node_22;
    aux_level6_ram_8x8_0_bit_4_18_node_27 = aux_level6_ram_8x8_0_bit_4_18_node_26;
    aux_level6_ram_8x8_0_bit_4_18_node_34 = aux_level6_ram_8x8_0_bit_4_18_node_33;
    aux_level6_ram_8x8_0_bit_4_18_node_38 = aux_level6_ram_8x8_0_bit_4_18_node_37;
    aux_level6_ram_8x8_0_bit_4_18_node_45 = aux_level6_ram_8x8_0_bit_4_18_node_44;
    aux_level6_ram_8x8_0_bit_4_18_node_49 = aux_level6_ram_8x8_0_bit_4_18_node_48;
    aux_level6_ram_8x8_0_bit_4_18_node_56 = aux_level6_ram_8x8_0_bit_4_18_node_55;
    aux_level6_ram_8x8_0_bit_4_18_node_60 = aux_level6_ram_8x8_0_bit_4_18_node_59;
    aux_level6_ram_8x8_0_bit_4_18_node_67 = aux_level6_ram_8x8_0_bit_4_18_node_66;
    aux_level6_ram_8x8_0_bit_4_18_node_71 = aux_level6_ram_8x8_0_bit_4_18_node_70;
    aux_level6_ram_8x8_0_bit_4_18_node_78 = aux_level6_ram_8x8_0_bit_4_18_node_77;
    aux_level6_ram_8x8_0_bit_4_18_node_82 = aux_level6_ram_8x8_0_bit_4_18_node_81;
    aux_level6_ram_8x8_0_bit_4_18_node_89 = aux_level6_ram_8x8_0_bit_4_18_node_88;
    aux_level6_ram_8x8_0_bit_4_18_node_93 = aux_level6_ram_8x8_0_bit_4_18_node_92;
    aux_level6_ram_8x8_0_bit_4_18_node_100 = aux_level6_ram_8x8_0_bit_4_18_node_99;
    aux_level6_ram_8x8_0_bit_4_18_node_104 = aux_level6_ram_8x8_0_bit_4_18_node_103;
    aux_level6_ram_8x8_0_bit_4_18_node_142 = aux_level6_ram_8x8_0_bit_4_18_node_141;
    aux_level6_ram_8x8_0_bit_4_18_node_144 = aux_level6_ram_8x8_0_bit_4_18_node_143;
    aux_level6_ram_8x8_0_bit_4_18_node_146 = aux_level6_ram_8x8_0_bit_4_18_node_145;
    // IC: READ
    aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_0 = aux_level6_ram_8x8_0_bit_4_18_node_27;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_1 = aux_level6_ram_8x8_0_bit_4_18_node_38;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_2 = aux_level6_ram_8x8_0_bit_4_18_node_49;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_3 = aux_level6_ram_8x8_0_bit_4_18_node_60;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_4 = aux_level6_ram_8x8_0_bit_4_18_node_71;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_5 = aux_level6_ram_8x8_0_bit_4_18_node_82;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_6 = aux_level6_ram_8x8_0_bit_4_18_node_93;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_7 = aux_level6_ram_8x8_0_bit_4_18_node_104;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_8 = aux_level6_ram_8x8_0_bit_4_18_node_142;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_9 = aux_level6_ram_8x8_0_bit_4_18_node_144;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_10 = aux_level6_ram_8x8_0_bit_4_18_node_146;
    aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_11 = HIGH;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_0 = aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_0;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_1 = aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_1;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_2 = aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_2;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_3 = aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_3;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_4 = aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_4;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_5 = aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_5;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_6 = aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_6;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_7 = aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_7;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_9 = aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_8;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_10 = aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_9;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_11 = aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_10;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_12 = aux_ic_input_level6_ram_8x8_0_bit_4_18_read_16_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_4_18_read_16_node_9 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_10 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_11 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit_4_18_read_16_mux_8 = aux_level6_ram_8x8_0_bit_4_18_read_16_node_0;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_read_16_node_9 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_10 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_11 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit_4_18_read_16_mux_8 = aux_level6_ram_8x8_0_bit_4_18_read_16_node_1;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_read_16_node_9 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_10 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_11 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit_4_18_read_16_mux_8 = aux_level6_ram_8x8_0_bit_4_18_read_16_node_2;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_read_16_node_9 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_10 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_11 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit_4_18_read_16_mux_8 = aux_level6_ram_8x8_0_bit_4_18_read_16_node_3;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_read_16_node_9 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_10 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_11 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit_4_18_read_16_mux_8 = aux_level6_ram_8x8_0_bit_4_18_read_16_node_4;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_read_16_node_9 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_10 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_11 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit_4_18_read_16_mux_8 = aux_level6_ram_8x8_0_bit_4_18_read_16_node_5;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_read_16_node_9 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_10 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_11 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit_4_18_read_16_mux_8 = aux_level6_ram_8x8_0_bit_4_18_read_16_node_6;
    } else if ((aux_level6_ram_8x8_0_bit_4_18_read_16_node_9 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_10 + (aux_level6_ram_8x8_0_bit_4_18_read_16_node_11 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit_4_18_read_16_mux_8 = aux_level6_ram_8x8_0_bit_4_18_read_16_node_7;
    } else {
        aux_level6_ram_8x8_0_bit_4_18_read_16_mux_8 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_14 = aux_level6_ram_8x8_0_bit_4_18_read_16_node_12;
    aux_level6_ram_8x8_0_bit_4_18_read_16_and_13 = aux_level6_ram_8x8_0_bit_4_18_read_16_mux_8 && aux_level6_ram_8x8_0_bit_4_18_read_16_node_14;
    aux_level6_ram_8x8_0_bit_4_18_read_16_node_15 = aux_level6_ram_8x8_0_bit_4_18_read_16_and_13;
    aux_level6_ram_8x8_0_bit_4_18_read_16_out = aux_level6_ram_8x8_0_bit_4_18_read_16_node_15;
    // End IC: READ
    aux_level6_ram_8x8_0_bit_4_18_node_24 = aux_level6_ram_8x8_0_bit_4_18_node_23;
    aux_level6_ram_8x8_0_bit_4_18_node_35 = aux_level6_ram_8x8_0_bit_4_18_node_34;
    aux_level6_ram_8x8_0_bit_4_18_node_46 = aux_level6_ram_8x8_0_bit_4_18_node_45;
    aux_level6_ram_8x8_0_bit_4_18_node_57 = aux_level6_ram_8x8_0_bit_4_18_node_56;
    aux_level6_ram_8x8_0_bit_4_18_node_68 = aux_level6_ram_8x8_0_bit_4_18_node_67;
    aux_level6_ram_8x8_0_bit_4_18_node_79 = aux_level6_ram_8x8_0_bit_4_18_node_78;
    aux_level6_ram_8x8_0_bit_4_18_node_90 = aux_level6_ram_8x8_0_bit_4_18_node_89;
    aux_level6_ram_8x8_0_bit_4_18_node_101 = aux_level6_ram_8x8_0_bit_4_18_node_100;
    aux_level6_ram_8x8_0_bit_4_18_node_25 = aux_level6_ram_8x8_0_bit_4_18_node_24;
    aux_level6_ram_8x8_0_bit_4_18_node_36 = aux_level6_ram_8x8_0_bit_4_18_node_35;
    aux_level6_ram_8x8_0_bit_4_18_node_47 = aux_level6_ram_8x8_0_bit_4_18_node_46;
    aux_level6_ram_8x8_0_bit_4_18_node_58 = aux_level6_ram_8x8_0_bit_4_18_node_57;
    aux_level6_ram_8x8_0_bit_4_18_node_69 = aux_level6_ram_8x8_0_bit_4_18_node_68;
    aux_level6_ram_8x8_0_bit_4_18_node_80 = aux_level6_ram_8x8_0_bit_4_18_node_79;
    aux_level6_ram_8x8_0_bit_4_18_node_91 = aux_level6_ram_8x8_0_bit_4_18_node_90;
    aux_level6_ram_8x8_0_bit_4_18_node_102 = aux_level6_ram_8x8_0_bit_4_18_node_101;
    aux_level6_ram_8x8_0_bit_4_18_node_147 = aux_level6_ram_8x8_0_bit_4_18_read_16_out;
    aux_level6_ram_8x8_0_bit_4_18_dataout = aux_level6_ram_8x8_0_bit_4_18_node_147;
    // End IC: BIT 4
    // IC: BIT 5
    aux_ic_input_level6_ram_8x8_0_bit_5_19_0 = aux_level6_ram_8x8_0_node_25;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_1 = aux_level6_ram_8x8_0_node_34;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_2 = aux_level6_ram_8x8_0_node_43;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_3 = aux_level6_ram_8x8_0_node_60;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_4 = aux_level6_ram_8x8_0_node_68;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_5 = aux_level6_ram_8x8_0_node_77;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_6 = aux_level6_ram_8x8_0_node_86;
    aux_level6_ram_8x8_0_bit_5_19_node_6 = aux_ic_input_level6_ram_8x8_0_bit_5_19_6;
    aux_level6_ram_8x8_0_bit_5_19_node_3 = aux_ic_input_level6_ram_8x8_0_bit_5_19_3;
    aux_level6_ram_8x8_0_bit_5_19_node_5 = aux_ic_input_level6_ram_8x8_0_bit_5_19_5;
    aux_level6_ram_8x8_0_bit_5_19_node_0 = aux_ic_input_level6_ram_8x8_0_bit_5_19_0;
    aux_level6_ram_8x8_0_bit_5_19_node_1 = aux_ic_input_level6_ram_8x8_0_bit_5_19_1;
    aux_level6_ram_8x8_0_bit_5_19_node_2 = aux_ic_input_level6_ram_8x8_0_bit_5_19_2;
    aux_level6_ram_8x8_0_bit_5_19_node_4 = aux_ic_input_level6_ram_8x8_0_bit_5_19_4;
    aux_level6_ram_8x8_0_bit_5_19_not_123 = !aux_level6_ram_8x8_0_bit_5_19_node_6;
    aux_level6_ram_8x8_0_bit_5_19_node_105 = aux_level6_ram_8x8_0_bit_5_19_node_3;
    aux_level6_ram_8x8_0_bit_5_19_node_124 = aux_level6_ram_8x8_0_bit_5_19_not_123;
    aux_level6_ram_8x8_0_bit_5_19_node_106 = aux_level6_ram_8x8_0_bit_5_19_node_105;
    aux_level6_ram_8x8_0_bit_5_19_node_114 = aux_level6_ram_8x8_0_bit_5_19_node_5;
    aux_level6_ram_8x8_0_bit_5_19_node_125 = aux_level6_ram_8x8_0_bit_5_19_node_124;
    aux_level6_ram_8x8_0_bit_5_19_node_107 = aux_level6_ram_8x8_0_bit_5_19_node_106;
    aux_level6_ram_8x8_0_bit_5_19_node_115 = aux_level6_ram_8x8_0_bit_5_19_node_114;
    aux_level6_ram_8x8_0_bit_5_19_node_127 = aux_level6_ram_8x8_0_bit_5_19_node_125;
    aux_level6_ram_8x8_0_bit_5_19_node_8 = aux_level6_ram_8x8_0_bit_5_19_node_0;
    aux_level6_ram_8x8_0_bit_5_19_node_10 = aux_level6_ram_8x8_0_bit_5_19_node_1;
    aux_level6_ram_8x8_0_bit_5_19_node_12 = aux_level6_ram_8x8_0_bit_5_19_node_2;
    aux_level6_ram_8x8_0_bit_5_19_node_14 = aux_level6_ram_8x8_0_bit_5_19_node_4;
    aux_level6_ram_8x8_0_bit_5_19_node_108 = aux_level6_ram_8x8_0_bit_5_19_node_107;
    aux_level6_ram_8x8_0_bit_5_19_node_116 = aux_level6_ram_8x8_0_bit_5_19_node_115;
    aux_level6_ram_8x8_0_bit_5_19_node_129 = aux_level6_ram_8x8_0_bit_5_19_node_127;
    aux_level6_ram_8x8_0_bit_5_19_node_9 = aux_level6_ram_8x8_0_bit_5_19_node_8;
    aux_level6_ram_8x8_0_bit_5_19_node_11 = aux_level6_ram_8x8_0_bit_5_19_node_10;
    aux_level6_ram_8x8_0_bit_5_19_node_13 = aux_level6_ram_8x8_0_bit_5_19_node_12;
    aux_level6_ram_8x8_0_bit_5_19_node_15 = aux_level6_ram_8x8_0_bit_5_19_node_14;
    aux_level6_ram_8x8_0_bit_5_19_node_109 = aux_level6_ram_8x8_0_bit_5_19_node_108;
    aux_level6_ram_8x8_0_bit_5_19_node_117 = aux_level6_ram_8x8_0_bit_5_19_node_116;
    aux_level6_ram_8x8_0_bit_5_19_node_131 = aux_level6_ram_8x8_0_bit_5_19_node_129;
    // IC: WHICH WORD
    aux_ic_input_level6_ram_8x8_0_bit_5_19_which_word_7_0 = aux_level6_ram_8x8_0_bit_5_19_node_9;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_which_word_7_1 = aux_level6_ram_8x8_0_bit_5_19_node_11;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_which_word_7_2 = aux_level6_ram_8x8_0_bit_5_19_node_13;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_which_word_7_3 = aux_level6_ram_8x8_0_bit_5_19_node_15;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_3 = aux_ic_input_level6_ram_8x8_0_bit_5_19_which_word_7_3;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit_5_19_which_word_7_0;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit_5_19_which_word_7_1;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit_5_19_which_word_7_2;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_42 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_3;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_43 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_42;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_44 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_12 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_0;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_22 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_1;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_32 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_2;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_45 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_not_13 = !aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_not_23 = !aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_not_33 = !aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_46 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_14 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_not_13;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_18 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_24 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_not_23;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_28 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_34 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_not_33;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_38 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_47 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_15 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_14;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_19 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_18;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_25 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_24;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_29 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_28;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_35 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_34;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_39 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_38;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_48 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_16 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_15;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_20 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_19;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_26 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_25;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_30 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_29;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_36 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_35;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_40 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_39;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_49 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_17 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_16;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_21 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_20;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_27 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_26;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_31 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_30;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_37 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_36;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_41 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_40;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_50 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_4 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_14 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_24 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_34 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_5 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_18 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_25 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_35 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_6 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_15 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_28 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_36 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_7 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_19 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_29 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_37 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_8 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_16 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_26 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_38 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_9 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_20 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_27 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_39 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_10 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_17 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_30 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_40 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_11 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_21 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_31 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_41 && aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_50;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_51 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_4;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_52 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_5;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_53 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_6;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_54 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_7;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_55 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_8;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_56 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_9;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_57 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_10;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_58 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_and_11;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_out0 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_51;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_out1_1 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_52;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_out2_2 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_53;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_out3_3 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_54;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_out4_4 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_55;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_out5_5 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_56;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_out6_6 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_57;
    aux_level6_ram_8x8_0_bit_5_19_which_word_7_out7_7 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_node_58;
    // End IC: WHICH WORD
    aux_level6_ram_8x8_0_bit_5_19_node_110 = aux_level6_ram_8x8_0_bit_5_19_node_109;
    aux_level6_ram_8x8_0_bit_5_19_node_118 = aux_level6_ram_8x8_0_bit_5_19_node_117;
    aux_level6_ram_8x8_0_bit_5_19_node_133 = aux_level6_ram_8x8_0_bit_5_19_node_131;
    aux_level6_ram_8x8_0_bit_5_19_node_19 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_out0;
    aux_level6_ram_8x8_0_bit_5_19_node_30 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_out1_1;
    aux_level6_ram_8x8_0_bit_5_19_node_41 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_out2_2;
    aux_level6_ram_8x8_0_bit_5_19_node_52 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_out3_3;
    aux_level6_ram_8x8_0_bit_5_19_node_63 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_out4_4;
    aux_level6_ram_8x8_0_bit_5_19_node_74 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_out5_5;
    aux_level6_ram_8x8_0_bit_5_19_node_85 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_out6_6;
    aux_level6_ram_8x8_0_bit_5_19_node_96 = aux_level6_ram_8x8_0_bit_5_19_which_word_7_out7_7;
    aux_level6_ram_8x8_0_bit_5_19_node_111 = aux_level6_ram_8x8_0_bit_5_19_node_110;
    aux_level6_ram_8x8_0_bit_5_19_node_119 = aux_level6_ram_8x8_0_bit_5_19_node_118;
    aux_level6_ram_8x8_0_bit_5_19_node_135 = aux_level6_ram_8x8_0_bit_5_19_node_133;
    aux_level6_ram_8x8_0_bit_5_19_node_20 = aux_level6_ram_8x8_0_bit_5_19_node_19;
    aux_level6_ram_8x8_0_bit_5_19_node_31 = aux_level6_ram_8x8_0_bit_5_19_node_30;
    aux_level6_ram_8x8_0_bit_5_19_node_42 = aux_level6_ram_8x8_0_bit_5_19_node_41;
    aux_level6_ram_8x8_0_bit_5_19_node_53 = aux_level6_ram_8x8_0_bit_5_19_node_52;
    aux_level6_ram_8x8_0_bit_5_19_node_64 = aux_level6_ram_8x8_0_bit_5_19_node_63;
    aux_level6_ram_8x8_0_bit_5_19_node_75 = aux_level6_ram_8x8_0_bit_5_19_node_74;
    aux_level6_ram_8x8_0_bit_5_19_node_86 = aux_level6_ram_8x8_0_bit_5_19_node_85;
    aux_level6_ram_8x8_0_bit_5_19_node_97 = aux_level6_ram_8x8_0_bit_5_19_node_96;
    aux_level6_ram_8x8_0_bit_5_19_node_112 = aux_level6_ram_8x8_0_bit_5_19_node_111;
    aux_level6_ram_8x8_0_bit_5_19_node_120 = aux_level6_ram_8x8_0_bit_5_19_node_119;
    aux_level6_ram_8x8_0_bit_5_19_node_137 = aux_level6_ram_8x8_0_bit_5_19_node_135;
    aux_level6_ram_8x8_0_bit_5_19_node_21 = aux_level6_ram_8x8_0_bit_5_19_node_20;
    aux_level6_ram_8x8_0_bit_5_19_node_32 = aux_level6_ram_8x8_0_bit_5_19_node_31;
    aux_level6_ram_8x8_0_bit_5_19_node_43 = aux_level6_ram_8x8_0_bit_5_19_node_42;
    aux_level6_ram_8x8_0_bit_5_19_node_54 = aux_level6_ram_8x8_0_bit_5_19_node_53;
    aux_level6_ram_8x8_0_bit_5_19_node_65 = aux_level6_ram_8x8_0_bit_5_19_node_64;
    aux_level6_ram_8x8_0_bit_5_19_node_76 = aux_level6_ram_8x8_0_bit_5_19_node_75;
    aux_level6_ram_8x8_0_bit_5_19_node_87 = aux_level6_ram_8x8_0_bit_5_19_node_86;
    aux_level6_ram_8x8_0_bit_5_19_node_98 = aux_level6_ram_8x8_0_bit_5_19_node_97;
    aux_level6_ram_8x8_0_bit_5_19_node_113 = aux_level6_ram_8x8_0_bit_5_19_node_112;
    aux_level6_ram_8x8_0_bit_5_19_node_121 = aux_level6_ram_8x8_0_bit_5_19_node_120;
    aux_level6_ram_8x8_0_bit_5_19_node_139 = aux_level6_ram_8x8_0_bit_5_19_node_137;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_5_19_node_21) == 0) {
        aux_level6_ram_8x8_0_bit_5_19_mux_17 = aux_level6_ram_8x8_0_bit_5_19_node_25;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_node_21) == 1) {
        aux_level6_ram_8x8_0_bit_5_19_mux_17 = aux_level6_ram_8x8_0_bit_5_19_node_113;
    } else {
        aux_level6_ram_8x8_0_bit_5_19_mux_17 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_5_19_node_32) == 0) {
        aux_level6_ram_8x8_0_bit_5_19_mux_28 = aux_level6_ram_8x8_0_bit_5_19_node_36;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_node_32) == 1) {
        aux_level6_ram_8x8_0_bit_5_19_mux_28 = aux_level6_ram_8x8_0_bit_5_19_node_112;
    } else {
        aux_level6_ram_8x8_0_bit_5_19_mux_28 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_5_19_node_43) == 0) {
        aux_level6_ram_8x8_0_bit_5_19_mux_39 = aux_level6_ram_8x8_0_bit_5_19_node_47;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_node_43) == 1) {
        aux_level6_ram_8x8_0_bit_5_19_mux_39 = aux_level6_ram_8x8_0_bit_5_19_node_111;
    } else {
        aux_level6_ram_8x8_0_bit_5_19_mux_39 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_5_19_node_54) == 0) {
        aux_level6_ram_8x8_0_bit_5_19_mux_50 = aux_level6_ram_8x8_0_bit_5_19_node_58;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_node_54) == 1) {
        aux_level6_ram_8x8_0_bit_5_19_mux_50 = aux_level6_ram_8x8_0_bit_5_19_node_110;
    } else {
        aux_level6_ram_8x8_0_bit_5_19_mux_50 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_5_19_node_65) == 0) {
        aux_level6_ram_8x8_0_bit_5_19_mux_61 = aux_level6_ram_8x8_0_bit_5_19_node_69;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_node_65) == 1) {
        aux_level6_ram_8x8_0_bit_5_19_mux_61 = aux_level6_ram_8x8_0_bit_5_19_node_109;
    } else {
        aux_level6_ram_8x8_0_bit_5_19_mux_61 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_5_19_node_76) == 0) {
        aux_level6_ram_8x8_0_bit_5_19_mux_72 = aux_level6_ram_8x8_0_bit_5_19_node_80;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_node_76) == 1) {
        aux_level6_ram_8x8_0_bit_5_19_mux_72 = aux_level6_ram_8x8_0_bit_5_19_node_108;
    } else {
        aux_level6_ram_8x8_0_bit_5_19_mux_72 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_5_19_node_87) == 0) {
        aux_level6_ram_8x8_0_bit_5_19_mux_83 = aux_level6_ram_8x8_0_bit_5_19_node_91;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_node_87) == 1) {
        aux_level6_ram_8x8_0_bit_5_19_mux_83 = aux_level6_ram_8x8_0_bit_5_19_node_107;
    } else {
        aux_level6_ram_8x8_0_bit_5_19_mux_83 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_5_19_node_98) == 0) {
        aux_level6_ram_8x8_0_bit_5_19_mux_94 = aux_level6_ram_8x8_0_bit_5_19_node_102;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_node_98) == 1) {
        aux_level6_ram_8x8_0_bit_5_19_mux_94 = aux_level6_ram_8x8_0_bit_5_19_node_106;
    } else {
        aux_level6_ram_8x8_0_bit_5_19_mux_94 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_5_19_node_122 = aux_level6_ram_8x8_0_bit_5_19_node_121;
    aux_level6_ram_8x8_0_bit_5_19_node_126 = aux_level6_ram_8x8_0_bit_5_19_node_125;
    aux_level6_ram_8x8_0_bit_5_19_node_128 = aux_level6_ram_8x8_0_bit_5_19_node_127;
    aux_level6_ram_8x8_0_bit_5_19_node_130 = aux_level6_ram_8x8_0_bit_5_19_node_129;
    aux_level6_ram_8x8_0_bit_5_19_node_132 = aux_level6_ram_8x8_0_bit_5_19_node_131;
    aux_level6_ram_8x8_0_bit_5_19_node_134 = aux_level6_ram_8x8_0_bit_5_19_node_133;
    aux_level6_ram_8x8_0_bit_5_19_node_136 = aux_level6_ram_8x8_0_bit_5_19_node_135;
    aux_level6_ram_8x8_0_bit_5_19_node_138 = aux_level6_ram_8x8_0_bit_5_19_node_137;
    aux_level6_ram_8x8_0_bit_5_19_node_140 = aux_level6_ram_8x8_0_bit_5_19_node_139;
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit_5_19_node_122 && !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_5_19_node_140) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_node_140; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_1_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_1_q;
    if (aux_level6_ram_8x8_0_bit_5_19_node_121 && !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q_last;
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_5_19_node_138) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_node_138; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_1_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_1_q;
    if (aux_level6_ram_8x8_0_bit_5_19_node_120 && !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q_last;
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_5_19_node_136) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_node_136; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_1_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_1_q;
    if (aux_level6_ram_8x8_0_bit_5_19_node_119 && !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q_last;
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_5_19_node_134) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_node_134; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_1_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_1_q;
    if (aux_level6_ram_8x8_0_bit_5_19_node_118 && !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q_last;
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_5_19_node_132) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_node_132; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_1_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_1_q;
    if (aux_level6_ram_8x8_0_bit_5_19_node_117 && !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q_last;
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_5_19_node_130) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_node_130; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_1_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_1_q;
    if (aux_level6_ram_8x8_0_bit_5_19_node_116 && !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q_last;
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_5_19_node_128) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_node_128; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_1_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_1_q;
    if (aux_level6_ram_8x8_0_bit_5_19_node_115 && !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q_last;
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_5_19_node_126) { 
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_5_19_node_126; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_ram_8x8_0_bit_5_19_node_22 = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_5_19_node_33 = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_5_19_node_44 = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_5_19_node_55 = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_5_19_node_66 = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_5_19_node_77 = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_5_19_node_88 = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_5_19_node_99 = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_5_19_node_26 = aux_level6_ram_8x8_0_bit_5_19_node_22;
    aux_level6_ram_8x8_0_bit_5_19_node_37 = aux_level6_ram_8x8_0_bit_5_19_node_33;
    aux_level6_ram_8x8_0_bit_5_19_node_48 = aux_level6_ram_8x8_0_bit_5_19_node_44;
    aux_level6_ram_8x8_0_bit_5_19_node_59 = aux_level6_ram_8x8_0_bit_5_19_node_55;
    aux_level6_ram_8x8_0_bit_5_19_node_70 = aux_level6_ram_8x8_0_bit_5_19_node_66;
    aux_level6_ram_8x8_0_bit_5_19_node_81 = aux_level6_ram_8x8_0_bit_5_19_node_77;
    aux_level6_ram_8x8_0_bit_5_19_node_92 = aux_level6_ram_8x8_0_bit_5_19_node_88;
    aux_level6_ram_8x8_0_bit_5_19_node_103 = aux_level6_ram_8x8_0_bit_5_19_node_99;
    aux_level6_ram_8x8_0_bit_5_19_node_141 = aux_level6_ram_8x8_0_bit_5_19_node_8;
    aux_level6_ram_8x8_0_bit_5_19_node_143 = aux_level6_ram_8x8_0_bit_5_19_node_10;
    aux_level6_ram_8x8_0_bit_5_19_node_145 = aux_level6_ram_8x8_0_bit_5_19_node_12;
    aux_level6_ram_8x8_0_bit_5_19_node_23 = aux_level6_ram_8x8_0_bit_5_19_node_22;
    aux_level6_ram_8x8_0_bit_5_19_node_27 = aux_level6_ram_8x8_0_bit_5_19_node_26;
    aux_level6_ram_8x8_0_bit_5_19_node_34 = aux_level6_ram_8x8_0_bit_5_19_node_33;
    aux_level6_ram_8x8_0_bit_5_19_node_38 = aux_level6_ram_8x8_0_bit_5_19_node_37;
    aux_level6_ram_8x8_0_bit_5_19_node_45 = aux_level6_ram_8x8_0_bit_5_19_node_44;
    aux_level6_ram_8x8_0_bit_5_19_node_49 = aux_level6_ram_8x8_0_bit_5_19_node_48;
    aux_level6_ram_8x8_0_bit_5_19_node_56 = aux_level6_ram_8x8_0_bit_5_19_node_55;
    aux_level6_ram_8x8_0_bit_5_19_node_60 = aux_level6_ram_8x8_0_bit_5_19_node_59;
    aux_level6_ram_8x8_0_bit_5_19_node_67 = aux_level6_ram_8x8_0_bit_5_19_node_66;
    aux_level6_ram_8x8_0_bit_5_19_node_71 = aux_level6_ram_8x8_0_bit_5_19_node_70;
    aux_level6_ram_8x8_0_bit_5_19_node_78 = aux_level6_ram_8x8_0_bit_5_19_node_77;
    aux_level6_ram_8x8_0_bit_5_19_node_82 = aux_level6_ram_8x8_0_bit_5_19_node_81;
    aux_level6_ram_8x8_0_bit_5_19_node_89 = aux_level6_ram_8x8_0_bit_5_19_node_88;
    aux_level6_ram_8x8_0_bit_5_19_node_93 = aux_level6_ram_8x8_0_bit_5_19_node_92;
    aux_level6_ram_8x8_0_bit_5_19_node_100 = aux_level6_ram_8x8_0_bit_5_19_node_99;
    aux_level6_ram_8x8_0_bit_5_19_node_104 = aux_level6_ram_8x8_0_bit_5_19_node_103;
    aux_level6_ram_8x8_0_bit_5_19_node_142 = aux_level6_ram_8x8_0_bit_5_19_node_141;
    aux_level6_ram_8x8_0_bit_5_19_node_144 = aux_level6_ram_8x8_0_bit_5_19_node_143;
    aux_level6_ram_8x8_0_bit_5_19_node_146 = aux_level6_ram_8x8_0_bit_5_19_node_145;
    // IC: READ
    aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_0 = aux_level6_ram_8x8_0_bit_5_19_node_27;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_1 = aux_level6_ram_8x8_0_bit_5_19_node_38;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_2 = aux_level6_ram_8x8_0_bit_5_19_node_49;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_3 = aux_level6_ram_8x8_0_bit_5_19_node_60;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_4 = aux_level6_ram_8x8_0_bit_5_19_node_71;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_5 = aux_level6_ram_8x8_0_bit_5_19_node_82;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_6 = aux_level6_ram_8x8_0_bit_5_19_node_93;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_7 = aux_level6_ram_8x8_0_bit_5_19_node_104;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_8 = aux_level6_ram_8x8_0_bit_5_19_node_142;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_9 = aux_level6_ram_8x8_0_bit_5_19_node_144;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_10 = aux_level6_ram_8x8_0_bit_5_19_node_146;
    aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_11 = HIGH;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_0 = aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_0;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_1 = aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_1;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_2 = aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_2;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_3 = aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_3;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_4 = aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_4;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_5 = aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_5;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_6 = aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_6;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_7 = aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_7;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_9 = aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_8;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_10 = aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_9;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_11 = aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_10;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_12 = aux_ic_input_level6_ram_8x8_0_bit_5_19_read_16_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_5_19_read_16_node_9 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_10 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_11 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit_5_19_read_16_mux_8 = aux_level6_ram_8x8_0_bit_5_19_read_16_node_0;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_read_16_node_9 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_10 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_11 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit_5_19_read_16_mux_8 = aux_level6_ram_8x8_0_bit_5_19_read_16_node_1;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_read_16_node_9 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_10 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_11 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit_5_19_read_16_mux_8 = aux_level6_ram_8x8_0_bit_5_19_read_16_node_2;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_read_16_node_9 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_10 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_11 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit_5_19_read_16_mux_8 = aux_level6_ram_8x8_0_bit_5_19_read_16_node_3;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_read_16_node_9 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_10 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_11 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit_5_19_read_16_mux_8 = aux_level6_ram_8x8_0_bit_5_19_read_16_node_4;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_read_16_node_9 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_10 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_11 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit_5_19_read_16_mux_8 = aux_level6_ram_8x8_0_bit_5_19_read_16_node_5;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_read_16_node_9 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_10 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_11 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit_5_19_read_16_mux_8 = aux_level6_ram_8x8_0_bit_5_19_read_16_node_6;
    } else if ((aux_level6_ram_8x8_0_bit_5_19_read_16_node_9 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_10 + (aux_level6_ram_8x8_0_bit_5_19_read_16_node_11 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit_5_19_read_16_mux_8 = aux_level6_ram_8x8_0_bit_5_19_read_16_node_7;
    } else {
        aux_level6_ram_8x8_0_bit_5_19_read_16_mux_8 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_14 = aux_level6_ram_8x8_0_bit_5_19_read_16_node_12;
    aux_level6_ram_8x8_0_bit_5_19_read_16_and_13 = aux_level6_ram_8x8_0_bit_5_19_read_16_mux_8 && aux_level6_ram_8x8_0_bit_5_19_read_16_node_14;
    aux_level6_ram_8x8_0_bit_5_19_read_16_node_15 = aux_level6_ram_8x8_0_bit_5_19_read_16_and_13;
    aux_level6_ram_8x8_0_bit_5_19_read_16_out = aux_level6_ram_8x8_0_bit_5_19_read_16_node_15;
    // End IC: READ
    aux_level6_ram_8x8_0_bit_5_19_node_24 = aux_level6_ram_8x8_0_bit_5_19_node_23;
    aux_level6_ram_8x8_0_bit_5_19_node_35 = aux_level6_ram_8x8_0_bit_5_19_node_34;
    aux_level6_ram_8x8_0_bit_5_19_node_46 = aux_level6_ram_8x8_0_bit_5_19_node_45;
    aux_level6_ram_8x8_0_bit_5_19_node_57 = aux_level6_ram_8x8_0_bit_5_19_node_56;
    aux_level6_ram_8x8_0_bit_5_19_node_68 = aux_level6_ram_8x8_0_bit_5_19_node_67;
    aux_level6_ram_8x8_0_bit_5_19_node_79 = aux_level6_ram_8x8_0_bit_5_19_node_78;
    aux_level6_ram_8x8_0_bit_5_19_node_90 = aux_level6_ram_8x8_0_bit_5_19_node_89;
    aux_level6_ram_8x8_0_bit_5_19_node_101 = aux_level6_ram_8x8_0_bit_5_19_node_100;
    aux_level6_ram_8x8_0_bit_5_19_node_25 = aux_level6_ram_8x8_0_bit_5_19_node_24;
    aux_level6_ram_8x8_0_bit_5_19_node_36 = aux_level6_ram_8x8_0_bit_5_19_node_35;
    aux_level6_ram_8x8_0_bit_5_19_node_47 = aux_level6_ram_8x8_0_bit_5_19_node_46;
    aux_level6_ram_8x8_0_bit_5_19_node_58 = aux_level6_ram_8x8_0_bit_5_19_node_57;
    aux_level6_ram_8x8_0_bit_5_19_node_69 = aux_level6_ram_8x8_0_bit_5_19_node_68;
    aux_level6_ram_8x8_0_bit_5_19_node_80 = aux_level6_ram_8x8_0_bit_5_19_node_79;
    aux_level6_ram_8x8_0_bit_5_19_node_91 = aux_level6_ram_8x8_0_bit_5_19_node_90;
    aux_level6_ram_8x8_0_bit_5_19_node_102 = aux_level6_ram_8x8_0_bit_5_19_node_101;
    aux_level6_ram_8x8_0_bit_5_19_node_147 = aux_level6_ram_8x8_0_bit_5_19_read_16_out;
    aux_level6_ram_8x8_0_bit_5_19_dataout = aux_level6_ram_8x8_0_bit_5_19_node_147;
    // End IC: BIT 5
    // IC: BIT 6
    aux_ic_input_level6_ram_8x8_0_bit_6_20_0 = aux_level6_ram_8x8_0_node_24;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_1 = aux_level6_ram_8x8_0_node_33;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_2 = aux_level6_ram_8x8_0_node_42;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_3 = aux_level6_ram_8x8_0_node_62;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_4 = aux_level6_ram_8x8_0_node_67;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_5 = aux_level6_ram_8x8_0_node_76;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_6 = aux_level6_ram_8x8_0_node_85;
    aux_level6_ram_8x8_0_bit_6_20_node_6 = aux_ic_input_level6_ram_8x8_0_bit_6_20_6;
    aux_level6_ram_8x8_0_bit_6_20_node_3 = aux_ic_input_level6_ram_8x8_0_bit_6_20_3;
    aux_level6_ram_8x8_0_bit_6_20_node_5 = aux_ic_input_level6_ram_8x8_0_bit_6_20_5;
    aux_level6_ram_8x8_0_bit_6_20_node_0 = aux_ic_input_level6_ram_8x8_0_bit_6_20_0;
    aux_level6_ram_8x8_0_bit_6_20_node_1 = aux_ic_input_level6_ram_8x8_0_bit_6_20_1;
    aux_level6_ram_8x8_0_bit_6_20_node_2 = aux_ic_input_level6_ram_8x8_0_bit_6_20_2;
    aux_level6_ram_8x8_0_bit_6_20_node_4 = aux_ic_input_level6_ram_8x8_0_bit_6_20_4;
    aux_level6_ram_8x8_0_bit_6_20_not_123 = !aux_level6_ram_8x8_0_bit_6_20_node_6;
    aux_level6_ram_8x8_0_bit_6_20_node_105 = aux_level6_ram_8x8_0_bit_6_20_node_3;
    aux_level6_ram_8x8_0_bit_6_20_node_124 = aux_level6_ram_8x8_0_bit_6_20_not_123;
    aux_level6_ram_8x8_0_bit_6_20_node_106 = aux_level6_ram_8x8_0_bit_6_20_node_105;
    aux_level6_ram_8x8_0_bit_6_20_node_114 = aux_level6_ram_8x8_0_bit_6_20_node_5;
    aux_level6_ram_8x8_0_bit_6_20_node_125 = aux_level6_ram_8x8_0_bit_6_20_node_124;
    aux_level6_ram_8x8_0_bit_6_20_node_107 = aux_level6_ram_8x8_0_bit_6_20_node_106;
    aux_level6_ram_8x8_0_bit_6_20_node_115 = aux_level6_ram_8x8_0_bit_6_20_node_114;
    aux_level6_ram_8x8_0_bit_6_20_node_127 = aux_level6_ram_8x8_0_bit_6_20_node_125;
    aux_level6_ram_8x8_0_bit_6_20_node_8 = aux_level6_ram_8x8_0_bit_6_20_node_0;
    aux_level6_ram_8x8_0_bit_6_20_node_10 = aux_level6_ram_8x8_0_bit_6_20_node_1;
    aux_level6_ram_8x8_0_bit_6_20_node_12 = aux_level6_ram_8x8_0_bit_6_20_node_2;
    aux_level6_ram_8x8_0_bit_6_20_node_14 = aux_level6_ram_8x8_0_bit_6_20_node_4;
    aux_level6_ram_8x8_0_bit_6_20_node_108 = aux_level6_ram_8x8_0_bit_6_20_node_107;
    aux_level6_ram_8x8_0_bit_6_20_node_116 = aux_level6_ram_8x8_0_bit_6_20_node_115;
    aux_level6_ram_8x8_0_bit_6_20_node_129 = aux_level6_ram_8x8_0_bit_6_20_node_127;
    aux_level6_ram_8x8_0_bit_6_20_node_9 = aux_level6_ram_8x8_0_bit_6_20_node_8;
    aux_level6_ram_8x8_0_bit_6_20_node_11 = aux_level6_ram_8x8_0_bit_6_20_node_10;
    aux_level6_ram_8x8_0_bit_6_20_node_13 = aux_level6_ram_8x8_0_bit_6_20_node_12;
    aux_level6_ram_8x8_0_bit_6_20_node_15 = aux_level6_ram_8x8_0_bit_6_20_node_14;
    aux_level6_ram_8x8_0_bit_6_20_node_109 = aux_level6_ram_8x8_0_bit_6_20_node_108;
    aux_level6_ram_8x8_0_bit_6_20_node_117 = aux_level6_ram_8x8_0_bit_6_20_node_116;
    aux_level6_ram_8x8_0_bit_6_20_node_131 = aux_level6_ram_8x8_0_bit_6_20_node_129;
    // IC: WHICH WORD
    aux_ic_input_level6_ram_8x8_0_bit_6_20_which_word_7_0 = aux_level6_ram_8x8_0_bit_6_20_node_9;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_which_word_7_1 = aux_level6_ram_8x8_0_bit_6_20_node_11;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_which_word_7_2 = aux_level6_ram_8x8_0_bit_6_20_node_13;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_which_word_7_3 = aux_level6_ram_8x8_0_bit_6_20_node_15;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_3 = aux_ic_input_level6_ram_8x8_0_bit_6_20_which_word_7_3;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit_6_20_which_word_7_0;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit_6_20_which_word_7_1;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit_6_20_which_word_7_2;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_42 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_3;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_43 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_42;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_44 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_12 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_0;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_22 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_1;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_32 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_2;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_45 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_not_13 = !aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_not_23 = !aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_not_33 = !aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_46 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_14 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_not_13;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_18 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_24 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_not_23;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_28 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_34 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_not_33;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_38 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_47 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_15 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_14;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_19 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_18;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_25 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_24;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_29 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_28;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_35 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_34;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_39 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_38;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_48 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_16 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_15;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_20 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_19;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_26 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_25;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_30 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_29;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_36 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_35;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_40 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_39;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_49 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_17 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_16;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_21 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_20;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_27 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_26;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_31 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_30;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_37 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_36;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_41 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_40;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_50 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_4 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_14 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_24 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_34 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_5 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_18 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_25 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_35 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_6 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_15 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_28 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_36 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_7 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_19 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_29 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_37 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_8 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_16 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_26 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_38 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_9 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_20 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_27 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_39 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_10 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_17 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_30 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_40 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_11 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_21 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_31 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_41 && aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_50;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_51 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_4;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_52 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_5;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_53 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_6;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_54 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_7;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_55 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_8;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_56 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_9;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_57 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_10;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_58 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_and_11;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_out0 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_51;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_out1_1 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_52;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_out2_2 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_53;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_out3_3 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_54;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_out4_4 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_55;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_out5_5 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_56;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_out6_6 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_57;
    aux_level6_ram_8x8_0_bit_6_20_which_word_7_out7_7 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_node_58;
    // End IC: WHICH WORD
    aux_level6_ram_8x8_0_bit_6_20_node_110 = aux_level6_ram_8x8_0_bit_6_20_node_109;
    aux_level6_ram_8x8_0_bit_6_20_node_118 = aux_level6_ram_8x8_0_bit_6_20_node_117;
    aux_level6_ram_8x8_0_bit_6_20_node_133 = aux_level6_ram_8x8_0_bit_6_20_node_131;
    aux_level6_ram_8x8_0_bit_6_20_node_19 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_out0;
    aux_level6_ram_8x8_0_bit_6_20_node_30 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_out1_1;
    aux_level6_ram_8x8_0_bit_6_20_node_41 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_out2_2;
    aux_level6_ram_8x8_0_bit_6_20_node_52 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_out3_3;
    aux_level6_ram_8x8_0_bit_6_20_node_63 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_out4_4;
    aux_level6_ram_8x8_0_bit_6_20_node_74 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_out5_5;
    aux_level6_ram_8x8_0_bit_6_20_node_85 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_out6_6;
    aux_level6_ram_8x8_0_bit_6_20_node_96 = aux_level6_ram_8x8_0_bit_6_20_which_word_7_out7_7;
    aux_level6_ram_8x8_0_bit_6_20_node_111 = aux_level6_ram_8x8_0_bit_6_20_node_110;
    aux_level6_ram_8x8_0_bit_6_20_node_119 = aux_level6_ram_8x8_0_bit_6_20_node_118;
    aux_level6_ram_8x8_0_bit_6_20_node_135 = aux_level6_ram_8x8_0_bit_6_20_node_133;
    aux_level6_ram_8x8_0_bit_6_20_node_20 = aux_level6_ram_8x8_0_bit_6_20_node_19;
    aux_level6_ram_8x8_0_bit_6_20_node_31 = aux_level6_ram_8x8_0_bit_6_20_node_30;
    aux_level6_ram_8x8_0_bit_6_20_node_42 = aux_level6_ram_8x8_0_bit_6_20_node_41;
    aux_level6_ram_8x8_0_bit_6_20_node_53 = aux_level6_ram_8x8_0_bit_6_20_node_52;
    aux_level6_ram_8x8_0_bit_6_20_node_64 = aux_level6_ram_8x8_0_bit_6_20_node_63;
    aux_level6_ram_8x8_0_bit_6_20_node_75 = aux_level6_ram_8x8_0_bit_6_20_node_74;
    aux_level6_ram_8x8_0_bit_6_20_node_86 = aux_level6_ram_8x8_0_bit_6_20_node_85;
    aux_level6_ram_8x8_0_bit_6_20_node_97 = aux_level6_ram_8x8_0_bit_6_20_node_96;
    aux_level6_ram_8x8_0_bit_6_20_node_112 = aux_level6_ram_8x8_0_bit_6_20_node_111;
    aux_level6_ram_8x8_0_bit_6_20_node_120 = aux_level6_ram_8x8_0_bit_6_20_node_119;
    aux_level6_ram_8x8_0_bit_6_20_node_137 = aux_level6_ram_8x8_0_bit_6_20_node_135;
    aux_level6_ram_8x8_0_bit_6_20_node_21 = aux_level6_ram_8x8_0_bit_6_20_node_20;
    aux_level6_ram_8x8_0_bit_6_20_node_32 = aux_level6_ram_8x8_0_bit_6_20_node_31;
    aux_level6_ram_8x8_0_bit_6_20_node_43 = aux_level6_ram_8x8_0_bit_6_20_node_42;
    aux_level6_ram_8x8_0_bit_6_20_node_54 = aux_level6_ram_8x8_0_bit_6_20_node_53;
    aux_level6_ram_8x8_0_bit_6_20_node_65 = aux_level6_ram_8x8_0_bit_6_20_node_64;
    aux_level6_ram_8x8_0_bit_6_20_node_76 = aux_level6_ram_8x8_0_bit_6_20_node_75;
    aux_level6_ram_8x8_0_bit_6_20_node_87 = aux_level6_ram_8x8_0_bit_6_20_node_86;
    aux_level6_ram_8x8_0_bit_6_20_node_98 = aux_level6_ram_8x8_0_bit_6_20_node_97;
    aux_level6_ram_8x8_0_bit_6_20_node_113 = aux_level6_ram_8x8_0_bit_6_20_node_112;
    aux_level6_ram_8x8_0_bit_6_20_node_121 = aux_level6_ram_8x8_0_bit_6_20_node_120;
    aux_level6_ram_8x8_0_bit_6_20_node_139 = aux_level6_ram_8x8_0_bit_6_20_node_137;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_6_20_node_21) == 0) {
        aux_level6_ram_8x8_0_bit_6_20_mux_17 = aux_level6_ram_8x8_0_bit_6_20_node_25;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_node_21) == 1) {
        aux_level6_ram_8x8_0_bit_6_20_mux_17 = aux_level6_ram_8x8_0_bit_6_20_node_113;
    } else {
        aux_level6_ram_8x8_0_bit_6_20_mux_17 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_6_20_node_32) == 0) {
        aux_level6_ram_8x8_0_bit_6_20_mux_28 = aux_level6_ram_8x8_0_bit_6_20_node_36;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_node_32) == 1) {
        aux_level6_ram_8x8_0_bit_6_20_mux_28 = aux_level6_ram_8x8_0_bit_6_20_node_112;
    } else {
        aux_level6_ram_8x8_0_bit_6_20_mux_28 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_6_20_node_43) == 0) {
        aux_level6_ram_8x8_0_bit_6_20_mux_39 = aux_level6_ram_8x8_0_bit_6_20_node_47;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_node_43) == 1) {
        aux_level6_ram_8x8_0_bit_6_20_mux_39 = aux_level6_ram_8x8_0_bit_6_20_node_111;
    } else {
        aux_level6_ram_8x8_0_bit_6_20_mux_39 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_6_20_node_54) == 0) {
        aux_level6_ram_8x8_0_bit_6_20_mux_50 = aux_level6_ram_8x8_0_bit_6_20_node_58;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_node_54) == 1) {
        aux_level6_ram_8x8_0_bit_6_20_mux_50 = aux_level6_ram_8x8_0_bit_6_20_node_110;
    } else {
        aux_level6_ram_8x8_0_bit_6_20_mux_50 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_6_20_node_65) == 0) {
        aux_level6_ram_8x8_0_bit_6_20_mux_61 = aux_level6_ram_8x8_0_bit_6_20_node_69;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_node_65) == 1) {
        aux_level6_ram_8x8_0_bit_6_20_mux_61 = aux_level6_ram_8x8_0_bit_6_20_node_109;
    } else {
        aux_level6_ram_8x8_0_bit_6_20_mux_61 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_6_20_node_76) == 0) {
        aux_level6_ram_8x8_0_bit_6_20_mux_72 = aux_level6_ram_8x8_0_bit_6_20_node_80;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_node_76) == 1) {
        aux_level6_ram_8x8_0_bit_6_20_mux_72 = aux_level6_ram_8x8_0_bit_6_20_node_108;
    } else {
        aux_level6_ram_8x8_0_bit_6_20_mux_72 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_6_20_node_87) == 0) {
        aux_level6_ram_8x8_0_bit_6_20_mux_83 = aux_level6_ram_8x8_0_bit_6_20_node_91;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_node_87) == 1) {
        aux_level6_ram_8x8_0_bit_6_20_mux_83 = aux_level6_ram_8x8_0_bit_6_20_node_107;
    } else {
        aux_level6_ram_8x8_0_bit_6_20_mux_83 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_6_20_node_98) == 0) {
        aux_level6_ram_8x8_0_bit_6_20_mux_94 = aux_level6_ram_8x8_0_bit_6_20_node_102;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_node_98) == 1) {
        aux_level6_ram_8x8_0_bit_6_20_mux_94 = aux_level6_ram_8x8_0_bit_6_20_node_106;
    } else {
        aux_level6_ram_8x8_0_bit_6_20_mux_94 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_6_20_node_122 = aux_level6_ram_8x8_0_bit_6_20_node_121;
    aux_level6_ram_8x8_0_bit_6_20_node_126 = aux_level6_ram_8x8_0_bit_6_20_node_125;
    aux_level6_ram_8x8_0_bit_6_20_node_128 = aux_level6_ram_8x8_0_bit_6_20_node_127;
    aux_level6_ram_8x8_0_bit_6_20_node_130 = aux_level6_ram_8x8_0_bit_6_20_node_129;
    aux_level6_ram_8x8_0_bit_6_20_node_132 = aux_level6_ram_8x8_0_bit_6_20_node_131;
    aux_level6_ram_8x8_0_bit_6_20_node_134 = aux_level6_ram_8x8_0_bit_6_20_node_133;
    aux_level6_ram_8x8_0_bit_6_20_node_136 = aux_level6_ram_8x8_0_bit_6_20_node_135;
    aux_level6_ram_8x8_0_bit_6_20_node_138 = aux_level6_ram_8x8_0_bit_6_20_node_137;
    aux_level6_ram_8x8_0_bit_6_20_node_140 = aux_level6_ram_8x8_0_bit_6_20_node_139;
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit_6_20_node_122 && !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_6_20_node_140) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_node_140; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_1_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_1_q;
    if (aux_level6_ram_8x8_0_bit_6_20_node_121 && !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q_last;
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_6_20_node_138) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_node_138; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_1_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_1_q;
    if (aux_level6_ram_8x8_0_bit_6_20_node_120 && !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q_last;
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_6_20_node_136) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_node_136; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_1_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_1_q;
    if (aux_level6_ram_8x8_0_bit_6_20_node_119 && !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q_last;
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_6_20_node_134) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_node_134; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_1_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_1_q;
    if (aux_level6_ram_8x8_0_bit_6_20_node_118 && !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q_last;
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_6_20_node_132) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_node_132; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_1_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_1_q;
    if (aux_level6_ram_8x8_0_bit_6_20_node_117 && !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q_last;
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_6_20_node_130) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_node_130; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_1_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_1_q;
    if (aux_level6_ram_8x8_0_bit_6_20_node_116 && !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q_last;
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_6_20_node_128) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_node_128; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_1_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_1_q;
    if (aux_level6_ram_8x8_0_bit_6_20_node_115 && !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q_last;
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_6_20_node_126) { 
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_6_20_node_126; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_ram_8x8_0_bit_6_20_node_22 = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_6_20_node_33 = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_6_20_node_44 = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_6_20_node_55 = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_6_20_node_66 = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_6_20_node_77 = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_6_20_node_88 = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_6_20_node_99 = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_6_20_node_26 = aux_level6_ram_8x8_0_bit_6_20_node_22;
    aux_level6_ram_8x8_0_bit_6_20_node_37 = aux_level6_ram_8x8_0_bit_6_20_node_33;
    aux_level6_ram_8x8_0_bit_6_20_node_48 = aux_level6_ram_8x8_0_bit_6_20_node_44;
    aux_level6_ram_8x8_0_bit_6_20_node_59 = aux_level6_ram_8x8_0_bit_6_20_node_55;
    aux_level6_ram_8x8_0_bit_6_20_node_70 = aux_level6_ram_8x8_0_bit_6_20_node_66;
    aux_level6_ram_8x8_0_bit_6_20_node_81 = aux_level6_ram_8x8_0_bit_6_20_node_77;
    aux_level6_ram_8x8_0_bit_6_20_node_92 = aux_level6_ram_8x8_0_bit_6_20_node_88;
    aux_level6_ram_8x8_0_bit_6_20_node_103 = aux_level6_ram_8x8_0_bit_6_20_node_99;
    aux_level6_ram_8x8_0_bit_6_20_node_141 = aux_level6_ram_8x8_0_bit_6_20_node_8;
    aux_level6_ram_8x8_0_bit_6_20_node_143 = aux_level6_ram_8x8_0_bit_6_20_node_10;
    aux_level6_ram_8x8_0_bit_6_20_node_145 = aux_level6_ram_8x8_0_bit_6_20_node_12;
    aux_level6_ram_8x8_0_bit_6_20_node_23 = aux_level6_ram_8x8_0_bit_6_20_node_22;
    aux_level6_ram_8x8_0_bit_6_20_node_27 = aux_level6_ram_8x8_0_bit_6_20_node_26;
    aux_level6_ram_8x8_0_bit_6_20_node_34 = aux_level6_ram_8x8_0_bit_6_20_node_33;
    aux_level6_ram_8x8_0_bit_6_20_node_38 = aux_level6_ram_8x8_0_bit_6_20_node_37;
    aux_level6_ram_8x8_0_bit_6_20_node_45 = aux_level6_ram_8x8_0_bit_6_20_node_44;
    aux_level6_ram_8x8_0_bit_6_20_node_49 = aux_level6_ram_8x8_0_bit_6_20_node_48;
    aux_level6_ram_8x8_0_bit_6_20_node_56 = aux_level6_ram_8x8_0_bit_6_20_node_55;
    aux_level6_ram_8x8_0_bit_6_20_node_60 = aux_level6_ram_8x8_0_bit_6_20_node_59;
    aux_level6_ram_8x8_0_bit_6_20_node_67 = aux_level6_ram_8x8_0_bit_6_20_node_66;
    aux_level6_ram_8x8_0_bit_6_20_node_71 = aux_level6_ram_8x8_0_bit_6_20_node_70;
    aux_level6_ram_8x8_0_bit_6_20_node_78 = aux_level6_ram_8x8_0_bit_6_20_node_77;
    aux_level6_ram_8x8_0_bit_6_20_node_82 = aux_level6_ram_8x8_0_bit_6_20_node_81;
    aux_level6_ram_8x8_0_bit_6_20_node_89 = aux_level6_ram_8x8_0_bit_6_20_node_88;
    aux_level6_ram_8x8_0_bit_6_20_node_93 = aux_level6_ram_8x8_0_bit_6_20_node_92;
    aux_level6_ram_8x8_0_bit_6_20_node_100 = aux_level6_ram_8x8_0_bit_6_20_node_99;
    aux_level6_ram_8x8_0_bit_6_20_node_104 = aux_level6_ram_8x8_0_bit_6_20_node_103;
    aux_level6_ram_8x8_0_bit_6_20_node_142 = aux_level6_ram_8x8_0_bit_6_20_node_141;
    aux_level6_ram_8x8_0_bit_6_20_node_144 = aux_level6_ram_8x8_0_bit_6_20_node_143;
    aux_level6_ram_8x8_0_bit_6_20_node_146 = aux_level6_ram_8x8_0_bit_6_20_node_145;
    // IC: READ
    aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_0 = aux_level6_ram_8x8_0_bit_6_20_node_27;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_1 = aux_level6_ram_8x8_0_bit_6_20_node_38;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_2 = aux_level6_ram_8x8_0_bit_6_20_node_49;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_3 = aux_level6_ram_8x8_0_bit_6_20_node_60;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_4 = aux_level6_ram_8x8_0_bit_6_20_node_71;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_5 = aux_level6_ram_8x8_0_bit_6_20_node_82;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_6 = aux_level6_ram_8x8_0_bit_6_20_node_93;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_7 = aux_level6_ram_8x8_0_bit_6_20_node_104;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_8 = aux_level6_ram_8x8_0_bit_6_20_node_142;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_9 = aux_level6_ram_8x8_0_bit_6_20_node_144;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_10 = aux_level6_ram_8x8_0_bit_6_20_node_146;
    aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_11 = HIGH;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_0 = aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_0;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_1 = aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_1;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_2 = aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_2;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_3 = aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_3;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_4 = aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_4;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_5 = aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_5;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_6 = aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_6;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_7 = aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_7;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_9 = aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_8;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_10 = aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_9;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_11 = aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_10;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_12 = aux_ic_input_level6_ram_8x8_0_bit_6_20_read_16_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_6_20_read_16_node_9 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_10 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_11 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit_6_20_read_16_mux_8 = aux_level6_ram_8x8_0_bit_6_20_read_16_node_0;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_read_16_node_9 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_10 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_11 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit_6_20_read_16_mux_8 = aux_level6_ram_8x8_0_bit_6_20_read_16_node_1;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_read_16_node_9 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_10 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_11 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit_6_20_read_16_mux_8 = aux_level6_ram_8x8_0_bit_6_20_read_16_node_2;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_read_16_node_9 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_10 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_11 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit_6_20_read_16_mux_8 = aux_level6_ram_8x8_0_bit_6_20_read_16_node_3;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_read_16_node_9 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_10 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_11 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit_6_20_read_16_mux_8 = aux_level6_ram_8x8_0_bit_6_20_read_16_node_4;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_read_16_node_9 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_10 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_11 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit_6_20_read_16_mux_8 = aux_level6_ram_8x8_0_bit_6_20_read_16_node_5;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_read_16_node_9 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_10 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_11 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit_6_20_read_16_mux_8 = aux_level6_ram_8x8_0_bit_6_20_read_16_node_6;
    } else if ((aux_level6_ram_8x8_0_bit_6_20_read_16_node_9 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_10 + (aux_level6_ram_8x8_0_bit_6_20_read_16_node_11 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit_6_20_read_16_mux_8 = aux_level6_ram_8x8_0_bit_6_20_read_16_node_7;
    } else {
        aux_level6_ram_8x8_0_bit_6_20_read_16_mux_8 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_14 = aux_level6_ram_8x8_0_bit_6_20_read_16_node_12;
    aux_level6_ram_8x8_0_bit_6_20_read_16_and_13 = aux_level6_ram_8x8_0_bit_6_20_read_16_mux_8 && aux_level6_ram_8x8_0_bit_6_20_read_16_node_14;
    aux_level6_ram_8x8_0_bit_6_20_read_16_node_15 = aux_level6_ram_8x8_0_bit_6_20_read_16_and_13;
    aux_level6_ram_8x8_0_bit_6_20_read_16_out = aux_level6_ram_8x8_0_bit_6_20_read_16_node_15;
    // End IC: READ
    aux_level6_ram_8x8_0_bit_6_20_node_24 = aux_level6_ram_8x8_0_bit_6_20_node_23;
    aux_level6_ram_8x8_0_bit_6_20_node_35 = aux_level6_ram_8x8_0_bit_6_20_node_34;
    aux_level6_ram_8x8_0_bit_6_20_node_46 = aux_level6_ram_8x8_0_bit_6_20_node_45;
    aux_level6_ram_8x8_0_bit_6_20_node_57 = aux_level6_ram_8x8_0_bit_6_20_node_56;
    aux_level6_ram_8x8_0_bit_6_20_node_68 = aux_level6_ram_8x8_0_bit_6_20_node_67;
    aux_level6_ram_8x8_0_bit_6_20_node_79 = aux_level6_ram_8x8_0_bit_6_20_node_78;
    aux_level6_ram_8x8_0_bit_6_20_node_90 = aux_level6_ram_8x8_0_bit_6_20_node_89;
    aux_level6_ram_8x8_0_bit_6_20_node_101 = aux_level6_ram_8x8_0_bit_6_20_node_100;
    aux_level6_ram_8x8_0_bit_6_20_node_25 = aux_level6_ram_8x8_0_bit_6_20_node_24;
    aux_level6_ram_8x8_0_bit_6_20_node_36 = aux_level6_ram_8x8_0_bit_6_20_node_35;
    aux_level6_ram_8x8_0_bit_6_20_node_47 = aux_level6_ram_8x8_0_bit_6_20_node_46;
    aux_level6_ram_8x8_0_bit_6_20_node_58 = aux_level6_ram_8x8_0_bit_6_20_node_57;
    aux_level6_ram_8x8_0_bit_6_20_node_69 = aux_level6_ram_8x8_0_bit_6_20_node_68;
    aux_level6_ram_8x8_0_bit_6_20_node_80 = aux_level6_ram_8x8_0_bit_6_20_node_79;
    aux_level6_ram_8x8_0_bit_6_20_node_91 = aux_level6_ram_8x8_0_bit_6_20_node_90;
    aux_level6_ram_8x8_0_bit_6_20_node_102 = aux_level6_ram_8x8_0_bit_6_20_node_101;
    aux_level6_ram_8x8_0_bit_6_20_node_147 = aux_level6_ram_8x8_0_bit_6_20_read_16_out;
    aux_level6_ram_8x8_0_bit_6_20_dataout = aux_level6_ram_8x8_0_bit_6_20_node_147;
    // End IC: BIT 6
    // IC: BIT 7
    aux_ic_input_level6_ram_8x8_0_bit_7_21_0 = aux_level6_ram_8x8_0_node_23;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_1 = aux_level6_ram_8x8_0_node_32;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_2 = aux_level6_ram_8x8_0_node_41;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_3 = aux_level6_ram_8x8_0_node_64;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_4 = aux_level6_ram_8x8_0_node_66;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_5 = aux_level6_ram_8x8_0_node_75;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_6 = aux_level6_ram_8x8_0_node_84;
    aux_level6_ram_8x8_0_bit_7_21_node_6 = aux_ic_input_level6_ram_8x8_0_bit_7_21_6;
    aux_level6_ram_8x8_0_bit_7_21_node_3 = aux_ic_input_level6_ram_8x8_0_bit_7_21_3;
    aux_level6_ram_8x8_0_bit_7_21_node_5 = aux_ic_input_level6_ram_8x8_0_bit_7_21_5;
    aux_level6_ram_8x8_0_bit_7_21_node_0 = aux_ic_input_level6_ram_8x8_0_bit_7_21_0;
    aux_level6_ram_8x8_0_bit_7_21_node_1 = aux_ic_input_level6_ram_8x8_0_bit_7_21_1;
    aux_level6_ram_8x8_0_bit_7_21_node_2 = aux_ic_input_level6_ram_8x8_0_bit_7_21_2;
    aux_level6_ram_8x8_0_bit_7_21_node_4 = aux_ic_input_level6_ram_8x8_0_bit_7_21_4;
    aux_level6_ram_8x8_0_bit_7_21_not_123 = !aux_level6_ram_8x8_0_bit_7_21_node_6;
    aux_level6_ram_8x8_0_bit_7_21_node_105 = aux_level6_ram_8x8_0_bit_7_21_node_3;
    aux_level6_ram_8x8_0_bit_7_21_node_124 = aux_level6_ram_8x8_0_bit_7_21_not_123;
    aux_level6_ram_8x8_0_bit_7_21_node_106 = aux_level6_ram_8x8_0_bit_7_21_node_105;
    aux_level6_ram_8x8_0_bit_7_21_node_114 = aux_level6_ram_8x8_0_bit_7_21_node_5;
    aux_level6_ram_8x8_0_bit_7_21_node_125 = aux_level6_ram_8x8_0_bit_7_21_node_124;
    aux_level6_ram_8x8_0_bit_7_21_node_107 = aux_level6_ram_8x8_0_bit_7_21_node_106;
    aux_level6_ram_8x8_0_bit_7_21_node_115 = aux_level6_ram_8x8_0_bit_7_21_node_114;
    aux_level6_ram_8x8_0_bit_7_21_node_127 = aux_level6_ram_8x8_0_bit_7_21_node_125;
    aux_level6_ram_8x8_0_bit_7_21_node_8 = aux_level6_ram_8x8_0_bit_7_21_node_0;
    aux_level6_ram_8x8_0_bit_7_21_node_10 = aux_level6_ram_8x8_0_bit_7_21_node_1;
    aux_level6_ram_8x8_0_bit_7_21_node_12 = aux_level6_ram_8x8_0_bit_7_21_node_2;
    aux_level6_ram_8x8_0_bit_7_21_node_14 = aux_level6_ram_8x8_0_bit_7_21_node_4;
    aux_level6_ram_8x8_0_bit_7_21_node_108 = aux_level6_ram_8x8_0_bit_7_21_node_107;
    aux_level6_ram_8x8_0_bit_7_21_node_116 = aux_level6_ram_8x8_0_bit_7_21_node_115;
    aux_level6_ram_8x8_0_bit_7_21_node_129 = aux_level6_ram_8x8_0_bit_7_21_node_127;
    aux_level6_ram_8x8_0_bit_7_21_node_9 = aux_level6_ram_8x8_0_bit_7_21_node_8;
    aux_level6_ram_8x8_0_bit_7_21_node_11 = aux_level6_ram_8x8_0_bit_7_21_node_10;
    aux_level6_ram_8x8_0_bit_7_21_node_13 = aux_level6_ram_8x8_0_bit_7_21_node_12;
    aux_level6_ram_8x8_0_bit_7_21_node_15 = aux_level6_ram_8x8_0_bit_7_21_node_14;
    aux_level6_ram_8x8_0_bit_7_21_node_109 = aux_level6_ram_8x8_0_bit_7_21_node_108;
    aux_level6_ram_8x8_0_bit_7_21_node_117 = aux_level6_ram_8x8_0_bit_7_21_node_116;
    aux_level6_ram_8x8_0_bit_7_21_node_131 = aux_level6_ram_8x8_0_bit_7_21_node_129;
    // IC: WHICH WORD
    aux_ic_input_level6_ram_8x8_0_bit_7_21_which_word_7_0 = aux_level6_ram_8x8_0_bit_7_21_node_9;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_which_word_7_1 = aux_level6_ram_8x8_0_bit_7_21_node_11;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_which_word_7_2 = aux_level6_ram_8x8_0_bit_7_21_node_13;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_which_word_7_3 = aux_level6_ram_8x8_0_bit_7_21_node_15;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_3 = aux_ic_input_level6_ram_8x8_0_bit_7_21_which_word_7_3;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_0 = aux_ic_input_level6_ram_8x8_0_bit_7_21_which_word_7_0;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_1 = aux_ic_input_level6_ram_8x8_0_bit_7_21_which_word_7_1;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_2 = aux_ic_input_level6_ram_8x8_0_bit_7_21_which_word_7_2;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_42 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_3;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_43 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_42;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_44 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_12 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_0;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_22 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_1;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_32 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_2;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_45 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_not_13 = !aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_not_23 = !aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_not_33 = !aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_46 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_14 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_not_13;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_18 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_12;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_24 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_not_23;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_28 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_22;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_34 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_not_33;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_38 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_32;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_47 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_15 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_14;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_19 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_18;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_25 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_24;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_29 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_28;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_35 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_34;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_39 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_38;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_48 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_16 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_15;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_20 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_19;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_26 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_25;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_30 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_29;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_36 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_35;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_40 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_39;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_49 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_17 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_16;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_21 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_20;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_27 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_26;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_31 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_30;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_37 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_36;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_41 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_40;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_50 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_4 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_14 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_24 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_34 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_43;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_5 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_18 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_25 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_35 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_44;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_6 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_15 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_28 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_36 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_45;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_7 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_19 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_29 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_37 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_46;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_8 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_16 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_26 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_38 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_47;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_9 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_20 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_27 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_39 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_48;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_10 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_17 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_30 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_40 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_49;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_11 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_21 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_31 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_41 && aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_50;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_51 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_4;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_52 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_5;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_53 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_6;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_54 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_7;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_55 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_8;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_56 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_9;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_57 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_10;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_58 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_and_11;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_out0 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_51;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_out1_1 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_52;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_out2_2 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_53;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_out3_3 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_54;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_out4_4 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_55;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_out5_5 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_56;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_out6_6 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_57;
    aux_level6_ram_8x8_0_bit_7_21_which_word_7_out7_7 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_node_58;
    // End IC: WHICH WORD
    aux_level6_ram_8x8_0_bit_7_21_node_110 = aux_level6_ram_8x8_0_bit_7_21_node_109;
    aux_level6_ram_8x8_0_bit_7_21_node_118 = aux_level6_ram_8x8_0_bit_7_21_node_117;
    aux_level6_ram_8x8_0_bit_7_21_node_133 = aux_level6_ram_8x8_0_bit_7_21_node_131;
    aux_level6_ram_8x8_0_bit_7_21_node_19 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_out0;
    aux_level6_ram_8x8_0_bit_7_21_node_30 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_out1_1;
    aux_level6_ram_8x8_0_bit_7_21_node_41 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_out2_2;
    aux_level6_ram_8x8_0_bit_7_21_node_52 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_out3_3;
    aux_level6_ram_8x8_0_bit_7_21_node_63 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_out4_4;
    aux_level6_ram_8x8_0_bit_7_21_node_74 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_out5_5;
    aux_level6_ram_8x8_0_bit_7_21_node_85 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_out6_6;
    aux_level6_ram_8x8_0_bit_7_21_node_96 = aux_level6_ram_8x8_0_bit_7_21_which_word_7_out7_7;
    aux_level6_ram_8x8_0_bit_7_21_node_111 = aux_level6_ram_8x8_0_bit_7_21_node_110;
    aux_level6_ram_8x8_0_bit_7_21_node_119 = aux_level6_ram_8x8_0_bit_7_21_node_118;
    aux_level6_ram_8x8_0_bit_7_21_node_135 = aux_level6_ram_8x8_0_bit_7_21_node_133;
    aux_level6_ram_8x8_0_bit_7_21_node_20 = aux_level6_ram_8x8_0_bit_7_21_node_19;
    aux_level6_ram_8x8_0_bit_7_21_node_31 = aux_level6_ram_8x8_0_bit_7_21_node_30;
    aux_level6_ram_8x8_0_bit_7_21_node_42 = aux_level6_ram_8x8_0_bit_7_21_node_41;
    aux_level6_ram_8x8_0_bit_7_21_node_53 = aux_level6_ram_8x8_0_bit_7_21_node_52;
    aux_level6_ram_8x8_0_bit_7_21_node_64 = aux_level6_ram_8x8_0_bit_7_21_node_63;
    aux_level6_ram_8x8_0_bit_7_21_node_75 = aux_level6_ram_8x8_0_bit_7_21_node_74;
    aux_level6_ram_8x8_0_bit_7_21_node_86 = aux_level6_ram_8x8_0_bit_7_21_node_85;
    aux_level6_ram_8x8_0_bit_7_21_node_97 = aux_level6_ram_8x8_0_bit_7_21_node_96;
    aux_level6_ram_8x8_0_bit_7_21_node_112 = aux_level6_ram_8x8_0_bit_7_21_node_111;
    aux_level6_ram_8x8_0_bit_7_21_node_120 = aux_level6_ram_8x8_0_bit_7_21_node_119;
    aux_level6_ram_8x8_0_bit_7_21_node_137 = aux_level6_ram_8x8_0_bit_7_21_node_135;
    aux_level6_ram_8x8_0_bit_7_21_node_21 = aux_level6_ram_8x8_0_bit_7_21_node_20;
    aux_level6_ram_8x8_0_bit_7_21_node_32 = aux_level6_ram_8x8_0_bit_7_21_node_31;
    aux_level6_ram_8x8_0_bit_7_21_node_43 = aux_level6_ram_8x8_0_bit_7_21_node_42;
    aux_level6_ram_8x8_0_bit_7_21_node_54 = aux_level6_ram_8x8_0_bit_7_21_node_53;
    aux_level6_ram_8x8_0_bit_7_21_node_65 = aux_level6_ram_8x8_0_bit_7_21_node_64;
    aux_level6_ram_8x8_0_bit_7_21_node_76 = aux_level6_ram_8x8_0_bit_7_21_node_75;
    aux_level6_ram_8x8_0_bit_7_21_node_87 = aux_level6_ram_8x8_0_bit_7_21_node_86;
    aux_level6_ram_8x8_0_bit_7_21_node_98 = aux_level6_ram_8x8_0_bit_7_21_node_97;
    aux_level6_ram_8x8_0_bit_7_21_node_113 = aux_level6_ram_8x8_0_bit_7_21_node_112;
    aux_level6_ram_8x8_0_bit_7_21_node_121 = aux_level6_ram_8x8_0_bit_7_21_node_120;
    aux_level6_ram_8x8_0_bit_7_21_node_139 = aux_level6_ram_8x8_0_bit_7_21_node_137;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_7_21_node_21) == 0) {
        aux_level6_ram_8x8_0_bit_7_21_mux_17 = aux_level6_ram_8x8_0_bit_7_21_node_25;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_node_21) == 1) {
        aux_level6_ram_8x8_0_bit_7_21_mux_17 = aux_level6_ram_8x8_0_bit_7_21_node_113;
    } else {
        aux_level6_ram_8x8_0_bit_7_21_mux_17 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_7_21_node_32) == 0) {
        aux_level6_ram_8x8_0_bit_7_21_mux_28 = aux_level6_ram_8x8_0_bit_7_21_node_36;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_node_32) == 1) {
        aux_level6_ram_8x8_0_bit_7_21_mux_28 = aux_level6_ram_8x8_0_bit_7_21_node_112;
    } else {
        aux_level6_ram_8x8_0_bit_7_21_mux_28 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_7_21_node_43) == 0) {
        aux_level6_ram_8x8_0_bit_7_21_mux_39 = aux_level6_ram_8x8_0_bit_7_21_node_47;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_node_43) == 1) {
        aux_level6_ram_8x8_0_bit_7_21_mux_39 = aux_level6_ram_8x8_0_bit_7_21_node_111;
    } else {
        aux_level6_ram_8x8_0_bit_7_21_mux_39 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_7_21_node_54) == 0) {
        aux_level6_ram_8x8_0_bit_7_21_mux_50 = aux_level6_ram_8x8_0_bit_7_21_node_58;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_node_54) == 1) {
        aux_level6_ram_8x8_0_bit_7_21_mux_50 = aux_level6_ram_8x8_0_bit_7_21_node_110;
    } else {
        aux_level6_ram_8x8_0_bit_7_21_mux_50 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_7_21_node_65) == 0) {
        aux_level6_ram_8x8_0_bit_7_21_mux_61 = aux_level6_ram_8x8_0_bit_7_21_node_69;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_node_65) == 1) {
        aux_level6_ram_8x8_0_bit_7_21_mux_61 = aux_level6_ram_8x8_0_bit_7_21_node_109;
    } else {
        aux_level6_ram_8x8_0_bit_7_21_mux_61 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_7_21_node_76) == 0) {
        aux_level6_ram_8x8_0_bit_7_21_mux_72 = aux_level6_ram_8x8_0_bit_7_21_node_80;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_node_76) == 1) {
        aux_level6_ram_8x8_0_bit_7_21_mux_72 = aux_level6_ram_8x8_0_bit_7_21_node_108;
    } else {
        aux_level6_ram_8x8_0_bit_7_21_mux_72 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_7_21_node_87) == 0) {
        aux_level6_ram_8x8_0_bit_7_21_mux_83 = aux_level6_ram_8x8_0_bit_7_21_node_91;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_node_87) == 1) {
        aux_level6_ram_8x8_0_bit_7_21_mux_83 = aux_level6_ram_8x8_0_bit_7_21_node_107;
    } else {
        aux_level6_ram_8x8_0_bit_7_21_mux_83 = LOW;
    }
    //End of Multiplexer
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_7_21_node_98) == 0) {
        aux_level6_ram_8x8_0_bit_7_21_mux_94 = aux_level6_ram_8x8_0_bit_7_21_node_102;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_node_98) == 1) {
        aux_level6_ram_8x8_0_bit_7_21_mux_94 = aux_level6_ram_8x8_0_bit_7_21_node_106;
    } else {
        aux_level6_ram_8x8_0_bit_7_21_mux_94 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_7_21_node_122 = aux_level6_ram_8x8_0_bit_7_21_node_121;
    aux_level6_ram_8x8_0_bit_7_21_node_126 = aux_level6_ram_8x8_0_bit_7_21_node_125;
    aux_level6_ram_8x8_0_bit_7_21_node_128 = aux_level6_ram_8x8_0_bit_7_21_node_127;
    aux_level6_ram_8x8_0_bit_7_21_node_130 = aux_level6_ram_8x8_0_bit_7_21_node_129;
    aux_level6_ram_8x8_0_bit_7_21_node_132 = aux_level6_ram_8x8_0_bit_7_21_node_131;
    aux_level6_ram_8x8_0_bit_7_21_node_134 = aux_level6_ram_8x8_0_bit_7_21_node_133;
    aux_level6_ram_8x8_0_bit_7_21_node_136 = aux_level6_ram_8x8_0_bit_7_21_node_135;
    aux_level6_ram_8x8_0_bit_7_21_node_138 = aux_level6_ram_8x8_0_bit_7_21_node_137;
    aux_level6_ram_8x8_0_bit_7_21_node_140 = aux_level6_ram_8x8_0_bit_7_21_node_139;
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_1_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_1_q;
    if (aux_level6_ram_8x8_0_bit_7_21_node_122 && !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q_last;
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_7_21_node_140) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_node_140; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_1_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_1_q;
    if (aux_level6_ram_8x8_0_bit_7_21_node_121 && !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q_last;
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_7_21_node_138) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_node_138; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_1_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_1_q;
    if (aux_level6_ram_8x8_0_bit_7_21_node_120 && !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q_last;
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_7_21_node_136) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_node_136; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_1_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_1_q;
    if (aux_level6_ram_8x8_0_bit_7_21_node_119 && !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q_last;
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_7_21_node_134) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_node_134; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_1_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_1_q;
    if (aux_level6_ram_8x8_0_bit_7_21_node_118 && !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q_last;
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_7_21_node_132) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_node_132; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_1_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_1_q;
    if (aux_level6_ram_8x8_0_bit_7_21_node_117 && !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q_last;
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_7_21_node_130) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_node_130; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_1_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_1_q;
    if (aux_level6_ram_8x8_0_bit_7_21_node_116 && !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q_last;
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_7_21_node_128) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_node_128; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_1_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_1_q;
    if (aux_level6_ram_8x8_0_bit_7_21_node_115 && !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q_inclk) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q_next = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q_last;
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q_last;
    }
    if (!HIGH || !aux_level6_ram_8x8_0_bit_7_21_node_126) { 
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q_next = !HIGH; //Preset
        aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_1_q_next = !aux_level6_ram_8x8_0_bit_7_21_node_126; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_ram_8x8_0_bit_7_21_node_22 = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q;
    aux_level6_ram_8x8_0_bit_7_21_node_33 = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q;
    aux_level6_ram_8x8_0_bit_7_21_node_44 = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q;
    aux_level6_ram_8x8_0_bit_7_21_node_55 = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q;
    aux_level6_ram_8x8_0_bit_7_21_node_66 = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q;
    aux_level6_ram_8x8_0_bit_7_21_node_77 = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q;
    aux_level6_ram_8x8_0_bit_7_21_node_88 = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q;
    aux_level6_ram_8x8_0_bit_7_21_node_99 = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q;
    aux_level6_ram_8x8_0_bit_7_21_node_26 = aux_level6_ram_8x8_0_bit_7_21_node_22;
    aux_level6_ram_8x8_0_bit_7_21_node_37 = aux_level6_ram_8x8_0_bit_7_21_node_33;
    aux_level6_ram_8x8_0_bit_7_21_node_48 = aux_level6_ram_8x8_0_bit_7_21_node_44;
    aux_level6_ram_8x8_0_bit_7_21_node_59 = aux_level6_ram_8x8_0_bit_7_21_node_55;
    aux_level6_ram_8x8_0_bit_7_21_node_70 = aux_level6_ram_8x8_0_bit_7_21_node_66;
    aux_level6_ram_8x8_0_bit_7_21_node_81 = aux_level6_ram_8x8_0_bit_7_21_node_77;
    aux_level6_ram_8x8_0_bit_7_21_node_92 = aux_level6_ram_8x8_0_bit_7_21_node_88;
    aux_level6_ram_8x8_0_bit_7_21_node_103 = aux_level6_ram_8x8_0_bit_7_21_node_99;
    aux_level6_ram_8x8_0_bit_7_21_node_141 = aux_level6_ram_8x8_0_bit_7_21_node_8;
    aux_level6_ram_8x8_0_bit_7_21_node_143 = aux_level6_ram_8x8_0_bit_7_21_node_10;
    aux_level6_ram_8x8_0_bit_7_21_node_145 = aux_level6_ram_8x8_0_bit_7_21_node_12;
    aux_level6_ram_8x8_0_bit_7_21_node_23 = aux_level6_ram_8x8_0_bit_7_21_node_22;
    aux_level6_ram_8x8_0_bit_7_21_node_27 = aux_level6_ram_8x8_0_bit_7_21_node_26;
    aux_level6_ram_8x8_0_bit_7_21_node_34 = aux_level6_ram_8x8_0_bit_7_21_node_33;
    aux_level6_ram_8x8_0_bit_7_21_node_38 = aux_level6_ram_8x8_0_bit_7_21_node_37;
    aux_level6_ram_8x8_0_bit_7_21_node_45 = aux_level6_ram_8x8_0_bit_7_21_node_44;
    aux_level6_ram_8x8_0_bit_7_21_node_49 = aux_level6_ram_8x8_0_bit_7_21_node_48;
    aux_level6_ram_8x8_0_bit_7_21_node_56 = aux_level6_ram_8x8_0_bit_7_21_node_55;
    aux_level6_ram_8x8_0_bit_7_21_node_60 = aux_level6_ram_8x8_0_bit_7_21_node_59;
    aux_level6_ram_8x8_0_bit_7_21_node_67 = aux_level6_ram_8x8_0_bit_7_21_node_66;
    aux_level6_ram_8x8_0_bit_7_21_node_71 = aux_level6_ram_8x8_0_bit_7_21_node_70;
    aux_level6_ram_8x8_0_bit_7_21_node_78 = aux_level6_ram_8x8_0_bit_7_21_node_77;
    aux_level6_ram_8x8_0_bit_7_21_node_82 = aux_level6_ram_8x8_0_bit_7_21_node_81;
    aux_level6_ram_8x8_0_bit_7_21_node_89 = aux_level6_ram_8x8_0_bit_7_21_node_88;
    aux_level6_ram_8x8_0_bit_7_21_node_93 = aux_level6_ram_8x8_0_bit_7_21_node_92;
    aux_level6_ram_8x8_0_bit_7_21_node_100 = aux_level6_ram_8x8_0_bit_7_21_node_99;
    aux_level6_ram_8x8_0_bit_7_21_node_104 = aux_level6_ram_8x8_0_bit_7_21_node_103;
    aux_level6_ram_8x8_0_bit_7_21_node_142 = aux_level6_ram_8x8_0_bit_7_21_node_141;
    aux_level6_ram_8x8_0_bit_7_21_node_144 = aux_level6_ram_8x8_0_bit_7_21_node_143;
    aux_level6_ram_8x8_0_bit_7_21_node_146 = aux_level6_ram_8x8_0_bit_7_21_node_145;
    // IC: READ
    aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_0 = aux_level6_ram_8x8_0_bit_7_21_node_27;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_1 = aux_level6_ram_8x8_0_bit_7_21_node_38;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_2 = aux_level6_ram_8x8_0_bit_7_21_node_49;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_3 = aux_level6_ram_8x8_0_bit_7_21_node_60;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_4 = aux_level6_ram_8x8_0_bit_7_21_node_71;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_5 = aux_level6_ram_8x8_0_bit_7_21_node_82;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_6 = aux_level6_ram_8x8_0_bit_7_21_node_93;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_7 = aux_level6_ram_8x8_0_bit_7_21_node_104;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_8 = aux_level6_ram_8x8_0_bit_7_21_node_142;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_9 = aux_level6_ram_8x8_0_bit_7_21_node_144;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_10 = aux_level6_ram_8x8_0_bit_7_21_node_146;
    aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_11 = HIGH;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_0 = aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_0;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_1 = aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_1;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_2 = aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_2;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_3 = aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_3;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_4 = aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_4;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_5 = aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_5;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_6 = aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_6;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_7 = aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_7;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_9 = aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_8;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_10 = aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_9;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_11 = aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_10;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_12 = aux_ic_input_level6_ram_8x8_0_bit_7_21_read_16_11;
    //Multiplexer
    if ((aux_level6_ram_8x8_0_bit_7_21_read_16_node_9 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_10 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_11 << 1) << 1)) == 0) {
        aux_level6_ram_8x8_0_bit_7_21_read_16_mux_8 = aux_level6_ram_8x8_0_bit_7_21_read_16_node_0;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_read_16_node_9 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_10 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_11 << 1) << 1)) == 1) {
        aux_level6_ram_8x8_0_bit_7_21_read_16_mux_8 = aux_level6_ram_8x8_0_bit_7_21_read_16_node_1;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_read_16_node_9 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_10 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_11 << 1) << 1)) == 2) {
        aux_level6_ram_8x8_0_bit_7_21_read_16_mux_8 = aux_level6_ram_8x8_0_bit_7_21_read_16_node_2;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_read_16_node_9 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_10 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_11 << 1) << 1)) == 3) {
        aux_level6_ram_8x8_0_bit_7_21_read_16_mux_8 = aux_level6_ram_8x8_0_bit_7_21_read_16_node_3;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_read_16_node_9 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_10 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_11 << 1) << 1)) == 4) {
        aux_level6_ram_8x8_0_bit_7_21_read_16_mux_8 = aux_level6_ram_8x8_0_bit_7_21_read_16_node_4;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_read_16_node_9 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_10 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_11 << 1) << 1)) == 5) {
        aux_level6_ram_8x8_0_bit_7_21_read_16_mux_8 = aux_level6_ram_8x8_0_bit_7_21_read_16_node_5;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_read_16_node_9 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_10 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_11 << 1) << 1)) == 6) {
        aux_level6_ram_8x8_0_bit_7_21_read_16_mux_8 = aux_level6_ram_8x8_0_bit_7_21_read_16_node_6;
    } else if ((aux_level6_ram_8x8_0_bit_7_21_read_16_node_9 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_10 + (aux_level6_ram_8x8_0_bit_7_21_read_16_node_11 << 1) << 1)) == 7) {
        aux_level6_ram_8x8_0_bit_7_21_read_16_mux_8 = aux_level6_ram_8x8_0_bit_7_21_read_16_node_7;
    } else {
        aux_level6_ram_8x8_0_bit_7_21_read_16_mux_8 = LOW;
    }
    //End of Multiplexer
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_14 = aux_level6_ram_8x8_0_bit_7_21_read_16_node_12;
    aux_level6_ram_8x8_0_bit_7_21_read_16_and_13 = aux_level6_ram_8x8_0_bit_7_21_read_16_mux_8 && aux_level6_ram_8x8_0_bit_7_21_read_16_node_14;
    aux_level6_ram_8x8_0_bit_7_21_read_16_node_15 = aux_level6_ram_8x8_0_bit_7_21_read_16_and_13;
    aux_level6_ram_8x8_0_bit_7_21_read_16_out = aux_level6_ram_8x8_0_bit_7_21_read_16_node_15;
    // End IC: READ
    aux_level6_ram_8x8_0_bit_7_21_node_24 = aux_level6_ram_8x8_0_bit_7_21_node_23;
    aux_level6_ram_8x8_0_bit_7_21_node_35 = aux_level6_ram_8x8_0_bit_7_21_node_34;
    aux_level6_ram_8x8_0_bit_7_21_node_46 = aux_level6_ram_8x8_0_bit_7_21_node_45;
    aux_level6_ram_8x8_0_bit_7_21_node_57 = aux_level6_ram_8x8_0_bit_7_21_node_56;
    aux_level6_ram_8x8_0_bit_7_21_node_68 = aux_level6_ram_8x8_0_bit_7_21_node_67;
    aux_level6_ram_8x8_0_bit_7_21_node_79 = aux_level6_ram_8x8_0_bit_7_21_node_78;
    aux_level6_ram_8x8_0_bit_7_21_node_90 = aux_level6_ram_8x8_0_bit_7_21_node_89;
    aux_level6_ram_8x8_0_bit_7_21_node_101 = aux_level6_ram_8x8_0_bit_7_21_node_100;
    aux_level6_ram_8x8_0_bit_7_21_node_25 = aux_level6_ram_8x8_0_bit_7_21_node_24;
    aux_level6_ram_8x8_0_bit_7_21_node_36 = aux_level6_ram_8x8_0_bit_7_21_node_35;
    aux_level6_ram_8x8_0_bit_7_21_node_47 = aux_level6_ram_8x8_0_bit_7_21_node_46;
    aux_level6_ram_8x8_0_bit_7_21_node_58 = aux_level6_ram_8x8_0_bit_7_21_node_57;
    aux_level6_ram_8x8_0_bit_7_21_node_69 = aux_level6_ram_8x8_0_bit_7_21_node_68;
    aux_level6_ram_8x8_0_bit_7_21_node_80 = aux_level6_ram_8x8_0_bit_7_21_node_79;
    aux_level6_ram_8x8_0_bit_7_21_node_91 = aux_level6_ram_8x8_0_bit_7_21_node_90;
    aux_level6_ram_8x8_0_bit_7_21_node_102 = aux_level6_ram_8x8_0_bit_7_21_node_101;
    aux_level6_ram_8x8_0_bit_7_21_node_147 = aux_level6_ram_8x8_0_bit_7_21_read_16_out;
    aux_level6_ram_8x8_0_bit_7_21_dataout = aux_level6_ram_8x8_0_bit_7_21_node_147;
    // End IC: BIT 7
    aux_level6_ram_8x8_0_node_92 = aux_level6_ram_8x8_0_bit_0_14_dataout;
    aux_level6_ram_8x8_0_node_93 = aux_level6_ram_8x8_0_bit_1_15_dataout;
    aux_level6_ram_8x8_0_node_94 = aux_level6_ram_8x8_0_bit_2_16_dataout;
    aux_level6_ram_8x8_0_node_95 = aux_level6_ram_8x8_0_bit_3_17_dataout;
    aux_level6_ram_8x8_0_node_96 = aux_level6_ram_8x8_0_bit_4_18_dataout;
    aux_level6_ram_8x8_0_node_97 = aux_level6_ram_8x8_0_bit_5_19_dataout;
    aux_level6_ram_8x8_0_node_98 = aux_level6_ram_8x8_0_bit_6_20_dataout;
    aux_level6_ram_8x8_0_node_99 = aux_level6_ram_8x8_0_bit_7_21_dataout;
    aux_level6_ram_8x8_0_dataout0 = aux_level6_ram_8x8_0_node_92;
    aux_level6_ram_8x8_0_dataout1_1 = aux_level6_ram_8x8_0_node_93;
    aux_level6_ram_8x8_0_dataout2_2 = aux_level6_ram_8x8_0_node_94;
    aux_level6_ram_8x8_0_dataout3_3 = aux_level6_ram_8x8_0_node_95;
    aux_level6_ram_8x8_0_dataout4_4 = aux_level6_ram_8x8_0_node_96;
    aux_level6_ram_8x8_0_dataout5_5 = aux_level6_ram_8x8_0_node_97;
    aux_level6_ram_8x8_0_dataout6_6 = aux_level6_ram_8x8_0_node_98;
    aux_level6_ram_8x8_0_dataout7_7 = aux_level6_ram_8x8_0_node_99;
    // End IC: LEVEL6_RAM_8X8
}

void commitFlipFlops() {
    // Clocks and data at the end of this tick, for the next one to compare with. //
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit_0_14_node_122;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit_0_14_mux_17;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q_inclk = aux_level6_ram_8x8_0_bit_0_14_node_121;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q_last = aux_level6_ram_8x8_0_bit_0_14_mux_28;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q_inclk = aux_level6_ram_8x8_0_bit_0_14_node_120;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q_last = aux_level6_ram_8x8_0_bit_0_14_mux_39;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q_inclk = aux_level6_ram_8x8_0_bit_0_14_node_119;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q_last = aux_level6_ram_8x8_0_bit_0_14_mux_50;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q_inclk = aux_level6_ram_8x8_0_bit_0_14_node_118;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q_last = aux_level6_ram_8x8_0_bit_0_14_mux_61;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q_inclk = aux_level6_ram_8x8_0_bit_0_14_node_117;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q_last = aux_level6_ram_8x8_0_bit_0_14_mux_72;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q_inclk = aux_level6_ram_8x8_0_bit_0_14_node_116;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q_last = aux_level6_ram_8x8_0_bit_0_14_mux_83;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q_inclk = aux_level6_ram_8x8_0_bit_0_14_node_115;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q_last = aux_level6_ram_8x8_0_bit_0_14_mux_94;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit_1_15_node_122;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit_1_15_mux_17;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q_inclk = aux_level6_ram_8x8_0_bit_1_15_node_121;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q_last = aux_level6_ram_8x8_0_bit_1_15_mux_28;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q_inclk = aux_level6_ram_8x8_0_bit_1_15_node_120;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q_last = aux_level6_ram_8x8_0_bit_1_15_mux_39;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q_inclk = aux_level6_ram_8x8_0_bit_1_15_node_119;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q_last = aux_level6_ram_8x8_0_bit_1_15_mux_50;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q_inclk = aux_level6_ram_8x8_0_bit_1_15_node_118;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q_last = aux_level6_ram_8x8_0_bit_1_15_mux_61;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q_inclk = aux_level6_ram_8x8_0_bit_1_15_node_117;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q_last = aux_level6_ram_8x8_0_bit_1_15_mux_72;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q_inclk = aux_level6_ram_8x8_0_bit_1_15_node_116;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q_last = aux_level6_ram_8x8_0_bit_1_15_mux_83;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q_inclk = aux_level6_ram_8x8_0_bit_1_15_node_115;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q_last = aux_level6_ram_8x8_0_bit_1_15_mux_94;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit_2_16_node_122;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit_2_16_mux_17;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q_inclk = aux_level6_ram_8x8_0_bit_2_16_node_121;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q_last = aux_level6_ram_8x8_0_bit_2_16_mux_28;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q_inclk = aux_level6_ram_8x8_0_bit_2_16_node_120;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q_last = aux_level6_ram_8x8_0_bit_2_16_mux_39;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q_inclk = aux_level6_ram_8x8_0_bit_2_16_node_119;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q_last = aux_level6_ram_8x8_0_bit_2_16_mux_50;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q_inclk = aux_level6_ram_8x8_0_bit_2_16_node_118;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q_last = aux_level6_ram_8x8_0_bit_2_16_mux_61;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q_inclk = aux_level6_ram_8x8_0_bit_2_16_node_117;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q_last = aux_level6_ram_8x8_0_bit_2_16_mux_72;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q_inclk = aux_level6_ram_8x8_0_bit_2_16_node_116;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q_last = aux_level6_ram_8x8_0_bit_2_16_mux_83;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q_inclk = aux_level6_ram_8x8_0_bit_2_16_node_115;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q_last = aux_level6_ram_8x8_0_bit_2_16_mux_94;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit_3_17_node_122;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit_3_17_mux_17;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q_inclk = aux_level6_ram_8x8_0_bit_3_17_node_121;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q_last = aux_level6_ram_8x8_0_bit_3_17_mux_28;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q_inclk = aux_level6_ram_8x8_0_bit_3_17_node_120;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q_last = aux_level6_ram_8x8_0_bit_3_17_mux_39;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q_inclk = aux_level6_ram_8x8_0_bit_3_17_node_119;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q_last = aux_level6_ram_8x8_0_bit_3_17_mux_50;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q_inclk = aux_level6_ram_8x8_0_bit_3_17_node_118;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q_last = aux_level6_ram_8x8_0_bit_3_17_mux_61;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q_inclk = aux_level6_ram_8x8_0_bit_3_17_node_117;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q_last = aux_level6_ram_8x8_0_bit_3_17_mux_72;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q_inclk = aux_level6_ram_8x8_0_bit_3_17_node_116;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q_last = aux_level6_ram_8x8_0_bit_3_17_mux_83;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q_inclk = aux_level6_ram_8x8_0_bit_3_17_node_115;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q_last = aux_level6_ram_8x8_0_bit_3_17_mux_94;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit_4_18_node_122;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit_4_18_mux_17;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q_inclk = aux_level6_ram_8x8_0_bit_4_18_node_121;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q_last = aux_level6_ram_8x8_0_bit_4_18_mux_28;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q_inclk = aux_level6_ram_8x8_0_bit_4_18_node_120;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q_last = aux_level6_ram_8x8_0_bit_4_18_mux_39;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q_inclk = aux_level6_ram_8x8_0_bit_4_18_node_119;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q_last = aux_level6_ram_8x8_0_bit_4_18_mux_50;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q_inclk = aux_level6_ram_8x8_0_bit_4_18_node_118;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q_last = aux_level6_ram_8x8_0_bit_4_18_mux_61;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q_inclk = aux_level6_ram_8x8_0_bit_4_18_node_117;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q_last = aux_level6_ram_8x8_0_bit_4_18_mux_72;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q_inclk = aux_level6_ram_8x8_0_bit_4_18_node_116;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q_last = aux_level6_ram_8x8_0_bit_4_18_mux_83;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q_inclk = aux_level6_ram_8x8_0_bit_4_18_node_115;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q_last = aux_level6_ram_8x8_0_bit_4_18_mux_94;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit_5_19_node_122;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit_5_19_mux_17;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q_inclk = aux_level6_ram_8x8_0_bit_5_19_node_121;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q_last = aux_level6_ram_8x8_0_bit_5_19_mux_28;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q_inclk = aux_level6_ram_8x8_0_bit_5_19_node_120;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q_last = aux_level6_ram_8x8_0_bit_5_19_mux_39;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q_inclk = aux_level6_ram_8x8_0_bit_5_19_node_119;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q_last = aux_level6_ram_8x8_0_bit_5_19_mux_50;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q_inclk = aux_level6_ram_8x8_0_bit_5_19_node_118;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q_last = aux_level6_ram_8x8_0_bit_5_19_mux_61;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q_inclk = aux_level6_ram_8x8_0_bit_5_19_node_117;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q_last = aux_level6_ram_8x8_0_bit_5_19_mux_72;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q_inclk = aux_level6_ram_8x8_0_bit_5_19_node_116;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q_last = aux_level6_ram_8x8_0_bit_5_19_mux_83;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q_inclk = aux_level6_ram_8x8_0_bit_5_19_node_115;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q_last = aux_level6_ram_8x8_0_bit_5_19_mux_94;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit_6_20_node_122;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit_6_20_mux_17;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q_inclk = aux_level6_ram_8x8_0_bit_6_20_node_121;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q_last = aux_level6_ram_8x8_0_bit_6_20_mux_28;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q_inclk = aux_level6_ram_8x8_0_bit_6_20_node_120;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q_last = aux_level6_ram_8x8_0_bit_6_20_mux_39;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q_inclk = aux_level6_ram_8x8_0_bit_6_20_node_119;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q_last = aux_level6_ram_8x8_0_bit_6_20_mux_50;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q_inclk = aux_level6_ram_8x8_0_bit_6_20_node_118;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q_last = aux_level6_ram_8x8_0_bit_6_20_mux_61;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q_inclk = aux_level6_ram_8x8_0_bit_6_20_node_117;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q_last = aux_level6_ram_8x8_0_bit_6_20_mux_72;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q_inclk = aux_level6_ram_8x8_0_bit_6_20_node_116;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q_last = aux_level6_ram_8x8_0_bit_6_20_mux_83;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q_inclk = aux_level6_ram_8x8_0_bit_6_20_node_115;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q_last = aux_level6_ram_8x8_0_bit_6_20_mux_94;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q_inclk = aux_level6_ram_8x8_0_bit_7_21_node_122;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q_last = aux_level6_ram_8x8_0_bit_7_21_mux_17;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q_inclk = aux_level6_ram_8x8_0_bit_7_21_node_121;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q_last = aux_level6_ram_8x8_0_bit_7_21_mux_28;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q_inclk = aux_level6_ram_8x8_0_bit_7_21_node_120;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q_last = aux_level6_ram_8x8_0_bit_7_21_mux_39;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q_inclk = aux_level6_ram_8x8_0_bit_7_21_node_119;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q_last = aux_level6_ram_8x8_0_bit_7_21_mux_50;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q_inclk = aux_level6_ram_8x8_0_bit_7_21_node_118;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q_last = aux_level6_ram_8x8_0_bit_7_21_mux_61;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q_inclk = aux_level6_ram_8x8_0_bit_7_21_node_117;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q_last = aux_level6_ram_8x8_0_bit_7_21_mux_72;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q_inclk = aux_level6_ram_8x8_0_bit_7_21_node_116;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q_last = aux_level6_ram_8x8_0_bit_7_21_mux_83;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q_inclk = aux_level6_ram_8x8_0_bit_7_21_node_115;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q_last = aux_level6_ram_8x8_0_bit_7_21_mux_94;
    // All outputs at once. //
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_0_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_1_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_29_1_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_0_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_1_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_40_1_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_0_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_1_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_51_1_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_0_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_1_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_62_1_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_0_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_1_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_73_1_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_0_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_1_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_84_1_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_0_q_next;
    aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_1_q = aux_level6_ram_8x8_0_bit_0_14_d_flip_flop_95_1_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_0_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_1_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_29_1_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_0_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_1_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_40_1_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_0_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_1_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_51_1_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_0_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_1_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_62_1_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_0_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_1_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_73_1_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_0_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_1_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_84_1_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_0_q_next;
    aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_1_q = aux_level6_ram_8x8_0_bit_1_15_d_flip_flop_95_1_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_0_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_1_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_29_1_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_0_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_1_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_40_1_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_0_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_1_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_51_1_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_0_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_1_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_62_1_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_0_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_1_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_73_1_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_0_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_1_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_84_1_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_0_q_next;
    aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_1_q = aux_level6_ram_8x8_0_bit_2_16_d_flip_flop_95_1_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_0_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_1_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_29_1_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_0_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_1_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_40_1_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_0_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_1_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_51_1_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_0_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_1_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_62_1_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_0_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_1_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_73_1_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_0_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_1_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_84_1_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_0_q_next;
    aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_1_q = aux_level6_ram_8x8_0_bit_3_17_d_flip_flop_95_1_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_0_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_1_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_29_1_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_0_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_1_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_40_1_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_0_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_1_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_51_1_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_0_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_1_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_62_1_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_0_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_1_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_73_1_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_0_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_1_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_84_1_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_0_q_next;
    aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_1_q = aux_level6_ram_8x8_0_bit_4_18_d_flip_flop_95_1_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_0_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_1_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_29_1_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_0_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_1_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_40_1_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_0_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_1_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_51_1_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_0_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_1_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_62_1_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_0_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_1_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_73_1_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_0_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_1_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_84_1_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_0_q_next;
    aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_1_q = aux_level6_ram_8x8_0_bit_5_19_d_flip_flop_95_1_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_0_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_1_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_29_1_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_0_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_1_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_40_1_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_0_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_1_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_51_1_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_0_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_1_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_62_1_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_0_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_1_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_73_1_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_0_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_1_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_84_1_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_0_q_next;
    aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_1_q = aux_level6_ram_8x8_0_bit_6_20_d_flip_flop_95_1_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_0_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_1_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_18_1_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_0_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_1_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_29_1_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_0_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_1_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_40_1_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_0_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_1_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_51_1_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_0_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_1_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_62_1_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_0_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_1_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_73_1_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_0_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_1_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_84_1_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_0_q_next;
    aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_1_q = aux_level6_ram_8x8_0_bit_7_21_d_flip_flop_95_1_q_next;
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
