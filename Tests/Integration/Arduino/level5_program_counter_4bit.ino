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
// IC: LoadMux
bool aux_level5_program_counter_4bit_0_loadmux_0_out0 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_out1_1 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_out2_2 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_out3_3 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_7 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_9 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_10 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_11 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_node_12 = LOW;
// IC: Mux0
bool aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_out = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_mux_3 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux0_13_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux0_13_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux0_13_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_out = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_mux_3 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux1_14_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux1_14_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux1_14_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_out = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_mux_3 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux2_15_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux2_15_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux2_15_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_out = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_mux_3 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux3_16_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux3_16_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux3_16_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_3 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_4 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_5 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_loadmux_0_8 = LOW;
// End IC: LoadMux
// IC: Register
bool aux_level5_program_counter_4bit_0_register_1_q0 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_q1_1 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_q2_2 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_q3_3 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_node_6 = LOW;
// IC: WriteMux
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_out0 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_out1_1 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_out2_2 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_out3_3 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_7 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_9 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_10 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_11 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_node_12 = LOW;
// IC: Mux0
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_out = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_mux_3 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_out = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_mux_3 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_out = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_mux_3 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_out = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_mux_3 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_and_5 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_3 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_4 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_5 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_8 = LOW;
// End IC: WriteMux
bool aux_level5_program_counter_4bit_0_register_1_not_8 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q = LOW;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q_next = LOW;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_1_q = HIGH;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_1_q_next = HIGH;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q_inclk = HIGH;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q_last = LOW;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q = LOW;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q_next = LOW;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_1_q = HIGH;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_1_q_next = HIGH;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q_inclk = HIGH;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q_last = LOW;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q = LOW;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q_next = LOW;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_1_q = HIGH;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_1_q_next = HIGH;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q_inclk = HIGH;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q_last = LOW;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q = LOW;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q_next = LOW;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_1_q = HIGH;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_1_q_next = HIGH;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q_inclk = HIGH;
bool aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q_last = LOW;
bool aux_level5_program_counter_4bit_0_register_1_node_14 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_node_15 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_node_16 = LOW;
bool aux_level5_program_counter_4bit_0_register_1_node_17 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_3 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_4 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_5 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_register_1_6 = LOW;
// End IC: Register
// IC: PlusOne
bool aux_level5_program_counter_4bit_0_plusone_2_sum0 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_sum1_1 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_sum2_2 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_sum3_3 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_carryout_4 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_7 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_9 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_10 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_11 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_12 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_node_13 = LOW;
// IC: FA0
bool aux_level5_program_counter_4bit_0_plusone_2_fa0_14_sum = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa0_14_carryout_1 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa0_14_xor_3 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa0_14_and_4 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa0_14_xor_5 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa0_14_and_6 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa0_14_or_7 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_9 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa0_14_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa0_14_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa0_14_2 = LOW;
// End IC: FA0
// IC: FA1
bool aux_level5_program_counter_4bit_0_plusone_2_fa1_15_sum = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa1_15_carryout_1 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa1_15_xor_3 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa1_15_and_4 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa1_15_xor_5 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa1_15_and_6 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa1_15_or_7 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_9 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa1_15_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa1_15_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa1_15_2 = LOW;
// End IC: FA1
// IC: FA2
bool aux_level5_program_counter_4bit_0_plusone_2_fa2_16_sum = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa2_16_carryout_1 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa2_16_xor_3 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa2_16_and_4 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa2_16_xor_5 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa2_16_and_6 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa2_16_or_7 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_9 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa2_16_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa2_16_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa2_16_2 = LOW;
// End IC: FA2
// IC: FA3
bool aux_level5_program_counter_4bit_0_plusone_2_fa3_17_sum = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa3_17_carryout_1 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_0 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_1 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_2 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa3_17_xor_3 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa3_17_and_4 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa3_17_xor_5 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa3_17_and_6 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa3_17_or_7 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_9 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa3_17_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa3_17_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa3_17_2 = LOW;
// End IC: FA3
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_0 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_1 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_2 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_3 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_4 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_5 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_6 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_7 = LOW;
bool aux_ic_input_level5_program_counter_4bit_0_plusone_2_8 = LOW;
// End IC: PlusOne
bool aux_level5_program_counter_4bit_0_node_3 = LOW;
bool aux_level5_program_counter_4bit_0_node_4 = LOW;
bool aux_level5_program_counter_4bit_0_node_5 = LOW;
bool aux_level5_program_counter_4bit_0_node_6 = LOW;
bool aux_level5_program_counter_4bit_0_node_7 = LOW;
bool aux_level5_program_counter_4bit_0_node_8 = LOW;
bool aux_level5_program_counter_4bit_0_node_9 = LOW;
bool aux_level5_program_counter_4bit_0_node_10 = LOW;
bool aux_level5_program_counter_4bit_0_node_11 = LOW;
bool aux_level5_program_counter_4bit_0_node_12 = LOW;
bool aux_level5_program_counter_4bit_0_node_13 = LOW;
bool aux_level5_program_counter_4bit_0_node_14 = LOW;
bool aux_level5_program_counter_4bit_0_node_15 = LOW;
bool aux_level5_program_counter_4bit_0_node_16 = LOW;
bool aux_level5_program_counter_4bit_0_node_17 = LOW;
bool aux_level5_program_counter_4bit_0_node_18 = LOW;
bool aux_level5_program_counter_4bit_0_or_19 = LOW;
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
    aux_level5_program_counter_4bit_0_node_3 = aux_ic_input_level5_program_counter_4bit_0_0;
    aux_level5_program_counter_4bit_0_node_4 = aux_ic_input_level5_program_counter_4bit_0_1;
    aux_level5_program_counter_4bit_0_node_5 = aux_ic_input_level5_program_counter_4bit_0_2;
    aux_level5_program_counter_4bit_0_node_6 = aux_ic_input_level5_program_counter_4bit_0_3;
    aux_level5_program_counter_4bit_0_node_7 = aux_ic_input_level5_program_counter_4bit_0_4;
    aux_level5_program_counter_4bit_0_node_8 = aux_ic_input_level5_program_counter_4bit_0_5;
    aux_level5_program_counter_4bit_0_node_9 = aux_ic_input_level5_program_counter_4bit_0_6;
    aux_level5_program_counter_4bit_0_node_10 = aux_ic_input_level5_program_counter_4bit_0_7;
    // IC: LoadMux
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_0 = aux_level5_program_counter_4bit_0_plusone_2_sum0;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_1 = aux_level5_program_counter_4bit_0_plusone_2_sum1_1;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_2 = aux_level5_program_counter_4bit_0_plusone_2_sum2_2;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_3 = aux_level5_program_counter_4bit_0_plusone_2_sum3_3;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_4 = aux_level5_program_counter_4bit_0_node_3;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_5 = aux_level5_program_counter_4bit_0_node_4;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_6 = aux_level5_program_counter_4bit_0_node_5;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_7 = aux_level5_program_counter_4bit_0_node_6;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_8 = aux_level5_program_counter_4bit_0_node_7;
    aux_level5_program_counter_4bit_0_loadmux_0_node_0 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_0;
    aux_level5_program_counter_4bit_0_loadmux_0_node_1 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_1;
    aux_level5_program_counter_4bit_0_loadmux_0_node_2 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_2;
    aux_level5_program_counter_4bit_0_loadmux_0_node_3 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_3;
    aux_level5_program_counter_4bit_0_loadmux_0_node_4 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_4;
    aux_level5_program_counter_4bit_0_loadmux_0_node_5 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_5;
    aux_level5_program_counter_4bit_0_loadmux_0_node_6 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_6;
    aux_level5_program_counter_4bit_0_loadmux_0_node_7 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_7;
    aux_level5_program_counter_4bit_0_loadmux_0_node_8 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_8;
    // IC: Mux0
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux0_13_0 = aux_level5_program_counter_4bit_0_loadmux_0_node_0;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux0_13_1 = aux_level5_program_counter_4bit_0_loadmux_0_node_4;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux0_13_2 = aux_level5_program_counter_4bit_0_loadmux_0_node_8;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux0_13_3 = HIGH;
    aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_0 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux0_13_0;
    aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_1 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux0_13_1;
    aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_2 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux0_13_2;
    aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_4 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux0_13_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_2) == 0) {
        aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_mux_3 = aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_0;
    } else if ((aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_2) == 1) {
        aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_mux_3 = aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_1;
    } else {
        aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_and_5 = aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_mux_3 && aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_4;
    aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_6 = aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_and_5;
    aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_out = aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux1_14_0 = aux_level5_program_counter_4bit_0_loadmux_0_node_1;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux1_14_1 = aux_level5_program_counter_4bit_0_loadmux_0_node_5;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux1_14_2 = aux_level5_program_counter_4bit_0_loadmux_0_node_8;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux1_14_3 = HIGH;
    aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_0 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux1_14_0;
    aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_1 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux1_14_1;
    aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_2 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux1_14_2;
    aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_4 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux1_14_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_2) == 0) {
        aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_mux_3 = aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_0;
    } else if ((aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_2) == 1) {
        aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_mux_3 = aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_1;
    } else {
        aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_and_5 = aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_mux_3 && aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_4;
    aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_6 = aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_and_5;
    aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_out = aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux2_15_0 = aux_level5_program_counter_4bit_0_loadmux_0_node_2;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux2_15_1 = aux_level5_program_counter_4bit_0_loadmux_0_node_6;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux2_15_2 = aux_level5_program_counter_4bit_0_loadmux_0_node_8;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux2_15_3 = HIGH;
    aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_0 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux2_15_0;
    aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_1 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux2_15_1;
    aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_2 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux2_15_2;
    aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_4 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux2_15_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_2) == 0) {
        aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_mux_3 = aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_0;
    } else if ((aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_2) == 1) {
        aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_mux_3 = aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_1;
    } else {
        aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_and_5 = aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_mux_3 && aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_4;
    aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_6 = aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_and_5;
    aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_out = aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux3_16_0 = aux_level5_program_counter_4bit_0_loadmux_0_node_3;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux3_16_1 = aux_level5_program_counter_4bit_0_loadmux_0_node_7;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux3_16_2 = aux_level5_program_counter_4bit_0_loadmux_0_node_8;
    aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux3_16_3 = HIGH;
    aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_0 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux3_16_0;
    aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_1 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux3_16_1;
    aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_2 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux3_16_2;
    aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_4 = aux_ic_input_level5_program_counter_4bit_0_loadmux_0_mux3_16_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_2) == 0) {
        aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_mux_3 = aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_0;
    } else if ((aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_2) == 1) {
        aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_mux_3 = aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_1;
    } else {
        aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_and_5 = aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_mux_3 && aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_4;
    aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_6 = aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_and_5;
    aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_out = aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_node_6;
    // End IC: Mux3
    aux_level5_program_counter_4bit_0_loadmux_0_node_9 = aux_level5_program_counter_4bit_0_loadmux_0_mux0_13_out;
    aux_level5_program_counter_4bit_0_loadmux_0_node_10 = aux_level5_program_counter_4bit_0_loadmux_0_mux1_14_out;
    aux_level5_program_counter_4bit_0_loadmux_0_node_11 = aux_level5_program_counter_4bit_0_loadmux_0_mux2_15_out;
    aux_level5_program_counter_4bit_0_loadmux_0_node_12 = aux_level5_program_counter_4bit_0_loadmux_0_mux3_16_out;
    aux_level5_program_counter_4bit_0_loadmux_0_out0 = aux_level5_program_counter_4bit_0_loadmux_0_node_9;
    aux_level5_program_counter_4bit_0_loadmux_0_out1_1 = aux_level5_program_counter_4bit_0_loadmux_0_node_10;
    aux_level5_program_counter_4bit_0_loadmux_0_out2_2 = aux_level5_program_counter_4bit_0_loadmux_0_node_11;
    aux_level5_program_counter_4bit_0_loadmux_0_out3_3 = aux_level5_program_counter_4bit_0_loadmux_0_node_12;
    // End IC: LoadMux
    aux_level5_program_counter_4bit_0_or_19 = aux_level5_program_counter_4bit_0_node_7 || aux_level5_program_counter_4bit_0_node_8;
    // IC: Register
    aux_ic_input_level5_program_counter_4bit_0_register_1_0 = aux_level5_program_counter_4bit_0_loadmux_0_out0;
    aux_ic_input_level5_program_counter_4bit_0_register_1_1 = aux_level5_program_counter_4bit_0_loadmux_0_out1_1;
    aux_ic_input_level5_program_counter_4bit_0_register_1_2 = aux_level5_program_counter_4bit_0_loadmux_0_out2_2;
    aux_ic_input_level5_program_counter_4bit_0_register_1_3 = aux_level5_program_counter_4bit_0_loadmux_0_out3_3;
    aux_ic_input_level5_program_counter_4bit_0_register_1_4 = aux_level5_program_counter_4bit_0_node_10;
    aux_ic_input_level5_program_counter_4bit_0_register_1_5 = aux_level5_program_counter_4bit_0_or_19;
    aux_ic_input_level5_program_counter_4bit_0_register_1_6 = aux_level5_program_counter_4bit_0_node_9;
    aux_level5_program_counter_4bit_0_register_1_node_0 = aux_ic_input_level5_program_counter_4bit_0_register_1_0;
    aux_level5_program_counter_4bit_0_register_1_node_1 = aux_ic_input_level5_program_counter_4bit_0_register_1_1;
    aux_level5_program_counter_4bit_0_register_1_node_2 = aux_ic_input_level5_program_counter_4bit_0_register_1_2;
    aux_level5_program_counter_4bit_0_register_1_node_3 = aux_ic_input_level5_program_counter_4bit_0_register_1_3;
    aux_level5_program_counter_4bit_0_register_1_node_5 = aux_ic_input_level5_program_counter_4bit_0_register_1_5;
    aux_level5_program_counter_4bit_0_register_1_node_6 = aux_ic_input_level5_program_counter_4bit_0_register_1_6;
    aux_level5_program_counter_4bit_0_register_1_node_4 = aux_ic_input_level5_program_counter_4bit_0_register_1_4;
    // IC: WriteMux
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_0 = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_1 = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_2 = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_3 = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_4 = aux_level5_program_counter_4bit_0_register_1_node_0;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_5 = aux_level5_program_counter_4bit_0_register_1_node_1;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_6 = aux_level5_program_counter_4bit_0_register_1_node_2;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_7 = aux_level5_program_counter_4bit_0_register_1_node_3;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_8 = aux_level5_program_counter_4bit_0_register_1_node_5;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_0 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_0;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_1 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_1;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_2 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_2;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_3 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_3;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_4 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_4;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_5 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_5;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_6 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_6;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_7 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_7;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_8 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_8;
    // IC: Mux0
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_0 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_0;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_1 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_4;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_2 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_8;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_3 = HIGH;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_0 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_0;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_1 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_1;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_2 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_2;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_4 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_2) == 0) {
        aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_mux_3 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_0;
    } else if ((aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_2) == 1) {
        aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_mux_3 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_1;
    } else {
        aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_and_5 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_mux_3 && aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_4;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_6 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_and_5;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_out = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_0 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_1;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_1 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_5;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_2 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_8;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_3 = HIGH;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_0 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_0;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_1 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_1;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_2 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_2;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_4 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_2) == 0) {
        aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_mux_3 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_0;
    } else if ((aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_2) == 1) {
        aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_mux_3 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_1;
    } else {
        aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_and_5 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_mux_3 && aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_4;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_6 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_and_5;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_out = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_0 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_2;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_1 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_6;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_2 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_8;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_3 = HIGH;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_0 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_0;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_1 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_1;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_2 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_2;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_4 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_2) == 0) {
        aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_mux_3 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_0;
    } else if ((aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_2) == 1) {
        aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_mux_3 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_1;
    } else {
        aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_and_5 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_mux_3 && aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_4;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_6 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_and_5;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_out = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_0 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_3;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_1 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_7;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_2 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_8;
    aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_3 = HIGH;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_0 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_0;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_1 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_1;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_2 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_2;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_4 = aux_ic_input_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_3;
    //Multiplexer
    if ((aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_2) == 0) {
        aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_mux_3 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_0;
    } else if ((aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_2) == 1) {
        aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_mux_3 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_1;
    } else {
        aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_and_5 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_mux_3 && aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_4;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_6 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_and_5;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_out = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_node_6;
    // End IC: Mux3
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_9 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux0_13_out;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_10 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux1_14_out;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_11 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux2_15_out;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_node_12 = aux_level5_program_counter_4bit_0_register_1_writemux_7_mux3_16_out;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_out0 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_9;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_out1_1 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_10;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_out2_2 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_11;
    aux_level5_program_counter_4bit_0_register_1_writemux_7_out3_3 = aux_level5_program_counter_4bit_0_register_1_writemux_7_node_12;
    // End IC: WriteMux
    aux_level5_program_counter_4bit_0_register_1_not_8 = !aux_level5_program_counter_4bit_0_register_1_node_6;
    //D FlipFlop
    if (g_sample) {
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q_next = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_1_q_next = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_1_q;
    if (aux_level5_program_counter_4bit_0_register_1_node_4 && !aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q_inclk) { 
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q_next = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q_last;
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_1_q_next = !aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q_last;
    }
    if (!HIGH || !aux_level5_program_counter_4bit_0_register_1_not_8) { 
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q_next = !HIGH; //Preset
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_1_q_next = !aux_level5_program_counter_4bit_0_register_1_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q_next = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_1_q_next = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_1_q;
    if (aux_level5_program_counter_4bit_0_register_1_node_4 && !aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q_inclk) { 
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q_next = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q_last;
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_1_q_next = !aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q_last;
    }
    if (!HIGH || !aux_level5_program_counter_4bit_0_register_1_not_8) { 
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q_next = !HIGH; //Preset
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_1_q_next = !aux_level5_program_counter_4bit_0_register_1_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q_next = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_1_q_next = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_1_q;
    if (aux_level5_program_counter_4bit_0_register_1_node_4 && !aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q_inclk) { 
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q_next = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q_last;
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_1_q_next = !aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q_last;
    }
    if (!HIGH || !aux_level5_program_counter_4bit_0_register_1_not_8) { 
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q_next = !HIGH; //Preset
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_1_q_next = !aux_level5_program_counter_4bit_0_register_1_not_8; //Clear
    }
    }
    //End of D FlipFlop
    //D FlipFlop
    if (g_sample) {
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q_next = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_1_q_next = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_1_q;
    if (aux_level5_program_counter_4bit_0_register_1_node_4 && !aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q_inclk) { 
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q_next = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q_last;
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_1_q_next = !aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q_last;
    }
    if (!HIGH || !aux_level5_program_counter_4bit_0_register_1_not_8) { 
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q_next = !HIGH; //Preset
        aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_1_q_next = !aux_level5_program_counter_4bit_0_register_1_not_8; //Clear
    }
    }
    //End of D FlipFlop
    aux_level5_program_counter_4bit_0_register_1_node_14 = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q;
    aux_level5_program_counter_4bit_0_register_1_node_15 = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q;
    aux_level5_program_counter_4bit_0_register_1_node_16 = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q;
    aux_level5_program_counter_4bit_0_register_1_node_17 = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q;
    aux_level5_program_counter_4bit_0_register_1_q0 = aux_level5_program_counter_4bit_0_register_1_node_14;
    aux_level5_program_counter_4bit_0_register_1_q1_1 = aux_level5_program_counter_4bit_0_register_1_node_15;
    aux_level5_program_counter_4bit_0_register_1_q2_2 = aux_level5_program_counter_4bit_0_register_1_node_16;
    aux_level5_program_counter_4bit_0_register_1_q3_3 = aux_level5_program_counter_4bit_0_register_1_node_17;
    // End IC: Register
    // IC: PlusOne
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_0 = aux_level5_program_counter_4bit_0_register_1_q0;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_1 = aux_level5_program_counter_4bit_0_register_1_q1_1;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_2 = aux_level5_program_counter_4bit_0_register_1_q2_2;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_3 = aux_level5_program_counter_4bit_0_register_1_q3_3;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_4 = HIGH;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_5 = LOW;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_6 = LOW;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_7 = LOW;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_8 = LOW;
    aux_level5_program_counter_4bit_0_plusone_2_node_0 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_0;
    aux_level5_program_counter_4bit_0_plusone_2_node_4 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_4;
    aux_level5_program_counter_4bit_0_plusone_2_node_8 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_8;
    aux_level5_program_counter_4bit_0_plusone_2_node_1 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_1;
    aux_level5_program_counter_4bit_0_plusone_2_node_5 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_5;
    aux_level5_program_counter_4bit_0_plusone_2_node_2 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_2;
    aux_level5_program_counter_4bit_0_plusone_2_node_6 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_6;
    aux_level5_program_counter_4bit_0_plusone_2_node_3 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_3;
    aux_level5_program_counter_4bit_0_plusone_2_node_7 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_7;
    // IC: FA0
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa0_14_0 = aux_level5_program_counter_4bit_0_plusone_2_node_0;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa0_14_1 = aux_level5_program_counter_4bit_0_plusone_2_node_4;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa0_14_2 = aux_level5_program_counter_4bit_0_plusone_2_node_8;
    aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_0 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa0_14_0;
    aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_1 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa0_14_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_2 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa0_14_2;
    aux_level5_program_counter_4bit_0_plusone_2_fa0_14_xor_3 = aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_0 ^ aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa0_14_and_4 = aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_0 && aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa0_14_and_6 = aux_level5_program_counter_4bit_0_plusone_2_fa0_14_xor_3 && aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_2;
    aux_level5_program_counter_4bit_0_plusone_2_fa0_14_xor_5 = aux_level5_program_counter_4bit_0_plusone_2_fa0_14_xor_3 ^ aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_2;
    aux_level5_program_counter_4bit_0_plusone_2_fa0_14_or_7 = aux_level5_program_counter_4bit_0_plusone_2_fa0_14_and_4 || aux_level5_program_counter_4bit_0_plusone_2_fa0_14_and_6;
    aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_8 = aux_level5_program_counter_4bit_0_plusone_2_fa0_14_xor_5;
    aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_9 = aux_level5_program_counter_4bit_0_plusone_2_fa0_14_or_7;
    aux_level5_program_counter_4bit_0_plusone_2_fa0_14_sum = aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_8;
    aux_level5_program_counter_4bit_0_plusone_2_fa0_14_carryout_1 = aux_level5_program_counter_4bit_0_plusone_2_fa0_14_node_9;
    // End IC: FA0
    // IC: FA1
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa1_15_0 = aux_level5_program_counter_4bit_0_plusone_2_node_1;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa1_15_1 = aux_level5_program_counter_4bit_0_plusone_2_node_5;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa1_15_2 = aux_level5_program_counter_4bit_0_plusone_2_fa0_14_carryout_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_0 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa1_15_0;
    aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_1 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa1_15_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_2 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa1_15_2;
    aux_level5_program_counter_4bit_0_plusone_2_fa1_15_xor_3 = aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_0 ^ aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa1_15_and_4 = aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_0 && aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa1_15_and_6 = aux_level5_program_counter_4bit_0_plusone_2_fa1_15_xor_3 && aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_2;
    aux_level5_program_counter_4bit_0_plusone_2_fa1_15_xor_5 = aux_level5_program_counter_4bit_0_plusone_2_fa1_15_xor_3 ^ aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_2;
    aux_level5_program_counter_4bit_0_plusone_2_fa1_15_or_7 = aux_level5_program_counter_4bit_0_plusone_2_fa1_15_and_4 || aux_level5_program_counter_4bit_0_plusone_2_fa1_15_and_6;
    aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_8 = aux_level5_program_counter_4bit_0_plusone_2_fa1_15_xor_5;
    aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_9 = aux_level5_program_counter_4bit_0_plusone_2_fa1_15_or_7;
    aux_level5_program_counter_4bit_0_plusone_2_fa1_15_sum = aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_8;
    aux_level5_program_counter_4bit_0_plusone_2_fa1_15_carryout_1 = aux_level5_program_counter_4bit_0_plusone_2_fa1_15_node_9;
    // End IC: FA1
    // IC: FA2
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa2_16_0 = aux_level5_program_counter_4bit_0_plusone_2_node_2;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa2_16_1 = aux_level5_program_counter_4bit_0_plusone_2_node_6;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa2_16_2 = aux_level5_program_counter_4bit_0_plusone_2_fa1_15_carryout_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_0 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa2_16_0;
    aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_1 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa2_16_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_2 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa2_16_2;
    aux_level5_program_counter_4bit_0_plusone_2_fa2_16_xor_3 = aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_0 ^ aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa2_16_and_4 = aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_0 && aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa2_16_and_6 = aux_level5_program_counter_4bit_0_plusone_2_fa2_16_xor_3 && aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_2;
    aux_level5_program_counter_4bit_0_plusone_2_fa2_16_xor_5 = aux_level5_program_counter_4bit_0_plusone_2_fa2_16_xor_3 ^ aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_2;
    aux_level5_program_counter_4bit_0_plusone_2_fa2_16_or_7 = aux_level5_program_counter_4bit_0_plusone_2_fa2_16_and_4 || aux_level5_program_counter_4bit_0_plusone_2_fa2_16_and_6;
    aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_8 = aux_level5_program_counter_4bit_0_plusone_2_fa2_16_xor_5;
    aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_9 = aux_level5_program_counter_4bit_0_plusone_2_fa2_16_or_7;
    aux_level5_program_counter_4bit_0_plusone_2_fa2_16_sum = aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_8;
    aux_level5_program_counter_4bit_0_plusone_2_fa2_16_carryout_1 = aux_level5_program_counter_4bit_0_plusone_2_fa2_16_node_9;
    // End IC: FA2
    // IC: FA3
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa3_17_0 = aux_level5_program_counter_4bit_0_plusone_2_node_3;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa3_17_1 = aux_level5_program_counter_4bit_0_plusone_2_node_7;
    aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa3_17_2 = aux_level5_program_counter_4bit_0_plusone_2_fa2_16_carryout_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_0 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa3_17_0;
    aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_1 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa3_17_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_2 = aux_ic_input_level5_program_counter_4bit_0_plusone_2_fa3_17_2;
    aux_level5_program_counter_4bit_0_plusone_2_fa3_17_xor_3 = aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_0 ^ aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa3_17_and_4 = aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_0 && aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_1;
    aux_level5_program_counter_4bit_0_plusone_2_fa3_17_and_6 = aux_level5_program_counter_4bit_0_plusone_2_fa3_17_xor_3 && aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_2;
    aux_level5_program_counter_4bit_0_plusone_2_fa3_17_xor_5 = aux_level5_program_counter_4bit_0_plusone_2_fa3_17_xor_3 ^ aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_2;
    aux_level5_program_counter_4bit_0_plusone_2_fa3_17_or_7 = aux_level5_program_counter_4bit_0_plusone_2_fa3_17_and_4 || aux_level5_program_counter_4bit_0_plusone_2_fa3_17_and_6;
    aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_8 = aux_level5_program_counter_4bit_0_plusone_2_fa3_17_xor_5;
    aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_9 = aux_level5_program_counter_4bit_0_plusone_2_fa3_17_or_7;
    aux_level5_program_counter_4bit_0_plusone_2_fa3_17_sum = aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_8;
    aux_level5_program_counter_4bit_0_plusone_2_fa3_17_carryout_1 = aux_level5_program_counter_4bit_0_plusone_2_fa3_17_node_9;
    // End IC: FA3
    aux_level5_program_counter_4bit_0_plusone_2_node_9 = aux_level5_program_counter_4bit_0_plusone_2_fa0_14_sum;
    aux_level5_program_counter_4bit_0_plusone_2_node_10 = aux_level5_program_counter_4bit_0_plusone_2_fa1_15_sum;
    aux_level5_program_counter_4bit_0_plusone_2_node_11 = aux_level5_program_counter_4bit_0_plusone_2_fa2_16_sum;
    aux_level5_program_counter_4bit_0_plusone_2_node_12 = aux_level5_program_counter_4bit_0_plusone_2_fa3_17_sum;
    aux_level5_program_counter_4bit_0_plusone_2_node_13 = aux_level5_program_counter_4bit_0_plusone_2_fa3_17_carryout_1;
    aux_level5_program_counter_4bit_0_plusone_2_sum0 = aux_level5_program_counter_4bit_0_plusone_2_node_9;
    aux_level5_program_counter_4bit_0_plusone_2_sum1_1 = aux_level5_program_counter_4bit_0_plusone_2_node_10;
    aux_level5_program_counter_4bit_0_plusone_2_sum2_2 = aux_level5_program_counter_4bit_0_plusone_2_node_11;
    aux_level5_program_counter_4bit_0_plusone_2_sum3_3 = aux_level5_program_counter_4bit_0_plusone_2_node_12;
    aux_level5_program_counter_4bit_0_plusone_2_carryout_4 = aux_level5_program_counter_4bit_0_plusone_2_node_13;
    // End IC: PlusOne
    aux_level5_program_counter_4bit_0_node_11 = aux_level5_program_counter_4bit_0_register_1_q0;
    aux_level5_program_counter_4bit_0_node_12 = aux_level5_program_counter_4bit_0_register_1_q1_1;
    aux_level5_program_counter_4bit_0_node_13 = aux_level5_program_counter_4bit_0_register_1_q2_2;
    aux_level5_program_counter_4bit_0_node_14 = aux_level5_program_counter_4bit_0_register_1_q3_3;
    aux_level5_program_counter_4bit_0_node_15 = aux_level5_program_counter_4bit_0_plusone_2_sum0;
    aux_level5_program_counter_4bit_0_node_16 = aux_level5_program_counter_4bit_0_plusone_2_sum1_1;
    aux_level5_program_counter_4bit_0_node_17 = aux_level5_program_counter_4bit_0_plusone_2_sum2_2;
    aux_level5_program_counter_4bit_0_node_18 = aux_level5_program_counter_4bit_0_plusone_2_sum3_3;
    aux_level5_program_counter_4bit_0_pc0 = aux_level5_program_counter_4bit_0_node_11;
    aux_level5_program_counter_4bit_0_pc1_1 = aux_level5_program_counter_4bit_0_node_12;
    aux_level5_program_counter_4bit_0_pc2_2 = aux_level5_program_counter_4bit_0_node_13;
    aux_level5_program_counter_4bit_0_pc3_3 = aux_level5_program_counter_4bit_0_node_14;
    aux_level5_program_counter_4bit_0_pcplus10_4 = aux_level5_program_counter_4bit_0_node_15;
    aux_level5_program_counter_4bit_0_pcplus11_5 = aux_level5_program_counter_4bit_0_node_16;
    aux_level5_program_counter_4bit_0_pcplus12_6 = aux_level5_program_counter_4bit_0_node_17;
    aux_level5_program_counter_4bit_0_pcplus13_7 = aux_level5_program_counter_4bit_0_node_18;
    // End IC: LEVEL5_PROGRAM_COUNTER_4BIT
}

void commitFlipFlops() {
    // Clocks and data at the end of this tick, for the next one to compare with. //
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q_inclk = aux_level5_program_counter_4bit_0_register_1_node_4;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q_last = aux_level5_program_counter_4bit_0_register_1_writemux_7_out0;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q_inclk = aux_level5_program_counter_4bit_0_register_1_node_4;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q_last = aux_level5_program_counter_4bit_0_register_1_writemux_7_out1_1;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q_inclk = aux_level5_program_counter_4bit_0_register_1_node_4;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q_last = aux_level5_program_counter_4bit_0_register_1_writemux_7_out2_2;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q_inclk = aux_level5_program_counter_4bit_0_register_1_node_4;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q_last = aux_level5_program_counter_4bit_0_register_1_writemux_7_out3_3;
    // All outputs at once. //
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_0_q_next;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_1_q = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_9_1_q_next;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_0_q_next;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_1_q = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_10_1_q_next;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_0_q_next;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_1_q = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_11_1_q_next;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_0_q_next;
    aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_1_q = aux_level5_program_counter_4bit_0_register_1_d_flip_flop_12_1_q_next;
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
