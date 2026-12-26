// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino Mega 2560
// Pin Usage: 28/68 pins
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

/* ========= Outputs ========== */
const int led1_1 = A10;
const int led2_1 = A11;
const int led3_1 = A12;
const int led4_1 = A13;
const int led5_1 = A14;
const int led6_1 = A15;
const int led7_1 = 2;
const int led8_1 = 3;
const int led9_1 = 4;
const int led10_1 = 5;
const int led11_1 = 6;
const int led12_1 = 7;
const int led13_1 = 8;
const int led14_1 = 9;
const int led15_1 = 10;
const int led16_1 = 11;
const int led17_1 = 12;
const int led18_1 = 13;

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
// IC: LEVEL4_RIPPLE_ALU_4BIT
bool aux_level4_ripple_alu_4bit_0_resultadd0 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultadd1_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultadd2_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultadd3_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultsub0_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultsub1_5 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultsub2_6 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultsub3_7 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultand0_8 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultand1_9 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultand2_10 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultand3_11 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultor0_12 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultor1_13 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultor2_14 = LOW;
bool aux_level4_ripple_alu_4bit_0_resultor3_15 = LOW;
bool aux_level4_ripple_alu_4bit_0_carryout_16 = LOW;
bool aux_level4_ripple_alu_4bit_0_subcarryout_17 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_0 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_5 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_6 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_7 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_8 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_9 = LOW;
// IC: Adder
bool aux_level4_ripple_alu_4bit_0_adder_10_sum0 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_sum1_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_sum2_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_sum3_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_carryout_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_0 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_5 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_6 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_7 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_8 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_9 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_10 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_11 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_12 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_node_13 = LOW;
// IC: FA0
bool aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_sum = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_carryout_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_0 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_xor_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_and_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_xor_5 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_and_6 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_or_7 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_8 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_9 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa0_14_0 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa0_14_1 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa0_14_2 = LOW;
// End IC: FA0
// IC: FA1
bool aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_sum = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_carryout_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_0 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_xor_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_and_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_xor_5 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_and_6 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_or_7 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_8 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_9 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa1_15_0 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa1_15_1 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa1_15_2 = LOW;
// End IC: FA1
// IC: FA2
bool aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_sum = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_carryout_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_0 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_xor_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_and_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_xor_5 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_and_6 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_or_7 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_8 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_9 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa2_16_0 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa2_16_1 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa2_16_2 = LOW;
// End IC: FA2
// IC: FA3
bool aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_sum = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_carryout_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_0 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_xor_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_and_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_xor_5 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_and_6 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_or_7 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_8 = LOW;
bool aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_9 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa3_17_0 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa3_17_1 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa3_17_2 = LOW;
// End IC: FA3
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_0 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_1 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_2 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_3 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_4 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_5 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_6 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_7 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_adder_10_8 = LOW;
// End IC: Adder
// IC: Subtractor
bool aux_level4_ripple_alu_4bit_0_subtractor_11_sum0 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_sum1_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_sum2_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_sum3_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_carryout_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_0 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_5 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_6 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_7 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_8 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_9 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_10 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_11 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_12 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_node_13 = LOW;
// IC: FA0
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_sum = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_carryout_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_0 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_xor_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_and_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_xor_5 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_and_6 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_or_7 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_8 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_9 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_0 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_1 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_2 = LOW;
// End IC: FA0
// IC: FA1
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_sum = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_carryout_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_0 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_xor_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_and_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_xor_5 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_and_6 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_or_7 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_8 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_9 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_0 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_1 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_2 = LOW;
// End IC: FA1
// IC: FA2
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_sum = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_carryout_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_0 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_xor_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_and_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_xor_5 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_and_6 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_or_7 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_8 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_9 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_0 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_1 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_2 = LOW;
// End IC: FA2
// IC: FA3
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_sum = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_carryout_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_0 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_1 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_2 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_xor_3 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_and_4 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_xor_5 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_and_6 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_or_7 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_8 = LOW;
bool aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_9 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_0 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_1 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_2 = LOW;
// End IC: FA3
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_0 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_1 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_2 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_3 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_4 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_5 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_6 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_7 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_8 = LOW;
// End IC: Subtractor
bool aux_level4_ripple_alu_4bit_0_node_12 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_13 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_14 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_15 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_16 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_17 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_18 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_19 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_20 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_21 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_22 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_23 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_24 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_25 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_26 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_27 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_28 = LOW;
bool aux_level4_ripple_alu_4bit_0_node_29 = LOW;
bool aux_level4_ripple_alu_4bit_0_not_30 = LOW;
bool aux_level4_ripple_alu_4bit_0_and_31 = LOW;
bool aux_level4_ripple_alu_4bit_0_or_32 = LOW;
bool aux_level4_ripple_alu_4bit_0_not_33 = LOW;
bool aux_level4_ripple_alu_4bit_0_and_34 = LOW;
bool aux_level4_ripple_alu_4bit_0_or_35 = LOW;
bool aux_level4_ripple_alu_4bit_0_not_36 = LOW;
bool aux_level4_ripple_alu_4bit_0_and_37 = LOW;
bool aux_level4_ripple_alu_4bit_0_or_38 = LOW;
bool aux_level4_ripple_alu_4bit_0_not_39 = LOW;
bool aux_level4_ripple_alu_4bit_0_and_40 = LOW;
bool aux_level4_ripple_alu_4bit_0_or_41 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_0 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_1 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_2 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_3 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_4 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_5 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_6 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_7 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_8 = LOW;
bool aux_ic_input_level4_ripple_alu_4bit_0_9 = LOW;
// End IC: LEVEL4_RIPPLE_ALU_4BIT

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
    pinMode(led13_1, OUTPUT);
    pinMode(led14_1, OUTPUT);
    pinMode(led15_1, OUTPUT);
    pinMode(led16_1, OUTPUT);
    pinMode(led17_1, OUTPUT);
    pinMode(led18_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL4_RIPPLE_ALU_4BIT
    aux_ic_input_level4_ripple_alu_4bit_0_0 = input_switch1_val;
    aux_ic_input_level4_ripple_alu_4bit_0_1 = input_switch2_val;
    aux_ic_input_level4_ripple_alu_4bit_0_2 = input_switch3_val;
    aux_ic_input_level4_ripple_alu_4bit_0_3 = input_switch4_val;
    aux_ic_input_level4_ripple_alu_4bit_0_4 = input_switch5_val;
    aux_ic_input_level4_ripple_alu_4bit_0_5 = input_switch6_val;
    aux_ic_input_level4_ripple_alu_4bit_0_6 = input_switch7_val;
    aux_ic_input_level4_ripple_alu_4bit_0_7 = input_switch8_val;
    aux_ic_input_level4_ripple_alu_4bit_0_8 = input_switch9_val;
    aux_ic_input_level4_ripple_alu_4bit_0_9 = input_switch10_val;
    aux_level4_ripple_alu_4bit_0_node_4 = aux_ic_input_level4_ripple_alu_4bit_0_4;
    aux_level4_ripple_alu_4bit_0_node_5 = aux_ic_input_level4_ripple_alu_4bit_0_5;
    aux_level4_ripple_alu_4bit_0_node_6 = aux_ic_input_level4_ripple_alu_4bit_0_6;
    aux_level4_ripple_alu_4bit_0_node_7 = aux_ic_input_level4_ripple_alu_4bit_0_7;
    aux_level4_ripple_alu_4bit_0_node_0 = aux_ic_input_level4_ripple_alu_4bit_0_0;
    aux_level4_ripple_alu_4bit_0_node_1 = aux_ic_input_level4_ripple_alu_4bit_0_1;
    aux_level4_ripple_alu_4bit_0_node_2 = aux_ic_input_level4_ripple_alu_4bit_0_2;
    aux_level4_ripple_alu_4bit_0_node_3 = aux_ic_input_level4_ripple_alu_4bit_0_3;
    aux_level4_ripple_alu_4bit_0_node_8 = aux_ic_input_level4_ripple_alu_4bit_0_8;
    aux_level4_ripple_alu_4bit_0_node_9 = aux_ic_input_level4_ripple_alu_4bit_0_9;
    aux_level4_ripple_alu_4bit_0_not_30 = !aux_level4_ripple_alu_4bit_0_node_4;
    aux_level4_ripple_alu_4bit_0_not_33 = !aux_level4_ripple_alu_4bit_0_node_5;
    aux_level4_ripple_alu_4bit_0_not_36 = !aux_level4_ripple_alu_4bit_0_node_6;
    aux_level4_ripple_alu_4bit_0_not_39 = !aux_level4_ripple_alu_4bit_0_node_7;
    // IC: Adder
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_0 = aux_level4_ripple_alu_4bit_0_node_0;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_1 = aux_level4_ripple_alu_4bit_0_node_1;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_2 = aux_level4_ripple_alu_4bit_0_node_2;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_3 = aux_level4_ripple_alu_4bit_0_node_3;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_4 = aux_level4_ripple_alu_4bit_0_node_4;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_5 = aux_level4_ripple_alu_4bit_0_node_5;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_6 = aux_level4_ripple_alu_4bit_0_node_6;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_7 = aux_level4_ripple_alu_4bit_0_node_7;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_8 = aux_level4_ripple_alu_4bit_0_node_8;
    aux_level4_ripple_alu_4bit_0_adder_10_node_0 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_0;
    aux_level4_ripple_alu_4bit_0_adder_10_node_4 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_4;
    aux_level4_ripple_alu_4bit_0_adder_10_node_8 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_8;
    aux_level4_ripple_alu_4bit_0_adder_10_node_1 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_1;
    aux_level4_ripple_alu_4bit_0_adder_10_node_5 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_5;
    aux_level4_ripple_alu_4bit_0_adder_10_node_2 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_2;
    aux_level4_ripple_alu_4bit_0_adder_10_node_6 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_6;
    aux_level4_ripple_alu_4bit_0_adder_10_node_3 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_3;
    aux_level4_ripple_alu_4bit_0_adder_10_node_7 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_7;
    // IC: FA0
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa0_14_0 = aux_level4_ripple_alu_4bit_0_adder_10_node_0;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa0_14_1 = aux_level4_ripple_alu_4bit_0_adder_10_node_4;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa0_14_2 = aux_level4_ripple_alu_4bit_0_adder_10_node_8;
    aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_0 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa0_14_0;
    aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_1 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa0_14_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_2 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa0_14_2;
    aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_xor_3 = aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_0 ^ aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_and_4 = aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_0 && aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_and_6 = aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_xor_3 && aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_2;
    aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_xor_5 = aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_xor_3 ^ aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_2;
    aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_or_7 = aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_and_4 || aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_and_6;
    aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_8 = aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_xor_5;
    aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_9 = aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_or_7;
    aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_sum = aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_8;
    aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_carryout_1 = aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_node_9;
    // End IC: FA0
    // IC: FA1
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa1_15_0 = aux_level4_ripple_alu_4bit_0_adder_10_node_1;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa1_15_1 = aux_level4_ripple_alu_4bit_0_adder_10_node_5;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa1_15_2 = aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_carryout_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_0 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa1_15_0;
    aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_1 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa1_15_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_2 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa1_15_2;
    aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_xor_3 = aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_0 ^ aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_and_4 = aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_0 && aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_and_6 = aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_xor_3 && aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_2;
    aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_xor_5 = aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_xor_3 ^ aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_2;
    aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_or_7 = aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_and_4 || aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_and_6;
    aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_8 = aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_xor_5;
    aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_9 = aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_or_7;
    aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_sum = aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_8;
    aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_carryout_1 = aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_node_9;
    // End IC: FA1
    // IC: FA2
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa2_16_0 = aux_level4_ripple_alu_4bit_0_adder_10_node_2;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa2_16_1 = aux_level4_ripple_alu_4bit_0_adder_10_node_6;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa2_16_2 = aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_carryout_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_0 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa2_16_0;
    aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_1 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa2_16_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_2 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa2_16_2;
    aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_xor_3 = aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_0 ^ aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_and_4 = aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_0 && aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_and_6 = aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_xor_3 && aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_2;
    aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_xor_5 = aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_xor_3 ^ aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_2;
    aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_or_7 = aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_and_4 || aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_and_6;
    aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_8 = aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_xor_5;
    aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_9 = aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_or_7;
    aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_sum = aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_8;
    aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_carryout_1 = aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_node_9;
    // End IC: FA2
    // IC: FA3
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa3_17_0 = aux_level4_ripple_alu_4bit_0_adder_10_node_3;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa3_17_1 = aux_level4_ripple_alu_4bit_0_adder_10_node_7;
    aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa3_17_2 = aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_carryout_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_0 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa3_17_0;
    aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_1 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa3_17_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_2 = aux_ic_input_level4_ripple_alu_4bit_0_adder_10_fa3_17_2;
    aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_xor_3 = aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_0 ^ aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_and_4 = aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_0 && aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_1;
    aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_and_6 = aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_xor_3 && aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_2;
    aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_xor_5 = aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_xor_3 ^ aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_2;
    aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_or_7 = aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_and_4 || aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_and_6;
    aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_8 = aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_xor_5;
    aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_9 = aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_or_7;
    aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_sum = aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_8;
    aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_carryout_1 = aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_node_9;
    // End IC: FA3
    aux_level4_ripple_alu_4bit_0_adder_10_node_9 = aux_level4_ripple_alu_4bit_0_adder_10_fa0_14_sum;
    aux_level4_ripple_alu_4bit_0_adder_10_node_10 = aux_level4_ripple_alu_4bit_0_adder_10_fa1_15_sum;
    aux_level4_ripple_alu_4bit_0_adder_10_node_11 = aux_level4_ripple_alu_4bit_0_adder_10_fa2_16_sum;
    aux_level4_ripple_alu_4bit_0_adder_10_node_12 = aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_sum;
    aux_level4_ripple_alu_4bit_0_adder_10_node_13 = aux_level4_ripple_alu_4bit_0_adder_10_fa3_17_carryout_1;
    aux_level4_ripple_alu_4bit_0_adder_10_sum0 = aux_level4_ripple_alu_4bit_0_adder_10_node_9;
    aux_level4_ripple_alu_4bit_0_adder_10_sum1_1 = aux_level4_ripple_alu_4bit_0_adder_10_node_10;
    aux_level4_ripple_alu_4bit_0_adder_10_sum2_2 = aux_level4_ripple_alu_4bit_0_adder_10_node_11;
    aux_level4_ripple_alu_4bit_0_adder_10_sum3_3 = aux_level4_ripple_alu_4bit_0_adder_10_node_12;
    aux_level4_ripple_alu_4bit_0_adder_10_carryout_4 = aux_level4_ripple_alu_4bit_0_adder_10_node_13;
    // End IC: Adder
    // IC: Subtractor
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_0 = aux_level4_ripple_alu_4bit_0_node_0;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_1 = aux_level4_ripple_alu_4bit_0_node_1;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_2 = aux_level4_ripple_alu_4bit_0_node_2;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_3 = aux_level4_ripple_alu_4bit_0_node_3;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_4 = aux_level4_ripple_alu_4bit_0_not_30;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_5 = aux_level4_ripple_alu_4bit_0_not_33;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_6 = aux_level4_ripple_alu_4bit_0_not_36;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_7 = aux_level4_ripple_alu_4bit_0_not_39;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_8 = aux_level4_ripple_alu_4bit_0_node_9;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_0 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_0;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_4 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_4;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_8 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_8;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_1 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_5 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_5;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_2 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_6 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_6;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_3 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_3;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_7 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_7;
    // IC: FA0
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_0 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_0;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_1 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_4;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_2 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_8;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_0 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_0;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_1 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_2 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_xor_3 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_0 ^ aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_and_4 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_0 && aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_and_6 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_xor_3 && aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_xor_5 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_xor_3 ^ aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_or_7 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_and_4 || aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_and_6;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_8 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_xor_5;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_9 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_or_7;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_sum = aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_8;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_carryout_1 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_node_9;
    // End IC: FA0
    // IC: FA1
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_0 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_1;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_1 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_5;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_2 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_carryout_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_0 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_0;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_1 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_2 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_xor_3 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_0 ^ aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_and_4 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_0 && aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_and_6 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_xor_3 && aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_xor_5 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_xor_3 ^ aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_or_7 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_and_4 || aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_and_6;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_8 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_xor_5;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_9 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_or_7;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_sum = aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_8;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_carryout_1 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_node_9;
    // End IC: FA1
    // IC: FA2
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_0 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_2;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_1 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_6;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_2 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_carryout_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_0 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_0;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_1 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_2 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_xor_3 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_0 ^ aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_and_4 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_0 && aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_and_6 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_xor_3 && aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_xor_5 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_xor_3 ^ aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_or_7 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_and_4 || aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_and_6;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_8 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_xor_5;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_9 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_or_7;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_sum = aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_8;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_carryout_1 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_node_9;
    // End IC: FA2
    // IC: FA3
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_0 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_3;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_1 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_7;
    aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_2 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_carryout_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_0 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_0;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_1 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_2 = aux_ic_input_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_xor_3 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_0 ^ aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_and_4 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_0 && aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_and_6 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_xor_3 && aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_xor_5 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_xor_3 ^ aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_2;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_or_7 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_and_4 || aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_and_6;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_8 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_xor_5;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_9 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_or_7;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_sum = aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_8;
    aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_carryout_1 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_node_9;
    // End IC: FA3
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_9 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa0_14_sum;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_10 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa1_15_sum;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_11 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa2_16_sum;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_12 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_sum;
    aux_level4_ripple_alu_4bit_0_subtractor_11_node_13 = aux_level4_ripple_alu_4bit_0_subtractor_11_fa3_17_carryout_1;
    aux_level4_ripple_alu_4bit_0_subtractor_11_sum0 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_9;
    aux_level4_ripple_alu_4bit_0_subtractor_11_sum1_1 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_10;
    aux_level4_ripple_alu_4bit_0_subtractor_11_sum2_2 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_11;
    aux_level4_ripple_alu_4bit_0_subtractor_11_sum3_3 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_12;
    aux_level4_ripple_alu_4bit_0_subtractor_11_carryout_4 = aux_level4_ripple_alu_4bit_0_subtractor_11_node_13;
    // End IC: Subtractor
    aux_level4_ripple_alu_4bit_0_and_31 = aux_level4_ripple_alu_4bit_0_node_0 && aux_level4_ripple_alu_4bit_0_node_4;
    aux_level4_ripple_alu_4bit_0_or_32 = aux_level4_ripple_alu_4bit_0_node_0 || aux_level4_ripple_alu_4bit_0_node_4;
    aux_level4_ripple_alu_4bit_0_and_34 = aux_level4_ripple_alu_4bit_0_node_1 && aux_level4_ripple_alu_4bit_0_node_5;
    aux_level4_ripple_alu_4bit_0_or_35 = aux_level4_ripple_alu_4bit_0_node_1 || aux_level4_ripple_alu_4bit_0_node_5;
    aux_level4_ripple_alu_4bit_0_and_37 = aux_level4_ripple_alu_4bit_0_node_2 && aux_level4_ripple_alu_4bit_0_node_6;
    aux_level4_ripple_alu_4bit_0_or_38 = aux_level4_ripple_alu_4bit_0_node_2 || aux_level4_ripple_alu_4bit_0_node_6;
    aux_level4_ripple_alu_4bit_0_and_40 = aux_level4_ripple_alu_4bit_0_node_3 && aux_level4_ripple_alu_4bit_0_node_7;
    aux_level4_ripple_alu_4bit_0_or_41 = aux_level4_ripple_alu_4bit_0_node_3 || aux_level4_ripple_alu_4bit_0_node_7;
    aux_level4_ripple_alu_4bit_0_node_12 = aux_level4_ripple_alu_4bit_0_adder_10_sum0;
    aux_level4_ripple_alu_4bit_0_node_13 = aux_level4_ripple_alu_4bit_0_adder_10_sum1_1;
    aux_level4_ripple_alu_4bit_0_node_14 = aux_level4_ripple_alu_4bit_0_adder_10_sum2_2;
    aux_level4_ripple_alu_4bit_0_node_15 = aux_level4_ripple_alu_4bit_0_adder_10_sum3_3;
    aux_level4_ripple_alu_4bit_0_node_16 = aux_level4_ripple_alu_4bit_0_subtractor_11_sum0;
    aux_level4_ripple_alu_4bit_0_node_17 = aux_level4_ripple_alu_4bit_0_subtractor_11_sum1_1;
    aux_level4_ripple_alu_4bit_0_node_18 = aux_level4_ripple_alu_4bit_0_subtractor_11_sum2_2;
    aux_level4_ripple_alu_4bit_0_node_19 = aux_level4_ripple_alu_4bit_0_subtractor_11_sum3_3;
    aux_level4_ripple_alu_4bit_0_node_20 = aux_level4_ripple_alu_4bit_0_and_31;
    aux_level4_ripple_alu_4bit_0_node_21 = aux_level4_ripple_alu_4bit_0_and_34;
    aux_level4_ripple_alu_4bit_0_node_22 = aux_level4_ripple_alu_4bit_0_and_37;
    aux_level4_ripple_alu_4bit_0_node_23 = aux_level4_ripple_alu_4bit_0_and_40;
    aux_level4_ripple_alu_4bit_0_node_24 = aux_level4_ripple_alu_4bit_0_or_32;
    aux_level4_ripple_alu_4bit_0_node_25 = aux_level4_ripple_alu_4bit_0_or_35;
    aux_level4_ripple_alu_4bit_0_node_26 = aux_level4_ripple_alu_4bit_0_or_38;
    aux_level4_ripple_alu_4bit_0_node_27 = aux_level4_ripple_alu_4bit_0_or_41;
    aux_level4_ripple_alu_4bit_0_node_28 = aux_level4_ripple_alu_4bit_0_adder_10_carryout_4;
    aux_level4_ripple_alu_4bit_0_node_29 = aux_level4_ripple_alu_4bit_0_subtractor_11_carryout_4;
    aux_level4_ripple_alu_4bit_0_resultadd0 = aux_level4_ripple_alu_4bit_0_node_12;
    aux_level4_ripple_alu_4bit_0_resultadd1_1 = aux_level4_ripple_alu_4bit_0_node_13;
    aux_level4_ripple_alu_4bit_0_resultadd2_2 = aux_level4_ripple_alu_4bit_0_node_14;
    aux_level4_ripple_alu_4bit_0_resultadd3_3 = aux_level4_ripple_alu_4bit_0_node_15;
    aux_level4_ripple_alu_4bit_0_resultsub0_4 = aux_level4_ripple_alu_4bit_0_node_16;
    aux_level4_ripple_alu_4bit_0_resultsub1_5 = aux_level4_ripple_alu_4bit_0_node_17;
    aux_level4_ripple_alu_4bit_0_resultsub2_6 = aux_level4_ripple_alu_4bit_0_node_18;
    aux_level4_ripple_alu_4bit_0_resultsub3_7 = aux_level4_ripple_alu_4bit_0_node_19;
    aux_level4_ripple_alu_4bit_0_resultand0_8 = aux_level4_ripple_alu_4bit_0_node_20;
    aux_level4_ripple_alu_4bit_0_resultand1_9 = aux_level4_ripple_alu_4bit_0_node_21;
    aux_level4_ripple_alu_4bit_0_resultand2_10 = aux_level4_ripple_alu_4bit_0_node_22;
    aux_level4_ripple_alu_4bit_0_resultand3_11 = aux_level4_ripple_alu_4bit_0_node_23;
    aux_level4_ripple_alu_4bit_0_resultor0_12 = aux_level4_ripple_alu_4bit_0_node_24;
    aux_level4_ripple_alu_4bit_0_resultor1_13 = aux_level4_ripple_alu_4bit_0_node_25;
    aux_level4_ripple_alu_4bit_0_resultor2_14 = aux_level4_ripple_alu_4bit_0_node_26;
    aux_level4_ripple_alu_4bit_0_resultor3_15 = aux_level4_ripple_alu_4bit_0_node_27;
    aux_level4_ripple_alu_4bit_0_carryout_16 = aux_level4_ripple_alu_4bit_0_node_28;
    aux_level4_ripple_alu_4bit_0_subcarryout_17 = aux_level4_ripple_alu_4bit_0_node_29;
    // End IC: LEVEL4_RIPPLE_ALU_4BIT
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

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level4_ripple_alu_4bit_0_resultadd0);
    digitalWrite(led2_1, aux_level4_ripple_alu_4bit_0_resultadd1_1);
    digitalWrite(led3_1, aux_level4_ripple_alu_4bit_0_resultadd2_2);
    digitalWrite(led4_1, aux_level4_ripple_alu_4bit_0_resultadd3_3);
    digitalWrite(led5_1, aux_level4_ripple_alu_4bit_0_resultsub0_4);
    digitalWrite(led6_1, aux_level4_ripple_alu_4bit_0_resultsub1_5);
    digitalWrite(led7_1, aux_level4_ripple_alu_4bit_0_resultsub2_6);
    digitalWrite(led8_1, aux_level4_ripple_alu_4bit_0_resultsub3_7);
    digitalWrite(led9_1, aux_level4_ripple_alu_4bit_0_resultand0_8);
    digitalWrite(led10_1, aux_level4_ripple_alu_4bit_0_resultand1_9);
    digitalWrite(led11_1, aux_level4_ripple_alu_4bit_0_resultand2_10);
    digitalWrite(led12_1, aux_level4_ripple_alu_4bit_0_resultand3_11);
    digitalWrite(led13_1, aux_level4_ripple_alu_4bit_0_resultor0_12);
    digitalWrite(led14_1, aux_level4_ripple_alu_4bit_0_resultor1_13);
    digitalWrite(led15_1, aux_level4_ripple_alu_4bit_0_resultor2_14);
    digitalWrite(led16_1, aux_level4_ripple_alu_4bit_0_resultor3_15);
    digitalWrite(led17_1, aux_level4_ripple_alu_4bit_0_carryout_16);
    digitalWrite(led18_1, aux_level4_ripple_alu_4bit_0_subcarryout_17);
}
