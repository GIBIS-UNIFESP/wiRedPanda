// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino Mega 2560
// Pin Usage: 26/68 pins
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

/* ========= Outputs ========== */
const int led1_1 = 3;
const int led2_1 = 4;
const int led3_1 = 5;
const int led4_1 = 6;
const int led5_1 = 7;
const int led6_1 = 8;
const int led7_1 = 9;
const int led8_1 = 10;
const int led9_1 = 11;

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
// IC: LEVEL6_RIPPLE_ADDER_8BIT
bool aux_level6_ripple_adder_8bit_0_sum0 = LOW;
bool aux_level6_ripple_adder_8bit_0_sum1_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_sum2_2 = LOW;
bool aux_level6_ripple_adder_8bit_0_sum3_3 = LOW;
bool aux_level6_ripple_adder_8bit_0_sum4_4 = LOW;
bool aux_level6_ripple_adder_8bit_0_sum5_5 = LOW;
bool aux_level6_ripple_adder_8bit_0_sum6_6 = LOW;
bool aux_level6_ripple_adder_8bit_0_sum7_7 = LOW;
bool aux_level6_ripple_adder_8bit_0_carryout_8 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_0 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_2 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_3 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_4 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_5 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_6 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_7 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_8 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_9 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_10 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_11 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_12 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_13 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_14 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_15 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_16 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_17 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_18 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_19 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_20 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_21 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_22 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_23 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_24 = LOW;
bool aux_level6_ripple_adder_8bit_0_node_25 = LOW;
// IC: FA0
bool aux_level6_ripple_adder_8bit_0_fa0_26_sum = LOW;
bool aux_level6_ripple_adder_8bit_0_fa0_26_carryout_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa0_26_node_0 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa0_26_node_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa0_26_node_2 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa0_26_xor_3 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa0_26_and_4 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa0_26_xor_5 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa0_26_and_6 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa0_26_or_7 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa0_26_node_8 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa0_26_node_9 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa0_26_0 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa0_26_1 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa0_26_2 = LOW;
// End IC: FA0
// IC: FA1
bool aux_level6_ripple_adder_8bit_0_fa1_27_sum = LOW;
bool aux_level6_ripple_adder_8bit_0_fa1_27_carryout_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa1_27_node_0 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa1_27_node_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa1_27_node_2 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa1_27_xor_3 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa1_27_and_4 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa1_27_xor_5 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa1_27_and_6 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa1_27_or_7 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa1_27_node_8 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa1_27_node_9 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa1_27_0 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa1_27_1 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa1_27_2 = LOW;
// End IC: FA1
// IC: FA2
bool aux_level6_ripple_adder_8bit_0_fa2_28_sum = LOW;
bool aux_level6_ripple_adder_8bit_0_fa2_28_carryout_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa2_28_node_0 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa2_28_node_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa2_28_node_2 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa2_28_xor_3 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa2_28_and_4 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa2_28_xor_5 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa2_28_and_6 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa2_28_or_7 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa2_28_node_8 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa2_28_node_9 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa2_28_0 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa2_28_1 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa2_28_2 = LOW;
// End IC: FA2
// IC: FA3
bool aux_level6_ripple_adder_8bit_0_fa3_29_sum = LOW;
bool aux_level6_ripple_adder_8bit_0_fa3_29_carryout_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa3_29_node_0 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa3_29_node_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa3_29_node_2 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa3_29_xor_3 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa3_29_and_4 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa3_29_xor_5 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa3_29_and_6 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa3_29_or_7 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa3_29_node_8 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa3_29_node_9 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa3_29_0 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa3_29_1 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa3_29_2 = LOW;
// End IC: FA3
// IC: FA4
bool aux_level6_ripple_adder_8bit_0_fa4_30_sum = LOW;
bool aux_level6_ripple_adder_8bit_0_fa4_30_carryout_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa4_30_node_0 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa4_30_node_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa4_30_node_2 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa4_30_xor_3 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa4_30_and_4 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa4_30_xor_5 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa4_30_and_6 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa4_30_or_7 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa4_30_node_8 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa4_30_node_9 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa4_30_0 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa4_30_1 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa4_30_2 = LOW;
// End IC: FA4
// IC: FA5
bool aux_level6_ripple_adder_8bit_0_fa5_31_sum = LOW;
bool aux_level6_ripple_adder_8bit_0_fa5_31_carryout_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa5_31_node_0 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa5_31_node_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa5_31_node_2 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa5_31_xor_3 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa5_31_and_4 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa5_31_xor_5 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa5_31_and_6 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa5_31_or_7 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa5_31_node_8 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa5_31_node_9 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa5_31_0 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa5_31_1 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa5_31_2 = LOW;
// End IC: FA5
// IC: FA6
bool aux_level6_ripple_adder_8bit_0_fa6_32_sum = LOW;
bool aux_level6_ripple_adder_8bit_0_fa6_32_carryout_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa6_32_node_0 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa6_32_node_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa6_32_node_2 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa6_32_xor_3 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa6_32_and_4 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa6_32_xor_5 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa6_32_and_6 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa6_32_or_7 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa6_32_node_8 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa6_32_node_9 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa6_32_0 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa6_32_1 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa6_32_2 = LOW;
// End IC: FA6
// IC: FA7
bool aux_level6_ripple_adder_8bit_0_fa7_33_sum = LOW;
bool aux_level6_ripple_adder_8bit_0_fa7_33_carryout_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa7_33_node_0 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa7_33_node_1 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa7_33_node_2 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa7_33_xor_3 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa7_33_and_4 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa7_33_xor_5 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa7_33_and_6 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa7_33_or_7 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa7_33_node_8 = LOW;
bool aux_level6_ripple_adder_8bit_0_fa7_33_node_9 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa7_33_0 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa7_33_1 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_fa7_33_2 = LOW;
// End IC: FA7
bool aux_ic_input_level6_ripple_adder_8bit_0_0 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_1 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_2 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_3 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_4 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_5 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_6 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_7 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_8 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_9 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_10 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_11 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_12 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_13 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_14 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_15 = LOW;
bool aux_ic_input_level6_ripple_adder_8bit_0_16 = LOW;
// End IC: LEVEL6_RIPPLE_ADDER_8BIT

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
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
    pinMode(led5_1, OUTPUT);
    pinMode(led6_1, OUTPUT);
    pinMode(led7_1, OUTPUT);
    pinMode(led8_1, OUTPUT);
    pinMode(led9_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL6_RIPPLE_ADDER_8BIT
    aux_ic_input_level6_ripple_adder_8bit_0_0 = input_switch1_val;
    aux_ic_input_level6_ripple_adder_8bit_0_1 = input_switch2_val;
    aux_ic_input_level6_ripple_adder_8bit_0_2 = input_switch3_val;
    aux_ic_input_level6_ripple_adder_8bit_0_3 = input_switch4_val;
    aux_ic_input_level6_ripple_adder_8bit_0_4 = input_switch5_val;
    aux_ic_input_level6_ripple_adder_8bit_0_5 = input_switch6_val;
    aux_ic_input_level6_ripple_adder_8bit_0_6 = input_switch7_val;
    aux_ic_input_level6_ripple_adder_8bit_0_7 = input_switch8_val;
    aux_ic_input_level6_ripple_adder_8bit_0_8 = input_switch9_val;
    aux_ic_input_level6_ripple_adder_8bit_0_9 = input_switch10_val;
    aux_ic_input_level6_ripple_adder_8bit_0_10 = input_switch11_val;
    aux_ic_input_level6_ripple_adder_8bit_0_11 = input_switch12_val;
    aux_ic_input_level6_ripple_adder_8bit_0_12 = input_switch13_val;
    aux_ic_input_level6_ripple_adder_8bit_0_13 = input_switch14_val;
    aux_ic_input_level6_ripple_adder_8bit_0_14 = input_switch15_val;
    aux_ic_input_level6_ripple_adder_8bit_0_15 = input_switch16_val;
    aux_ic_input_level6_ripple_adder_8bit_0_16 = input_switch17_val;
    aux_level6_ripple_adder_8bit_0_node_0 = aux_ic_input_level6_ripple_adder_8bit_0_0;
    aux_level6_ripple_adder_8bit_0_node_8 = aux_ic_input_level6_ripple_adder_8bit_0_8;
    aux_level6_ripple_adder_8bit_0_node_16 = aux_ic_input_level6_ripple_adder_8bit_0_16;
    aux_level6_ripple_adder_8bit_0_node_1 = aux_ic_input_level6_ripple_adder_8bit_0_1;
    aux_level6_ripple_adder_8bit_0_node_9 = aux_ic_input_level6_ripple_adder_8bit_0_9;
    aux_level6_ripple_adder_8bit_0_node_2 = aux_ic_input_level6_ripple_adder_8bit_0_2;
    aux_level6_ripple_adder_8bit_0_node_10 = aux_ic_input_level6_ripple_adder_8bit_0_10;
    aux_level6_ripple_adder_8bit_0_node_3 = aux_ic_input_level6_ripple_adder_8bit_0_3;
    aux_level6_ripple_adder_8bit_0_node_11 = aux_ic_input_level6_ripple_adder_8bit_0_11;
    aux_level6_ripple_adder_8bit_0_node_4 = aux_ic_input_level6_ripple_adder_8bit_0_4;
    aux_level6_ripple_adder_8bit_0_node_12 = aux_ic_input_level6_ripple_adder_8bit_0_12;
    aux_level6_ripple_adder_8bit_0_node_5 = aux_ic_input_level6_ripple_adder_8bit_0_5;
    aux_level6_ripple_adder_8bit_0_node_13 = aux_ic_input_level6_ripple_adder_8bit_0_13;
    aux_level6_ripple_adder_8bit_0_node_6 = aux_ic_input_level6_ripple_adder_8bit_0_6;
    aux_level6_ripple_adder_8bit_0_node_14 = aux_ic_input_level6_ripple_adder_8bit_0_14;
    aux_level6_ripple_adder_8bit_0_node_7 = aux_ic_input_level6_ripple_adder_8bit_0_7;
    aux_level6_ripple_adder_8bit_0_node_15 = aux_ic_input_level6_ripple_adder_8bit_0_15;
    // IC: FA0
    aux_ic_input_level6_ripple_adder_8bit_0_fa0_26_0 = aux_level6_ripple_adder_8bit_0_node_0;
    aux_ic_input_level6_ripple_adder_8bit_0_fa0_26_1 = aux_level6_ripple_adder_8bit_0_node_8;
    aux_ic_input_level6_ripple_adder_8bit_0_fa0_26_2 = aux_level6_ripple_adder_8bit_0_node_16;
    aux_level6_ripple_adder_8bit_0_fa0_26_node_0 = aux_ic_input_level6_ripple_adder_8bit_0_fa0_26_0;
    aux_level6_ripple_adder_8bit_0_fa0_26_node_1 = aux_ic_input_level6_ripple_adder_8bit_0_fa0_26_1;
    aux_level6_ripple_adder_8bit_0_fa0_26_node_2 = aux_ic_input_level6_ripple_adder_8bit_0_fa0_26_2;
    aux_level6_ripple_adder_8bit_0_fa0_26_xor_3 = aux_level6_ripple_adder_8bit_0_fa0_26_node_0 ^ aux_level6_ripple_adder_8bit_0_fa0_26_node_1;
    aux_level6_ripple_adder_8bit_0_fa0_26_and_4 = aux_level6_ripple_adder_8bit_0_fa0_26_node_0 && aux_level6_ripple_adder_8bit_0_fa0_26_node_1;
    aux_level6_ripple_adder_8bit_0_fa0_26_and_6 = aux_level6_ripple_adder_8bit_0_fa0_26_xor_3 && aux_level6_ripple_adder_8bit_0_fa0_26_node_2;
    aux_level6_ripple_adder_8bit_0_fa0_26_xor_5 = aux_level6_ripple_adder_8bit_0_fa0_26_xor_3 ^ aux_level6_ripple_adder_8bit_0_fa0_26_node_2;
    aux_level6_ripple_adder_8bit_0_fa0_26_or_7 = aux_level6_ripple_adder_8bit_0_fa0_26_and_4 || aux_level6_ripple_adder_8bit_0_fa0_26_and_6;
    aux_level6_ripple_adder_8bit_0_fa0_26_node_8 = aux_level6_ripple_adder_8bit_0_fa0_26_xor_5;
    aux_level6_ripple_adder_8bit_0_fa0_26_node_9 = aux_level6_ripple_adder_8bit_0_fa0_26_or_7;
    aux_level6_ripple_adder_8bit_0_fa0_26_sum = aux_level6_ripple_adder_8bit_0_fa0_26_node_8;
    aux_level6_ripple_adder_8bit_0_fa0_26_carryout_1 = aux_level6_ripple_adder_8bit_0_fa0_26_node_9;
    // End IC: FA0
    // IC: FA1
    aux_ic_input_level6_ripple_adder_8bit_0_fa1_27_0 = aux_level6_ripple_adder_8bit_0_node_1;
    aux_ic_input_level6_ripple_adder_8bit_0_fa1_27_1 = aux_level6_ripple_adder_8bit_0_node_9;
    aux_ic_input_level6_ripple_adder_8bit_0_fa1_27_2 = aux_level6_ripple_adder_8bit_0_fa0_26_carryout_1;
    aux_level6_ripple_adder_8bit_0_fa1_27_node_0 = aux_ic_input_level6_ripple_adder_8bit_0_fa1_27_0;
    aux_level6_ripple_adder_8bit_0_fa1_27_node_1 = aux_ic_input_level6_ripple_adder_8bit_0_fa1_27_1;
    aux_level6_ripple_adder_8bit_0_fa1_27_node_2 = aux_ic_input_level6_ripple_adder_8bit_0_fa1_27_2;
    aux_level6_ripple_adder_8bit_0_fa1_27_xor_3 = aux_level6_ripple_adder_8bit_0_fa1_27_node_0 ^ aux_level6_ripple_adder_8bit_0_fa1_27_node_1;
    aux_level6_ripple_adder_8bit_0_fa1_27_and_4 = aux_level6_ripple_adder_8bit_0_fa1_27_node_0 && aux_level6_ripple_adder_8bit_0_fa1_27_node_1;
    aux_level6_ripple_adder_8bit_0_fa1_27_and_6 = aux_level6_ripple_adder_8bit_0_fa1_27_xor_3 && aux_level6_ripple_adder_8bit_0_fa1_27_node_2;
    aux_level6_ripple_adder_8bit_0_fa1_27_xor_5 = aux_level6_ripple_adder_8bit_0_fa1_27_xor_3 ^ aux_level6_ripple_adder_8bit_0_fa1_27_node_2;
    aux_level6_ripple_adder_8bit_0_fa1_27_or_7 = aux_level6_ripple_adder_8bit_0_fa1_27_and_4 || aux_level6_ripple_adder_8bit_0_fa1_27_and_6;
    aux_level6_ripple_adder_8bit_0_fa1_27_node_8 = aux_level6_ripple_adder_8bit_0_fa1_27_xor_5;
    aux_level6_ripple_adder_8bit_0_fa1_27_node_9 = aux_level6_ripple_adder_8bit_0_fa1_27_or_7;
    aux_level6_ripple_adder_8bit_0_fa1_27_sum = aux_level6_ripple_adder_8bit_0_fa1_27_node_8;
    aux_level6_ripple_adder_8bit_0_fa1_27_carryout_1 = aux_level6_ripple_adder_8bit_0_fa1_27_node_9;
    // End IC: FA1
    // IC: FA2
    aux_ic_input_level6_ripple_adder_8bit_0_fa2_28_0 = aux_level6_ripple_adder_8bit_0_node_2;
    aux_ic_input_level6_ripple_adder_8bit_0_fa2_28_1 = aux_level6_ripple_adder_8bit_0_node_10;
    aux_ic_input_level6_ripple_adder_8bit_0_fa2_28_2 = aux_level6_ripple_adder_8bit_0_fa1_27_carryout_1;
    aux_level6_ripple_adder_8bit_0_fa2_28_node_0 = aux_ic_input_level6_ripple_adder_8bit_0_fa2_28_0;
    aux_level6_ripple_adder_8bit_0_fa2_28_node_1 = aux_ic_input_level6_ripple_adder_8bit_0_fa2_28_1;
    aux_level6_ripple_adder_8bit_0_fa2_28_node_2 = aux_ic_input_level6_ripple_adder_8bit_0_fa2_28_2;
    aux_level6_ripple_adder_8bit_0_fa2_28_xor_3 = aux_level6_ripple_adder_8bit_0_fa2_28_node_0 ^ aux_level6_ripple_adder_8bit_0_fa2_28_node_1;
    aux_level6_ripple_adder_8bit_0_fa2_28_and_4 = aux_level6_ripple_adder_8bit_0_fa2_28_node_0 && aux_level6_ripple_adder_8bit_0_fa2_28_node_1;
    aux_level6_ripple_adder_8bit_0_fa2_28_and_6 = aux_level6_ripple_adder_8bit_0_fa2_28_xor_3 && aux_level6_ripple_adder_8bit_0_fa2_28_node_2;
    aux_level6_ripple_adder_8bit_0_fa2_28_xor_5 = aux_level6_ripple_adder_8bit_0_fa2_28_xor_3 ^ aux_level6_ripple_adder_8bit_0_fa2_28_node_2;
    aux_level6_ripple_adder_8bit_0_fa2_28_or_7 = aux_level6_ripple_adder_8bit_0_fa2_28_and_4 || aux_level6_ripple_adder_8bit_0_fa2_28_and_6;
    aux_level6_ripple_adder_8bit_0_fa2_28_node_8 = aux_level6_ripple_adder_8bit_0_fa2_28_xor_5;
    aux_level6_ripple_adder_8bit_0_fa2_28_node_9 = aux_level6_ripple_adder_8bit_0_fa2_28_or_7;
    aux_level6_ripple_adder_8bit_0_fa2_28_sum = aux_level6_ripple_adder_8bit_0_fa2_28_node_8;
    aux_level6_ripple_adder_8bit_0_fa2_28_carryout_1 = aux_level6_ripple_adder_8bit_0_fa2_28_node_9;
    // End IC: FA2
    // IC: FA3
    aux_ic_input_level6_ripple_adder_8bit_0_fa3_29_0 = aux_level6_ripple_adder_8bit_0_node_3;
    aux_ic_input_level6_ripple_adder_8bit_0_fa3_29_1 = aux_level6_ripple_adder_8bit_0_node_11;
    aux_ic_input_level6_ripple_adder_8bit_0_fa3_29_2 = aux_level6_ripple_adder_8bit_0_fa2_28_carryout_1;
    aux_level6_ripple_adder_8bit_0_fa3_29_node_0 = aux_ic_input_level6_ripple_adder_8bit_0_fa3_29_0;
    aux_level6_ripple_adder_8bit_0_fa3_29_node_1 = aux_ic_input_level6_ripple_adder_8bit_0_fa3_29_1;
    aux_level6_ripple_adder_8bit_0_fa3_29_node_2 = aux_ic_input_level6_ripple_adder_8bit_0_fa3_29_2;
    aux_level6_ripple_adder_8bit_0_fa3_29_xor_3 = aux_level6_ripple_adder_8bit_0_fa3_29_node_0 ^ aux_level6_ripple_adder_8bit_0_fa3_29_node_1;
    aux_level6_ripple_adder_8bit_0_fa3_29_and_4 = aux_level6_ripple_adder_8bit_0_fa3_29_node_0 && aux_level6_ripple_adder_8bit_0_fa3_29_node_1;
    aux_level6_ripple_adder_8bit_0_fa3_29_and_6 = aux_level6_ripple_adder_8bit_0_fa3_29_xor_3 && aux_level6_ripple_adder_8bit_0_fa3_29_node_2;
    aux_level6_ripple_adder_8bit_0_fa3_29_xor_5 = aux_level6_ripple_adder_8bit_0_fa3_29_xor_3 ^ aux_level6_ripple_adder_8bit_0_fa3_29_node_2;
    aux_level6_ripple_adder_8bit_0_fa3_29_or_7 = aux_level6_ripple_adder_8bit_0_fa3_29_and_4 || aux_level6_ripple_adder_8bit_0_fa3_29_and_6;
    aux_level6_ripple_adder_8bit_0_fa3_29_node_8 = aux_level6_ripple_adder_8bit_0_fa3_29_xor_5;
    aux_level6_ripple_adder_8bit_0_fa3_29_node_9 = aux_level6_ripple_adder_8bit_0_fa3_29_or_7;
    aux_level6_ripple_adder_8bit_0_fa3_29_sum = aux_level6_ripple_adder_8bit_0_fa3_29_node_8;
    aux_level6_ripple_adder_8bit_0_fa3_29_carryout_1 = aux_level6_ripple_adder_8bit_0_fa3_29_node_9;
    // End IC: FA3
    // IC: FA4
    aux_ic_input_level6_ripple_adder_8bit_0_fa4_30_0 = aux_level6_ripple_adder_8bit_0_node_4;
    aux_ic_input_level6_ripple_adder_8bit_0_fa4_30_1 = aux_level6_ripple_adder_8bit_0_node_12;
    aux_ic_input_level6_ripple_adder_8bit_0_fa4_30_2 = aux_level6_ripple_adder_8bit_0_fa3_29_carryout_1;
    aux_level6_ripple_adder_8bit_0_fa4_30_node_0 = aux_ic_input_level6_ripple_adder_8bit_0_fa4_30_0;
    aux_level6_ripple_adder_8bit_0_fa4_30_node_1 = aux_ic_input_level6_ripple_adder_8bit_0_fa4_30_1;
    aux_level6_ripple_adder_8bit_0_fa4_30_node_2 = aux_ic_input_level6_ripple_adder_8bit_0_fa4_30_2;
    aux_level6_ripple_adder_8bit_0_fa4_30_xor_3 = aux_level6_ripple_adder_8bit_0_fa4_30_node_0 ^ aux_level6_ripple_adder_8bit_0_fa4_30_node_1;
    aux_level6_ripple_adder_8bit_0_fa4_30_and_4 = aux_level6_ripple_adder_8bit_0_fa4_30_node_0 && aux_level6_ripple_adder_8bit_0_fa4_30_node_1;
    aux_level6_ripple_adder_8bit_0_fa4_30_and_6 = aux_level6_ripple_adder_8bit_0_fa4_30_xor_3 && aux_level6_ripple_adder_8bit_0_fa4_30_node_2;
    aux_level6_ripple_adder_8bit_0_fa4_30_xor_5 = aux_level6_ripple_adder_8bit_0_fa4_30_xor_3 ^ aux_level6_ripple_adder_8bit_0_fa4_30_node_2;
    aux_level6_ripple_adder_8bit_0_fa4_30_or_7 = aux_level6_ripple_adder_8bit_0_fa4_30_and_4 || aux_level6_ripple_adder_8bit_0_fa4_30_and_6;
    aux_level6_ripple_adder_8bit_0_fa4_30_node_8 = aux_level6_ripple_adder_8bit_0_fa4_30_xor_5;
    aux_level6_ripple_adder_8bit_0_fa4_30_node_9 = aux_level6_ripple_adder_8bit_0_fa4_30_or_7;
    aux_level6_ripple_adder_8bit_0_fa4_30_sum = aux_level6_ripple_adder_8bit_0_fa4_30_node_8;
    aux_level6_ripple_adder_8bit_0_fa4_30_carryout_1 = aux_level6_ripple_adder_8bit_0_fa4_30_node_9;
    // End IC: FA4
    // IC: FA5
    aux_ic_input_level6_ripple_adder_8bit_0_fa5_31_0 = aux_level6_ripple_adder_8bit_0_node_5;
    aux_ic_input_level6_ripple_adder_8bit_0_fa5_31_1 = aux_level6_ripple_adder_8bit_0_node_13;
    aux_ic_input_level6_ripple_adder_8bit_0_fa5_31_2 = aux_level6_ripple_adder_8bit_0_fa4_30_carryout_1;
    aux_level6_ripple_adder_8bit_0_fa5_31_node_0 = aux_ic_input_level6_ripple_adder_8bit_0_fa5_31_0;
    aux_level6_ripple_adder_8bit_0_fa5_31_node_1 = aux_ic_input_level6_ripple_adder_8bit_0_fa5_31_1;
    aux_level6_ripple_adder_8bit_0_fa5_31_node_2 = aux_ic_input_level6_ripple_adder_8bit_0_fa5_31_2;
    aux_level6_ripple_adder_8bit_0_fa5_31_xor_3 = aux_level6_ripple_adder_8bit_0_fa5_31_node_0 ^ aux_level6_ripple_adder_8bit_0_fa5_31_node_1;
    aux_level6_ripple_adder_8bit_0_fa5_31_and_4 = aux_level6_ripple_adder_8bit_0_fa5_31_node_0 && aux_level6_ripple_adder_8bit_0_fa5_31_node_1;
    aux_level6_ripple_adder_8bit_0_fa5_31_and_6 = aux_level6_ripple_adder_8bit_0_fa5_31_xor_3 && aux_level6_ripple_adder_8bit_0_fa5_31_node_2;
    aux_level6_ripple_adder_8bit_0_fa5_31_xor_5 = aux_level6_ripple_adder_8bit_0_fa5_31_xor_3 ^ aux_level6_ripple_adder_8bit_0_fa5_31_node_2;
    aux_level6_ripple_adder_8bit_0_fa5_31_or_7 = aux_level6_ripple_adder_8bit_0_fa5_31_and_4 || aux_level6_ripple_adder_8bit_0_fa5_31_and_6;
    aux_level6_ripple_adder_8bit_0_fa5_31_node_8 = aux_level6_ripple_adder_8bit_0_fa5_31_xor_5;
    aux_level6_ripple_adder_8bit_0_fa5_31_node_9 = aux_level6_ripple_adder_8bit_0_fa5_31_or_7;
    aux_level6_ripple_adder_8bit_0_fa5_31_sum = aux_level6_ripple_adder_8bit_0_fa5_31_node_8;
    aux_level6_ripple_adder_8bit_0_fa5_31_carryout_1 = aux_level6_ripple_adder_8bit_0_fa5_31_node_9;
    // End IC: FA5
    // IC: FA6
    aux_ic_input_level6_ripple_adder_8bit_0_fa6_32_0 = aux_level6_ripple_adder_8bit_0_node_6;
    aux_ic_input_level6_ripple_adder_8bit_0_fa6_32_1 = aux_level6_ripple_adder_8bit_0_node_14;
    aux_ic_input_level6_ripple_adder_8bit_0_fa6_32_2 = aux_level6_ripple_adder_8bit_0_fa5_31_carryout_1;
    aux_level6_ripple_adder_8bit_0_fa6_32_node_0 = aux_ic_input_level6_ripple_adder_8bit_0_fa6_32_0;
    aux_level6_ripple_adder_8bit_0_fa6_32_node_1 = aux_ic_input_level6_ripple_adder_8bit_0_fa6_32_1;
    aux_level6_ripple_adder_8bit_0_fa6_32_node_2 = aux_ic_input_level6_ripple_adder_8bit_0_fa6_32_2;
    aux_level6_ripple_adder_8bit_0_fa6_32_xor_3 = aux_level6_ripple_adder_8bit_0_fa6_32_node_0 ^ aux_level6_ripple_adder_8bit_0_fa6_32_node_1;
    aux_level6_ripple_adder_8bit_0_fa6_32_and_4 = aux_level6_ripple_adder_8bit_0_fa6_32_node_0 && aux_level6_ripple_adder_8bit_0_fa6_32_node_1;
    aux_level6_ripple_adder_8bit_0_fa6_32_and_6 = aux_level6_ripple_adder_8bit_0_fa6_32_xor_3 && aux_level6_ripple_adder_8bit_0_fa6_32_node_2;
    aux_level6_ripple_adder_8bit_0_fa6_32_xor_5 = aux_level6_ripple_adder_8bit_0_fa6_32_xor_3 ^ aux_level6_ripple_adder_8bit_0_fa6_32_node_2;
    aux_level6_ripple_adder_8bit_0_fa6_32_or_7 = aux_level6_ripple_adder_8bit_0_fa6_32_and_4 || aux_level6_ripple_adder_8bit_0_fa6_32_and_6;
    aux_level6_ripple_adder_8bit_0_fa6_32_node_8 = aux_level6_ripple_adder_8bit_0_fa6_32_xor_5;
    aux_level6_ripple_adder_8bit_0_fa6_32_node_9 = aux_level6_ripple_adder_8bit_0_fa6_32_or_7;
    aux_level6_ripple_adder_8bit_0_fa6_32_sum = aux_level6_ripple_adder_8bit_0_fa6_32_node_8;
    aux_level6_ripple_adder_8bit_0_fa6_32_carryout_1 = aux_level6_ripple_adder_8bit_0_fa6_32_node_9;
    // End IC: FA6
    // IC: FA7
    aux_ic_input_level6_ripple_adder_8bit_0_fa7_33_0 = aux_level6_ripple_adder_8bit_0_node_7;
    aux_ic_input_level6_ripple_adder_8bit_0_fa7_33_1 = aux_level6_ripple_adder_8bit_0_node_15;
    aux_ic_input_level6_ripple_adder_8bit_0_fa7_33_2 = aux_level6_ripple_adder_8bit_0_fa6_32_carryout_1;
    aux_level6_ripple_adder_8bit_0_fa7_33_node_0 = aux_ic_input_level6_ripple_adder_8bit_0_fa7_33_0;
    aux_level6_ripple_adder_8bit_0_fa7_33_node_1 = aux_ic_input_level6_ripple_adder_8bit_0_fa7_33_1;
    aux_level6_ripple_adder_8bit_0_fa7_33_node_2 = aux_ic_input_level6_ripple_adder_8bit_0_fa7_33_2;
    aux_level6_ripple_adder_8bit_0_fa7_33_xor_3 = aux_level6_ripple_adder_8bit_0_fa7_33_node_0 ^ aux_level6_ripple_adder_8bit_0_fa7_33_node_1;
    aux_level6_ripple_adder_8bit_0_fa7_33_and_4 = aux_level6_ripple_adder_8bit_0_fa7_33_node_0 && aux_level6_ripple_adder_8bit_0_fa7_33_node_1;
    aux_level6_ripple_adder_8bit_0_fa7_33_and_6 = aux_level6_ripple_adder_8bit_0_fa7_33_xor_3 && aux_level6_ripple_adder_8bit_0_fa7_33_node_2;
    aux_level6_ripple_adder_8bit_0_fa7_33_xor_5 = aux_level6_ripple_adder_8bit_0_fa7_33_xor_3 ^ aux_level6_ripple_adder_8bit_0_fa7_33_node_2;
    aux_level6_ripple_adder_8bit_0_fa7_33_or_7 = aux_level6_ripple_adder_8bit_0_fa7_33_and_4 || aux_level6_ripple_adder_8bit_0_fa7_33_and_6;
    aux_level6_ripple_adder_8bit_0_fa7_33_node_8 = aux_level6_ripple_adder_8bit_0_fa7_33_xor_5;
    aux_level6_ripple_adder_8bit_0_fa7_33_node_9 = aux_level6_ripple_adder_8bit_0_fa7_33_or_7;
    aux_level6_ripple_adder_8bit_0_fa7_33_sum = aux_level6_ripple_adder_8bit_0_fa7_33_node_8;
    aux_level6_ripple_adder_8bit_0_fa7_33_carryout_1 = aux_level6_ripple_adder_8bit_0_fa7_33_node_9;
    // End IC: FA7
    aux_level6_ripple_adder_8bit_0_node_17 = aux_level6_ripple_adder_8bit_0_fa0_26_sum;
    aux_level6_ripple_adder_8bit_0_node_18 = aux_level6_ripple_adder_8bit_0_fa1_27_sum;
    aux_level6_ripple_adder_8bit_0_node_19 = aux_level6_ripple_adder_8bit_0_fa2_28_sum;
    aux_level6_ripple_adder_8bit_0_node_20 = aux_level6_ripple_adder_8bit_0_fa3_29_sum;
    aux_level6_ripple_adder_8bit_0_node_21 = aux_level6_ripple_adder_8bit_0_fa4_30_sum;
    aux_level6_ripple_adder_8bit_0_node_22 = aux_level6_ripple_adder_8bit_0_fa5_31_sum;
    aux_level6_ripple_adder_8bit_0_node_23 = aux_level6_ripple_adder_8bit_0_fa6_32_sum;
    aux_level6_ripple_adder_8bit_0_node_24 = aux_level6_ripple_adder_8bit_0_fa7_33_sum;
    aux_level6_ripple_adder_8bit_0_node_25 = aux_level6_ripple_adder_8bit_0_fa7_33_carryout_1;
    aux_level6_ripple_adder_8bit_0_sum0 = aux_level6_ripple_adder_8bit_0_node_17;
    aux_level6_ripple_adder_8bit_0_sum1_1 = aux_level6_ripple_adder_8bit_0_node_18;
    aux_level6_ripple_adder_8bit_0_sum2_2 = aux_level6_ripple_adder_8bit_0_node_19;
    aux_level6_ripple_adder_8bit_0_sum3_3 = aux_level6_ripple_adder_8bit_0_node_20;
    aux_level6_ripple_adder_8bit_0_sum4_4 = aux_level6_ripple_adder_8bit_0_node_21;
    aux_level6_ripple_adder_8bit_0_sum5_5 = aux_level6_ripple_adder_8bit_0_node_22;
    aux_level6_ripple_adder_8bit_0_sum6_6 = aux_level6_ripple_adder_8bit_0_node_23;
    aux_level6_ripple_adder_8bit_0_sum7_7 = aux_level6_ripple_adder_8bit_0_node_24;
    aux_level6_ripple_adder_8bit_0_carryout_8 = aux_level6_ripple_adder_8bit_0_node_25;
    // End IC: LEVEL6_RIPPLE_ADDER_8BIT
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

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level6_ripple_adder_8bit_0_sum0);
    digitalWrite(led2_1, aux_level6_ripple_adder_8bit_0_sum1_1);
    digitalWrite(led3_1, aux_level6_ripple_adder_8bit_0_sum2_2);
    digitalWrite(led4_1, aux_level6_ripple_adder_8bit_0_sum3_3);
    digitalWrite(led5_1, aux_level6_ripple_adder_8bit_0_sum4_4);
    digitalWrite(led6_1, aux_level6_ripple_adder_8bit_0_sum5_5);
    digitalWrite(led7_1, aux_level6_ripple_adder_8bit_0_sum6_6);
    digitalWrite(led8_1, aux_level6_ripple_adder_8bit_0_sum7_7);
    digitalWrite(led9_1, aux_level6_ripple_adder_8bit_0_carryout_8);
}
