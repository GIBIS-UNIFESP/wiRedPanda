// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino Mega 2560
// Pin Usage: 35/68 pins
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
const int input_switch15 = A14;
const int input_switch16 = A15;
const int input_switch17 = 2;
const int input_switch18 = 3;
const int input_switch19 = 4;
const int input_switch20 = 5;
const int input_switch21 = 6;
const int input_switch22 = 7;
const int input_switch23 = 8;

/* ========= Outputs ========== */
const int led1_1 = 9;
const int led2_1 = 10;
const int led3_1 = 11;
const int led4_1 = 12;
const int led5_1 = 13;
const int led6_1 = 14;
const int led7_1 = 15;
const int led8_1 = 16;
const int led9_1 = 17;
const int led10_1 = 18;
const int led11_1 = 19;
const int led12_1 = 20;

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
bool input_switch15_val = LOW;
bool input_switch16_val = LOW;
bool input_switch17_val = LOW;
bool input_switch18_val = LOW;
bool input_switch19_val = LOW;
bool input_switch20_val = LOW;
bool input_switch21_val = LOW;
bool input_switch22_val = LOW;
bool input_switch23_val = LOW;
// IC: LEVEL6_ALU_8BIT
bool aux_level6_alu_8bit_0_result0 = LOW;
bool aux_level6_alu_8bit_0_result1_1 = LOW;
bool aux_level6_alu_8bit_0_result2_2 = LOW;
bool aux_level6_alu_8bit_0_result3_3 = LOW;
bool aux_level6_alu_8bit_0_result4_4 = LOW;
bool aux_level6_alu_8bit_0_result5_5 = LOW;
bool aux_level6_alu_8bit_0_result6_6 = LOW;
bool aux_level6_alu_8bit_0_result7_7 = LOW;
bool aux_level6_alu_8bit_0_zero_8 = LOW;
bool aux_level6_alu_8bit_0_sign_9 = LOW;
bool aux_level6_alu_8bit_0_carryout_10 = LOW;
bool aux_level6_alu_8bit_0_subcarryout_11 = LOW;
bool aux_level6_alu_8bit_0_node_0 = LOW;
bool aux_level6_alu_8bit_0_node_1 = LOW;
bool aux_level6_alu_8bit_0_node_2 = LOW;
bool aux_level6_alu_8bit_0_node_3 = LOW;
bool aux_level6_alu_8bit_0_node_4 = LOW;
bool aux_level6_alu_8bit_0_node_5 = LOW;
bool aux_level6_alu_8bit_0_node_6 = LOW;
bool aux_level6_alu_8bit_0_node_7 = LOW;
bool aux_level6_alu_8bit_0_node_8 = LOW;
bool aux_level6_alu_8bit_0_node_9 = LOW;
bool aux_level6_alu_8bit_0_node_10 = LOW;
bool aux_level6_alu_8bit_0_node_11 = LOW;
bool aux_level6_alu_8bit_0_node_12 = LOW;
bool aux_level6_alu_8bit_0_node_13 = LOW;
bool aux_level6_alu_8bit_0_node_14 = LOW;
bool aux_level6_alu_8bit_0_node_15 = LOW;
bool aux_level6_alu_8bit_0_node_16 = LOW;
bool aux_level6_alu_8bit_0_node_17 = LOW;
bool aux_level6_alu_8bit_0_node_18 = LOW;
bool aux_level6_alu_8bit_0_node_19 = LOW;
bool aux_level6_alu_8bit_0_node_20 = LOW;
bool aux_level6_alu_8bit_0_node_21 = LOW;
bool aux_level6_alu_8bit_0_node_22 = LOW;
// IC: ALU_Low
bool aux_level6_alu_8bit_0_alu_low_23_resultadd0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultadd1_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultadd2_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultadd3_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultsub0_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultsub1_5 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultsub2_6 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultsub3_7 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultand0_8 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultand1_9 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultand2_10 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultand3_11 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultor0_12 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultor1_13 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultor2_14 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_resultor3_15 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_carryout_16 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subcarryout_17 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_5 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_6 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_7 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_9 = LOW;
// IC: Adder
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_sum0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_sum1_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_sum2_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_sum3_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_carryout_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_5 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_6 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_7 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_9 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_10 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_11 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_12 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_node_13 = LOW;
// IC: FA0
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_sum = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_2 = LOW;
// End IC: FA0
// IC: FA1
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_sum = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_2 = LOW;
// End IC: FA1
// IC: FA2
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_sum = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_2 = LOW;
// End IC: FA2
// IC: FA3
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_sum = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_2 = LOW;
// End IC: FA3
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_8 = LOW;
// End IC: Adder
// IC: Subtractor
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_sum0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_sum1_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_sum2_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_sum3_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_carryout_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_5 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_6 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_7 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_9 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_10 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_11 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_12 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_13 = LOW;
// IC: FA0
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_sum = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_2 = LOW;
// End IC: FA0
// IC: FA1
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_sum = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_2 = LOW;
// End IC: FA1
// IC: FA2
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_sum = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_2 = LOW;
// End IC: FA2
// IC: FA3
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_sum = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_2 = LOW;
// End IC: FA3
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_8 = LOW;
// End IC: Subtractor
bool aux_level6_alu_8bit_0_alu_low_23_node_12 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_13 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_14 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_15 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_16 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_17 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_18 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_19 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_20 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_21 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_22 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_23 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_24 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_25 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_26 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_27 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_28 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_node_29 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_not_30 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_and_31 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_or_32 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_not_33 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_and_34 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_or_35 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_not_36 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_and_37 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_or_38 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_not_39 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_and_40 = LOW;
bool aux_level6_alu_8bit_0_alu_low_23_or_41 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_8 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_low_23_9 = LOW;
// End IC: ALU_Low
// IC: ALU_High
bool aux_level6_alu_8bit_0_alu_high_24_resultadd0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultadd1_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultadd2_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultadd3_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultsub0_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultsub1_5 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultsub2_6 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultsub3_7 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultand0_8 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultand1_9 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultand2_10 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultand3_11 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultor0_12 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultor1_13 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultor2_14 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_resultor3_15 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_carryout_16 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subcarryout_17 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_5 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_6 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_7 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_9 = LOW;
// IC: Adder
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_sum0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_sum1_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_sum2_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_sum3_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_carryout_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_5 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_6 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_7 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_9 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_10 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_11 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_12 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_node_13 = LOW;
// IC: FA0
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_sum = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_2 = LOW;
// End IC: FA0
// IC: FA1
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_sum = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_2 = LOW;
// End IC: FA1
// IC: FA2
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_sum = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_2 = LOW;
// End IC: FA2
// IC: FA3
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_sum = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_2 = LOW;
// End IC: FA3
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_8 = LOW;
// End IC: Adder
// IC: Subtractor
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_sum0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_sum1_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_sum2_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_sum3_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_carryout_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_5 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_6 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_7 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_9 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_10 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_11 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_12 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_13 = LOW;
// IC: FA0
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_sum = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_2 = LOW;
// End IC: FA0
// IC: FA1
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_sum = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_2 = LOW;
// End IC: FA1
// IC: FA2
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_sum = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_2 = LOW;
// End IC: FA2
// IC: FA3
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_sum = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_carryout_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_0 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_1 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_2 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_xor_3 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_and_4 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_xor_5 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_and_6 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_or_7 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_8 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_2 = LOW;
// End IC: FA3
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_8 = LOW;
// End IC: Subtractor
bool aux_level6_alu_8bit_0_alu_high_24_node_12 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_13 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_14 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_15 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_16 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_17 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_18 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_19 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_20 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_21 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_22 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_23 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_24 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_25 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_26 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_27 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_28 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_node_29 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_not_30 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_and_31 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_or_32 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_not_33 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_and_34 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_or_35 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_not_36 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_and_37 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_or_38 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_not_39 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_and_40 = LOW;
bool aux_level6_alu_8bit_0_alu_high_24_or_41 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_8 = LOW;
bool aux_ic_input_level6_alu_8bit_0_alu_high_24_9 = LOW;
// End IC: ALU_High
// IC: OpMux0
bool aux_level6_alu_8bit_0_opmux0_25_out = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_0 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_1 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_2 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_3 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_4 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_5 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_6 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_7 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_8 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_9 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_10 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_mux_11 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_12 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_and_13 = LOW;
bool aux_level6_alu_8bit_0_opmux0_25_node_14 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux0_25_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux0_25_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux0_25_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux0_25_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux0_25_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux0_25_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux0_25_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux0_25_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux0_25_8 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux0_25_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux0_25_10 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux0_25_11 = LOW;
// End IC: OpMux0
// IC: OpMux1
bool aux_level6_alu_8bit_0_opmux1_26_out = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_0 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_1 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_2 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_3 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_4 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_5 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_6 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_7 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_8 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_9 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_10 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_mux_11 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_12 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_and_13 = LOW;
bool aux_level6_alu_8bit_0_opmux1_26_node_14 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux1_26_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux1_26_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux1_26_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux1_26_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux1_26_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux1_26_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux1_26_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux1_26_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux1_26_8 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux1_26_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux1_26_10 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux1_26_11 = LOW;
// End IC: OpMux1
// IC: OpMux2
bool aux_level6_alu_8bit_0_opmux2_27_out = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_0 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_1 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_2 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_3 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_4 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_5 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_6 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_7 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_8 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_9 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_10 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_mux_11 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_12 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_and_13 = LOW;
bool aux_level6_alu_8bit_0_opmux2_27_node_14 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux2_27_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux2_27_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux2_27_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux2_27_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux2_27_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux2_27_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux2_27_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux2_27_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux2_27_8 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux2_27_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux2_27_10 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux2_27_11 = LOW;
// End IC: OpMux2
// IC: OpMux3
bool aux_level6_alu_8bit_0_opmux3_28_out = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_0 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_1 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_2 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_3 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_4 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_5 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_6 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_7 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_8 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_9 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_10 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_mux_11 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_12 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_and_13 = LOW;
bool aux_level6_alu_8bit_0_opmux3_28_node_14 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux3_28_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux3_28_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux3_28_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux3_28_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux3_28_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux3_28_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux3_28_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux3_28_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux3_28_8 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux3_28_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux3_28_10 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux3_28_11 = LOW;
// End IC: OpMux3
// IC: OpMux4
bool aux_level6_alu_8bit_0_opmux4_29_out = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_0 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_1 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_2 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_3 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_4 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_5 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_6 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_7 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_8 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_9 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_10 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_mux_11 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_12 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_and_13 = LOW;
bool aux_level6_alu_8bit_0_opmux4_29_node_14 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux4_29_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux4_29_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux4_29_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux4_29_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux4_29_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux4_29_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux4_29_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux4_29_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux4_29_8 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux4_29_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux4_29_10 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux4_29_11 = LOW;
// End IC: OpMux4
// IC: OpMux5
bool aux_level6_alu_8bit_0_opmux5_30_out = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_0 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_1 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_2 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_3 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_4 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_5 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_6 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_7 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_8 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_9 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_10 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_mux_11 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_12 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_and_13 = LOW;
bool aux_level6_alu_8bit_0_opmux5_30_node_14 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux5_30_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux5_30_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux5_30_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux5_30_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux5_30_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux5_30_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux5_30_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux5_30_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux5_30_8 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux5_30_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux5_30_10 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux5_30_11 = LOW;
// End IC: OpMux5
// IC: OpMux6
bool aux_level6_alu_8bit_0_opmux6_31_out = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_0 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_1 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_2 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_3 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_4 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_5 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_6 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_7 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_8 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_9 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_10 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_mux_11 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_12 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_and_13 = LOW;
bool aux_level6_alu_8bit_0_opmux6_31_node_14 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux6_31_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux6_31_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux6_31_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux6_31_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux6_31_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux6_31_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux6_31_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux6_31_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux6_31_8 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux6_31_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux6_31_10 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux6_31_11 = LOW;
// End IC: OpMux6
// IC: OpMux7
bool aux_level6_alu_8bit_0_opmux7_32_out = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_0 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_1 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_2 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_3 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_4 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_5 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_6 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_7 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_8 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_9 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_10 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_mux_11 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_12 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_and_13 = LOW;
bool aux_level6_alu_8bit_0_opmux7_32_node_14 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux7_32_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux7_32_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux7_32_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux7_32_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux7_32_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux7_32_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux7_32_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux7_32_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux7_32_8 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux7_32_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux7_32_10 = LOW;
bool aux_ic_input_level6_alu_8bit_0_opmux7_32_11 = LOW;
// End IC: OpMux7
bool aux_level6_alu_8bit_0_node_33 = LOW;
bool aux_level6_alu_8bit_0_node_34 = LOW;
bool aux_level6_alu_8bit_0_node_35 = LOW;
bool aux_level6_alu_8bit_0_node_36 = LOW;
bool aux_level6_alu_8bit_0_node_37 = LOW;
bool aux_level6_alu_8bit_0_node_38 = LOW;
bool aux_level6_alu_8bit_0_node_39 = LOW;
bool aux_level6_alu_8bit_0_node_40 = LOW;
bool aux_level6_alu_8bit_0_node_41 = LOW;
bool aux_level6_alu_8bit_0_node_42 = LOW;
bool aux_level6_alu_8bit_0_node_43 = LOW;
bool aux_level6_alu_8bit_0_node_44 = LOW;
bool aux_level6_alu_8bit_0_nor_45 = LOW;
bool aux_level6_alu_8bit_0_xor_46 = LOW;
bool aux_level6_alu_8bit_0_not_47 = LOW;
bool aux_level6_alu_8bit_0_xor_48 = LOW;
bool aux_level6_alu_8bit_0_not_49 = LOW;
bool aux_level6_alu_8bit_0_xor_50 = LOW;
bool aux_level6_alu_8bit_0_not_51 = LOW;
bool aux_level6_alu_8bit_0_xor_52 = LOW;
bool aux_level6_alu_8bit_0_not_53 = LOW;
bool aux_level6_alu_8bit_0_xor_54 = LOW;
bool aux_level6_alu_8bit_0_not_55 = LOW;
bool aux_level6_alu_8bit_0_xor_56 = LOW;
bool aux_level6_alu_8bit_0_not_57 = LOW;
bool aux_level6_alu_8bit_0_xor_58 = LOW;
bool aux_level6_alu_8bit_0_not_59 = LOW;
bool aux_level6_alu_8bit_0_xor_60 = LOW;
bool aux_level6_alu_8bit_0_not_61 = LOW;
bool aux_ic_input_level6_alu_8bit_0_0 = LOW;
bool aux_ic_input_level6_alu_8bit_0_1 = LOW;
bool aux_ic_input_level6_alu_8bit_0_2 = LOW;
bool aux_ic_input_level6_alu_8bit_0_3 = LOW;
bool aux_ic_input_level6_alu_8bit_0_4 = LOW;
bool aux_ic_input_level6_alu_8bit_0_5 = LOW;
bool aux_ic_input_level6_alu_8bit_0_6 = LOW;
bool aux_ic_input_level6_alu_8bit_0_7 = LOW;
bool aux_ic_input_level6_alu_8bit_0_8 = LOW;
bool aux_ic_input_level6_alu_8bit_0_9 = LOW;
bool aux_ic_input_level6_alu_8bit_0_10 = LOW;
bool aux_ic_input_level6_alu_8bit_0_11 = LOW;
bool aux_ic_input_level6_alu_8bit_0_12 = LOW;
bool aux_ic_input_level6_alu_8bit_0_13 = LOW;
bool aux_ic_input_level6_alu_8bit_0_14 = LOW;
bool aux_ic_input_level6_alu_8bit_0_15 = LOW;
bool aux_ic_input_level6_alu_8bit_0_16 = LOW;
bool aux_ic_input_level6_alu_8bit_0_17 = LOW;
bool aux_ic_input_level6_alu_8bit_0_18 = LOW;
bool aux_ic_input_level6_alu_8bit_0_19 = LOW;
bool aux_ic_input_level6_alu_8bit_0_20 = LOW;
bool aux_ic_input_level6_alu_8bit_0_21 = LOW;
bool aux_ic_input_level6_alu_8bit_0_22 = LOW;
// End IC: LEVEL6_ALU_8BIT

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
    pinMode(input_switch15, INPUT);
    pinMode(input_switch16, INPUT);
    pinMode(input_switch17, INPUT);
    pinMode(input_switch18, INPUT);
    pinMode(input_switch19, INPUT);
    pinMode(input_switch20, INPUT);
    pinMode(input_switch21, INPUT);
    pinMode(input_switch22, INPUT);
    pinMode(input_switch23, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
    pinMode(led5_1, OUTPUT);
    pinMode(led6_1, OUTPUT);
    pinMode(led7_1, OUTPUT);
    pinMode(led8_1, OUTPUT);
    pinMode(led9_1, OUTPUT);
    pinMode(led10_1, OUTPUT);
    pinMode(led11_1, OUTPUT);
    pinMode(led12_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL6_ALU_8BIT
    aux_ic_input_level6_alu_8bit_0_0 = input_switch1_val;
    aux_ic_input_level6_alu_8bit_0_1 = input_switch2_val;
    aux_ic_input_level6_alu_8bit_0_2 = input_switch3_val;
    aux_ic_input_level6_alu_8bit_0_3 = input_switch4_val;
    aux_ic_input_level6_alu_8bit_0_4 = input_switch5_val;
    aux_ic_input_level6_alu_8bit_0_5 = input_switch6_val;
    aux_ic_input_level6_alu_8bit_0_6 = input_switch7_val;
    aux_ic_input_level6_alu_8bit_0_7 = input_switch8_val;
    aux_ic_input_level6_alu_8bit_0_8 = input_switch9_val;
    aux_ic_input_level6_alu_8bit_0_9 = input_switch10_val;
    aux_ic_input_level6_alu_8bit_0_10 = input_switch11_val;
    aux_ic_input_level6_alu_8bit_0_11 = input_switch12_val;
    aux_ic_input_level6_alu_8bit_0_12 = input_switch13_val;
    aux_ic_input_level6_alu_8bit_0_13 = input_switch14_val;
    aux_ic_input_level6_alu_8bit_0_14 = input_switch15_val;
    aux_ic_input_level6_alu_8bit_0_15 = input_switch16_val;
    aux_ic_input_level6_alu_8bit_0_16 = input_switch17_val;
    aux_ic_input_level6_alu_8bit_0_17 = input_switch18_val;
    aux_ic_input_level6_alu_8bit_0_18 = input_switch19_val;
    aux_ic_input_level6_alu_8bit_0_19 = input_switch20_val;
    aux_ic_input_level6_alu_8bit_0_20 = input_switch21_val;
    aux_ic_input_level6_alu_8bit_0_21 = input_switch22_val;
    aux_ic_input_level6_alu_8bit_0_22 = input_switch23_val;
    aux_level6_alu_8bit_0_node_0 = aux_ic_input_level6_alu_8bit_0_0;
    aux_level6_alu_8bit_0_node_1 = aux_ic_input_level6_alu_8bit_0_1;
    aux_level6_alu_8bit_0_node_2 = aux_ic_input_level6_alu_8bit_0_2;
    aux_level6_alu_8bit_0_node_3 = aux_ic_input_level6_alu_8bit_0_3;
    aux_level6_alu_8bit_0_node_8 = aux_ic_input_level6_alu_8bit_0_8;
    aux_level6_alu_8bit_0_node_9 = aux_ic_input_level6_alu_8bit_0_9;
    aux_level6_alu_8bit_0_node_10 = aux_ic_input_level6_alu_8bit_0_10;
    aux_level6_alu_8bit_0_node_11 = aux_ic_input_level6_alu_8bit_0_11;
    aux_level6_alu_8bit_0_node_19 = aux_ic_input_level6_alu_8bit_0_19;
    aux_level6_alu_8bit_0_node_20 = aux_ic_input_level6_alu_8bit_0_20;
    aux_level6_alu_8bit_0_node_4 = aux_ic_input_level6_alu_8bit_0_4;
    aux_level6_alu_8bit_0_node_5 = aux_ic_input_level6_alu_8bit_0_5;
    aux_level6_alu_8bit_0_node_6 = aux_ic_input_level6_alu_8bit_0_6;
    aux_level6_alu_8bit_0_node_7 = aux_ic_input_level6_alu_8bit_0_7;
    aux_level6_alu_8bit_0_node_12 = aux_ic_input_level6_alu_8bit_0_12;
    aux_level6_alu_8bit_0_node_13 = aux_ic_input_level6_alu_8bit_0_13;
    aux_level6_alu_8bit_0_node_14 = aux_ic_input_level6_alu_8bit_0_14;
    aux_level6_alu_8bit_0_node_15 = aux_ic_input_level6_alu_8bit_0_15;
    aux_level6_alu_8bit_0_node_16 = aux_ic_input_level6_alu_8bit_0_16;
    aux_level6_alu_8bit_0_node_17 = aux_ic_input_level6_alu_8bit_0_17;
    aux_level6_alu_8bit_0_node_18 = aux_ic_input_level6_alu_8bit_0_18;
    aux_level6_alu_8bit_0_node_21 = aux_ic_input_level6_alu_8bit_0_21;
    aux_level6_alu_8bit_0_node_22 = aux_ic_input_level6_alu_8bit_0_22;
    // IC: ALU_Low
    aux_ic_input_level6_alu_8bit_0_alu_low_23_0 = aux_level6_alu_8bit_0_node_0;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_1 = aux_level6_alu_8bit_0_node_1;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_2 = aux_level6_alu_8bit_0_node_2;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_3 = aux_level6_alu_8bit_0_node_3;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_4 = aux_level6_alu_8bit_0_node_8;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_5 = aux_level6_alu_8bit_0_node_9;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_6 = aux_level6_alu_8bit_0_node_10;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_7 = aux_level6_alu_8bit_0_node_11;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_8 = aux_level6_alu_8bit_0_node_19;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_9 = aux_level6_alu_8bit_0_node_20;
    aux_level6_alu_8bit_0_alu_low_23_node_4 = aux_ic_input_level6_alu_8bit_0_alu_low_23_4;
    aux_level6_alu_8bit_0_alu_low_23_node_5 = aux_ic_input_level6_alu_8bit_0_alu_low_23_5;
    aux_level6_alu_8bit_0_alu_low_23_node_6 = aux_ic_input_level6_alu_8bit_0_alu_low_23_6;
    aux_level6_alu_8bit_0_alu_low_23_node_7 = aux_ic_input_level6_alu_8bit_0_alu_low_23_7;
    aux_level6_alu_8bit_0_alu_low_23_node_0 = aux_ic_input_level6_alu_8bit_0_alu_low_23_0;
    aux_level6_alu_8bit_0_alu_low_23_node_1 = aux_ic_input_level6_alu_8bit_0_alu_low_23_1;
    aux_level6_alu_8bit_0_alu_low_23_node_2 = aux_ic_input_level6_alu_8bit_0_alu_low_23_2;
    aux_level6_alu_8bit_0_alu_low_23_node_3 = aux_ic_input_level6_alu_8bit_0_alu_low_23_3;
    aux_level6_alu_8bit_0_alu_low_23_node_8 = aux_ic_input_level6_alu_8bit_0_alu_low_23_8;
    aux_level6_alu_8bit_0_alu_low_23_node_9 = aux_ic_input_level6_alu_8bit_0_alu_low_23_9;
    aux_level6_alu_8bit_0_alu_low_23_not_30 = !aux_level6_alu_8bit_0_alu_low_23_node_4;
    aux_level6_alu_8bit_0_alu_low_23_not_33 = !aux_level6_alu_8bit_0_alu_low_23_node_5;
    aux_level6_alu_8bit_0_alu_low_23_not_36 = !aux_level6_alu_8bit_0_alu_low_23_node_6;
    aux_level6_alu_8bit_0_alu_low_23_not_39 = !aux_level6_alu_8bit_0_alu_low_23_node_7;
    // IC: Adder
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_0 = aux_level6_alu_8bit_0_alu_low_23_node_0;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_1 = aux_level6_alu_8bit_0_alu_low_23_node_1;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_2 = aux_level6_alu_8bit_0_alu_low_23_node_2;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_3 = aux_level6_alu_8bit_0_alu_low_23_node_3;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_4 = aux_level6_alu_8bit_0_alu_low_23_node_4;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_5 = aux_level6_alu_8bit_0_alu_low_23_node_5;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_6 = aux_level6_alu_8bit_0_alu_low_23_node_6;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_7 = aux_level6_alu_8bit_0_alu_low_23_node_7;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_8 = aux_level6_alu_8bit_0_alu_low_23_node_8;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_0 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_0;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_4 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_4;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_8 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_8;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_1 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_5 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_5;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_2 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_6 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_6;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_3 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_3;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_7 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_7;
    // IC: FA0
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_0 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_0;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_1 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_4;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_2 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_8;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_0 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_0;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_1 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_2 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_xor_3 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_0 ^ aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_and_4 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_0 && aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_and_6 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_xor_3 && aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_xor_5 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_xor_3 ^ aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_or_7 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_and_4 || aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_and_6;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_8 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_xor_5;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_9 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_or_7;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_sum = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_8;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_carryout_1 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_node_9;
    // End IC: FA0
    // IC: FA1
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_0 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_1;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_1 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_5;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_2 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_carryout_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_0 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_0;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_1 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_2 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_xor_3 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_0 ^ aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_and_4 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_0 && aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_and_6 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_xor_3 && aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_xor_5 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_xor_3 ^ aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_or_7 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_and_4 || aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_and_6;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_8 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_xor_5;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_9 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_or_7;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_sum = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_8;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_carryout_1 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_node_9;
    // End IC: FA1
    // IC: FA2
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_0 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_2;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_1 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_6;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_2 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_carryout_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_0 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_0;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_1 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_2 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_xor_3 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_0 ^ aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_and_4 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_0 && aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_and_6 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_xor_3 && aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_xor_5 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_xor_3 ^ aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_or_7 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_and_4 || aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_and_6;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_8 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_xor_5;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_9 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_or_7;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_sum = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_8;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_carryout_1 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_node_9;
    // End IC: FA2
    // IC: FA3
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_0 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_3;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_1 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_7;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_2 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_carryout_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_0 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_0;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_1 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_2 = aux_ic_input_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_xor_3 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_0 ^ aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_and_4 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_0 && aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_and_6 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_xor_3 && aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_xor_5 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_xor_3 ^ aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_2;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_or_7 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_and_4 || aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_and_6;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_8 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_xor_5;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_9 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_or_7;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_sum = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_8;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_carryout_1 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_node_9;
    // End IC: FA3
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_9 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa0_14_sum;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_10 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa1_15_sum;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_11 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa2_16_sum;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_12 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_sum;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_node_13 = aux_level6_alu_8bit_0_alu_low_23_adder_10_fa3_17_carryout_1;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_sum0 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_9;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_sum1_1 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_10;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_sum2_2 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_11;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_sum3_3 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_12;
    aux_level6_alu_8bit_0_alu_low_23_adder_10_carryout_4 = aux_level6_alu_8bit_0_alu_low_23_adder_10_node_13;
    // End IC: Adder
    // IC: Subtractor
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_0 = aux_level6_alu_8bit_0_alu_low_23_node_0;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_1 = aux_level6_alu_8bit_0_alu_low_23_node_1;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_2 = aux_level6_alu_8bit_0_alu_low_23_node_2;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_3 = aux_level6_alu_8bit_0_alu_low_23_node_3;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_4 = aux_level6_alu_8bit_0_alu_low_23_not_30;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_5 = aux_level6_alu_8bit_0_alu_low_23_not_33;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_6 = aux_level6_alu_8bit_0_alu_low_23_not_36;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_7 = aux_level6_alu_8bit_0_alu_low_23_not_39;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_8 = aux_level6_alu_8bit_0_alu_low_23_node_9;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_0 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_0;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_4 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_4;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_8 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_8;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_1 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_5 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_5;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_2 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_6 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_6;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_3 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_3;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_7 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_7;
    // IC: FA0
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_0 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_0;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_1 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_4;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_2 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_8;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_0 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_0;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_1 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_2 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_xor_3 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_0 ^ aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_and_4 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_0 && aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_and_6 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_xor_3 && aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_xor_5 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_xor_3 ^ aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_or_7 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_and_4 || aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_and_6;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_8 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_xor_5;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_9 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_or_7;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_sum = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_8;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_carryout_1 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_node_9;
    // End IC: FA0
    // IC: FA1
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_0 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_1;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_1 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_5;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_2 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_carryout_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_0 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_0;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_1 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_2 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_xor_3 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_0 ^ aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_and_4 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_0 && aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_and_6 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_xor_3 && aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_xor_5 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_xor_3 ^ aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_or_7 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_and_4 || aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_and_6;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_8 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_xor_5;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_9 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_or_7;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_sum = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_8;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_carryout_1 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_node_9;
    // End IC: FA1
    // IC: FA2
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_0 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_2;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_1 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_6;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_2 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_carryout_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_0 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_0;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_1 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_2 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_xor_3 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_0 ^ aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_and_4 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_0 && aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_and_6 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_xor_3 && aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_xor_5 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_xor_3 ^ aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_or_7 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_and_4 || aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_and_6;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_8 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_xor_5;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_9 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_or_7;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_sum = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_8;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_carryout_1 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_node_9;
    // End IC: FA2
    // IC: FA3
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_0 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_3;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_1 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_7;
    aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_2 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_carryout_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_0 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_0;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_1 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_2 = aux_ic_input_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_xor_3 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_0 ^ aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_and_4 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_0 && aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_and_6 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_xor_3 && aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_xor_5 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_xor_3 ^ aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_2;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_or_7 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_and_4 || aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_and_6;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_8 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_xor_5;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_9 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_or_7;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_sum = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_8;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_carryout_1 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_node_9;
    // End IC: FA3
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_9 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa0_14_sum;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_10 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa1_15_sum;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_11 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa2_16_sum;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_12 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_sum;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_13 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_fa3_17_carryout_1;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_sum0 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_9;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_sum1_1 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_10;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_sum2_2 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_11;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_sum3_3 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_12;
    aux_level6_alu_8bit_0_alu_low_23_subtractor_11_carryout_4 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_node_13;
    // End IC: Subtractor
    aux_level6_alu_8bit_0_alu_low_23_and_31 = aux_level6_alu_8bit_0_alu_low_23_node_0 && aux_level6_alu_8bit_0_alu_low_23_node_4;
    aux_level6_alu_8bit_0_alu_low_23_or_32 = aux_level6_alu_8bit_0_alu_low_23_node_0 || aux_level6_alu_8bit_0_alu_low_23_node_4;
    aux_level6_alu_8bit_0_alu_low_23_and_34 = aux_level6_alu_8bit_0_alu_low_23_node_1 && aux_level6_alu_8bit_0_alu_low_23_node_5;
    aux_level6_alu_8bit_0_alu_low_23_or_35 = aux_level6_alu_8bit_0_alu_low_23_node_1 || aux_level6_alu_8bit_0_alu_low_23_node_5;
    aux_level6_alu_8bit_0_alu_low_23_and_37 = aux_level6_alu_8bit_0_alu_low_23_node_2 && aux_level6_alu_8bit_0_alu_low_23_node_6;
    aux_level6_alu_8bit_0_alu_low_23_or_38 = aux_level6_alu_8bit_0_alu_low_23_node_2 || aux_level6_alu_8bit_0_alu_low_23_node_6;
    aux_level6_alu_8bit_0_alu_low_23_and_40 = aux_level6_alu_8bit_0_alu_low_23_node_3 && aux_level6_alu_8bit_0_alu_low_23_node_7;
    aux_level6_alu_8bit_0_alu_low_23_or_41 = aux_level6_alu_8bit_0_alu_low_23_node_3 || aux_level6_alu_8bit_0_alu_low_23_node_7;
    aux_level6_alu_8bit_0_alu_low_23_node_12 = aux_level6_alu_8bit_0_alu_low_23_adder_10_sum0;
    aux_level6_alu_8bit_0_alu_low_23_node_13 = aux_level6_alu_8bit_0_alu_low_23_adder_10_sum1_1;
    aux_level6_alu_8bit_0_alu_low_23_node_14 = aux_level6_alu_8bit_0_alu_low_23_adder_10_sum2_2;
    aux_level6_alu_8bit_0_alu_low_23_node_15 = aux_level6_alu_8bit_0_alu_low_23_adder_10_sum3_3;
    aux_level6_alu_8bit_0_alu_low_23_node_16 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_sum0;
    aux_level6_alu_8bit_0_alu_low_23_node_17 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_sum1_1;
    aux_level6_alu_8bit_0_alu_low_23_node_18 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_sum2_2;
    aux_level6_alu_8bit_0_alu_low_23_node_19 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_sum3_3;
    aux_level6_alu_8bit_0_alu_low_23_node_20 = aux_level6_alu_8bit_0_alu_low_23_and_31;
    aux_level6_alu_8bit_0_alu_low_23_node_21 = aux_level6_alu_8bit_0_alu_low_23_and_34;
    aux_level6_alu_8bit_0_alu_low_23_node_22 = aux_level6_alu_8bit_0_alu_low_23_and_37;
    aux_level6_alu_8bit_0_alu_low_23_node_23 = aux_level6_alu_8bit_0_alu_low_23_and_40;
    aux_level6_alu_8bit_0_alu_low_23_node_24 = aux_level6_alu_8bit_0_alu_low_23_or_32;
    aux_level6_alu_8bit_0_alu_low_23_node_25 = aux_level6_alu_8bit_0_alu_low_23_or_35;
    aux_level6_alu_8bit_0_alu_low_23_node_26 = aux_level6_alu_8bit_0_alu_low_23_or_38;
    aux_level6_alu_8bit_0_alu_low_23_node_27 = aux_level6_alu_8bit_0_alu_low_23_or_41;
    aux_level6_alu_8bit_0_alu_low_23_node_28 = aux_level6_alu_8bit_0_alu_low_23_adder_10_carryout_4;
    aux_level6_alu_8bit_0_alu_low_23_node_29 = aux_level6_alu_8bit_0_alu_low_23_subtractor_11_carryout_4;
    aux_level6_alu_8bit_0_alu_low_23_resultadd0 = aux_level6_alu_8bit_0_alu_low_23_node_12;
    aux_level6_alu_8bit_0_alu_low_23_resultadd1_1 = aux_level6_alu_8bit_0_alu_low_23_node_13;
    aux_level6_alu_8bit_0_alu_low_23_resultadd2_2 = aux_level6_alu_8bit_0_alu_low_23_node_14;
    aux_level6_alu_8bit_0_alu_low_23_resultadd3_3 = aux_level6_alu_8bit_0_alu_low_23_node_15;
    aux_level6_alu_8bit_0_alu_low_23_resultsub0_4 = aux_level6_alu_8bit_0_alu_low_23_node_16;
    aux_level6_alu_8bit_0_alu_low_23_resultsub1_5 = aux_level6_alu_8bit_0_alu_low_23_node_17;
    aux_level6_alu_8bit_0_alu_low_23_resultsub2_6 = aux_level6_alu_8bit_0_alu_low_23_node_18;
    aux_level6_alu_8bit_0_alu_low_23_resultsub3_7 = aux_level6_alu_8bit_0_alu_low_23_node_19;
    aux_level6_alu_8bit_0_alu_low_23_resultand0_8 = aux_level6_alu_8bit_0_alu_low_23_node_20;
    aux_level6_alu_8bit_0_alu_low_23_resultand1_9 = aux_level6_alu_8bit_0_alu_low_23_node_21;
    aux_level6_alu_8bit_0_alu_low_23_resultand2_10 = aux_level6_alu_8bit_0_alu_low_23_node_22;
    aux_level6_alu_8bit_0_alu_low_23_resultand3_11 = aux_level6_alu_8bit_0_alu_low_23_node_23;
    aux_level6_alu_8bit_0_alu_low_23_resultor0_12 = aux_level6_alu_8bit_0_alu_low_23_node_24;
    aux_level6_alu_8bit_0_alu_low_23_resultor1_13 = aux_level6_alu_8bit_0_alu_low_23_node_25;
    aux_level6_alu_8bit_0_alu_low_23_resultor2_14 = aux_level6_alu_8bit_0_alu_low_23_node_26;
    aux_level6_alu_8bit_0_alu_low_23_resultor3_15 = aux_level6_alu_8bit_0_alu_low_23_node_27;
    aux_level6_alu_8bit_0_alu_low_23_carryout_16 = aux_level6_alu_8bit_0_alu_low_23_node_28;
    aux_level6_alu_8bit_0_alu_low_23_subcarryout_17 = aux_level6_alu_8bit_0_alu_low_23_node_29;
    // End IC: ALU_Low
    // IC: ALU_High
    aux_ic_input_level6_alu_8bit_0_alu_high_24_0 = aux_level6_alu_8bit_0_node_4;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_1 = aux_level6_alu_8bit_0_node_5;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_2 = aux_level6_alu_8bit_0_node_6;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_3 = aux_level6_alu_8bit_0_node_7;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_4 = aux_level6_alu_8bit_0_node_12;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_5 = aux_level6_alu_8bit_0_node_13;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_6 = aux_level6_alu_8bit_0_node_14;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_7 = aux_level6_alu_8bit_0_node_15;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_8 = aux_level6_alu_8bit_0_alu_low_23_carryout_16;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_9 = aux_level6_alu_8bit_0_alu_low_23_subcarryout_17;
    aux_level6_alu_8bit_0_alu_high_24_node_4 = aux_ic_input_level6_alu_8bit_0_alu_high_24_4;
    aux_level6_alu_8bit_0_alu_high_24_node_5 = aux_ic_input_level6_alu_8bit_0_alu_high_24_5;
    aux_level6_alu_8bit_0_alu_high_24_node_6 = aux_ic_input_level6_alu_8bit_0_alu_high_24_6;
    aux_level6_alu_8bit_0_alu_high_24_node_7 = aux_ic_input_level6_alu_8bit_0_alu_high_24_7;
    aux_level6_alu_8bit_0_alu_high_24_node_0 = aux_ic_input_level6_alu_8bit_0_alu_high_24_0;
    aux_level6_alu_8bit_0_alu_high_24_node_1 = aux_ic_input_level6_alu_8bit_0_alu_high_24_1;
    aux_level6_alu_8bit_0_alu_high_24_node_2 = aux_ic_input_level6_alu_8bit_0_alu_high_24_2;
    aux_level6_alu_8bit_0_alu_high_24_node_3 = aux_ic_input_level6_alu_8bit_0_alu_high_24_3;
    aux_level6_alu_8bit_0_alu_high_24_node_8 = aux_ic_input_level6_alu_8bit_0_alu_high_24_8;
    aux_level6_alu_8bit_0_alu_high_24_node_9 = aux_ic_input_level6_alu_8bit_0_alu_high_24_9;
    aux_level6_alu_8bit_0_alu_high_24_not_30 = !aux_level6_alu_8bit_0_alu_high_24_node_4;
    aux_level6_alu_8bit_0_alu_high_24_not_33 = !aux_level6_alu_8bit_0_alu_high_24_node_5;
    aux_level6_alu_8bit_0_alu_high_24_not_36 = !aux_level6_alu_8bit_0_alu_high_24_node_6;
    aux_level6_alu_8bit_0_alu_high_24_not_39 = !aux_level6_alu_8bit_0_alu_high_24_node_7;
    // IC: Adder
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_0 = aux_level6_alu_8bit_0_alu_high_24_node_0;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_1 = aux_level6_alu_8bit_0_alu_high_24_node_1;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_2 = aux_level6_alu_8bit_0_alu_high_24_node_2;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_3 = aux_level6_alu_8bit_0_alu_high_24_node_3;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_4 = aux_level6_alu_8bit_0_alu_high_24_node_4;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_5 = aux_level6_alu_8bit_0_alu_high_24_node_5;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_6 = aux_level6_alu_8bit_0_alu_high_24_node_6;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_7 = aux_level6_alu_8bit_0_alu_high_24_node_7;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_8 = aux_level6_alu_8bit_0_alu_high_24_node_8;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_0 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_0;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_4 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_4;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_8 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_8;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_1 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_5 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_5;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_2 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_6 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_6;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_3 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_3;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_7 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_7;
    // IC: FA0
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_0 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_0;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_1 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_4;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_2 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_8;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_0 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_0;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_1 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_2 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_xor_3 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_0 ^ aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_and_4 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_0 && aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_and_6 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_xor_3 && aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_xor_5 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_xor_3 ^ aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_or_7 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_and_4 || aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_and_6;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_8 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_xor_5;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_9 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_or_7;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_sum = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_8;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_carryout_1 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_node_9;
    // End IC: FA0
    // IC: FA1
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_0 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_1;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_1 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_5;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_2 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_carryout_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_0 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_0;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_1 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_2 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_xor_3 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_0 ^ aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_and_4 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_0 && aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_and_6 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_xor_3 && aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_xor_5 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_xor_3 ^ aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_or_7 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_and_4 || aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_and_6;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_8 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_xor_5;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_9 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_or_7;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_sum = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_8;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_carryout_1 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_node_9;
    // End IC: FA1
    // IC: FA2
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_0 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_2;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_1 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_6;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_2 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_carryout_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_0 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_0;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_1 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_2 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_xor_3 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_0 ^ aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_and_4 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_0 && aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_and_6 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_xor_3 && aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_xor_5 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_xor_3 ^ aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_or_7 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_and_4 || aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_and_6;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_8 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_xor_5;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_9 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_or_7;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_sum = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_8;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_carryout_1 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_node_9;
    // End IC: FA2
    // IC: FA3
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_0 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_3;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_1 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_7;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_2 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_carryout_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_0 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_0;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_1 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_2 = aux_ic_input_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_xor_3 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_0 ^ aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_and_4 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_0 && aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_and_6 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_xor_3 && aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_xor_5 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_xor_3 ^ aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_2;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_or_7 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_and_4 || aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_and_6;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_8 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_xor_5;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_9 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_or_7;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_sum = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_8;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_carryout_1 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_node_9;
    // End IC: FA3
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_9 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa0_14_sum;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_10 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa1_15_sum;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_11 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa2_16_sum;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_12 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_sum;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_node_13 = aux_level6_alu_8bit_0_alu_high_24_adder_10_fa3_17_carryout_1;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_sum0 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_9;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_sum1_1 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_10;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_sum2_2 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_11;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_sum3_3 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_12;
    aux_level6_alu_8bit_0_alu_high_24_adder_10_carryout_4 = aux_level6_alu_8bit_0_alu_high_24_adder_10_node_13;
    // End IC: Adder
    // IC: Subtractor
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_0 = aux_level6_alu_8bit_0_alu_high_24_node_0;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_1 = aux_level6_alu_8bit_0_alu_high_24_node_1;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_2 = aux_level6_alu_8bit_0_alu_high_24_node_2;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_3 = aux_level6_alu_8bit_0_alu_high_24_node_3;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_4 = aux_level6_alu_8bit_0_alu_high_24_not_30;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_5 = aux_level6_alu_8bit_0_alu_high_24_not_33;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_6 = aux_level6_alu_8bit_0_alu_high_24_not_36;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_7 = aux_level6_alu_8bit_0_alu_high_24_not_39;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_8 = aux_level6_alu_8bit_0_alu_high_24_node_9;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_0 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_0;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_4 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_4;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_8 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_8;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_1 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_5 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_5;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_2 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_6 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_6;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_3 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_3;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_7 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_7;
    // IC: FA0
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_0 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_0;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_1 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_4;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_2 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_8;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_0 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_0;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_1 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_2 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_xor_3 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_0 ^ aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_and_4 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_0 && aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_and_6 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_xor_3 && aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_xor_5 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_xor_3 ^ aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_or_7 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_and_4 || aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_and_6;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_8 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_xor_5;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_9 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_or_7;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_sum = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_8;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_carryout_1 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_node_9;
    // End IC: FA0
    // IC: FA1
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_0 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_1;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_1 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_5;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_2 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_carryout_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_0 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_0;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_1 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_2 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_xor_3 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_0 ^ aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_and_4 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_0 && aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_and_6 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_xor_3 && aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_xor_5 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_xor_3 ^ aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_or_7 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_and_4 || aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_and_6;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_8 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_xor_5;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_9 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_or_7;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_sum = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_8;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_carryout_1 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_node_9;
    // End IC: FA1
    // IC: FA2
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_0 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_2;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_1 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_6;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_2 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_carryout_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_0 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_0;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_1 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_2 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_xor_3 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_0 ^ aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_and_4 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_0 && aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_and_6 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_xor_3 && aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_xor_5 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_xor_3 ^ aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_or_7 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_and_4 || aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_and_6;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_8 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_xor_5;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_9 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_or_7;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_sum = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_8;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_carryout_1 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_node_9;
    // End IC: FA2
    // IC: FA3
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_0 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_3;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_1 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_7;
    aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_2 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_carryout_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_0 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_0;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_1 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_2 = aux_ic_input_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_xor_3 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_0 ^ aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_and_4 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_0 && aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_and_6 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_xor_3 && aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_xor_5 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_xor_3 ^ aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_2;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_or_7 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_and_4 || aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_and_6;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_8 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_xor_5;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_9 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_or_7;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_sum = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_8;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_carryout_1 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_node_9;
    // End IC: FA3
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_9 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa0_14_sum;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_10 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa1_15_sum;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_11 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa2_16_sum;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_12 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_sum;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_13 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_fa3_17_carryout_1;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_sum0 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_9;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_sum1_1 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_10;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_sum2_2 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_11;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_sum3_3 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_12;
    aux_level6_alu_8bit_0_alu_high_24_subtractor_11_carryout_4 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_node_13;
    // End IC: Subtractor
    aux_level6_alu_8bit_0_alu_high_24_and_31 = aux_level6_alu_8bit_0_alu_high_24_node_0 && aux_level6_alu_8bit_0_alu_high_24_node_4;
    aux_level6_alu_8bit_0_alu_high_24_or_32 = aux_level6_alu_8bit_0_alu_high_24_node_0 || aux_level6_alu_8bit_0_alu_high_24_node_4;
    aux_level6_alu_8bit_0_alu_high_24_and_34 = aux_level6_alu_8bit_0_alu_high_24_node_1 && aux_level6_alu_8bit_0_alu_high_24_node_5;
    aux_level6_alu_8bit_0_alu_high_24_or_35 = aux_level6_alu_8bit_0_alu_high_24_node_1 || aux_level6_alu_8bit_0_alu_high_24_node_5;
    aux_level6_alu_8bit_0_alu_high_24_and_37 = aux_level6_alu_8bit_0_alu_high_24_node_2 && aux_level6_alu_8bit_0_alu_high_24_node_6;
    aux_level6_alu_8bit_0_alu_high_24_or_38 = aux_level6_alu_8bit_0_alu_high_24_node_2 || aux_level6_alu_8bit_0_alu_high_24_node_6;
    aux_level6_alu_8bit_0_alu_high_24_and_40 = aux_level6_alu_8bit_0_alu_high_24_node_3 && aux_level6_alu_8bit_0_alu_high_24_node_7;
    aux_level6_alu_8bit_0_alu_high_24_or_41 = aux_level6_alu_8bit_0_alu_high_24_node_3 || aux_level6_alu_8bit_0_alu_high_24_node_7;
    aux_level6_alu_8bit_0_alu_high_24_node_12 = aux_level6_alu_8bit_0_alu_high_24_adder_10_sum0;
    aux_level6_alu_8bit_0_alu_high_24_node_13 = aux_level6_alu_8bit_0_alu_high_24_adder_10_sum1_1;
    aux_level6_alu_8bit_0_alu_high_24_node_14 = aux_level6_alu_8bit_0_alu_high_24_adder_10_sum2_2;
    aux_level6_alu_8bit_0_alu_high_24_node_15 = aux_level6_alu_8bit_0_alu_high_24_adder_10_sum3_3;
    aux_level6_alu_8bit_0_alu_high_24_node_16 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_sum0;
    aux_level6_alu_8bit_0_alu_high_24_node_17 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_sum1_1;
    aux_level6_alu_8bit_0_alu_high_24_node_18 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_sum2_2;
    aux_level6_alu_8bit_0_alu_high_24_node_19 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_sum3_3;
    aux_level6_alu_8bit_0_alu_high_24_node_20 = aux_level6_alu_8bit_0_alu_high_24_and_31;
    aux_level6_alu_8bit_0_alu_high_24_node_21 = aux_level6_alu_8bit_0_alu_high_24_and_34;
    aux_level6_alu_8bit_0_alu_high_24_node_22 = aux_level6_alu_8bit_0_alu_high_24_and_37;
    aux_level6_alu_8bit_0_alu_high_24_node_23 = aux_level6_alu_8bit_0_alu_high_24_and_40;
    aux_level6_alu_8bit_0_alu_high_24_node_24 = aux_level6_alu_8bit_0_alu_high_24_or_32;
    aux_level6_alu_8bit_0_alu_high_24_node_25 = aux_level6_alu_8bit_0_alu_high_24_or_35;
    aux_level6_alu_8bit_0_alu_high_24_node_26 = aux_level6_alu_8bit_0_alu_high_24_or_38;
    aux_level6_alu_8bit_0_alu_high_24_node_27 = aux_level6_alu_8bit_0_alu_high_24_or_41;
    aux_level6_alu_8bit_0_alu_high_24_node_28 = aux_level6_alu_8bit_0_alu_high_24_adder_10_carryout_4;
    aux_level6_alu_8bit_0_alu_high_24_node_29 = aux_level6_alu_8bit_0_alu_high_24_subtractor_11_carryout_4;
    aux_level6_alu_8bit_0_alu_high_24_resultadd0 = aux_level6_alu_8bit_0_alu_high_24_node_12;
    aux_level6_alu_8bit_0_alu_high_24_resultadd1_1 = aux_level6_alu_8bit_0_alu_high_24_node_13;
    aux_level6_alu_8bit_0_alu_high_24_resultadd2_2 = aux_level6_alu_8bit_0_alu_high_24_node_14;
    aux_level6_alu_8bit_0_alu_high_24_resultadd3_3 = aux_level6_alu_8bit_0_alu_high_24_node_15;
    aux_level6_alu_8bit_0_alu_high_24_resultsub0_4 = aux_level6_alu_8bit_0_alu_high_24_node_16;
    aux_level6_alu_8bit_0_alu_high_24_resultsub1_5 = aux_level6_alu_8bit_0_alu_high_24_node_17;
    aux_level6_alu_8bit_0_alu_high_24_resultsub2_6 = aux_level6_alu_8bit_0_alu_high_24_node_18;
    aux_level6_alu_8bit_0_alu_high_24_resultsub3_7 = aux_level6_alu_8bit_0_alu_high_24_node_19;
    aux_level6_alu_8bit_0_alu_high_24_resultand0_8 = aux_level6_alu_8bit_0_alu_high_24_node_20;
    aux_level6_alu_8bit_0_alu_high_24_resultand1_9 = aux_level6_alu_8bit_0_alu_high_24_node_21;
    aux_level6_alu_8bit_0_alu_high_24_resultand2_10 = aux_level6_alu_8bit_0_alu_high_24_node_22;
    aux_level6_alu_8bit_0_alu_high_24_resultand3_11 = aux_level6_alu_8bit_0_alu_high_24_node_23;
    aux_level6_alu_8bit_0_alu_high_24_resultor0_12 = aux_level6_alu_8bit_0_alu_high_24_node_24;
    aux_level6_alu_8bit_0_alu_high_24_resultor1_13 = aux_level6_alu_8bit_0_alu_high_24_node_25;
    aux_level6_alu_8bit_0_alu_high_24_resultor2_14 = aux_level6_alu_8bit_0_alu_high_24_node_26;
    aux_level6_alu_8bit_0_alu_high_24_resultor3_15 = aux_level6_alu_8bit_0_alu_high_24_node_27;
    aux_level6_alu_8bit_0_alu_high_24_carryout_16 = aux_level6_alu_8bit_0_alu_high_24_node_28;
    aux_level6_alu_8bit_0_alu_high_24_subcarryout_17 = aux_level6_alu_8bit_0_alu_high_24_node_29;
    // End IC: ALU_High
    aux_level6_alu_8bit_0_xor_46 = aux_level6_alu_8bit_0_node_0 ^ aux_level6_alu_8bit_0_node_8;
    aux_level6_alu_8bit_0_not_47 = !aux_level6_alu_8bit_0_node_0;
    aux_level6_alu_8bit_0_xor_48 = aux_level6_alu_8bit_0_node_1 ^ aux_level6_alu_8bit_0_node_9;
    aux_level6_alu_8bit_0_not_49 = !aux_level6_alu_8bit_0_node_1;
    aux_level6_alu_8bit_0_xor_50 = aux_level6_alu_8bit_0_node_2 ^ aux_level6_alu_8bit_0_node_10;
    aux_level6_alu_8bit_0_not_51 = !aux_level6_alu_8bit_0_node_2;
    aux_level6_alu_8bit_0_xor_52 = aux_level6_alu_8bit_0_node_3 ^ aux_level6_alu_8bit_0_node_11;
    aux_level6_alu_8bit_0_not_53 = !aux_level6_alu_8bit_0_node_3;
    aux_level6_alu_8bit_0_xor_54 = aux_level6_alu_8bit_0_node_4 ^ aux_level6_alu_8bit_0_node_12;
    aux_level6_alu_8bit_0_not_55 = !aux_level6_alu_8bit_0_node_4;
    aux_level6_alu_8bit_0_xor_56 = aux_level6_alu_8bit_0_node_5 ^ aux_level6_alu_8bit_0_node_13;
    aux_level6_alu_8bit_0_not_57 = !aux_level6_alu_8bit_0_node_5;
    aux_level6_alu_8bit_0_xor_58 = aux_level6_alu_8bit_0_node_6 ^ aux_level6_alu_8bit_0_node_14;
    aux_level6_alu_8bit_0_not_59 = !aux_level6_alu_8bit_0_node_6;
    aux_level6_alu_8bit_0_xor_60 = aux_level6_alu_8bit_0_node_7 ^ aux_level6_alu_8bit_0_node_15;
    aux_level6_alu_8bit_0_not_61 = !aux_level6_alu_8bit_0_node_7;
    // IC: OpMux0
    aux_ic_input_level6_alu_8bit_0_opmux0_25_0 = aux_level6_alu_8bit_0_alu_low_23_resultadd0;
    aux_ic_input_level6_alu_8bit_0_opmux0_25_1 = aux_level6_alu_8bit_0_alu_low_23_resultsub0_4;
    aux_ic_input_level6_alu_8bit_0_opmux0_25_2 = aux_level6_alu_8bit_0_alu_low_23_resultand0_8;
    aux_ic_input_level6_alu_8bit_0_opmux0_25_3 = aux_level6_alu_8bit_0_alu_low_23_resultor0_12;
    aux_ic_input_level6_alu_8bit_0_opmux0_25_4 = aux_level6_alu_8bit_0_xor_46;
    aux_ic_input_level6_alu_8bit_0_opmux0_25_5 = aux_level6_alu_8bit_0_not_47;
    aux_ic_input_level6_alu_8bit_0_opmux0_25_6 = aux_level6_alu_8bit_0_node_22;
    aux_ic_input_level6_alu_8bit_0_opmux0_25_7 = aux_level6_alu_8bit_0_node_1;
    aux_ic_input_level6_alu_8bit_0_opmux0_25_8 = aux_level6_alu_8bit_0_node_16;
    aux_ic_input_level6_alu_8bit_0_opmux0_25_9 = aux_level6_alu_8bit_0_node_17;
    aux_ic_input_level6_alu_8bit_0_opmux0_25_10 = aux_level6_alu_8bit_0_node_18;
    aux_ic_input_level6_alu_8bit_0_opmux0_25_11 = HIGH;
    aux_level6_alu_8bit_0_opmux0_25_node_0 = aux_ic_input_level6_alu_8bit_0_opmux0_25_0;
    aux_level6_alu_8bit_0_opmux0_25_node_1 = aux_ic_input_level6_alu_8bit_0_opmux0_25_1;
    aux_level6_alu_8bit_0_opmux0_25_node_2 = aux_ic_input_level6_alu_8bit_0_opmux0_25_2;
    aux_level6_alu_8bit_0_opmux0_25_node_3 = aux_ic_input_level6_alu_8bit_0_opmux0_25_3;
    aux_level6_alu_8bit_0_opmux0_25_node_4 = aux_ic_input_level6_alu_8bit_0_opmux0_25_4;
    aux_level6_alu_8bit_0_opmux0_25_node_5 = aux_ic_input_level6_alu_8bit_0_opmux0_25_5;
    aux_level6_alu_8bit_0_opmux0_25_node_6 = aux_ic_input_level6_alu_8bit_0_opmux0_25_6;
    aux_level6_alu_8bit_0_opmux0_25_node_7 = aux_ic_input_level6_alu_8bit_0_opmux0_25_7;
    aux_level6_alu_8bit_0_opmux0_25_node_8 = aux_ic_input_level6_alu_8bit_0_opmux0_25_8;
    aux_level6_alu_8bit_0_opmux0_25_node_9 = aux_ic_input_level6_alu_8bit_0_opmux0_25_9;
    aux_level6_alu_8bit_0_opmux0_25_node_10 = aux_ic_input_level6_alu_8bit_0_opmux0_25_10;
    aux_level6_alu_8bit_0_opmux0_25_node_12 = aux_ic_input_level6_alu_8bit_0_opmux0_25_11;
    //Multiplexer
    if ((aux_level6_alu_8bit_0_opmux0_25_node_8 + (aux_level6_alu_8bit_0_opmux0_25_node_9 + (aux_level6_alu_8bit_0_opmux0_25_node_10 << 1) << 1)) == 0) {
        aux_level6_alu_8bit_0_opmux0_25_mux_11 = aux_level6_alu_8bit_0_opmux0_25_node_0;
    } else if ((aux_level6_alu_8bit_0_opmux0_25_node_8 + (aux_level6_alu_8bit_0_opmux0_25_node_9 + (aux_level6_alu_8bit_0_opmux0_25_node_10 << 1) << 1)) == 1) {
        aux_level6_alu_8bit_0_opmux0_25_mux_11 = aux_level6_alu_8bit_0_opmux0_25_node_1;
    } else if ((aux_level6_alu_8bit_0_opmux0_25_node_8 + (aux_level6_alu_8bit_0_opmux0_25_node_9 + (aux_level6_alu_8bit_0_opmux0_25_node_10 << 1) << 1)) == 2) {
        aux_level6_alu_8bit_0_opmux0_25_mux_11 = aux_level6_alu_8bit_0_opmux0_25_node_2;
    } else if ((aux_level6_alu_8bit_0_opmux0_25_node_8 + (aux_level6_alu_8bit_0_opmux0_25_node_9 + (aux_level6_alu_8bit_0_opmux0_25_node_10 << 1) << 1)) == 3) {
        aux_level6_alu_8bit_0_opmux0_25_mux_11 = aux_level6_alu_8bit_0_opmux0_25_node_3;
    } else if ((aux_level6_alu_8bit_0_opmux0_25_node_8 + (aux_level6_alu_8bit_0_opmux0_25_node_9 + (aux_level6_alu_8bit_0_opmux0_25_node_10 << 1) << 1)) == 4) {
        aux_level6_alu_8bit_0_opmux0_25_mux_11 = aux_level6_alu_8bit_0_opmux0_25_node_4;
    } else if ((aux_level6_alu_8bit_0_opmux0_25_node_8 + (aux_level6_alu_8bit_0_opmux0_25_node_9 + (aux_level6_alu_8bit_0_opmux0_25_node_10 << 1) << 1)) == 5) {
        aux_level6_alu_8bit_0_opmux0_25_mux_11 = aux_level6_alu_8bit_0_opmux0_25_node_5;
    } else if ((aux_level6_alu_8bit_0_opmux0_25_node_8 + (aux_level6_alu_8bit_0_opmux0_25_node_9 + (aux_level6_alu_8bit_0_opmux0_25_node_10 << 1) << 1)) == 6) {
        aux_level6_alu_8bit_0_opmux0_25_mux_11 = aux_level6_alu_8bit_0_opmux0_25_node_6;
    } else if ((aux_level6_alu_8bit_0_opmux0_25_node_8 + (aux_level6_alu_8bit_0_opmux0_25_node_9 + (aux_level6_alu_8bit_0_opmux0_25_node_10 << 1) << 1)) == 7) {
        aux_level6_alu_8bit_0_opmux0_25_mux_11 = aux_level6_alu_8bit_0_opmux0_25_node_7;
    } else {
        aux_level6_alu_8bit_0_opmux0_25_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_alu_8bit_0_opmux0_25_and_13 = aux_level6_alu_8bit_0_opmux0_25_mux_11 && aux_level6_alu_8bit_0_opmux0_25_node_12;
    aux_level6_alu_8bit_0_opmux0_25_node_14 = aux_level6_alu_8bit_0_opmux0_25_and_13;
    aux_level6_alu_8bit_0_opmux0_25_out = aux_level6_alu_8bit_0_opmux0_25_node_14;
    // End IC: OpMux0
    // IC: OpMux1
    aux_ic_input_level6_alu_8bit_0_opmux1_26_0 = aux_level6_alu_8bit_0_alu_low_23_resultadd1_1;
    aux_ic_input_level6_alu_8bit_0_opmux1_26_1 = aux_level6_alu_8bit_0_alu_low_23_resultsub1_5;
    aux_ic_input_level6_alu_8bit_0_opmux1_26_2 = aux_level6_alu_8bit_0_alu_low_23_resultand1_9;
    aux_ic_input_level6_alu_8bit_0_opmux1_26_3 = aux_level6_alu_8bit_0_alu_low_23_resultor1_13;
    aux_ic_input_level6_alu_8bit_0_opmux1_26_4 = aux_level6_alu_8bit_0_xor_48;
    aux_ic_input_level6_alu_8bit_0_opmux1_26_5 = aux_level6_alu_8bit_0_not_49;
    aux_ic_input_level6_alu_8bit_0_opmux1_26_6 = aux_level6_alu_8bit_0_node_0;
    aux_ic_input_level6_alu_8bit_0_opmux1_26_7 = aux_level6_alu_8bit_0_node_2;
    aux_ic_input_level6_alu_8bit_0_opmux1_26_8 = aux_level6_alu_8bit_0_node_16;
    aux_ic_input_level6_alu_8bit_0_opmux1_26_9 = aux_level6_alu_8bit_0_node_17;
    aux_ic_input_level6_alu_8bit_0_opmux1_26_10 = aux_level6_alu_8bit_0_node_18;
    aux_ic_input_level6_alu_8bit_0_opmux1_26_11 = HIGH;
    aux_level6_alu_8bit_0_opmux1_26_node_0 = aux_ic_input_level6_alu_8bit_0_opmux1_26_0;
    aux_level6_alu_8bit_0_opmux1_26_node_1 = aux_ic_input_level6_alu_8bit_0_opmux1_26_1;
    aux_level6_alu_8bit_0_opmux1_26_node_2 = aux_ic_input_level6_alu_8bit_0_opmux1_26_2;
    aux_level6_alu_8bit_0_opmux1_26_node_3 = aux_ic_input_level6_alu_8bit_0_opmux1_26_3;
    aux_level6_alu_8bit_0_opmux1_26_node_4 = aux_ic_input_level6_alu_8bit_0_opmux1_26_4;
    aux_level6_alu_8bit_0_opmux1_26_node_5 = aux_ic_input_level6_alu_8bit_0_opmux1_26_5;
    aux_level6_alu_8bit_0_opmux1_26_node_6 = aux_ic_input_level6_alu_8bit_0_opmux1_26_6;
    aux_level6_alu_8bit_0_opmux1_26_node_7 = aux_ic_input_level6_alu_8bit_0_opmux1_26_7;
    aux_level6_alu_8bit_0_opmux1_26_node_8 = aux_ic_input_level6_alu_8bit_0_opmux1_26_8;
    aux_level6_alu_8bit_0_opmux1_26_node_9 = aux_ic_input_level6_alu_8bit_0_opmux1_26_9;
    aux_level6_alu_8bit_0_opmux1_26_node_10 = aux_ic_input_level6_alu_8bit_0_opmux1_26_10;
    aux_level6_alu_8bit_0_opmux1_26_node_12 = aux_ic_input_level6_alu_8bit_0_opmux1_26_11;
    //Multiplexer
    if ((aux_level6_alu_8bit_0_opmux1_26_node_8 + (aux_level6_alu_8bit_0_opmux1_26_node_9 + (aux_level6_alu_8bit_0_opmux1_26_node_10 << 1) << 1)) == 0) {
        aux_level6_alu_8bit_0_opmux1_26_mux_11 = aux_level6_alu_8bit_0_opmux1_26_node_0;
    } else if ((aux_level6_alu_8bit_0_opmux1_26_node_8 + (aux_level6_alu_8bit_0_opmux1_26_node_9 + (aux_level6_alu_8bit_0_opmux1_26_node_10 << 1) << 1)) == 1) {
        aux_level6_alu_8bit_0_opmux1_26_mux_11 = aux_level6_alu_8bit_0_opmux1_26_node_1;
    } else if ((aux_level6_alu_8bit_0_opmux1_26_node_8 + (aux_level6_alu_8bit_0_opmux1_26_node_9 + (aux_level6_alu_8bit_0_opmux1_26_node_10 << 1) << 1)) == 2) {
        aux_level6_alu_8bit_0_opmux1_26_mux_11 = aux_level6_alu_8bit_0_opmux1_26_node_2;
    } else if ((aux_level6_alu_8bit_0_opmux1_26_node_8 + (aux_level6_alu_8bit_0_opmux1_26_node_9 + (aux_level6_alu_8bit_0_opmux1_26_node_10 << 1) << 1)) == 3) {
        aux_level6_alu_8bit_0_opmux1_26_mux_11 = aux_level6_alu_8bit_0_opmux1_26_node_3;
    } else if ((aux_level6_alu_8bit_0_opmux1_26_node_8 + (aux_level6_alu_8bit_0_opmux1_26_node_9 + (aux_level6_alu_8bit_0_opmux1_26_node_10 << 1) << 1)) == 4) {
        aux_level6_alu_8bit_0_opmux1_26_mux_11 = aux_level6_alu_8bit_0_opmux1_26_node_4;
    } else if ((aux_level6_alu_8bit_0_opmux1_26_node_8 + (aux_level6_alu_8bit_0_opmux1_26_node_9 + (aux_level6_alu_8bit_0_opmux1_26_node_10 << 1) << 1)) == 5) {
        aux_level6_alu_8bit_0_opmux1_26_mux_11 = aux_level6_alu_8bit_0_opmux1_26_node_5;
    } else if ((aux_level6_alu_8bit_0_opmux1_26_node_8 + (aux_level6_alu_8bit_0_opmux1_26_node_9 + (aux_level6_alu_8bit_0_opmux1_26_node_10 << 1) << 1)) == 6) {
        aux_level6_alu_8bit_0_opmux1_26_mux_11 = aux_level6_alu_8bit_0_opmux1_26_node_6;
    } else if ((aux_level6_alu_8bit_0_opmux1_26_node_8 + (aux_level6_alu_8bit_0_opmux1_26_node_9 + (aux_level6_alu_8bit_0_opmux1_26_node_10 << 1) << 1)) == 7) {
        aux_level6_alu_8bit_0_opmux1_26_mux_11 = aux_level6_alu_8bit_0_opmux1_26_node_7;
    } else {
        aux_level6_alu_8bit_0_opmux1_26_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_alu_8bit_0_opmux1_26_and_13 = aux_level6_alu_8bit_0_opmux1_26_mux_11 && aux_level6_alu_8bit_0_opmux1_26_node_12;
    aux_level6_alu_8bit_0_opmux1_26_node_14 = aux_level6_alu_8bit_0_opmux1_26_and_13;
    aux_level6_alu_8bit_0_opmux1_26_out = aux_level6_alu_8bit_0_opmux1_26_node_14;
    // End IC: OpMux1
    // IC: OpMux2
    aux_ic_input_level6_alu_8bit_0_opmux2_27_0 = aux_level6_alu_8bit_0_alu_low_23_resultadd2_2;
    aux_ic_input_level6_alu_8bit_0_opmux2_27_1 = aux_level6_alu_8bit_0_alu_low_23_resultsub2_6;
    aux_ic_input_level6_alu_8bit_0_opmux2_27_2 = aux_level6_alu_8bit_0_alu_low_23_resultand2_10;
    aux_ic_input_level6_alu_8bit_0_opmux2_27_3 = aux_level6_alu_8bit_0_alu_low_23_resultor2_14;
    aux_ic_input_level6_alu_8bit_0_opmux2_27_4 = aux_level6_alu_8bit_0_xor_50;
    aux_ic_input_level6_alu_8bit_0_opmux2_27_5 = aux_level6_alu_8bit_0_not_51;
    aux_ic_input_level6_alu_8bit_0_opmux2_27_6 = aux_level6_alu_8bit_0_node_1;
    aux_ic_input_level6_alu_8bit_0_opmux2_27_7 = aux_level6_alu_8bit_0_node_3;
    aux_ic_input_level6_alu_8bit_0_opmux2_27_8 = aux_level6_alu_8bit_0_node_16;
    aux_ic_input_level6_alu_8bit_0_opmux2_27_9 = aux_level6_alu_8bit_0_node_17;
    aux_ic_input_level6_alu_8bit_0_opmux2_27_10 = aux_level6_alu_8bit_0_node_18;
    aux_ic_input_level6_alu_8bit_0_opmux2_27_11 = HIGH;
    aux_level6_alu_8bit_0_opmux2_27_node_0 = aux_ic_input_level6_alu_8bit_0_opmux2_27_0;
    aux_level6_alu_8bit_0_opmux2_27_node_1 = aux_ic_input_level6_alu_8bit_0_opmux2_27_1;
    aux_level6_alu_8bit_0_opmux2_27_node_2 = aux_ic_input_level6_alu_8bit_0_opmux2_27_2;
    aux_level6_alu_8bit_0_opmux2_27_node_3 = aux_ic_input_level6_alu_8bit_0_opmux2_27_3;
    aux_level6_alu_8bit_0_opmux2_27_node_4 = aux_ic_input_level6_alu_8bit_0_opmux2_27_4;
    aux_level6_alu_8bit_0_opmux2_27_node_5 = aux_ic_input_level6_alu_8bit_0_opmux2_27_5;
    aux_level6_alu_8bit_0_opmux2_27_node_6 = aux_ic_input_level6_alu_8bit_0_opmux2_27_6;
    aux_level6_alu_8bit_0_opmux2_27_node_7 = aux_ic_input_level6_alu_8bit_0_opmux2_27_7;
    aux_level6_alu_8bit_0_opmux2_27_node_8 = aux_ic_input_level6_alu_8bit_0_opmux2_27_8;
    aux_level6_alu_8bit_0_opmux2_27_node_9 = aux_ic_input_level6_alu_8bit_0_opmux2_27_9;
    aux_level6_alu_8bit_0_opmux2_27_node_10 = aux_ic_input_level6_alu_8bit_0_opmux2_27_10;
    aux_level6_alu_8bit_0_opmux2_27_node_12 = aux_ic_input_level6_alu_8bit_0_opmux2_27_11;
    //Multiplexer
    if ((aux_level6_alu_8bit_0_opmux2_27_node_8 + (aux_level6_alu_8bit_0_opmux2_27_node_9 + (aux_level6_alu_8bit_0_opmux2_27_node_10 << 1) << 1)) == 0) {
        aux_level6_alu_8bit_0_opmux2_27_mux_11 = aux_level6_alu_8bit_0_opmux2_27_node_0;
    } else if ((aux_level6_alu_8bit_0_opmux2_27_node_8 + (aux_level6_alu_8bit_0_opmux2_27_node_9 + (aux_level6_alu_8bit_0_opmux2_27_node_10 << 1) << 1)) == 1) {
        aux_level6_alu_8bit_0_opmux2_27_mux_11 = aux_level6_alu_8bit_0_opmux2_27_node_1;
    } else if ((aux_level6_alu_8bit_0_opmux2_27_node_8 + (aux_level6_alu_8bit_0_opmux2_27_node_9 + (aux_level6_alu_8bit_0_opmux2_27_node_10 << 1) << 1)) == 2) {
        aux_level6_alu_8bit_0_opmux2_27_mux_11 = aux_level6_alu_8bit_0_opmux2_27_node_2;
    } else if ((aux_level6_alu_8bit_0_opmux2_27_node_8 + (aux_level6_alu_8bit_0_opmux2_27_node_9 + (aux_level6_alu_8bit_0_opmux2_27_node_10 << 1) << 1)) == 3) {
        aux_level6_alu_8bit_0_opmux2_27_mux_11 = aux_level6_alu_8bit_0_opmux2_27_node_3;
    } else if ((aux_level6_alu_8bit_0_opmux2_27_node_8 + (aux_level6_alu_8bit_0_opmux2_27_node_9 + (aux_level6_alu_8bit_0_opmux2_27_node_10 << 1) << 1)) == 4) {
        aux_level6_alu_8bit_0_opmux2_27_mux_11 = aux_level6_alu_8bit_0_opmux2_27_node_4;
    } else if ((aux_level6_alu_8bit_0_opmux2_27_node_8 + (aux_level6_alu_8bit_0_opmux2_27_node_9 + (aux_level6_alu_8bit_0_opmux2_27_node_10 << 1) << 1)) == 5) {
        aux_level6_alu_8bit_0_opmux2_27_mux_11 = aux_level6_alu_8bit_0_opmux2_27_node_5;
    } else if ((aux_level6_alu_8bit_0_opmux2_27_node_8 + (aux_level6_alu_8bit_0_opmux2_27_node_9 + (aux_level6_alu_8bit_0_opmux2_27_node_10 << 1) << 1)) == 6) {
        aux_level6_alu_8bit_0_opmux2_27_mux_11 = aux_level6_alu_8bit_0_opmux2_27_node_6;
    } else if ((aux_level6_alu_8bit_0_opmux2_27_node_8 + (aux_level6_alu_8bit_0_opmux2_27_node_9 + (aux_level6_alu_8bit_0_opmux2_27_node_10 << 1) << 1)) == 7) {
        aux_level6_alu_8bit_0_opmux2_27_mux_11 = aux_level6_alu_8bit_0_opmux2_27_node_7;
    } else {
        aux_level6_alu_8bit_0_opmux2_27_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_alu_8bit_0_opmux2_27_and_13 = aux_level6_alu_8bit_0_opmux2_27_mux_11 && aux_level6_alu_8bit_0_opmux2_27_node_12;
    aux_level6_alu_8bit_0_opmux2_27_node_14 = aux_level6_alu_8bit_0_opmux2_27_and_13;
    aux_level6_alu_8bit_0_opmux2_27_out = aux_level6_alu_8bit_0_opmux2_27_node_14;
    // End IC: OpMux2
    // IC: OpMux3
    aux_ic_input_level6_alu_8bit_0_opmux3_28_0 = aux_level6_alu_8bit_0_alu_low_23_resultadd3_3;
    aux_ic_input_level6_alu_8bit_0_opmux3_28_1 = aux_level6_alu_8bit_0_alu_low_23_resultsub3_7;
    aux_ic_input_level6_alu_8bit_0_opmux3_28_2 = aux_level6_alu_8bit_0_alu_low_23_resultand3_11;
    aux_ic_input_level6_alu_8bit_0_opmux3_28_3 = aux_level6_alu_8bit_0_alu_low_23_resultor3_15;
    aux_ic_input_level6_alu_8bit_0_opmux3_28_4 = aux_level6_alu_8bit_0_xor_52;
    aux_ic_input_level6_alu_8bit_0_opmux3_28_5 = aux_level6_alu_8bit_0_not_53;
    aux_ic_input_level6_alu_8bit_0_opmux3_28_6 = aux_level6_alu_8bit_0_node_2;
    aux_ic_input_level6_alu_8bit_0_opmux3_28_7 = aux_level6_alu_8bit_0_node_4;
    aux_ic_input_level6_alu_8bit_0_opmux3_28_8 = aux_level6_alu_8bit_0_node_16;
    aux_ic_input_level6_alu_8bit_0_opmux3_28_9 = aux_level6_alu_8bit_0_node_17;
    aux_ic_input_level6_alu_8bit_0_opmux3_28_10 = aux_level6_alu_8bit_0_node_18;
    aux_ic_input_level6_alu_8bit_0_opmux3_28_11 = HIGH;
    aux_level6_alu_8bit_0_opmux3_28_node_0 = aux_ic_input_level6_alu_8bit_0_opmux3_28_0;
    aux_level6_alu_8bit_0_opmux3_28_node_1 = aux_ic_input_level6_alu_8bit_0_opmux3_28_1;
    aux_level6_alu_8bit_0_opmux3_28_node_2 = aux_ic_input_level6_alu_8bit_0_opmux3_28_2;
    aux_level6_alu_8bit_0_opmux3_28_node_3 = aux_ic_input_level6_alu_8bit_0_opmux3_28_3;
    aux_level6_alu_8bit_0_opmux3_28_node_4 = aux_ic_input_level6_alu_8bit_0_opmux3_28_4;
    aux_level6_alu_8bit_0_opmux3_28_node_5 = aux_ic_input_level6_alu_8bit_0_opmux3_28_5;
    aux_level6_alu_8bit_0_opmux3_28_node_6 = aux_ic_input_level6_alu_8bit_0_opmux3_28_6;
    aux_level6_alu_8bit_0_opmux3_28_node_7 = aux_ic_input_level6_alu_8bit_0_opmux3_28_7;
    aux_level6_alu_8bit_0_opmux3_28_node_8 = aux_ic_input_level6_alu_8bit_0_opmux3_28_8;
    aux_level6_alu_8bit_0_opmux3_28_node_9 = aux_ic_input_level6_alu_8bit_0_opmux3_28_9;
    aux_level6_alu_8bit_0_opmux3_28_node_10 = aux_ic_input_level6_alu_8bit_0_opmux3_28_10;
    aux_level6_alu_8bit_0_opmux3_28_node_12 = aux_ic_input_level6_alu_8bit_0_opmux3_28_11;
    //Multiplexer
    if ((aux_level6_alu_8bit_0_opmux3_28_node_8 + (aux_level6_alu_8bit_0_opmux3_28_node_9 + (aux_level6_alu_8bit_0_opmux3_28_node_10 << 1) << 1)) == 0) {
        aux_level6_alu_8bit_0_opmux3_28_mux_11 = aux_level6_alu_8bit_0_opmux3_28_node_0;
    } else if ((aux_level6_alu_8bit_0_opmux3_28_node_8 + (aux_level6_alu_8bit_0_opmux3_28_node_9 + (aux_level6_alu_8bit_0_opmux3_28_node_10 << 1) << 1)) == 1) {
        aux_level6_alu_8bit_0_opmux3_28_mux_11 = aux_level6_alu_8bit_0_opmux3_28_node_1;
    } else if ((aux_level6_alu_8bit_0_opmux3_28_node_8 + (aux_level6_alu_8bit_0_opmux3_28_node_9 + (aux_level6_alu_8bit_0_opmux3_28_node_10 << 1) << 1)) == 2) {
        aux_level6_alu_8bit_0_opmux3_28_mux_11 = aux_level6_alu_8bit_0_opmux3_28_node_2;
    } else if ((aux_level6_alu_8bit_0_opmux3_28_node_8 + (aux_level6_alu_8bit_0_opmux3_28_node_9 + (aux_level6_alu_8bit_0_opmux3_28_node_10 << 1) << 1)) == 3) {
        aux_level6_alu_8bit_0_opmux3_28_mux_11 = aux_level6_alu_8bit_0_opmux3_28_node_3;
    } else if ((aux_level6_alu_8bit_0_opmux3_28_node_8 + (aux_level6_alu_8bit_0_opmux3_28_node_9 + (aux_level6_alu_8bit_0_opmux3_28_node_10 << 1) << 1)) == 4) {
        aux_level6_alu_8bit_0_opmux3_28_mux_11 = aux_level6_alu_8bit_0_opmux3_28_node_4;
    } else if ((aux_level6_alu_8bit_0_opmux3_28_node_8 + (aux_level6_alu_8bit_0_opmux3_28_node_9 + (aux_level6_alu_8bit_0_opmux3_28_node_10 << 1) << 1)) == 5) {
        aux_level6_alu_8bit_0_opmux3_28_mux_11 = aux_level6_alu_8bit_0_opmux3_28_node_5;
    } else if ((aux_level6_alu_8bit_0_opmux3_28_node_8 + (aux_level6_alu_8bit_0_opmux3_28_node_9 + (aux_level6_alu_8bit_0_opmux3_28_node_10 << 1) << 1)) == 6) {
        aux_level6_alu_8bit_0_opmux3_28_mux_11 = aux_level6_alu_8bit_0_opmux3_28_node_6;
    } else if ((aux_level6_alu_8bit_0_opmux3_28_node_8 + (aux_level6_alu_8bit_0_opmux3_28_node_9 + (aux_level6_alu_8bit_0_opmux3_28_node_10 << 1) << 1)) == 7) {
        aux_level6_alu_8bit_0_opmux3_28_mux_11 = aux_level6_alu_8bit_0_opmux3_28_node_7;
    } else {
        aux_level6_alu_8bit_0_opmux3_28_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_alu_8bit_0_opmux3_28_and_13 = aux_level6_alu_8bit_0_opmux3_28_mux_11 && aux_level6_alu_8bit_0_opmux3_28_node_12;
    aux_level6_alu_8bit_0_opmux3_28_node_14 = aux_level6_alu_8bit_0_opmux3_28_and_13;
    aux_level6_alu_8bit_0_opmux3_28_out = aux_level6_alu_8bit_0_opmux3_28_node_14;
    // End IC: OpMux3
    // IC: OpMux4
    aux_ic_input_level6_alu_8bit_0_opmux4_29_0 = aux_level6_alu_8bit_0_alu_high_24_resultadd0;
    aux_ic_input_level6_alu_8bit_0_opmux4_29_1 = aux_level6_alu_8bit_0_alu_high_24_resultsub0_4;
    aux_ic_input_level6_alu_8bit_0_opmux4_29_2 = aux_level6_alu_8bit_0_alu_high_24_resultand0_8;
    aux_ic_input_level6_alu_8bit_0_opmux4_29_3 = aux_level6_alu_8bit_0_alu_high_24_resultor0_12;
    aux_ic_input_level6_alu_8bit_0_opmux4_29_4 = aux_level6_alu_8bit_0_xor_54;
    aux_ic_input_level6_alu_8bit_0_opmux4_29_5 = aux_level6_alu_8bit_0_not_55;
    aux_ic_input_level6_alu_8bit_0_opmux4_29_6 = aux_level6_alu_8bit_0_node_3;
    aux_ic_input_level6_alu_8bit_0_opmux4_29_7 = aux_level6_alu_8bit_0_node_5;
    aux_ic_input_level6_alu_8bit_0_opmux4_29_8 = aux_level6_alu_8bit_0_node_16;
    aux_ic_input_level6_alu_8bit_0_opmux4_29_9 = aux_level6_alu_8bit_0_node_17;
    aux_ic_input_level6_alu_8bit_0_opmux4_29_10 = aux_level6_alu_8bit_0_node_18;
    aux_ic_input_level6_alu_8bit_0_opmux4_29_11 = HIGH;
    aux_level6_alu_8bit_0_opmux4_29_node_0 = aux_ic_input_level6_alu_8bit_0_opmux4_29_0;
    aux_level6_alu_8bit_0_opmux4_29_node_1 = aux_ic_input_level6_alu_8bit_0_opmux4_29_1;
    aux_level6_alu_8bit_0_opmux4_29_node_2 = aux_ic_input_level6_alu_8bit_0_opmux4_29_2;
    aux_level6_alu_8bit_0_opmux4_29_node_3 = aux_ic_input_level6_alu_8bit_0_opmux4_29_3;
    aux_level6_alu_8bit_0_opmux4_29_node_4 = aux_ic_input_level6_alu_8bit_0_opmux4_29_4;
    aux_level6_alu_8bit_0_opmux4_29_node_5 = aux_ic_input_level6_alu_8bit_0_opmux4_29_5;
    aux_level6_alu_8bit_0_opmux4_29_node_6 = aux_ic_input_level6_alu_8bit_0_opmux4_29_6;
    aux_level6_alu_8bit_0_opmux4_29_node_7 = aux_ic_input_level6_alu_8bit_0_opmux4_29_7;
    aux_level6_alu_8bit_0_opmux4_29_node_8 = aux_ic_input_level6_alu_8bit_0_opmux4_29_8;
    aux_level6_alu_8bit_0_opmux4_29_node_9 = aux_ic_input_level6_alu_8bit_0_opmux4_29_9;
    aux_level6_alu_8bit_0_opmux4_29_node_10 = aux_ic_input_level6_alu_8bit_0_opmux4_29_10;
    aux_level6_alu_8bit_0_opmux4_29_node_12 = aux_ic_input_level6_alu_8bit_0_opmux4_29_11;
    //Multiplexer
    if ((aux_level6_alu_8bit_0_opmux4_29_node_8 + (aux_level6_alu_8bit_0_opmux4_29_node_9 + (aux_level6_alu_8bit_0_opmux4_29_node_10 << 1) << 1)) == 0) {
        aux_level6_alu_8bit_0_opmux4_29_mux_11 = aux_level6_alu_8bit_0_opmux4_29_node_0;
    } else if ((aux_level6_alu_8bit_0_opmux4_29_node_8 + (aux_level6_alu_8bit_0_opmux4_29_node_9 + (aux_level6_alu_8bit_0_opmux4_29_node_10 << 1) << 1)) == 1) {
        aux_level6_alu_8bit_0_opmux4_29_mux_11 = aux_level6_alu_8bit_0_opmux4_29_node_1;
    } else if ((aux_level6_alu_8bit_0_opmux4_29_node_8 + (aux_level6_alu_8bit_0_opmux4_29_node_9 + (aux_level6_alu_8bit_0_opmux4_29_node_10 << 1) << 1)) == 2) {
        aux_level6_alu_8bit_0_opmux4_29_mux_11 = aux_level6_alu_8bit_0_opmux4_29_node_2;
    } else if ((aux_level6_alu_8bit_0_opmux4_29_node_8 + (aux_level6_alu_8bit_0_opmux4_29_node_9 + (aux_level6_alu_8bit_0_opmux4_29_node_10 << 1) << 1)) == 3) {
        aux_level6_alu_8bit_0_opmux4_29_mux_11 = aux_level6_alu_8bit_0_opmux4_29_node_3;
    } else if ((aux_level6_alu_8bit_0_opmux4_29_node_8 + (aux_level6_alu_8bit_0_opmux4_29_node_9 + (aux_level6_alu_8bit_0_opmux4_29_node_10 << 1) << 1)) == 4) {
        aux_level6_alu_8bit_0_opmux4_29_mux_11 = aux_level6_alu_8bit_0_opmux4_29_node_4;
    } else if ((aux_level6_alu_8bit_0_opmux4_29_node_8 + (aux_level6_alu_8bit_0_opmux4_29_node_9 + (aux_level6_alu_8bit_0_opmux4_29_node_10 << 1) << 1)) == 5) {
        aux_level6_alu_8bit_0_opmux4_29_mux_11 = aux_level6_alu_8bit_0_opmux4_29_node_5;
    } else if ((aux_level6_alu_8bit_0_opmux4_29_node_8 + (aux_level6_alu_8bit_0_opmux4_29_node_9 + (aux_level6_alu_8bit_0_opmux4_29_node_10 << 1) << 1)) == 6) {
        aux_level6_alu_8bit_0_opmux4_29_mux_11 = aux_level6_alu_8bit_0_opmux4_29_node_6;
    } else if ((aux_level6_alu_8bit_0_opmux4_29_node_8 + (aux_level6_alu_8bit_0_opmux4_29_node_9 + (aux_level6_alu_8bit_0_opmux4_29_node_10 << 1) << 1)) == 7) {
        aux_level6_alu_8bit_0_opmux4_29_mux_11 = aux_level6_alu_8bit_0_opmux4_29_node_7;
    } else {
        aux_level6_alu_8bit_0_opmux4_29_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_alu_8bit_0_opmux4_29_and_13 = aux_level6_alu_8bit_0_opmux4_29_mux_11 && aux_level6_alu_8bit_0_opmux4_29_node_12;
    aux_level6_alu_8bit_0_opmux4_29_node_14 = aux_level6_alu_8bit_0_opmux4_29_and_13;
    aux_level6_alu_8bit_0_opmux4_29_out = aux_level6_alu_8bit_0_opmux4_29_node_14;
    // End IC: OpMux4
    // IC: OpMux5
    aux_ic_input_level6_alu_8bit_0_opmux5_30_0 = aux_level6_alu_8bit_0_alu_high_24_resultadd1_1;
    aux_ic_input_level6_alu_8bit_0_opmux5_30_1 = aux_level6_alu_8bit_0_alu_high_24_resultsub1_5;
    aux_ic_input_level6_alu_8bit_0_opmux5_30_2 = aux_level6_alu_8bit_0_alu_high_24_resultand1_9;
    aux_ic_input_level6_alu_8bit_0_opmux5_30_3 = aux_level6_alu_8bit_0_alu_high_24_resultor1_13;
    aux_ic_input_level6_alu_8bit_0_opmux5_30_4 = aux_level6_alu_8bit_0_xor_56;
    aux_ic_input_level6_alu_8bit_0_opmux5_30_5 = aux_level6_alu_8bit_0_not_57;
    aux_ic_input_level6_alu_8bit_0_opmux5_30_6 = aux_level6_alu_8bit_0_node_4;
    aux_ic_input_level6_alu_8bit_0_opmux5_30_7 = aux_level6_alu_8bit_0_node_6;
    aux_ic_input_level6_alu_8bit_0_opmux5_30_8 = aux_level6_alu_8bit_0_node_16;
    aux_ic_input_level6_alu_8bit_0_opmux5_30_9 = aux_level6_alu_8bit_0_node_17;
    aux_ic_input_level6_alu_8bit_0_opmux5_30_10 = aux_level6_alu_8bit_0_node_18;
    aux_ic_input_level6_alu_8bit_0_opmux5_30_11 = HIGH;
    aux_level6_alu_8bit_0_opmux5_30_node_0 = aux_ic_input_level6_alu_8bit_0_opmux5_30_0;
    aux_level6_alu_8bit_0_opmux5_30_node_1 = aux_ic_input_level6_alu_8bit_0_opmux5_30_1;
    aux_level6_alu_8bit_0_opmux5_30_node_2 = aux_ic_input_level6_alu_8bit_0_opmux5_30_2;
    aux_level6_alu_8bit_0_opmux5_30_node_3 = aux_ic_input_level6_alu_8bit_0_opmux5_30_3;
    aux_level6_alu_8bit_0_opmux5_30_node_4 = aux_ic_input_level6_alu_8bit_0_opmux5_30_4;
    aux_level6_alu_8bit_0_opmux5_30_node_5 = aux_ic_input_level6_alu_8bit_0_opmux5_30_5;
    aux_level6_alu_8bit_0_opmux5_30_node_6 = aux_ic_input_level6_alu_8bit_0_opmux5_30_6;
    aux_level6_alu_8bit_0_opmux5_30_node_7 = aux_ic_input_level6_alu_8bit_0_opmux5_30_7;
    aux_level6_alu_8bit_0_opmux5_30_node_8 = aux_ic_input_level6_alu_8bit_0_opmux5_30_8;
    aux_level6_alu_8bit_0_opmux5_30_node_9 = aux_ic_input_level6_alu_8bit_0_opmux5_30_9;
    aux_level6_alu_8bit_0_opmux5_30_node_10 = aux_ic_input_level6_alu_8bit_0_opmux5_30_10;
    aux_level6_alu_8bit_0_opmux5_30_node_12 = aux_ic_input_level6_alu_8bit_0_opmux5_30_11;
    //Multiplexer
    if ((aux_level6_alu_8bit_0_opmux5_30_node_8 + (aux_level6_alu_8bit_0_opmux5_30_node_9 + (aux_level6_alu_8bit_0_opmux5_30_node_10 << 1) << 1)) == 0) {
        aux_level6_alu_8bit_0_opmux5_30_mux_11 = aux_level6_alu_8bit_0_opmux5_30_node_0;
    } else if ((aux_level6_alu_8bit_0_opmux5_30_node_8 + (aux_level6_alu_8bit_0_opmux5_30_node_9 + (aux_level6_alu_8bit_0_opmux5_30_node_10 << 1) << 1)) == 1) {
        aux_level6_alu_8bit_0_opmux5_30_mux_11 = aux_level6_alu_8bit_0_opmux5_30_node_1;
    } else if ((aux_level6_alu_8bit_0_opmux5_30_node_8 + (aux_level6_alu_8bit_0_opmux5_30_node_9 + (aux_level6_alu_8bit_0_opmux5_30_node_10 << 1) << 1)) == 2) {
        aux_level6_alu_8bit_0_opmux5_30_mux_11 = aux_level6_alu_8bit_0_opmux5_30_node_2;
    } else if ((aux_level6_alu_8bit_0_opmux5_30_node_8 + (aux_level6_alu_8bit_0_opmux5_30_node_9 + (aux_level6_alu_8bit_0_opmux5_30_node_10 << 1) << 1)) == 3) {
        aux_level6_alu_8bit_0_opmux5_30_mux_11 = aux_level6_alu_8bit_0_opmux5_30_node_3;
    } else if ((aux_level6_alu_8bit_0_opmux5_30_node_8 + (aux_level6_alu_8bit_0_opmux5_30_node_9 + (aux_level6_alu_8bit_0_opmux5_30_node_10 << 1) << 1)) == 4) {
        aux_level6_alu_8bit_0_opmux5_30_mux_11 = aux_level6_alu_8bit_0_opmux5_30_node_4;
    } else if ((aux_level6_alu_8bit_0_opmux5_30_node_8 + (aux_level6_alu_8bit_0_opmux5_30_node_9 + (aux_level6_alu_8bit_0_opmux5_30_node_10 << 1) << 1)) == 5) {
        aux_level6_alu_8bit_0_opmux5_30_mux_11 = aux_level6_alu_8bit_0_opmux5_30_node_5;
    } else if ((aux_level6_alu_8bit_0_opmux5_30_node_8 + (aux_level6_alu_8bit_0_opmux5_30_node_9 + (aux_level6_alu_8bit_0_opmux5_30_node_10 << 1) << 1)) == 6) {
        aux_level6_alu_8bit_0_opmux5_30_mux_11 = aux_level6_alu_8bit_0_opmux5_30_node_6;
    } else if ((aux_level6_alu_8bit_0_opmux5_30_node_8 + (aux_level6_alu_8bit_0_opmux5_30_node_9 + (aux_level6_alu_8bit_0_opmux5_30_node_10 << 1) << 1)) == 7) {
        aux_level6_alu_8bit_0_opmux5_30_mux_11 = aux_level6_alu_8bit_0_opmux5_30_node_7;
    } else {
        aux_level6_alu_8bit_0_opmux5_30_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_alu_8bit_0_opmux5_30_and_13 = aux_level6_alu_8bit_0_opmux5_30_mux_11 && aux_level6_alu_8bit_0_opmux5_30_node_12;
    aux_level6_alu_8bit_0_opmux5_30_node_14 = aux_level6_alu_8bit_0_opmux5_30_and_13;
    aux_level6_alu_8bit_0_opmux5_30_out = aux_level6_alu_8bit_0_opmux5_30_node_14;
    // End IC: OpMux5
    // IC: OpMux6
    aux_ic_input_level6_alu_8bit_0_opmux6_31_0 = aux_level6_alu_8bit_0_alu_high_24_resultadd2_2;
    aux_ic_input_level6_alu_8bit_0_opmux6_31_1 = aux_level6_alu_8bit_0_alu_high_24_resultsub2_6;
    aux_ic_input_level6_alu_8bit_0_opmux6_31_2 = aux_level6_alu_8bit_0_alu_high_24_resultand2_10;
    aux_ic_input_level6_alu_8bit_0_opmux6_31_3 = aux_level6_alu_8bit_0_alu_high_24_resultor2_14;
    aux_ic_input_level6_alu_8bit_0_opmux6_31_4 = aux_level6_alu_8bit_0_xor_58;
    aux_ic_input_level6_alu_8bit_0_opmux6_31_5 = aux_level6_alu_8bit_0_not_59;
    aux_ic_input_level6_alu_8bit_0_opmux6_31_6 = aux_level6_alu_8bit_0_node_5;
    aux_ic_input_level6_alu_8bit_0_opmux6_31_7 = aux_level6_alu_8bit_0_node_7;
    aux_ic_input_level6_alu_8bit_0_opmux6_31_8 = aux_level6_alu_8bit_0_node_16;
    aux_ic_input_level6_alu_8bit_0_opmux6_31_9 = aux_level6_alu_8bit_0_node_17;
    aux_ic_input_level6_alu_8bit_0_opmux6_31_10 = aux_level6_alu_8bit_0_node_18;
    aux_ic_input_level6_alu_8bit_0_opmux6_31_11 = HIGH;
    aux_level6_alu_8bit_0_opmux6_31_node_0 = aux_ic_input_level6_alu_8bit_0_opmux6_31_0;
    aux_level6_alu_8bit_0_opmux6_31_node_1 = aux_ic_input_level6_alu_8bit_0_opmux6_31_1;
    aux_level6_alu_8bit_0_opmux6_31_node_2 = aux_ic_input_level6_alu_8bit_0_opmux6_31_2;
    aux_level6_alu_8bit_0_opmux6_31_node_3 = aux_ic_input_level6_alu_8bit_0_opmux6_31_3;
    aux_level6_alu_8bit_0_opmux6_31_node_4 = aux_ic_input_level6_alu_8bit_0_opmux6_31_4;
    aux_level6_alu_8bit_0_opmux6_31_node_5 = aux_ic_input_level6_alu_8bit_0_opmux6_31_5;
    aux_level6_alu_8bit_0_opmux6_31_node_6 = aux_ic_input_level6_alu_8bit_0_opmux6_31_6;
    aux_level6_alu_8bit_0_opmux6_31_node_7 = aux_ic_input_level6_alu_8bit_0_opmux6_31_7;
    aux_level6_alu_8bit_0_opmux6_31_node_8 = aux_ic_input_level6_alu_8bit_0_opmux6_31_8;
    aux_level6_alu_8bit_0_opmux6_31_node_9 = aux_ic_input_level6_alu_8bit_0_opmux6_31_9;
    aux_level6_alu_8bit_0_opmux6_31_node_10 = aux_ic_input_level6_alu_8bit_0_opmux6_31_10;
    aux_level6_alu_8bit_0_opmux6_31_node_12 = aux_ic_input_level6_alu_8bit_0_opmux6_31_11;
    //Multiplexer
    if ((aux_level6_alu_8bit_0_opmux6_31_node_8 + (aux_level6_alu_8bit_0_opmux6_31_node_9 + (aux_level6_alu_8bit_0_opmux6_31_node_10 << 1) << 1)) == 0) {
        aux_level6_alu_8bit_0_opmux6_31_mux_11 = aux_level6_alu_8bit_0_opmux6_31_node_0;
    } else if ((aux_level6_alu_8bit_0_opmux6_31_node_8 + (aux_level6_alu_8bit_0_opmux6_31_node_9 + (aux_level6_alu_8bit_0_opmux6_31_node_10 << 1) << 1)) == 1) {
        aux_level6_alu_8bit_0_opmux6_31_mux_11 = aux_level6_alu_8bit_0_opmux6_31_node_1;
    } else if ((aux_level6_alu_8bit_0_opmux6_31_node_8 + (aux_level6_alu_8bit_0_opmux6_31_node_9 + (aux_level6_alu_8bit_0_opmux6_31_node_10 << 1) << 1)) == 2) {
        aux_level6_alu_8bit_0_opmux6_31_mux_11 = aux_level6_alu_8bit_0_opmux6_31_node_2;
    } else if ((aux_level6_alu_8bit_0_opmux6_31_node_8 + (aux_level6_alu_8bit_0_opmux6_31_node_9 + (aux_level6_alu_8bit_0_opmux6_31_node_10 << 1) << 1)) == 3) {
        aux_level6_alu_8bit_0_opmux6_31_mux_11 = aux_level6_alu_8bit_0_opmux6_31_node_3;
    } else if ((aux_level6_alu_8bit_0_opmux6_31_node_8 + (aux_level6_alu_8bit_0_opmux6_31_node_9 + (aux_level6_alu_8bit_0_opmux6_31_node_10 << 1) << 1)) == 4) {
        aux_level6_alu_8bit_0_opmux6_31_mux_11 = aux_level6_alu_8bit_0_opmux6_31_node_4;
    } else if ((aux_level6_alu_8bit_0_opmux6_31_node_8 + (aux_level6_alu_8bit_0_opmux6_31_node_9 + (aux_level6_alu_8bit_0_opmux6_31_node_10 << 1) << 1)) == 5) {
        aux_level6_alu_8bit_0_opmux6_31_mux_11 = aux_level6_alu_8bit_0_opmux6_31_node_5;
    } else if ((aux_level6_alu_8bit_0_opmux6_31_node_8 + (aux_level6_alu_8bit_0_opmux6_31_node_9 + (aux_level6_alu_8bit_0_opmux6_31_node_10 << 1) << 1)) == 6) {
        aux_level6_alu_8bit_0_opmux6_31_mux_11 = aux_level6_alu_8bit_0_opmux6_31_node_6;
    } else if ((aux_level6_alu_8bit_0_opmux6_31_node_8 + (aux_level6_alu_8bit_0_opmux6_31_node_9 + (aux_level6_alu_8bit_0_opmux6_31_node_10 << 1) << 1)) == 7) {
        aux_level6_alu_8bit_0_opmux6_31_mux_11 = aux_level6_alu_8bit_0_opmux6_31_node_7;
    } else {
        aux_level6_alu_8bit_0_opmux6_31_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_alu_8bit_0_opmux6_31_and_13 = aux_level6_alu_8bit_0_opmux6_31_mux_11 && aux_level6_alu_8bit_0_opmux6_31_node_12;
    aux_level6_alu_8bit_0_opmux6_31_node_14 = aux_level6_alu_8bit_0_opmux6_31_and_13;
    aux_level6_alu_8bit_0_opmux6_31_out = aux_level6_alu_8bit_0_opmux6_31_node_14;
    // End IC: OpMux6
    // IC: OpMux7
    aux_ic_input_level6_alu_8bit_0_opmux7_32_0 = aux_level6_alu_8bit_0_alu_high_24_resultadd3_3;
    aux_ic_input_level6_alu_8bit_0_opmux7_32_1 = aux_level6_alu_8bit_0_alu_high_24_resultsub3_7;
    aux_ic_input_level6_alu_8bit_0_opmux7_32_2 = aux_level6_alu_8bit_0_alu_high_24_resultand3_11;
    aux_ic_input_level6_alu_8bit_0_opmux7_32_3 = aux_level6_alu_8bit_0_alu_high_24_resultor3_15;
    aux_ic_input_level6_alu_8bit_0_opmux7_32_4 = aux_level6_alu_8bit_0_xor_60;
    aux_ic_input_level6_alu_8bit_0_opmux7_32_5 = aux_level6_alu_8bit_0_not_61;
    aux_ic_input_level6_alu_8bit_0_opmux7_32_6 = aux_level6_alu_8bit_0_node_6;
    aux_ic_input_level6_alu_8bit_0_opmux7_32_7 = aux_level6_alu_8bit_0_node_21;
    aux_ic_input_level6_alu_8bit_0_opmux7_32_8 = aux_level6_alu_8bit_0_node_16;
    aux_ic_input_level6_alu_8bit_0_opmux7_32_9 = aux_level6_alu_8bit_0_node_17;
    aux_ic_input_level6_alu_8bit_0_opmux7_32_10 = aux_level6_alu_8bit_0_node_18;
    aux_ic_input_level6_alu_8bit_0_opmux7_32_11 = HIGH;
    aux_level6_alu_8bit_0_opmux7_32_node_0 = aux_ic_input_level6_alu_8bit_0_opmux7_32_0;
    aux_level6_alu_8bit_0_opmux7_32_node_1 = aux_ic_input_level6_alu_8bit_0_opmux7_32_1;
    aux_level6_alu_8bit_0_opmux7_32_node_2 = aux_ic_input_level6_alu_8bit_0_opmux7_32_2;
    aux_level6_alu_8bit_0_opmux7_32_node_3 = aux_ic_input_level6_alu_8bit_0_opmux7_32_3;
    aux_level6_alu_8bit_0_opmux7_32_node_4 = aux_ic_input_level6_alu_8bit_0_opmux7_32_4;
    aux_level6_alu_8bit_0_opmux7_32_node_5 = aux_ic_input_level6_alu_8bit_0_opmux7_32_5;
    aux_level6_alu_8bit_0_opmux7_32_node_6 = aux_ic_input_level6_alu_8bit_0_opmux7_32_6;
    aux_level6_alu_8bit_0_opmux7_32_node_7 = aux_ic_input_level6_alu_8bit_0_opmux7_32_7;
    aux_level6_alu_8bit_0_opmux7_32_node_8 = aux_ic_input_level6_alu_8bit_0_opmux7_32_8;
    aux_level6_alu_8bit_0_opmux7_32_node_9 = aux_ic_input_level6_alu_8bit_0_opmux7_32_9;
    aux_level6_alu_8bit_0_opmux7_32_node_10 = aux_ic_input_level6_alu_8bit_0_opmux7_32_10;
    aux_level6_alu_8bit_0_opmux7_32_node_12 = aux_ic_input_level6_alu_8bit_0_opmux7_32_11;
    //Multiplexer
    if ((aux_level6_alu_8bit_0_opmux7_32_node_8 + (aux_level6_alu_8bit_0_opmux7_32_node_9 + (aux_level6_alu_8bit_0_opmux7_32_node_10 << 1) << 1)) == 0) {
        aux_level6_alu_8bit_0_opmux7_32_mux_11 = aux_level6_alu_8bit_0_opmux7_32_node_0;
    } else if ((aux_level6_alu_8bit_0_opmux7_32_node_8 + (aux_level6_alu_8bit_0_opmux7_32_node_9 + (aux_level6_alu_8bit_0_opmux7_32_node_10 << 1) << 1)) == 1) {
        aux_level6_alu_8bit_0_opmux7_32_mux_11 = aux_level6_alu_8bit_0_opmux7_32_node_1;
    } else if ((aux_level6_alu_8bit_0_opmux7_32_node_8 + (aux_level6_alu_8bit_0_opmux7_32_node_9 + (aux_level6_alu_8bit_0_opmux7_32_node_10 << 1) << 1)) == 2) {
        aux_level6_alu_8bit_0_opmux7_32_mux_11 = aux_level6_alu_8bit_0_opmux7_32_node_2;
    } else if ((aux_level6_alu_8bit_0_opmux7_32_node_8 + (aux_level6_alu_8bit_0_opmux7_32_node_9 + (aux_level6_alu_8bit_0_opmux7_32_node_10 << 1) << 1)) == 3) {
        aux_level6_alu_8bit_0_opmux7_32_mux_11 = aux_level6_alu_8bit_0_opmux7_32_node_3;
    } else if ((aux_level6_alu_8bit_0_opmux7_32_node_8 + (aux_level6_alu_8bit_0_opmux7_32_node_9 + (aux_level6_alu_8bit_0_opmux7_32_node_10 << 1) << 1)) == 4) {
        aux_level6_alu_8bit_0_opmux7_32_mux_11 = aux_level6_alu_8bit_0_opmux7_32_node_4;
    } else if ((aux_level6_alu_8bit_0_opmux7_32_node_8 + (aux_level6_alu_8bit_0_opmux7_32_node_9 + (aux_level6_alu_8bit_0_opmux7_32_node_10 << 1) << 1)) == 5) {
        aux_level6_alu_8bit_0_opmux7_32_mux_11 = aux_level6_alu_8bit_0_opmux7_32_node_5;
    } else if ((aux_level6_alu_8bit_0_opmux7_32_node_8 + (aux_level6_alu_8bit_0_opmux7_32_node_9 + (aux_level6_alu_8bit_0_opmux7_32_node_10 << 1) << 1)) == 6) {
        aux_level6_alu_8bit_0_opmux7_32_mux_11 = aux_level6_alu_8bit_0_opmux7_32_node_6;
    } else if ((aux_level6_alu_8bit_0_opmux7_32_node_8 + (aux_level6_alu_8bit_0_opmux7_32_node_9 + (aux_level6_alu_8bit_0_opmux7_32_node_10 << 1) << 1)) == 7) {
        aux_level6_alu_8bit_0_opmux7_32_mux_11 = aux_level6_alu_8bit_0_opmux7_32_node_7;
    } else {
        aux_level6_alu_8bit_0_opmux7_32_mux_11 = LOW;
    }
    //End of Multiplexer
    aux_level6_alu_8bit_0_opmux7_32_and_13 = aux_level6_alu_8bit_0_opmux7_32_mux_11 && aux_level6_alu_8bit_0_opmux7_32_node_12;
    aux_level6_alu_8bit_0_opmux7_32_node_14 = aux_level6_alu_8bit_0_opmux7_32_and_13;
    aux_level6_alu_8bit_0_opmux7_32_out = aux_level6_alu_8bit_0_opmux7_32_node_14;
    // End IC: OpMux7
    aux_level6_alu_8bit_0_nor_45 = !(aux_level6_alu_8bit_0_opmux0_25_out || aux_level6_alu_8bit_0_opmux1_26_out || aux_level6_alu_8bit_0_opmux2_27_out || aux_level6_alu_8bit_0_opmux3_28_out || aux_level6_alu_8bit_0_opmux4_29_out || aux_level6_alu_8bit_0_opmux5_30_out || aux_level6_alu_8bit_0_opmux6_31_out || aux_level6_alu_8bit_0_opmux7_32_out);
    aux_level6_alu_8bit_0_node_33 = aux_level6_alu_8bit_0_opmux0_25_out;
    aux_level6_alu_8bit_0_node_34 = aux_level6_alu_8bit_0_opmux1_26_out;
    aux_level6_alu_8bit_0_node_35 = aux_level6_alu_8bit_0_opmux2_27_out;
    aux_level6_alu_8bit_0_node_36 = aux_level6_alu_8bit_0_opmux3_28_out;
    aux_level6_alu_8bit_0_node_37 = aux_level6_alu_8bit_0_opmux4_29_out;
    aux_level6_alu_8bit_0_node_38 = aux_level6_alu_8bit_0_opmux5_30_out;
    aux_level6_alu_8bit_0_node_39 = aux_level6_alu_8bit_0_opmux6_31_out;
    aux_level6_alu_8bit_0_node_40 = aux_level6_alu_8bit_0_opmux7_32_out;
    aux_level6_alu_8bit_0_node_41 = aux_level6_alu_8bit_0_nor_45;
    aux_level6_alu_8bit_0_node_42 = aux_level6_alu_8bit_0_opmux7_32_out;
    aux_level6_alu_8bit_0_node_43 = aux_level6_alu_8bit_0_alu_high_24_carryout_16;
    aux_level6_alu_8bit_0_node_44 = aux_level6_alu_8bit_0_alu_high_24_subcarryout_17;
    aux_level6_alu_8bit_0_result0 = aux_level6_alu_8bit_0_node_33;
    aux_level6_alu_8bit_0_result1_1 = aux_level6_alu_8bit_0_node_34;
    aux_level6_alu_8bit_0_result2_2 = aux_level6_alu_8bit_0_node_35;
    aux_level6_alu_8bit_0_result3_3 = aux_level6_alu_8bit_0_node_36;
    aux_level6_alu_8bit_0_result4_4 = aux_level6_alu_8bit_0_node_37;
    aux_level6_alu_8bit_0_result5_5 = aux_level6_alu_8bit_0_node_38;
    aux_level6_alu_8bit_0_result6_6 = aux_level6_alu_8bit_0_node_39;
    aux_level6_alu_8bit_0_result7_7 = aux_level6_alu_8bit_0_node_40;
    aux_level6_alu_8bit_0_zero_8 = aux_level6_alu_8bit_0_node_41;
    aux_level6_alu_8bit_0_sign_9 = aux_level6_alu_8bit_0_node_42;
    aux_level6_alu_8bit_0_carryout_10 = aux_level6_alu_8bit_0_node_43;
    aux_level6_alu_8bit_0_subcarryout_11 = aux_level6_alu_8bit_0_node_44;
    // End IC: LEVEL6_ALU_8BIT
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
    input_switch15_val = digitalRead(input_switch15);
    input_switch16_val = digitalRead(input_switch16);
    input_switch17_val = digitalRead(input_switch17);
    input_switch18_val = digitalRead(input_switch18);
    input_switch19_val = digitalRead(input_switch19);
    input_switch20_val = digitalRead(input_switch20);
    input_switch21_val = digitalRead(input_switch21);
    input_switch22_val = digitalRead(input_switch22);
    input_switch23_val = digitalRead(input_switch23);

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level6_alu_8bit_0_result0);
    digitalWrite(led2_1, aux_level6_alu_8bit_0_result1_1);
    digitalWrite(led3_1, aux_level6_alu_8bit_0_result2_2);
    digitalWrite(led4_1, aux_level6_alu_8bit_0_result3_3);
    digitalWrite(led5_1, aux_level6_alu_8bit_0_result4_4);
    digitalWrite(led6_1, aux_level6_alu_8bit_0_result5_5);
    digitalWrite(led7_1, aux_level6_alu_8bit_0_result6_6);
    digitalWrite(led8_1, aux_level6_alu_8bit_0_result7_7);
    digitalWrite(led9_1, aux_level6_alu_8bit_0_zero_8);
    digitalWrite(led10_1, aux_level6_alu_8bit_0_sign_9);
    digitalWrite(led11_1, aux_level6_alu_8bit_0_carryout_10);
    digitalWrite(led12_1, aux_level6_alu_8bit_0_subcarryout_11);
}
