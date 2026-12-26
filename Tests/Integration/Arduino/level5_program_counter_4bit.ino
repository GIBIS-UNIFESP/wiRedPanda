// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 16/18 pins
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
const int led5_1 = 8;
const int led6_1 = 9;
const int led7_1 = 10;
const int led8_1 = 11;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
bool input_switch7_val = LOW;
bool input_switch8_val = LOW;
// IC: LEVEL5_PROGRAM_COUNTER_4BIT
bool aux_level5_program_counter_4bit_0_pc0 = LOW;
bool aux_level5_program_counter_4bit_0_pc1_1 = LOW;
bool aux_level5_program_counter_4bit_0_pc2_2 = LOW;
bool aux_level5_program_counter_4bit_0_pc3_3 = LOW;
bool aux_level5_program_counter_4bit_0_pcplus10_4 = LOW;
bool aux_level5_program_counter_4bit_0_pcplus11_5 = LOW;
bool aux_level5_program_counter_4bit_0_pcplus12_6 = LOW;
bool aux_level5_program_counter_4bit_0_pcplus13_7 = LOW;
// IC: NEXT
bool aux_level5_program_counter_4bit_0_next_0_out0 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_out1_1 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_out2_2 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_out3_3 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_7 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_8 = LOW;
// IC: BIT 0
bool aux_level5_program_counter_4bit_0_next_0_bit_0_9_out = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_0_9_mux_2 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_0_9_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_0_9_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_0_9_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_0_9_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_0_9_3 = LOW;
// End IC: BIT 0
// IC: BIT 1
bool aux_level5_program_counter_4bit_0_next_0_bit_1_10_out = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_1_10_mux_2 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_1_10_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_1_10_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_1_10_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_1_10_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_1_10_3 = LOW;
// End IC: BIT 1
// IC: BIT 2
bool aux_level5_program_counter_4bit_0_next_0_bit_2_11_out = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_2_11_mux_2 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_2_11_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_2_11_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_2_11_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_2_11_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_2_11_3 = LOW;
// End IC: BIT 2
// IC: BIT 3
bool aux_level5_program_counter_4bit_0_next_0_bit_3_12_out = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_3_12_mux_2 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_3_12_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_3_12_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_3_12_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_3_12_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_bit_3_12_3 = LOW;
// End IC: BIT 3
bool aux_level5_program_counter_4bit_0_next_0_node_13 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_14 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_15 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_16 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_17 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_18 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_19 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_20 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_21 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_22 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_23 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_24 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_25 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_26 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_27 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_28 = LOW;
bool aux_level5_program_counter_4bit_0_next_0_node_29 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_3 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_4 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_5 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_next_0_8 = LOW;
// End IC: NEXT
// IC: PC
bool aux_level5_program_counter_4bit_0_pc_1_q0 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q1_1 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q2_2 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q3_3 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_6 = LOW;
// IC: Q OR DATA
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_out0 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_out1_1 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_out2_2 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_out3_3 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_7 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_8 = LOW;
// IC: BIT 0
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_out = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_mux_2 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_3 = LOW;
// End IC: BIT 0
// IC: BIT 1
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_out = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_mux_2 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_3 = LOW;
// End IC: BIT 1
// IC: BIT 2
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_out = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_mux_2 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_3 = LOW;
// End IC: BIT 2
// IC: BIT 3
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_out = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_mux_2 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_3 = LOW;
// End IC: BIT 3
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_13 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_14 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_15 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_16 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_17 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_18 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_19 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_20 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_21 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_22 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_23 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_24 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_25 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_26 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_27 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_28 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_29 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_3 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_4 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_5 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_8 = LOW;
// End IC: Q OR DATA
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q_next = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_1_q = HIGH;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_1_q_next = HIGH;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q_inclk = HIGH;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q_last = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q_next = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_1_q = HIGH;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_1_q_next = HIGH;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q_inclk = HIGH;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q_last = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q_next = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_1_q = HIGH;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_1_q_next = HIGH;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q_inclk = HIGH;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q_last = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q_next = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_1_q = HIGH;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_1_q_next = HIGH;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q_inclk = HIGH;
bool aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q_last = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_12 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_13 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_14 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_15 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_16 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_17 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_18 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_19 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_20 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_21 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_22 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_23 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_24 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_25 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_26 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_27 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_28 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_29 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_30 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_31 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_32 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_33 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_34 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_35 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_36 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_37 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_38 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_39 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_40 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_41 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_42 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_43 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_44 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_45 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_46 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_47 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_48 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_49 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_50 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_51 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_52 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_not_53 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_54 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_55 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_56 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_57 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_58 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_59 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_60 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_61 = LOW;
bool aux_level5_program_counter_4bit_0_pc_1_node_62 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_3 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_4 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_5 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_pc_1_6 = LOW;
// End IC: PC
// IC: PLUS 1
bool aux_level5_program_counter_4bit_0_plus_1_2_sum0 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_sum1_1 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_sum2_2 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_sum3_3 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_carryout_4 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_7 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_8 = LOW;
// IC: BIT 0
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_sum = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_carryout_1 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_xor_3 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_and_4 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_7 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_9 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_xor_10 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_and_11 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_12 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_13 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_14 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_15 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_16 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_or_17 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_18 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_19 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_20 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_21 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_0_9_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_0_9_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_0_9_2 = LOW;
// End IC: BIT 0
bool aux_level5_program_counter_4bit_0_plus_1_2_node_10 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_11 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_12 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_13 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_14 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_15 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_16 = LOW;
// IC: BIT 1
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_sum = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_carryout_1 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_xor_3 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_and_4 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_7 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_9 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_xor_10 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_and_11 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_12 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_13 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_14 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_15 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_16 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_or_17 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_18 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_19 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_20 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_21 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_1_17_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_1_17_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_1_17_2 = LOW;
// End IC: BIT 1
bool aux_level5_program_counter_4bit_0_plus_1_2_node_18 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_19 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_20 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_21 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_22 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_23 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_24 = LOW;
// IC: BIT 2
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_sum = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_carryout_1 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_xor_3 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_and_4 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_7 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_9 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_xor_10 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_and_11 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_12 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_13 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_14 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_15 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_16 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_or_17 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_18 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_19 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_20 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_21 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_2_25_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_2_25_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_2_25_2 = LOW;
// End IC: BIT 2
bool aux_level5_program_counter_4bit_0_plus_1_2_node_26 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_27 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_28 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_29 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_30 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_31 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_32 = LOW;
// IC: BIT 3
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_sum = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_carryout_1 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_xor_3 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_and_4 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_7 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_9 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_xor_10 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_and_11 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_12 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_13 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_14 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_15 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_16 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_or_17 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_18 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_19 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_20 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_21 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_3_33_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_3_33_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_3_33_2 = LOW;
// End IC: BIT 3
bool aux_level5_program_counter_4bit_0_plus_1_2_node_34 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_35 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_36 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_37 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_38 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_39 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_40 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_41 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_42 = LOW;
bool aux_level5_program_counter_4bit_0_plus_1_2_node_43 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_3 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_4 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_5 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plus_1_2_8 = LOW;
// End IC: PLUS 1
bool aux_level5_program_counter_4bit_0_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_node_7 = LOW;
bool aux_level5_program_counter_4bit_0_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_node_9 = LOW;
bool aux_level5_program_counter_4bit_0_node_10 = LOW;
bool aux_level5_program_counter_4bit_0_or_11 = LOW;
bool aux_level5_program_counter_4bit_0_node_12 = LOW;
bool aux_level5_program_counter_4bit_0_node_13 = LOW;
bool aux_level5_program_counter_4bit_0_node_14 = LOW;
bool aux_level5_program_counter_4bit_0_node_15 = LOW;
bool aux_level5_program_counter_4bit_0_node_16 = LOW;
bool aux_level5_program_counter_4bit_0_node_17 = LOW;
bool aux_level5_program_counter_4bit_0_node_18 = LOW;
bool aux_level5_program_counter_4bit_0_node_19 = LOW;
bool aux_level5_program_counter_4bit_0_node_20 = LOW;
bool aux_level5_program_counter_4bit_0_node_21 = LOW;
bool aux_level5_program_counter_4bit_0_node_23 = LOW;
bool aux_level5_program_counter_4bit_0_node_24 = LOW;
bool aux_level5_program_counter_4bit_0_node_25 = LOW;
bool aux_level5_program_counter_4bit_0_node_26 = LOW;
bool aux_level5_program_counter_4bit_0_node_27 = LOW;
bool aux_level5_program_counter_4bit_0_node_28 = LOW;
bool aux_level5_program_counter_4bit_0_node_29 = LOW;
bool aux_level5_program_counter_4bit_0_node_30 = LOW;
bool aux_level5_program_counter_4bit_0_node_31 = LOW;
bool aux_level5_program_counter_4bit_0_node_32 = LOW;
bool aux_level5_program_counter_4bit_0_node_33 = LOW;
bool aux_level5_program_counter_4bit_0_node_34 = LOW;
bool aux_level5_program_counter_4bit_0_node_35 = LOW;
bool aux_level5_program_counter_4bit_0_node_36 = LOW;
bool aux_level5_program_counter_4bit_0_node_37 = LOW;
bool aux_level5_program_counter_4bit_0_node_38 = LOW;
bool aux_level5_program_counter_4bit_0_node_39 = LOW;
bool aux_level5_program_counter_4bit_0_node_40 = LOW;
bool aux_level5_program_counter_4bit_0_node_41 = LOW;
bool aux_level5_program_counter_4bit_0_node_42 = LOW;
bool aux_level5_program_counter_4bit_0_node_43 = LOW;
bool aux_level5_program_counter_4bit_0_node_44 = LOW;
bool aux_level5_program_counter_4bit_0_node_45 = LOW;
bool aux_level5_program_counter_4bit_0_node_46 = LOW;
bool aux_level5_program_counter_4bit_0_node_47 = LOW;
bool aux_level5_program_counter_4bit_0_node_48 = LOW;
bool aux_level5_program_counter_4bit_0_node_49 = LOW;
bool aux_level5_program_counter_4bit_0_node_50 = LOW;
bool aux_level5_program_counter_4bit_0_node_51 = LOW;
bool aux_level5_program_counter_4bit_0_node_52 = LOW;
bool aux_level5_program_counter_4bit_0_node_53 = LOW;
bool aux_level5_program_counter_4bit_0_node_54 = LOW;
bool aux_level5_program_counter_4bit_0_node_55 = LOW;
bool aux_level5_program_counter_4bit_0_node_56 = LOW;
bool aux_level5_program_counter_4bit_0_node_57 = LOW;
bool aux_level5_program_counter_4bit_0_node_58 = LOW;
bool aux_level5_program_counter_4bit_0_node_59 = LOW;
bool aux_level5_program_counter_4bit_0_node_60 = LOW;
bool aux_level5_program_counter_4bit_0_node_61 = LOW;
bool aux_level5_program_counter_4bit_0_node_62 = LOW;
bool aux_level5_program_counter_4bit_0_node_63 = LOW;
bool aux_level5_program_counter_4bit_0_node_64 = LOW;
bool aux_level5_program_counter_4bit_0_node_65 = LOW;
bool aux_level5_program_counter_4bit_0_node_66 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_3 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_4 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_5 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_7 = LOW;
// End IC: LEVEL5_PROGRAM_COUNTER_4BIT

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
    // IC: LEVEL5_PROGRAM_COUNTER_4BIT
    aux_ic_input_level5_program_counter_4bit_0_0 = input_switch1_val;
    aux_ic_input_level5_program_counter_4bit_0_1 = input_switch2_val;
    aux_ic_input_level5_program_counter_4bit_0_2 = input_switch3_val;
    aux_ic_input_level5_program_counter_4bit_0_3 = input_switch4_val;
    aux_ic_input_level5_program_counter_4bit_0_4 = input_switch5_val;
    aux_ic_input_level5_program_counter_4bit_0_5 = input_switch6_val;
    aux_ic_input_level5_program_counter_4bit_0_6 = input_switch7_val;
    aux_ic_input_level5_program_counter_4bit_0_7 = input_switch8_val;
    aux_level5_program_counter_4bit_0_node_8 = aux_ic_input_level5_program_counter_4bit_0_5;
    aux_level5_program_counter_4bit_0_node_7 = aux_ic_input_level5_program_counter_4bit_0_4;
    aux_level5_program_counter_4bit_0_node_3 = aux_ic_input_level5_program_counter_4bit_0_0;
    aux_level5_program_counter_4bit_0_node_4 = aux_ic_input_level5_program_counter_4bit_0_1;
    aux_level5_program_counter_4bit_0_node_5 = aux_ic_input_level5_program_counter_4bit_0_2;
    aux_level5_program_counter_4bit_0_node_6 = aux_ic_input_level5_program_counter_4bit_0_3;
    aux_level5_program_counter_4bit_0_node_9 = aux_ic_input_level5_program_counter_4bit_0_6;
    aux_level5_program_counter_4bit_0_node_10 = aux_ic_input_level5_program_counter_4bit_0_7;
    aux_level5_program_counter_4bit_0_node_14 = aux_level5_program_counter_4bit_0_node_8;
    aux_level5_program_counter_4bit_0_node_12 = aux_level5_program_counter_4bit_0_node_7;
    aux_level5_program_counter_4bit_0_node_15 = aux_level5_program_counter_4bit_0_node_14;
    aux_level5_program_counter_4bit_0_or_11 = aux_level5_program_counter_4bit_0_node_12 || aux_level5_program_counter_4bit_0_node_15;
    aux_level5_program_counter_4bit_0_node_23 = aux_level5_program_counter_4bit_0_node_3;
    aux_level5_program_counter_4bit_0_node_34 = aux_level5_program_counter_4bit_0_node_4;
    aux_level5_program_counter_4bit_0_node_45 = aux_level5_program_counter_4bit_0_node_5;
    aux_level5_program_counter_4bit_0_node_56 = aux_level5_program_counter_4bit_0_node_6;
    aux_level5_program_counter_4bit_0_node_13 = aux_level5_program_counter_4bit_0_node_12;
    aux_level5_program_counter_4bit_0_node_16 = aux_level5_program_counter_4bit_0_node_10;
    aux_level5_program_counter_4bit_0_node_18 = aux_level5_program_counter_4bit_0_or_11;
    aux_level5_program_counter_4bit_0_node_20 = aux_level5_program_counter_4bit_0_node_9;
    aux_level5_program_counter_4bit_0_node_24 = aux_level5_program_counter_4bit_0_node_23;
    aux_level5_program_counter_4bit_0_node_35 = aux_level5_program_counter_4bit_0_node_34;
    aux_level5_program_counter_4bit_0_node_46 = aux_level5_program_counter_4bit_0_node_45;
    aux_level5_program_counter_4bit_0_node_57 = aux_level5_program_counter_4bit_0_node_56;
    // IC: NEXT
    aux_ic_input_level5_program_counter_4bit_0_next_0_0 = aux_level5_program_counter_4bit_0_node_31;
    aux_ic_input_level5_program_counter_4bit_0_next_0_1 = aux_level5_program_counter_4bit_0_node_42;
    aux_ic_input_level5_program_counter_4bit_0_next_0_2 = aux_level5_program_counter_4bit_0_node_53;
    aux_ic_input_level5_program_counter_4bit_0_next_0_3 = aux_level5_program_counter_4bit_0_node_64;
    aux_ic_input_level5_program_counter_4bit_0_next_0_4 = aux_level5_program_counter_4bit_0_node_24;
    aux_ic_input_level5_program_counter_4bit_0_next_0_5 = aux_level5_program_counter_4bit_0_node_35;
    aux_ic_input_level5_program_counter_4bit_0_next_0_6 = aux_level5_program_counter_4bit_0_node_46;
    aux_ic_input_level5_program_counter_4bit_0_next_0_7 = aux_level5_program_counter_4bit_0_node_57;
    aux_ic_input_level5_program_counter_4bit_0_next_0_8 = aux_level5_program_counter_4bit_0_node_13;
    aux_level5_program_counter_4bit_0_next_0_node_8 = aux_ic_input_level5_program_counter_4bit_0_next_0_8;
    aux_level5_program_counter_4bit_0_next_0_node_4 = aux_ic_input_level5_program_counter_4bit_0_next_0_4;
    aux_level5_program_counter_4bit_0_next_0_node_5 = aux_ic_input_level5_program_counter_4bit_0_next_0_5;
    aux_level5_program_counter_4bit_0_next_0_node_6 = aux_ic_input_level5_program_counter_4bit_0_next_0_6;
    aux_level5_program_counter_4bit_0_next_0_node_7 = aux_ic_input_level5_program_counter_4bit_0_next_0_7;
    aux_level5_program_counter_4bit_0_next_0_node_0 = aux_ic_input_level5_program_counter_4bit_0_next_0_0;
    aux_level5_program_counter_4bit_0_next_0_node_1 = aux_ic_input_level5_program_counter_4bit_0_next_0_1;
    aux_level5_program_counter_4bit_0_next_0_node_2 = aux_ic_input_level5_program_counter_4bit_0_next_0_2;
    aux_level5_program_counter_4bit_0_next_0_node_3 = aux_ic_input_level5_program_counter_4bit_0_next_0_3;
    aux_level5_program_counter_4bit_0_next_0_node_21 = aux_level5_program_counter_4bit_0_next_0_node_8;
    aux_level5_program_counter_4bit_0_next_0_node_22 = aux_level5_program_counter_4bit_0_next_0_node_21;
    aux_level5_program_counter_4bit_0_next_0_node_23 = aux_level5_program_counter_4bit_0_next_0_node_22;
    aux_level5_program_counter_4bit_0_next_0_node_13 = aux_level5_program_counter_4bit_0_next_0_node_4;
    aux_level5_program_counter_4bit_0_next_0_node_15 = aux_level5_program_counter_4bit_0_next_0_node_5;
    aux_level5_program_counter_4bit_0_next_0_node_17 = aux_level5_program_counter_4bit_0_next_0_node_6;
    aux_level5_program_counter_4bit_0_next_0_node_19 = aux_level5_program_counter_4bit_0_next_0_node_7;
    aux_level5_program_counter_4bit_0_next_0_node_24 = aux_level5_program_counter_4bit_0_next_0_node_23;
    aux_level5_program_counter_4bit_0_next_0_node_14 = aux_level5_program_counter_4bit_0_next_0_node_13;
    aux_level5_program_counter_4bit_0_next_0_node_16 = aux_level5_program_counter_4bit_0_next_0_node_15;
    aux_level5_program_counter_4bit_0_next_0_node_18 = aux_level5_program_counter_4bit_0_next_0_node_17;
    aux_level5_program_counter_4bit_0_next_0_node_20 = aux_level5_program_counter_4bit_0_next_0_node_19;
    aux_level5_program_counter_4bit_0_next_0_node_25 = aux_level5_program_counter_4bit_0_next_0_node_24;
    // IC: BIT 0
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_0_9_0 = aux_level5_program_counter_4bit_0_next_0_node_0;
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_0_9_1 = aux_level5_program_counter_4bit_0_next_0_node_14;
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_0_9_2 = aux_level5_program_counter_4bit_0_next_0_node_25;
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_0_9_3 = HIGH;
    aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_0 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_0_9_0;
    aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_1 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_0_9_1;
    aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_3 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_0_9_2;
    aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_4 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_0_9_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_3) == 0) {
        aux_level5_program_counter_4bit_0_next_0_bit_0_9_mux_2 = aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_0;
    } else if ((aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_3) == 1) {
        aux_level5_program_counter_4bit_0_next_0_bit_0_9_mux_2 = aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_1;
    } else {
        aux_level5_program_counter_4bit_0_next_0_bit_0_9_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_6 = aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_4;
    aux_level5_program_counter_4bit_0_next_0_bit_0_9_and_5 = aux_level5_program_counter_4bit_0_next_0_bit_0_9_mux_2 && aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_6;
    aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_7 = aux_level5_program_counter_4bit_0_next_0_bit_0_9_and_5;
    aux_level5_program_counter_4bit_0_next_0_bit_0_9_out = aux_level5_program_counter_4bit_0_next_0_bit_0_9_node_7;
    // End IC: BIT 0
    // IC: BIT 1
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_1_10_0 = aux_level5_program_counter_4bit_0_next_0_node_1;
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_1_10_1 = aux_level5_program_counter_4bit_0_next_0_node_16;
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_1_10_2 = aux_level5_program_counter_4bit_0_next_0_node_24;
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_1_10_3 = HIGH;
    aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_0 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_1_10_0;
    aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_1 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_1_10_1;
    aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_3 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_1_10_2;
    aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_4 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_1_10_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_3) == 0) {
        aux_level5_program_counter_4bit_0_next_0_bit_1_10_mux_2 = aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_0;
    } else if ((aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_3) == 1) {
        aux_level5_program_counter_4bit_0_next_0_bit_1_10_mux_2 = aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_1;
    } else {
        aux_level5_program_counter_4bit_0_next_0_bit_1_10_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_6 = aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_4;
    aux_level5_program_counter_4bit_0_next_0_bit_1_10_and_5 = aux_level5_program_counter_4bit_0_next_0_bit_1_10_mux_2 && aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_6;
    aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_7 = aux_level5_program_counter_4bit_0_next_0_bit_1_10_and_5;
    aux_level5_program_counter_4bit_0_next_0_bit_1_10_out = aux_level5_program_counter_4bit_0_next_0_bit_1_10_node_7;
    // End IC: BIT 1
    // IC: BIT 2
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_2_11_0 = aux_level5_program_counter_4bit_0_next_0_node_2;
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_2_11_1 = aux_level5_program_counter_4bit_0_next_0_node_18;
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_2_11_2 = aux_level5_program_counter_4bit_0_next_0_node_23;
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_2_11_3 = HIGH;
    aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_0 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_2_11_0;
    aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_1 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_2_11_1;
    aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_3 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_2_11_2;
    aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_4 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_2_11_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_3) == 0) {
        aux_level5_program_counter_4bit_0_next_0_bit_2_11_mux_2 = aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_0;
    } else if ((aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_3) == 1) {
        aux_level5_program_counter_4bit_0_next_0_bit_2_11_mux_2 = aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_1;
    } else {
        aux_level5_program_counter_4bit_0_next_0_bit_2_11_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_6 = aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_4;
    aux_level5_program_counter_4bit_0_next_0_bit_2_11_and_5 = aux_level5_program_counter_4bit_0_next_0_bit_2_11_mux_2 && aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_6;
    aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_7 = aux_level5_program_counter_4bit_0_next_0_bit_2_11_and_5;
    aux_level5_program_counter_4bit_0_next_0_bit_2_11_out = aux_level5_program_counter_4bit_0_next_0_bit_2_11_node_7;
    // End IC: BIT 2
    // IC: BIT 3
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_3_12_0 = aux_level5_program_counter_4bit_0_next_0_node_3;
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_3_12_1 = aux_level5_program_counter_4bit_0_next_0_node_20;
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_3_12_2 = aux_level5_program_counter_4bit_0_next_0_node_22;
    aux_ic_input_level5_program_counter_4bit_0_next_0_bit_3_12_3 = HIGH;
    aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_0 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_3_12_0;
    aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_1 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_3_12_1;
    aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_3 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_3_12_2;
    aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_4 = aux_ic_input_level5_program_counter_4bit_0_next_0_bit_3_12_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_3) == 0) {
        aux_level5_program_counter_4bit_0_next_0_bit_3_12_mux_2 = aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_0;
    } else if ((aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_3) == 1) {
        aux_level5_program_counter_4bit_0_next_0_bit_3_12_mux_2 = aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_1;
    } else {
        aux_level5_program_counter_4bit_0_next_0_bit_3_12_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_6 = aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_4;
    aux_level5_program_counter_4bit_0_next_0_bit_3_12_and_5 = aux_level5_program_counter_4bit_0_next_0_bit_3_12_mux_2 && aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_6;
    aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_7 = aux_level5_program_counter_4bit_0_next_0_bit_3_12_and_5;
    aux_level5_program_counter_4bit_0_next_0_bit_3_12_out = aux_level5_program_counter_4bit_0_next_0_bit_3_12_node_7;
    // End IC: BIT 3
    aux_level5_program_counter_4bit_0_next_0_node_26 = aux_level5_program_counter_4bit_0_next_0_bit_0_9_out;
    aux_level5_program_counter_4bit_0_next_0_node_27 = aux_level5_program_counter_4bit_0_next_0_bit_1_10_out;
    aux_level5_program_counter_4bit_0_next_0_node_28 = aux_level5_program_counter_4bit_0_next_0_bit_2_11_out;
    aux_level5_program_counter_4bit_0_next_0_node_29 = aux_level5_program_counter_4bit_0_next_0_bit_3_12_out;
    aux_level5_program_counter_4bit_0_next_0_out0 = aux_level5_program_counter_4bit_0_next_0_node_26;
    aux_level5_program_counter_4bit_0_next_0_out1_1 = aux_level5_program_counter_4bit_0_next_0_node_27;
    aux_level5_program_counter_4bit_0_next_0_out2_2 = aux_level5_program_counter_4bit_0_next_0_node_28;
    aux_level5_program_counter_4bit_0_next_0_out3_3 = aux_level5_program_counter_4bit_0_next_0_node_29;
    // End IC: NEXT
    aux_level5_program_counter_4bit_0_node_17 = aux_level5_program_counter_4bit_0_node_16;
    aux_level5_program_counter_4bit_0_node_19 = aux_level5_program_counter_4bit_0_node_18;
    aux_level5_program_counter_4bit_0_node_21 = aux_level5_program_counter_4bit_0_node_20;
    // IC: PC
    aux_ic_input_level5_program_counter_4bit_0_pc_1_0 = aux_level5_program_counter_4bit_0_next_0_out0;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_1 = aux_level5_program_counter_4bit_0_next_0_out1_1;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_2 = aux_level5_program_counter_4bit_0_next_0_out2_2;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_3 = aux_level5_program_counter_4bit_0_next_0_out3_3;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_4 = aux_level5_program_counter_4bit_0_node_17;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_5 = aux_level5_program_counter_4bit_0_node_19;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_6 = aux_level5_program_counter_4bit_0_node_21;
    aux_level5_program_counter_4bit_0_pc_1_node_6 = aux_ic_input_level5_program_counter_4bit_0_pc_1_6;
    aux_level5_program_counter_4bit_0_pc_1_node_0 = aux_ic_input_level5_program_counter_4bit_0_pc_1_0;
    aux_level5_program_counter_4bit_0_pc_1_node_1 = aux_ic_input_level5_program_counter_4bit_0_pc_1_1;
    aux_level5_program_counter_4bit_0_pc_1_node_2 = aux_ic_input_level5_program_counter_4bit_0_pc_1_2;
    aux_level5_program_counter_4bit_0_pc_1_node_3 = aux_ic_input_level5_program_counter_4bit_0_pc_1_3;
    aux_level5_program_counter_4bit_0_pc_1_node_4 = aux_ic_input_level5_program_counter_4bit_0_pc_1_4;
    aux_level5_program_counter_4bit_0_pc_1_node_5 = aux_ic_input_level5_program_counter_4bit_0_pc_1_5;
    aux_level5_program_counter_4bit_0_pc_1_not_53 = !aux_level5_program_counter_4bit_0_pc_1_node_6;
    aux_level5_program_counter_4bit_0_pc_1_node_54 = aux_level5_program_counter_4bit_0_pc_1_not_53;
    aux_level5_program_counter_4bit_0_pc_1_node_12 = aux_level5_program_counter_4bit_0_pc_1_node_5;
    aux_level5_program_counter_4bit_0_pc_1_node_14 = aux_level5_program_counter_4bit_0_pc_1_node_0;
    aux_level5_program_counter_4bit_0_pc_1_node_21 = aux_level5_program_counter_4bit_0_pc_1_node_1;
    aux_level5_program_counter_4bit_0_pc_1_node_30 = aux_level5_program_counter_4bit_0_pc_1_node_2;
    aux_level5_program_counter_4bit_0_pc_1_node_39 = aux_level5_program_counter_4bit_0_pc_1_node_3;
    aux_level5_program_counter_4bit_0_pc_1_node_48 = aux_level5_program_counter_4bit_0_pc_1_node_4;
    aux_level5_program_counter_4bit_0_pc_1_node_55 = aux_level5_program_counter_4bit_0_pc_1_node_54;
    aux_level5_program_counter_4bit_0_pc_1_node_13 = aux_level5_program_counter_4bit_0_pc_1_node_12;
    aux_level5_program_counter_4bit_0_pc_1_node_15 = aux_level5_program_counter_4bit_0_pc_1_node_14;
    aux_level5_program_counter_4bit_0_pc_1_node_22 = aux_level5_program_counter_4bit_0_pc_1_node_21;
    aux_level5_program_counter_4bit_0_pc_1_node_31 = aux_level5_program_counter_4bit_0_pc_1_node_30;
    aux_level5_program_counter_4bit_0_pc_1_node_40 = aux_level5_program_counter_4bit_0_pc_1_node_39;
    aux_level5_program_counter_4bit_0_pc_1_node_49 = aux_level5_program_counter_4bit_0_pc_1_node_48;
    aux_level5_program_counter_4bit_0_pc_1_node_57 = aux_level5_program_counter_4bit_0_pc_1_node_55;
    // IC: Q OR DATA
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_0 = aux_level5_program_counter_4bit_0_pc_1_node_20;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_1 = aux_level5_program_counter_4bit_0_pc_1_node_29;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_2 = aux_level5_program_counter_4bit_0_pc_1_node_38;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_3 = aux_level5_program_counter_4bit_0_pc_1_node_47;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_4 = aux_level5_program_counter_4bit_0_pc_1_node_15;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_5 = aux_level5_program_counter_4bit_0_pc_1_node_22;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_6 = aux_level5_program_counter_4bit_0_pc_1_node_31;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_7 = aux_level5_program_counter_4bit_0_pc_1_node_40;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_8 = aux_level5_program_counter_4bit_0_pc_1_node_13;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_8 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_8;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_4 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_4;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_5 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_5;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_6 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_6;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_7 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_7;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_0 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_0;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_1 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_1;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_2 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_2;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_3 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_3;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_21 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_8;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_22 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_21;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_23 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_22;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_13 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_4;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_15 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_5;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_17 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_6;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_19 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_7;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_24 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_23;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_14 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_13;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_16 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_15;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_18 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_17;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_20 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_19;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_25 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_24;
    // IC: BIT 0
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_0 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_0;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_1 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_14;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_25;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_3 = HIGH;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_0 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_0;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_1 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_1;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_3 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_2;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_4 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_3) == 0) {
        aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_mux_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_0;
    } else if ((aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_3) == 1) {
        aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_mux_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_1;
    } else {
        aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_6 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_4;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_and_5 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_mux_2 && aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_6;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_7 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_and_5;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_out = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_node_7;
    // End IC: BIT 0
    // IC: BIT 1
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_0 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_1;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_1 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_16;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_24;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_3 = HIGH;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_0 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_0;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_1 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_1;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_3 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_2;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_4 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_3) == 0) {
        aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_mux_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_0;
    } else if ((aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_3) == 1) {
        aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_mux_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_1;
    } else {
        aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_6 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_4;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_and_5 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_mux_2 && aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_6;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_7 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_and_5;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_out = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_node_7;
    // End IC: BIT 1
    // IC: BIT 2
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_0 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_2;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_1 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_18;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_23;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_3 = HIGH;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_0 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_0;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_1 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_1;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_3 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_2;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_4 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_3) == 0) {
        aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_mux_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_0;
    } else if ((aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_3) == 1) {
        aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_mux_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_1;
    } else {
        aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_6 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_4;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_and_5 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_mux_2 && aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_6;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_7 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_and_5;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_out = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_node_7;
    // End IC: BIT 2
    // IC: BIT 3
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_0 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_3;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_1 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_20;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_22;
    aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_3 = HIGH;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_0 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_0;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_1 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_1;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_3 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_2;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_4 = aux_ic_input_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_3) == 0) {
        aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_mux_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_0;
    } else if ((aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_3) == 1) {
        aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_mux_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_1;
    } else {
        aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_mux_2 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_6 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_4;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_and_5 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_mux_2 && aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_6;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_7 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_and_5;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_out = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_node_7;
    // End IC: BIT 3
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_26 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_0_9_out;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_27 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_1_10_out;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_28 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_2_11_out;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_29 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_bit_3_12_out;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_out0 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_26;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_out1_1 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_27;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_out2_2 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_28;
    aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_out3_3 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_node_29;
    // End IC: Q OR DATA
    aux_level5_program_counter_4bit_0_pc_1_node_50 = aux_level5_program_counter_4bit_0_pc_1_node_49;
    aux_level5_program_counter_4bit_0_pc_1_node_59 = aux_level5_program_counter_4bit_0_pc_1_node_57;
    aux_level5_program_counter_4bit_0_pc_1_node_23 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_out1_1;
    aux_level5_program_counter_4bit_0_pc_1_node_32 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_out2_2;
    aux_level5_program_counter_4bit_0_pc_1_node_41 = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_out3_3;
    aux_level5_program_counter_4bit_0_pc_1_node_51 = aux_level5_program_counter_4bit_0_pc_1_node_50;
    aux_level5_program_counter_4bit_0_pc_1_node_61 = aux_level5_program_counter_4bit_0_pc_1_node_59;
    aux_level5_program_counter_4bit_0_pc_1_node_24 = aux_level5_program_counter_4bit_0_pc_1_node_23;
    aux_level5_program_counter_4bit_0_pc_1_node_33 = aux_level5_program_counter_4bit_0_pc_1_node_32;
    aux_level5_program_counter_4bit_0_pc_1_node_42 = aux_level5_program_counter_4bit_0_pc_1_node_41;
    aux_level5_program_counter_4bit_0_pc_1_node_52 = aux_level5_program_counter_4bit_0_pc_1_node_51;
    aux_level5_program_counter_4bit_0_pc_1_node_56 = aux_level5_program_counter_4bit_0_pc_1_node_55;
    aux_level5_program_counter_4bit_0_pc_1_node_58 = aux_level5_program_counter_4bit_0_pc_1_node_57;
    aux_level5_program_counter_4bit_0_pc_1_node_60 = aux_level5_program_counter_4bit_0_pc_1_node_59;
    aux_level5_program_counter_4bit_0_pc_1_node_62 = aux_level5_program_counter_4bit_0_pc_1_node_61;
    //D FlipFlop
    if (g_sample) {
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q_next = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_1_q_next = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_1_q;
    if (aux_level5_program_counter_4bit_0_pc_1_node_52 && !aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q_inclk) { 
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q_next = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q_last;
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_1_q_next = !aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q_last;
    }
    if (!HIGH || !aux_level5_program_counter_4bit_0_pc_1_node_62) { 
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q_next = !HIGH; //Preset
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_1_q_next = !aux_level5_program_counter_4bit_0_pc_1_node_62; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q_next = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_1_q_next = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_1_q;
    if (aux_level5_program_counter_4bit_0_pc_1_node_51 && !aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q_inclk) { 
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q_next = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q_last;
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_1_q_next = !aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q_last;
    }
    if (!HIGH || !aux_level5_program_counter_4bit_0_pc_1_node_60) { 
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q_next = !HIGH; //Preset
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_1_q_next = !aux_level5_program_counter_4bit_0_pc_1_node_60; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q_next = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_1_q_next = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_1_q;
    if (aux_level5_program_counter_4bit_0_pc_1_node_50 && !aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q_inclk) { 
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q_next = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q_last;
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_1_q_next = !aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q_last;
    }
    if (!HIGH || !aux_level5_program_counter_4bit_0_pc_1_node_58) { 
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q_next = !HIGH; //Preset
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_1_q_next = !aux_level5_program_counter_4bit_0_pc_1_node_58; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q_next = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_1_q_next = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_1_q;
    if (aux_level5_program_counter_4bit_0_pc_1_node_49 && !aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q_inclk) { 
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q_next = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q_last;
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_1_q_next = !aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q_last;
    }
    if (!HIGH || !aux_level5_program_counter_4bit_0_pc_1_node_56) { 
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q_next = !HIGH; //Preset
        aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_1_q_next = !aux_level5_program_counter_4bit_0_pc_1_node_56; //Clear
    }
    }
    //End of D FlipFlop
    aux_level5_program_counter_4bit_0_pc_1_node_16 = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q;
    aux_level5_program_counter_4bit_0_pc_1_node_25 = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q;
    aux_level5_program_counter_4bit_0_pc_1_node_34 = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q;
    aux_level5_program_counter_4bit_0_pc_1_node_43 = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q;
    aux_level5_program_counter_4bit_0_pc_1_node_18 = aux_level5_program_counter_4bit_0_pc_1_node_16;
    aux_level5_program_counter_4bit_0_pc_1_node_27 = aux_level5_program_counter_4bit_0_pc_1_node_25;
    aux_level5_program_counter_4bit_0_pc_1_node_36 = aux_level5_program_counter_4bit_0_pc_1_node_34;
    aux_level5_program_counter_4bit_0_pc_1_node_45 = aux_level5_program_counter_4bit_0_pc_1_node_43;
    aux_level5_program_counter_4bit_0_pc_1_node_19 = aux_level5_program_counter_4bit_0_pc_1_node_18;
    aux_level5_program_counter_4bit_0_pc_1_node_28 = aux_level5_program_counter_4bit_0_pc_1_node_27;
    aux_level5_program_counter_4bit_0_pc_1_node_37 = aux_level5_program_counter_4bit_0_pc_1_node_36;
    aux_level5_program_counter_4bit_0_pc_1_node_46 = aux_level5_program_counter_4bit_0_pc_1_node_45;
    aux_level5_program_counter_4bit_0_pc_1_node_17 = aux_level5_program_counter_4bit_0_pc_1_node_16;
    aux_level5_program_counter_4bit_0_pc_1_node_20 = aux_level5_program_counter_4bit_0_pc_1_node_19;
    aux_level5_program_counter_4bit_0_pc_1_node_26 = aux_level5_program_counter_4bit_0_pc_1_node_25;
    aux_level5_program_counter_4bit_0_pc_1_node_29 = aux_level5_program_counter_4bit_0_pc_1_node_28;
    aux_level5_program_counter_4bit_0_pc_1_node_35 = aux_level5_program_counter_4bit_0_pc_1_node_34;
    aux_level5_program_counter_4bit_0_pc_1_node_38 = aux_level5_program_counter_4bit_0_pc_1_node_37;
    aux_level5_program_counter_4bit_0_pc_1_node_44 = aux_level5_program_counter_4bit_0_pc_1_node_43;
    aux_level5_program_counter_4bit_0_pc_1_node_47 = aux_level5_program_counter_4bit_0_pc_1_node_46;
    aux_level5_program_counter_4bit_0_pc_1_q0 = aux_level5_program_counter_4bit_0_pc_1_node_17;
    aux_level5_program_counter_4bit_0_pc_1_q1_1 = aux_level5_program_counter_4bit_0_pc_1_node_26;
    aux_level5_program_counter_4bit_0_pc_1_q2_2 = aux_level5_program_counter_4bit_0_pc_1_node_35;
    aux_level5_program_counter_4bit_0_pc_1_q3_3 = aux_level5_program_counter_4bit_0_pc_1_node_44;
    // End IC: PC
    aux_level5_program_counter_4bit_0_node_25 = aux_level5_program_counter_4bit_0_pc_1_q0;
    aux_level5_program_counter_4bit_0_node_36 = aux_level5_program_counter_4bit_0_pc_1_q1_1;
    aux_level5_program_counter_4bit_0_node_47 = aux_level5_program_counter_4bit_0_pc_1_q2_2;
    aux_level5_program_counter_4bit_0_node_58 = aux_level5_program_counter_4bit_0_pc_1_q3_3;
    // IC: PLUS 1
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_0 = aux_level5_program_counter_4bit_0_node_25;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_1 = aux_level5_program_counter_4bit_0_node_36;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_2 = aux_level5_program_counter_4bit_0_node_47;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_3 = aux_level5_program_counter_4bit_0_node_58;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_4 = LOW;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_5 = LOW;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_6 = LOW;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_7 = LOW;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_8 = HIGH;
    aux_level5_program_counter_4bit_0_plus_1_2_node_0 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_0;
    aux_level5_program_counter_4bit_0_plus_1_2_node_4 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_4;
    aux_level5_program_counter_4bit_0_plus_1_2_node_1 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_1;
    aux_level5_program_counter_4bit_0_plus_1_2_node_5 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_5;
    aux_level5_program_counter_4bit_0_plus_1_2_node_2 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_2;
    aux_level5_program_counter_4bit_0_plus_1_2_node_6 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_6;
    aux_level5_program_counter_4bit_0_plus_1_2_node_8 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_8;
    aux_level5_program_counter_4bit_0_plus_1_2_node_3 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_3;
    aux_level5_program_counter_4bit_0_plus_1_2_node_7 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_7;
    aux_level5_program_counter_4bit_0_plus_1_2_node_10 = aux_level5_program_counter_4bit_0_plus_1_2_node_0;
    aux_level5_program_counter_4bit_0_plus_1_2_node_12 = aux_level5_program_counter_4bit_0_plus_1_2_node_4;
    aux_level5_program_counter_4bit_0_plus_1_2_node_11 = aux_level5_program_counter_4bit_0_plus_1_2_node_10;
    aux_level5_program_counter_4bit_0_plus_1_2_node_13 = aux_level5_program_counter_4bit_0_plus_1_2_node_12;
    aux_level5_program_counter_4bit_0_plus_1_2_node_18 = aux_level5_program_counter_4bit_0_plus_1_2_node_1;
    aux_level5_program_counter_4bit_0_plus_1_2_node_20 = aux_level5_program_counter_4bit_0_plus_1_2_node_5;
    // IC: BIT 0
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_0_9_0 = aux_level5_program_counter_4bit_0_plus_1_2_node_11;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_0_9_1 = aux_level5_program_counter_4bit_0_plus_1_2_node_13;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_0_9_2 = aux_level5_program_counter_4bit_0_plus_1_2_node_8;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_1 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_0_9_1;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_0 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_0_9_0;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_2 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_0_9_2;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_7 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_1;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_5 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_0;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_8 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_7;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_xor_3 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_5 ^ aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_8;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_12 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_xor_3;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_14 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_2;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_13 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_12;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_15 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_14;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_and_11 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_13 && aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_15;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_6 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_5;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_9 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_7;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_18 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_and_11;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_and_4 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_9 && aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_6;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_16 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_15;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_19 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_18;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_xor_10 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_12 ^ aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_16;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_or_17 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_19 || aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_and_4;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_20 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_xor_10;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_21 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_or_17;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_sum = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_20;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_carryout_1 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_node_21;
    // End IC: BIT 0
    aux_level5_program_counter_4bit_0_plus_1_2_node_19 = aux_level5_program_counter_4bit_0_plus_1_2_node_18;
    aux_level5_program_counter_4bit_0_plus_1_2_node_21 = aux_level5_program_counter_4bit_0_plus_1_2_node_20;
    aux_level5_program_counter_4bit_0_plus_1_2_node_26 = aux_level5_program_counter_4bit_0_plus_1_2_node_2;
    aux_level5_program_counter_4bit_0_plus_1_2_node_28 = aux_level5_program_counter_4bit_0_plus_1_2_node_6;
    // IC: BIT 1
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_1_17_0 = aux_level5_program_counter_4bit_0_plus_1_2_node_19;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_1_17_1 = aux_level5_program_counter_4bit_0_plus_1_2_node_21;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_1_17_2 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_carryout_1;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_1 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_1_17_1;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_0 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_1_17_0;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_2 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_1_17_2;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_7 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_1;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_5 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_0;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_8 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_7;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_xor_3 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_5 ^ aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_8;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_12 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_xor_3;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_14 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_2;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_13 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_12;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_15 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_14;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_and_11 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_13 && aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_15;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_6 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_5;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_9 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_7;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_18 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_and_11;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_and_4 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_9 && aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_6;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_16 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_15;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_19 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_18;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_xor_10 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_12 ^ aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_16;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_or_17 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_19 || aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_and_4;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_20 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_xor_10;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_21 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_or_17;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_sum = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_20;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_carryout_1 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_node_21;
    // End IC: BIT 1
    aux_level5_program_counter_4bit_0_plus_1_2_node_27 = aux_level5_program_counter_4bit_0_plus_1_2_node_26;
    aux_level5_program_counter_4bit_0_plus_1_2_node_29 = aux_level5_program_counter_4bit_0_plus_1_2_node_28;
    aux_level5_program_counter_4bit_0_plus_1_2_node_34 = aux_level5_program_counter_4bit_0_plus_1_2_node_3;
    aux_level5_program_counter_4bit_0_plus_1_2_node_36 = aux_level5_program_counter_4bit_0_plus_1_2_node_7;
    // IC: BIT 2
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_2_25_0 = aux_level5_program_counter_4bit_0_plus_1_2_node_27;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_2_25_1 = aux_level5_program_counter_4bit_0_plus_1_2_node_29;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_2_25_2 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_carryout_1;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_1 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_2_25_1;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_0 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_2_25_0;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_2 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_2_25_2;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_7 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_1;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_5 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_0;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_8 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_7;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_xor_3 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_5 ^ aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_8;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_12 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_xor_3;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_14 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_2;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_13 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_12;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_15 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_14;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_and_11 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_13 && aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_15;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_6 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_5;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_9 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_7;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_18 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_and_11;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_and_4 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_9 && aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_6;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_16 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_15;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_19 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_18;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_xor_10 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_12 ^ aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_16;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_or_17 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_19 || aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_and_4;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_20 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_xor_10;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_21 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_or_17;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_sum = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_20;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_carryout_1 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_node_21;
    // End IC: BIT 2
    aux_level5_program_counter_4bit_0_plus_1_2_node_35 = aux_level5_program_counter_4bit_0_plus_1_2_node_34;
    aux_level5_program_counter_4bit_0_plus_1_2_node_37 = aux_level5_program_counter_4bit_0_plus_1_2_node_36;
    // IC: BIT 3
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_3_33_0 = aux_level5_program_counter_4bit_0_plus_1_2_node_35;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_3_33_1 = aux_level5_program_counter_4bit_0_plus_1_2_node_37;
    aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_3_33_2 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_carryout_1;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_1 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_3_33_1;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_0 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_3_33_0;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_2 = aux_ic_input_level5_program_counter_4bit_0_plus_1_2_bit_3_33_2;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_7 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_1;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_5 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_0;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_8 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_7;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_xor_3 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_5 ^ aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_8;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_12 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_xor_3;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_14 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_2;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_13 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_12;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_15 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_14;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_and_11 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_13 && aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_15;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_6 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_5;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_9 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_7;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_18 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_and_11;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_and_4 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_9 && aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_6;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_16 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_15;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_19 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_18;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_xor_10 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_12 ^ aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_16;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_or_17 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_19 || aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_and_4;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_20 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_xor_10;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_21 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_or_17;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_sum = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_20;
    aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_carryout_1 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_node_21;
    // End IC: BIT 3
    aux_level5_program_counter_4bit_0_plus_1_2_node_15 = aux_level5_program_counter_4bit_0_plus_1_2_bit_0_9_sum;
    aux_level5_program_counter_4bit_0_plus_1_2_node_23 = aux_level5_program_counter_4bit_0_plus_1_2_bit_1_17_sum;
    aux_level5_program_counter_4bit_0_plus_1_2_node_31 = aux_level5_program_counter_4bit_0_plus_1_2_bit_2_25_sum;
    aux_level5_program_counter_4bit_0_plus_1_2_node_39 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_sum;
    aux_level5_program_counter_4bit_0_plus_1_2_node_42 = aux_level5_program_counter_4bit_0_plus_1_2_bit_3_33_carryout_1;
    aux_level5_program_counter_4bit_0_plus_1_2_node_16 = aux_level5_program_counter_4bit_0_plus_1_2_node_15;
    aux_level5_program_counter_4bit_0_plus_1_2_node_24 = aux_level5_program_counter_4bit_0_plus_1_2_node_23;
    aux_level5_program_counter_4bit_0_plus_1_2_node_32 = aux_level5_program_counter_4bit_0_plus_1_2_node_31;
    aux_level5_program_counter_4bit_0_plus_1_2_node_40 = aux_level5_program_counter_4bit_0_plus_1_2_node_39;
    aux_level5_program_counter_4bit_0_plus_1_2_node_43 = aux_level5_program_counter_4bit_0_plus_1_2_node_42;
    aux_level5_program_counter_4bit_0_plus_1_2_node_14 = aux_level5_program_counter_4bit_0_plus_1_2_node_16;
    aux_level5_program_counter_4bit_0_plus_1_2_node_22 = aux_level5_program_counter_4bit_0_plus_1_2_node_24;
    aux_level5_program_counter_4bit_0_plus_1_2_node_30 = aux_level5_program_counter_4bit_0_plus_1_2_node_32;
    aux_level5_program_counter_4bit_0_plus_1_2_node_38 = aux_level5_program_counter_4bit_0_plus_1_2_node_40;
    aux_level5_program_counter_4bit_0_plus_1_2_node_41 = aux_level5_program_counter_4bit_0_plus_1_2_node_43;
    aux_level5_program_counter_4bit_0_plus_1_2_sum0 = aux_level5_program_counter_4bit_0_plus_1_2_node_14;
    aux_level5_program_counter_4bit_0_plus_1_2_sum1_1 = aux_level5_program_counter_4bit_0_plus_1_2_node_22;
    aux_level5_program_counter_4bit_0_plus_1_2_sum2_2 = aux_level5_program_counter_4bit_0_plus_1_2_node_30;
    aux_level5_program_counter_4bit_0_plus_1_2_sum3_3 = aux_level5_program_counter_4bit_0_plus_1_2_node_38;
    aux_level5_program_counter_4bit_0_plus_1_2_carryout_4 = aux_level5_program_counter_4bit_0_plus_1_2_node_41;
    // End IC: PLUS 1
    aux_level5_program_counter_4bit_0_node_28 = aux_level5_program_counter_4bit_0_plus_1_2_sum0;
    aux_level5_program_counter_4bit_0_node_39 = aux_level5_program_counter_4bit_0_plus_1_2_sum1_1;
    aux_level5_program_counter_4bit_0_node_50 = aux_level5_program_counter_4bit_0_plus_1_2_sum2_2;
    aux_level5_program_counter_4bit_0_node_61 = aux_level5_program_counter_4bit_0_plus_1_2_sum3_3;
    aux_level5_program_counter_4bit_0_node_29 = aux_level5_program_counter_4bit_0_node_28;
    aux_level5_program_counter_4bit_0_node_40 = aux_level5_program_counter_4bit_0_node_39;
    aux_level5_program_counter_4bit_0_node_51 = aux_level5_program_counter_4bit_0_node_50;
    aux_level5_program_counter_4bit_0_node_62 = aux_level5_program_counter_4bit_0_node_61;
    aux_level5_program_counter_4bit_0_node_27 = aux_level5_program_counter_4bit_0_node_25;
    aux_level5_program_counter_4bit_0_node_30 = aux_level5_program_counter_4bit_0_node_29;
    aux_level5_program_counter_4bit_0_node_33 = aux_level5_program_counter_4bit_0_node_28;
    aux_level5_program_counter_4bit_0_node_38 = aux_level5_program_counter_4bit_0_node_36;
    aux_level5_program_counter_4bit_0_node_41 = aux_level5_program_counter_4bit_0_node_40;
    aux_level5_program_counter_4bit_0_node_44 = aux_level5_program_counter_4bit_0_node_39;
    aux_level5_program_counter_4bit_0_node_49 = aux_level5_program_counter_4bit_0_node_47;
    aux_level5_program_counter_4bit_0_node_52 = aux_level5_program_counter_4bit_0_node_51;
    aux_level5_program_counter_4bit_0_node_55 = aux_level5_program_counter_4bit_0_node_50;
    aux_level5_program_counter_4bit_0_node_60 = aux_level5_program_counter_4bit_0_node_58;
    aux_level5_program_counter_4bit_0_node_63 = aux_level5_program_counter_4bit_0_node_62;
    aux_level5_program_counter_4bit_0_node_66 = aux_level5_program_counter_4bit_0_node_61;
    aux_level5_program_counter_4bit_0_node_26 = aux_level5_program_counter_4bit_0_node_27;
    aux_level5_program_counter_4bit_0_node_31 = aux_level5_program_counter_4bit_0_node_30;
    aux_level5_program_counter_4bit_0_node_32 = aux_level5_program_counter_4bit_0_node_33;
    aux_level5_program_counter_4bit_0_node_37 = aux_level5_program_counter_4bit_0_node_38;
    aux_level5_program_counter_4bit_0_node_42 = aux_level5_program_counter_4bit_0_node_41;
    aux_level5_program_counter_4bit_0_node_43 = aux_level5_program_counter_4bit_0_node_44;
    aux_level5_program_counter_4bit_0_node_48 = aux_level5_program_counter_4bit_0_node_49;
    aux_level5_program_counter_4bit_0_node_53 = aux_level5_program_counter_4bit_0_node_52;
    aux_level5_program_counter_4bit_0_node_54 = aux_level5_program_counter_4bit_0_node_55;
    aux_level5_program_counter_4bit_0_node_59 = aux_level5_program_counter_4bit_0_node_60;
    aux_level5_program_counter_4bit_0_node_64 = aux_level5_program_counter_4bit_0_node_63;
    aux_level5_program_counter_4bit_0_node_65 = aux_level5_program_counter_4bit_0_node_66;
    aux_level5_program_counter_4bit_0_pc0 = aux_level5_program_counter_4bit_0_node_26;
    aux_level5_program_counter_4bit_0_pc1_1 = aux_level5_program_counter_4bit_0_node_37;
    aux_level5_program_counter_4bit_0_pc2_2 = aux_level5_program_counter_4bit_0_node_48;
    aux_level5_program_counter_4bit_0_pc3_3 = aux_level5_program_counter_4bit_0_node_59;
    aux_level5_program_counter_4bit_0_pcplus10_4 = aux_level5_program_counter_4bit_0_node_32;
    aux_level5_program_counter_4bit_0_pcplus11_5 = aux_level5_program_counter_4bit_0_node_43;
    aux_level5_program_counter_4bit_0_pcplus12_6 = aux_level5_program_counter_4bit_0_node_54;
    aux_level5_program_counter_4bit_0_pcplus13_7 = aux_level5_program_counter_4bit_0_node_65;
    // End IC: LEVEL5_PROGRAM_COUNTER_4BIT
}

void commitFlipFlops() {
    // Clocks and data at the end of this tick, for the next one to compare with. //
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q_inclk = aux_level5_program_counter_4bit_0_pc_1_node_52;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q_last = aux_level5_program_counter_4bit_0_pc_1_q_or_data_7_out0;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q_inclk = aux_level5_program_counter_4bit_0_pc_1_node_51;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q_last = aux_level5_program_counter_4bit_0_pc_1_node_24;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q_inclk = aux_level5_program_counter_4bit_0_pc_1_node_50;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q_last = aux_level5_program_counter_4bit_0_pc_1_node_33;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q_inclk = aux_level5_program_counter_4bit_0_pc_1_node_49;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q_last = aux_level5_program_counter_4bit_0_pc_1_node_42;
    // All outputs at once. //
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_0_q_next;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_1_q = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_8_1_q_next;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_0_q_next;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_1_q = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_9_1_q_next;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_0_q_next;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_1_q = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_10_1_q_next;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_0_q_next;
    aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_1_q = aux_level5_program_counter_4bit_0_pc_1_d_flip_flop_11_1_q_next;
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

    g_sample = true;
    for (int s = 0; s < 10; s++) { computeLogic(); }
    commitFlipFlops();
    g_sample = false;
    for (int s = 0; s < 10; s++) { computeLogic(); }

    // Writing output data. //
    digitalWrite(led1_1, aux_level5_program_counter_4bit_0_pc0);
    digitalWrite(led2_1, aux_level5_program_counter_4bit_0_pc1_1);
    digitalWrite(led3_1, aux_level5_program_counter_4bit_0_pc2_2);
    digitalWrite(led4_1, aux_level5_program_counter_4bit_0_pc3_3);
    digitalWrite(led5_1, aux_level5_program_counter_4bit_0_pcplus10_4);
    digitalWrite(led6_1, aux_level5_program_counter_4bit_0_pcplus11_5);
    digitalWrite(led7_1, aux_level5_program_counter_4bit_0_pcplus12_6);
    digitalWrite(led8_1, aux_level5_program_counter_4bit_0_pcplus13_7);
}
