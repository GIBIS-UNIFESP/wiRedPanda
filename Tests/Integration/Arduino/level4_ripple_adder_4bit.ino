// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 14/18 pins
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
const int input_switch9 = 4;

/* ========= Outputs ========== */
const int led1_1 = 5;
const int led2_1 = 6;
const int led3_1 = 7;
const int led4_1 = 8;
const int led5_1 = 9;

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
// IC: LEVEL4_RIPPLE_ADDER_4BIT
bool aux_level4_ripple_adder_4bit_0_sum0 = LOW;
bool aux_level4_ripple_adder_4bit_0_sum1_1 = LOW;
bool aux_level4_ripple_adder_4bit_0_sum2_2 = LOW;
bool aux_level4_ripple_adder_4bit_0_sum3_3 = LOW;
bool aux_level4_ripple_adder_4bit_0_carryout_4 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_0 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_1 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_2 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_3 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_4 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_5 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_6 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_7 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_8 = LOW;
// IC: BIT 0
bool aux_level4_ripple_adder_4bit_0_bit_0_9_sum = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_carryout_1 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_0 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_1 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_2 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_xor_3 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_and_4 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_5 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_6 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_7 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_8 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_9 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_xor_10 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_and_11 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_12 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_13 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_14 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_15 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_16 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_or_17 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_18 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_19 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_20 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_0_9_node_21 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_bit_0_9_0 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_bit_0_9_1 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_bit_0_9_2 = LOW;
// End IC: BIT 0
bool aux_level4_ripple_adder_4bit_0_node_10 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_11 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_12 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_13 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_14 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_15 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_16 = LOW;
// IC: BIT 1
bool aux_level4_ripple_adder_4bit_0_bit_1_17_sum = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_carryout_1 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_0 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_1 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_2 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_xor_3 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_and_4 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_5 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_6 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_7 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_8 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_9 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_xor_10 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_and_11 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_12 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_13 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_14 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_15 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_16 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_or_17 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_18 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_19 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_20 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_1_17_node_21 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_bit_1_17_0 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_bit_1_17_1 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_bit_1_17_2 = LOW;
// End IC: BIT 1
bool aux_level4_ripple_adder_4bit_0_node_18 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_19 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_20 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_21 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_22 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_23 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_24 = LOW;
// IC: BIT 2
bool aux_level4_ripple_adder_4bit_0_bit_2_25_sum = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_carryout_1 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_0 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_1 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_2 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_xor_3 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_and_4 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_5 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_6 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_7 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_8 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_9 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_xor_10 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_and_11 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_12 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_13 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_14 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_15 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_16 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_or_17 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_18 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_19 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_20 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_2_25_node_21 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_bit_2_25_0 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_bit_2_25_1 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_bit_2_25_2 = LOW;
// End IC: BIT 2
bool aux_level4_ripple_adder_4bit_0_node_26 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_27 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_28 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_29 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_30 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_31 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_32 = LOW;
// IC: BIT 3
bool aux_level4_ripple_adder_4bit_0_bit_3_33_sum = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_carryout_1 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_0 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_1 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_2 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_xor_3 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_and_4 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_5 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_6 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_7 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_8 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_9 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_xor_10 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_and_11 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_12 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_13 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_14 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_15 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_16 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_or_17 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_18 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_19 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_20 = LOW;
bool aux_level4_ripple_adder_4bit_0_bit_3_33_node_21 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_bit_3_33_0 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_bit_3_33_1 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_bit_3_33_2 = LOW;
// End IC: BIT 3
bool aux_level4_ripple_adder_4bit_0_node_34 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_35 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_36 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_37 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_38 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_39 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_40 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_41 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_42 = LOW;
bool aux_level4_ripple_adder_4bit_0_node_43 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_0 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_1 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_2 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_3 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_4 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_5 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_6 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_7 = LOW;
bool aux_ic_input_level4_ripple_adder_4bit_0_8 = LOW;
// End IC: LEVEL4_RIPPLE_ADDER_4BIT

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
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
    pinMode(led5_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL4_RIPPLE_ADDER_4BIT
    aux_ic_input_level4_ripple_adder_4bit_0_0 = input_switch1_val;
    aux_ic_input_level4_ripple_adder_4bit_0_1 = input_switch2_val;
    aux_ic_input_level4_ripple_adder_4bit_0_2 = input_switch3_val;
    aux_ic_input_level4_ripple_adder_4bit_0_3 = input_switch4_val;
    aux_ic_input_level4_ripple_adder_4bit_0_4 = input_switch5_val;
    aux_ic_input_level4_ripple_adder_4bit_0_5 = input_switch6_val;
    aux_ic_input_level4_ripple_adder_4bit_0_6 = input_switch7_val;
    aux_ic_input_level4_ripple_adder_4bit_0_7 = input_switch8_val;
    aux_ic_input_level4_ripple_adder_4bit_0_8 = input_switch9_val;
    aux_level4_ripple_adder_4bit_0_node_0 = aux_ic_input_level4_ripple_adder_4bit_0_0;
    aux_level4_ripple_adder_4bit_0_node_4 = aux_ic_input_level4_ripple_adder_4bit_0_4;
    aux_level4_ripple_adder_4bit_0_node_1 = aux_ic_input_level4_ripple_adder_4bit_0_1;
    aux_level4_ripple_adder_4bit_0_node_5 = aux_ic_input_level4_ripple_adder_4bit_0_5;
    aux_level4_ripple_adder_4bit_0_node_2 = aux_ic_input_level4_ripple_adder_4bit_0_2;
    aux_level4_ripple_adder_4bit_0_node_6 = aux_ic_input_level4_ripple_adder_4bit_0_6;
    aux_level4_ripple_adder_4bit_0_node_8 = aux_ic_input_level4_ripple_adder_4bit_0_8;
    aux_level4_ripple_adder_4bit_0_node_3 = aux_ic_input_level4_ripple_adder_4bit_0_3;
    aux_level4_ripple_adder_4bit_0_node_7 = aux_ic_input_level4_ripple_adder_4bit_0_7;
    aux_level4_ripple_adder_4bit_0_node_10 = aux_level4_ripple_adder_4bit_0_node_0;
    aux_level4_ripple_adder_4bit_0_node_12 = aux_level4_ripple_adder_4bit_0_node_4;
    aux_level4_ripple_adder_4bit_0_node_11 = aux_level4_ripple_adder_4bit_0_node_10;
    aux_level4_ripple_adder_4bit_0_node_13 = aux_level4_ripple_adder_4bit_0_node_12;
    aux_level4_ripple_adder_4bit_0_node_18 = aux_level4_ripple_adder_4bit_0_node_1;
    aux_level4_ripple_adder_4bit_0_node_20 = aux_level4_ripple_adder_4bit_0_node_5;
    // IC: BIT 0
    aux_ic_input_level4_ripple_adder_4bit_0_bit_0_9_0 = aux_level4_ripple_adder_4bit_0_node_11;
    aux_ic_input_level4_ripple_adder_4bit_0_bit_0_9_1 = aux_level4_ripple_adder_4bit_0_node_13;
    aux_ic_input_level4_ripple_adder_4bit_0_bit_0_9_2 = aux_level4_ripple_adder_4bit_0_node_8;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_1 = aux_ic_input_level4_ripple_adder_4bit_0_bit_0_9_1;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_0 = aux_ic_input_level4_ripple_adder_4bit_0_bit_0_9_0;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_2 = aux_ic_input_level4_ripple_adder_4bit_0_bit_0_9_2;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_7 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_1;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_5 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_0;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_8 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_7;
    aux_level4_ripple_adder_4bit_0_bit_0_9_xor_3 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_5 ^ aux_level4_ripple_adder_4bit_0_bit_0_9_node_8;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_12 = aux_level4_ripple_adder_4bit_0_bit_0_9_xor_3;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_14 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_2;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_13 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_12;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_15 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_14;
    aux_level4_ripple_adder_4bit_0_bit_0_9_and_11 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_13 && aux_level4_ripple_adder_4bit_0_bit_0_9_node_15;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_6 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_5;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_9 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_7;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_18 = aux_level4_ripple_adder_4bit_0_bit_0_9_and_11;
    aux_level4_ripple_adder_4bit_0_bit_0_9_and_4 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_9 && aux_level4_ripple_adder_4bit_0_bit_0_9_node_6;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_16 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_15;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_19 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_18;
    aux_level4_ripple_adder_4bit_0_bit_0_9_xor_10 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_12 ^ aux_level4_ripple_adder_4bit_0_bit_0_9_node_16;
    aux_level4_ripple_adder_4bit_0_bit_0_9_or_17 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_19 || aux_level4_ripple_adder_4bit_0_bit_0_9_and_4;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_20 = aux_level4_ripple_adder_4bit_0_bit_0_9_xor_10;
    aux_level4_ripple_adder_4bit_0_bit_0_9_node_21 = aux_level4_ripple_adder_4bit_0_bit_0_9_or_17;
    aux_level4_ripple_adder_4bit_0_bit_0_9_sum = aux_level4_ripple_adder_4bit_0_bit_0_9_node_20;
    aux_level4_ripple_adder_4bit_0_bit_0_9_carryout_1 = aux_level4_ripple_adder_4bit_0_bit_0_9_node_21;
    // End IC: BIT 0
    aux_level4_ripple_adder_4bit_0_node_19 = aux_level4_ripple_adder_4bit_0_node_18;
    aux_level4_ripple_adder_4bit_0_node_21 = aux_level4_ripple_adder_4bit_0_node_20;
    aux_level4_ripple_adder_4bit_0_node_26 = aux_level4_ripple_adder_4bit_0_node_2;
    aux_level4_ripple_adder_4bit_0_node_28 = aux_level4_ripple_adder_4bit_0_node_6;
    // IC: BIT 1
    aux_ic_input_level4_ripple_adder_4bit_0_bit_1_17_0 = aux_level4_ripple_adder_4bit_0_node_19;
    aux_ic_input_level4_ripple_adder_4bit_0_bit_1_17_1 = aux_level4_ripple_adder_4bit_0_node_21;
    aux_ic_input_level4_ripple_adder_4bit_0_bit_1_17_2 = aux_level4_ripple_adder_4bit_0_bit_0_9_carryout_1;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_1 = aux_ic_input_level4_ripple_adder_4bit_0_bit_1_17_1;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_0 = aux_ic_input_level4_ripple_adder_4bit_0_bit_1_17_0;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_2 = aux_ic_input_level4_ripple_adder_4bit_0_bit_1_17_2;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_7 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_1;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_5 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_0;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_8 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_7;
    aux_level4_ripple_adder_4bit_0_bit_1_17_xor_3 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_5 ^ aux_level4_ripple_adder_4bit_0_bit_1_17_node_8;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_12 = aux_level4_ripple_adder_4bit_0_bit_1_17_xor_3;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_14 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_2;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_13 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_12;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_15 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_14;
    aux_level4_ripple_adder_4bit_0_bit_1_17_and_11 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_13 && aux_level4_ripple_adder_4bit_0_bit_1_17_node_15;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_6 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_5;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_9 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_7;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_18 = aux_level4_ripple_adder_4bit_0_bit_1_17_and_11;
    aux_level4_ripple_adder_4bit_0_bit_1_17_and_4 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_9 && aux_level4_ripple_adder_4bit_0_bit_1_17_node_6;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_16 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_15;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_19 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_18;
    aux_level4_ripple_adder_4bit_0_bit_1_17_xor_10 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_12 ^ aux_level4_ripple_adder_4bit_0_bit_1_17_node_16;
    aux_level4_ripple_adder_4bit_0_bit_1_17_or_17 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_19 || aux_level4_ripple_adder_4bit_0_bit_1_17_and_4;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_20 = aux_level4_ripple_adder_4bit_0_bit_1_17_xor_10;
    aux_level4_ripple_adder_4bit_0_bit_1_17_node_21 = aux_level4_ripple_adder_4bit_0_bit_1_17_or_17;
    aux_level4_ripple_adder_4bit_0_bit_1_17_sum = aux_level4_ripple_adder_4bit_0_bit_1_17_node_20;
    aux_level4_ripple_adder_4bit_0_bit_1_17_carryout_1 = aux_level4_ripple_adder_4bit_0_bit_1_17_node_21;
    // End IC: BIT 1
    aux_level4_ripple_adder_4bit_0_node_27 = aux_level4_ripple_adder_4bit_0_node_26;
    aux_level4_ripple_adder_4bit_0_node_29 = aux_level4_ripple_adder_4bit_0_node_28;
    aux_level4_ripple_adder_4bit_0_node_34 = aux_level4_ripple_adder_4bit_0_node_3;
    aux_level4_ripple_adder_4bit_0_node_36 = aux_level4_ripple_adder_4bit_0_node_7;
    // IC: BIT 2
    aux_ic_input_level4_ripple_adder_4bit_0_bit_2_25_0 = aux_level4_ripple_adder_4bit_0_node_27;
    aux_ic_input_level4_ripple_adder_4bit_0_bit_2_25_1 = aux_level4_ripple_adder_4bit_0_node_29;
    aux_ic_input_level4_ripple_adder_4bit_0_bit_2_25_2 = aux_level4_ripple_adder_4bit_0_bit_1_17_carryout_1;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_1 = aux_ic_input_level4_ripple_adder_4bit_0_bit_2_25_1;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_0 = aux_ic_input_level4_ripple_adder_4bit_0_bit_2_25_0;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_2 = aux_ic_input_level4_ripple_adder_4bit_0_bit_2_25_2;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_7 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_1;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_5 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_0;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_8 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_7;
    aux_level4_ripple_adder_4bit_0_bit_2_25_xor_3 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_5 ^ aux_level4_ripple_adder_4bit_0_bit_2_25_node_8;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_12 = aux_level4_ripple_adder_4bit_0_bit_2_25_xor_3;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_14 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_2;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_13 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_12;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_15 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_14;
    aux_level4_ripple_adder_4bit_0_bit_2_25_and_11 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_13 && aux_level4_ripple_adder_4bit_0_bit_2_25_node_15;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_6 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_5;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_9 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_7;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_18 = aux_level4_ripple_adder_4bit_0_bit_2_25_and_11;
    aux_level4_ripple_adder_4bit_0_bit_2_25_and_4 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_9 && aux_level4_ripple_adder_4bit_0_bit_2_25_node_6;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_16 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_15;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_19 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_18;
    aux_level4_ripple_adder_4bit_0_bit_2_25_xor_10 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_12 ^ aux_level4_ripple_adder_4bit_0_bit_2_25_node_16;
    aux_level4_ripple_adder_4bit_0_bit_2_25_or_17 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_19 || aux_level4_ripple_adder_4bit_0_bit_2_25_and_4;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_20 = aux_level4_ripple_adder_4bit_0_bit_2_25_xor_10;
    aux_level4_ripple_adder_4bit_0_bit_2_25_node_21 = aux_level4_ripple_adder_4bit_0_bit_2_25_or_17;
    aux_level4_ripple_adder_4bit_0_bit_2_25_sum = aux_level4_ripple_adder_4bit_0_bit_2_25_node_20;
    aux_level4_ripple_adder_4bit_0_bit_2_25_carryout_1 = aux_level4_ripple_adder_4bit_0_bit_2_25_node_21;
    // End IC: BIT 2
    aux_level4_ripple_adder_4bit_0_node_35 = aux_level4_ripple_adder_4bit_0_node_34;
    aux_level4_ripple_adder_4bit_0_node_37 = aux_level4_ripple_adder_4bit_0_node_36;
    // IC: BIT 3
    aux_ic_input_level4_ripple_adder_4bit_0_bit_3_33_0 = aux_level4_ripple_adder_4bit_0_node_35;
    aux_ic_input_level4_ripple_adder_4bit_0_bit_3_33_1 = aux_level4_ripple_adder_4bit_0_node_37;
    aux_ic_input_level4_ripple_adder_4bit_0_bit_3_33_2 = aux_level4_ripple_adder_4bit_0_bit_2_25_carryout_1;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_1 = aux_ic_input_level4_ripple_adder_4bit_0_bit_3_33_1;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_0 = aux_ic_input_level4_ripple_adder_4bit_0_bit_3_33_0;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_2 = aux_ic_input_level4_ripple_adder_4bit_0_bit_3_33_2;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_7 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_1;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_5 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_0;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_8 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_7;
    aux_level4_ripple_adder_4bit_0_bit_3_33_xor_3 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_5 ^ aux_level4_ripple_adder_4bit_0_bit_3_33_node_8;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_12 = aux_level4_ripple_adder_4bit_0_bit_3_33_xor_3;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_14 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_2;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_13 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_12;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_15 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_14;
    aux_level4_ripple_adder_4bit_0_bit_3_33_and_11 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_13 && aux_level4_ripple_adder_4bit_0_bit_3_33_node_15;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_6 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_5;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_9 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_7;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_18 = aux_level4_ripple_adder_4bit_0_bit_3_33_and_11;
    aux_level4_ripple_adder_4bit_0_bit_3_33_and_4 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_9 && aux_level4_ripple_adder_4bit_0_bit_3_33_node_6;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_16 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_15;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_19 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_18;
    aux_level4_ripple_adder_4bit_0_bit_3_33_xor_10 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_12 ^ aux_level4_ripple_adder_4bit_0_bit_3_33_node_16;
    aux_level4_ripple_adder_4bit_0_bit_3_33_or_17 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_19 || aux_level4_ripple_adder_4bit_0_bit_3_33_and_4;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_20 = aux_level4_ripple_adder_4bit_0_bit_3_33_xor_10;
    aux_level4_ripple_adder_4bit_0_bit_3_33_node_21 = aux_level4_ripple_adder_4bit_0_bit_3_33_or_17;
    aux_level4_ripple_adder_4bit_0_bit_3_33_sum = aux_level4_ripple_adder_4bit_0_bit_3_33_node_20;
    aux_level4_ripple_adder_4bit_0_bit_3_33_carryout_1 = aux_level4_ripple_adder_4bit_0_bit_3_33_node_21;
    // End IC: BIT 3
    aux_level4_ripple_adder_4bit_0_node_15 = aux_level4_ripple_adder_4bit_0_bit_0_9_sum;
    aux_level4_ripple_adder_4bit_0_node_23 = aux_level4_ripple_adder_4bit_0_bit_1_17_sum;
    aux_level4_ripple_adder_4bit_0_node_31 = aux_level4_ripple_adder_4bit_0_bit_2_25_sum;
    aux_level4_ripple_adder_4bit_0_node_39 = aux_level4_ripple_adder_4bit_0_bit_3_33_sum;
    aux_level4_ripple_adder_4bit_0_node_42 = aux_level4_ripple_adder_4bit_0_bit_3_33_carryout_1;
    aux_level4_ripple_adder_4bit_0_node_16 = aux_level4_ripple_adder_4bit_0_node_15;
    aux_level4_ripple_adder_4bit_0_node_24 = aux_level4_ripple_adder_4bit_0_node_23;
    aux_level4_ripple_adder_4bit_0_node_32 = aux_level4_ripple_adder_4bit_0_node_31;
    aux_level4_ripple_adder_4bit_0_node_40 = aux_level4_ripple_adder_4bit_0_node_39;
    aux_level4_ripple_adder_4bit_0_node_43 = aux_level4_ripple_adder_4bit_0_node_42;
    aux_level4_ripple_adder_4bit_0_node_14 = aux_level4_ripple_adder_4bit_0_node_16;
    aux_level4_ripple_adder_4bit_0_node_22 = aux_level4_ripple_adder_4bit_0_node_24;
    aux_level4_ripple_adder_4bit_0_node_30 = aux_level4_ripple_adder_4bit_0_node_32;
    aux_level4_ripple_adder_4bit_0_node_38 = aux_level4_ripple_adder_4bit_0_node_40;
    aux_level4_ripple_adder_4bit_0_node_41 = aux_level4_ripple_adder_4bit_0_node_43;
    aux_level4_ripple_adder_4bit_0_sum0 = aux_level4_ripple_adder_4bit_0_node_14;
    aux_level4_ripple_adder_4bit_0_sum1_1 = aux_level4_ripple_adder_4bit_0_node_22;
    aux_level4_ripple_adder_4bit_0_sum2_2 = aux_level4_ripple_adder_4bit_0_node_30;
    aux_level4_ripple_adder_4bit_0_sum3_3 = aux_level4_ripple_adder_4bit_0_node_38;
    aux_level4_ripple_adder_4bit_0_carryout_4 = aux_level4_ripple_adder_4bit_0_node_41;
    // End IC: LEVEL4_RIPPLE_ADDER_4BIT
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

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level4_ripple_adder_4bit_0_sum0);
    digitalWrite(led2_1, aux_level4_ripple_adder_4bit_0_sum1_1);
    digitalWrite(led3_1, aux_level4_ripple_adder_4bit_0_sum2_2);
    digitalWrite(led4_1, aux_level4_ripple_adder_4bit_0_sum3_3);
    digitalWrite(led5_1, aux_level4_ripple_adder_4bit_0_carryout_4);
}
