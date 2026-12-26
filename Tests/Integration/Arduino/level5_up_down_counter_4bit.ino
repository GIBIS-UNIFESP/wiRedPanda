// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 8/18 pins
//


#include <elapsedMillis.h>
/* ========= Inputs ========== */
const int input_switch1 = A0;
const int input_switch2 = A1;
const int input_switch3 = A2;
const int input_switch4 = A3;

/* ========= Outputs ========== */
const int led1_1 = A4;
const int led2_1 = A5;
const int led3_1 = 2;
const int led4_1 = 3;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
// IC: LEVEL5_UP_DOWN_COUNTER_4BIT
bool aux_level5_up_down_counter_4bit_0_q0 = LOW;
bool aux_level5_up_down_counter_4bit_0_q1_1 = LOW;
bool aux_level5_up_down_counter_4bit_0_q2_2 = LOW;
bool aux_level5_up_down_counter_4bit_0_q3_3 = LOW;
bool aux_level5_up_down_counter_4bit_0_node_0 = LOW;
bool aux_level5_up_down_counter_4bit_0_node_1 = LOW;
bool aux_level5_up_down_counter_4bit_0_node_2 = LOW;
bool aux_level5_up_down_counter_4bit_0_node_3 = LOW;
bool aux_level5_up_down_counter_4bit_0_xnor_4 = LOW;
bool aux_level5_up_down_counter_4bit_0_xnor_5 = LOW;
bool aux_level5_up_down_counter_4bit_0_xnor_6 = LOW;
bool aux_level5_up_down_counter_4bit_0_and_7 = LOW;
bool aux_level5_up_down_counter_4bit_0_and_8 = LOW;
bool aux_level5_up_down_counter_4bit_0_and_9 = LOW;
bool aux_level5_up_down_counter_4bit_0_xor_10 = LOW;
bool aux_level5_up_down_counter_4bit_0_xor_11 = LOW;
bool aux_level5_up_down_counter_4bit_0_xor_12 = LOW;
bool aux_level5_up_down_counter_4bit_0_xor_13 = LOW;
bool aux_level5_up_down_counter_4bit_0_not_14 = LOW;
bool aux_level5_up_down_counter_4bit_0_node_16 = LOW;
bool aux_level5_up_down_counter_4bit_0_node_17 = LOW;
bool aux_level5_up_down_counter_4bit_0_node_18 = LOW;
bool aux_level5_up_down_counter_4bit_0_node_19 = LOW;
// IC: FF0
bool aux_level5_up_down_counter_4bit_0_ff0_20_q = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_q_bar_1 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_node_0 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_node_1 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_node_2 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_node_3 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_not_4 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_not_5 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_not_6 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_or_7 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_or_8 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_or_9 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_or_10 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_not_11 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_and_12 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_and_13 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_nor_14 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_nor_15 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_and_16 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_and_17 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_nor_18 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_nor_19 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_node_20 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff0_20_node_21 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff0_20_0 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff0_20_1 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff0_20_2 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff0_20_3 = LOW;
// End IC: FF0
// IC: FF1
bool aux_level5_up_down_counter_4bit_0_ff1_21_q = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_q_bar_1 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_node_0 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_node_1 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_node_2 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_node_3 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_not_4 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_not_5 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_not_6 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_or_7 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_or_8 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_or_9 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_or_10 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_not_11 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_and_12 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_and_13 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_nor_14 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_nor_15 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_and_16 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_and_17 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_nor_18 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_nor_19 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_node_20 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff1_21_node_21 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff1_21_0 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff1_21_1 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff1_21_2 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff1_21_3 = LOW;
// End IC: FF1
// IC: FF2
bool aux_level5_up_down_counter_4bit_0_ff2_22_q = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_q_bar_1 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_node_0 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_node_1 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_node_2 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_node_3 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_not_4 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_not_5 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_not_6 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_or_7 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_or_8 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_or_9 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_or_10 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_not_11 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_and_12 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_and_13 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_nor_14 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_nor_15 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_and_16 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_and_17 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_nor_18 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_nor_19 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_node_20 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff2_22_node_21 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff2_22_0 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff2_22_1 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff2_22_2 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff2_22_3 = LOW;
// End IC: FF2
// IC: FF3
bool aux_level5_up_down_counter_4bit_0_ff3_23_q = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_q_bar_1 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_node_0 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_node_1 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_node_2 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_node_3 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_not_4 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_not_5 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_not_6 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_or_7 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_or_8 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_or_9 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_or_10 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_not_11 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_and_12 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_and_13 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_nor_14 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_nor_15 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_and_16 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_and_17 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_nor_18 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_nor_19 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_node_20 = LOW;
bool aux_level5_up_down_counter_4bit_0_ff3_23_node_21 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff3_23_0 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff3_23_1 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff3_23_2 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_ff3_23_3 = LOW;
// End IC: FF3
bool aux_ic_input_level5_up_down_counter_4bit_0_0 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_1 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_2 = LOW;
bool aux_ic_input_level5_up_down_counter_4bit_0_3 = LOW;
// End IC: LEVEL5_UP_DOWN_COUNTER_4BIT

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL5_UP_DOWN_COUNTER_4BIT
    aux_ic_input_level5_up_down_counter_4bit_0_0 = input_switch1_val;
    aux_ic_input_level5_up_down_counter_4bit_0_1 = input_switch2_val;
    aux_ic_input_level5_up_down_counter_4bit_0_2 = input_switch3_val;
    aux_ic_input_level5_up_down_counter_4bit_0_3 = input_switch4_val;
    aux_level5_up_down_counter_4bit_0_node_3 = aux_ic_input_level5_up_down_counter_4bit_0_3;
    aux_level5_up_down_counter_4bit_0_node_0 = aux_ic_input_level5_up_down_counter_4bit_0_0;
    aux_level5_up_down_counter_4bit_0_node_1 = aux_ic_input_level5_up_down_counter_4bit_0_1;
    aux_level5_up_down_counter_4bit_0_node_2 = aux_ic_input_level5_up_down_counter_4bit_0_2;
    aux_level5_up_down_counter_4bit_0_not_14 = !aux_level5_up_down_counter_4bit_0_node_3;
    // IC: FF0
    aux_ic_input_level5_up_down_counter_4bit_0_ff0_20_0 = aux_level5_up_down_counter_4bit_0_xor_10;
    aux_ic_input_level5_up_down_counter_4bit_0_ff0_20_1 = aux_level5_up_down_counter_4bit_0_node_0;
    aux_ic_input_level5_up_down_counter_4bit_0_ff0_20_2 = HIGH;
    aux_ic_input_level5_up_down_counter_4bit_0_ff0_20_3 = aux_level5_up_down_counter_4bit_0_not_14;
    aux_level5_up_down_counter_4bit_0_ff0_20_node_0 = aux_ic_input_level5_up_down_counter_4bit_0_ff0_20_0;
    aux_level5_up_down_counter_4bit_0_ff0_20_node_2 = aux_ic_input_level5_up_down_counter_4bit_0_ff0_20_2;
    aux_level5_up_down_counter_4bit_0_ff0_20_node_1 = aux_ic_input_level5_up_down_counter_4bit_0_ff0_20_1;
    aux_level5_up_down_counter_4bit_0_ff0_20_node_3 = aux_ic_input_level5_up_down_counter_4bit_0_ff0_20_3;
    aux_level5_up_down_counter_4bit_0_ff0_20_not_4 = !aux_level5_up_down_counter_4bit_0_ff0_20_node_1;
    aux_level5_up_down_counter_4bit_0_ff0_20_not_5 = !aux_level5_up_down_counter_4bit_0_ff0_20_node_2;
    aux_level5_up_down_counter_4bit_0_ff0_20_and_12 = aux_level5_up_down_counter_4bit_0_ff0_20_node_0 && aux_level5_up_down_counter_4bit_0_ff0_20_not_4;
    aux_level5_up_down_counter_4bit_0_ff0_20_or_10 = aux_level5_up_down_counter_4bit_0_ff0_20_and_12 || aux_level5_up_down_counter_4bit_0_ff0_20_not_5;
    aux_level5_up_down_counter_4bit_0_ff0_20_nor_15 = !(aux_level5_up_down_counter_4bit_0_ff0_20_or_10 || aux_level5_up_down_counter_4bit_0_ff0_20_nor_14);
    aux_level5_up_down_counter_4bit_0_ff0_20_not_6 = !aux_level5_up_down_counter_4bit_0_ff0_20_node_3;
    aux_level5_up_down_counter_4bit_0_ff0_20_not_11 = !aux_level5_up_down_counter_4bit_0_ff0_20_node_0;
    aux_level5_up_down_counter_4bit_0_ff0_20_and_17 = aux_level5_up_down_counter_4bit_0_ff0_20_nor_15 && aux_level5_up_down_counter_4bit_0_ff0_20_node_1;
    aux_level5_up_down_counter_4bit_0_ff0_20_or_7 = aux_level5_up_down_counter_4bit_0_ff0_20_and_17 || aux_level5_up_down_counter_4bit_0_ff0_20_not_6;
    aux_level5_up_down_counter_4bit_0_ff0_20_and_13 = aux_level5_up_down_counter_4bit_0_ff0_20_not_11 && aux_level5_up_down_counter_4bit_0_ff0_20_not_4;
    aux_level5_up_down_counter_4bit_0_ff0_20_and_16 = aux_level5_up_down_counter_4bit_0_ff0_20_nor_14 && aux_level5_up_down_counter_4bit_0_ff0_20_node_1;
    aux_level5_up_down_counter_4bit_0_ff0_20_or_8 = aux_level5_up_down_counter_4bit_0_ff0_20_and_16 || aux_level5_up_down_counter_4bit_0_ff0_20_not_5;
    aux_level5_up_down_counter_4bit_0_ff0_20_or_9 = aux_level5_up_down_counter_4bit_0_ff0_20_and_13 || aux_level5_up_down_counter_4bit_0_ff0_20_not_6;
    aux_level5_up_down_counter_4bit_0_ff0_20_nor_18 = !(aux_level5_up_down_counter_4bit_0_ff0_20_or_7 || aux_level5_up_down_counter_4bit_0_ff0_20_nor_19);
    aux_level5_up_down_counter_4bit_0_ff0_20_nor_14 = !(aux_level5_up_down_counter_4bit_0_ff0_20_or_9 || aux_level5_up_down_counter_4bit_0_ff0_20_nor_15);
    aux_level5_up_down_counter_4bit_0_ff0_20_nor_19 = !(aux_level5_up_down_counter_4bit_0_ff0_20_or_8 || aux_level5_up_down_counter_4bit_0_ff0_20_nor_18);
    aux_level5_up_down_counter_4bit_0_ff0_20_node_20 = aux_level5_up_down_counter_4bit_0_ff0_20_nor_18;
    aux_level5_up_down_counter_4bit_0_ff0_20_node_21 = aux_level5_up_down_counter_4bit_0_ff0_20_nor_19;
    aux_level5_up_down_counter_4bit_0_ff0_20_q = aux_level5_up_down_counter_4bit_0_ff0_20_node_20;
    aux_level5_up_down_counter_4bit_0_ff0_20_q_bar_1 = aux_level5_up_down_counter_4bit_0_ff0_20_node_21;
    // End IC: FF0
    aux_level5_up_down_counter_4bit_0_xnor_4 = !(aux_level5_up_down_counter_4bit_0_ff0_20_q ^ aux_level5_up_down_counter_4bit_0_node_1);
    // IC: FF1
    aux_ic_input_level5_up_down_counter_4bit_0_ff1_21_0 = aux_level5_up_down_counter_4bit_0_xor_11;
    aux_ic_input_level5_up_down_counter_4bit_0_ff1_21_1 = aux_level5_up_down_counter_4bit_0_node_0;
    aux_ic_input_level5_up_down_counter_4bit_0_ff1_21_2 = HIGH;
    aux_ic_input_level5_up_down_counter_4bit_0_ff1_21_3 = aux_level5_up_down_counter_4bit_0_not_14;
    aux_level5_up_down_counter_4bit_0_ff1_21_node_0 = aux_ic_input_level5_up_down_counter_4bit_0_ff1_21_0;
    aux_level5_up_down_counter_4bit_0_ff1_21_node_2 = aux_ic_input_level5_up_down_counter_4bit_0_ff1_21_2;
    aux_level5_up_down_counter_4bit_0_ff1_21_node_1 = aux_ic_input_level5_up_down_counter_4bit_0_ff1_21_1;
    aux_level5_up_down_counter_4bit_0_ff1_21_node_3 = aux_ic_input_level5_up_down_counter_4bit_0_ff1_21_3;
    aux_level5_up_down_counter_4bit_0_ff1_21_not_4 = !aux_level5_up_down_counter_4bit_0_ff1_21_node_1;
    aux_level5_up_down_counter_4bit_0_ff1_21_not_5 = !aux_level5_up_down_counter_4bit_0_ff1_21_node_2;
    aux_level5_up_down_counter_4bit_0_ff1_21_and_12 = aux_level5_up_down_counter_4bit_0_ff1_21_node_0 && aux_level5_up_down_counter_4bit_0_ff1_21_not_4;
    aux_level5_up_down_counter_4bit_0_ff1_21_or_10 = aux_level5_up_down_counter_4bit_0_ff1_21_and_12 || aux_level5_up_down_counter_4bit_0_ff1_21_not_5;
    aux_level5_up_down_counter_4bit_0_ff1_21_nor_15 = !(aux_level5_up_down_counter_4bit_0_ff1_21_or_10 || aux_level5_up_down_counter_4bit_0_ff1_21_nor_14);
    aux_level5_up_down_counter_4bit_0_ff1_21_not_6 = !aux_level5_up_down_counter_4bit_0_ff1_21_node_3;
    aux_level5_up_down_counter_4bit_0_ff1_21_not_11 = !aux_level5_up_down_counter_4bit_0_ff1_21_node_0;
    aux_level5_up_down_counter_4bit_0_ff1_21_and_17 = aux_level5_up_down_counter_4bit_0_ff1_21_nor_15 && aux_level5_up_down_counter_4bit_0_ff1_21_node_1;
    aux_level5_up_down_counter_4bit_0_ff1_21_or_7 = aux_level5_up_down_counter_4bit_0_ff1_21_and_17 || aux_level5_up_down_counter_4bit_0_ff1_21_not_6;
    aux_level5_up_down_counter_4bit_0_ff1_21_and_13 = aux_level5_up_down_counter_4bit_0_ff1_21_not_11 && aux_level5_up_down_counter_4bit_0_ff1_21_not_4;
    aux_level5_up_down_counter_4bit_0_ff1_21_and_16 = aux_level5_up_down_counter_4bit_0_ff1_21_nor_14 && aux_level5_up_down_counter_4bit_0_ff1_21_node_1;
    aux_level5_up_down_counter_4bit_0_ff1_21_or_8 = aux_level5_up_down_counter_4bit_0_ff1_21_and_16 || aux_level5_up_down_counter_4bit_0_ff1_21_not_5;
    aux_level5_up_down_counter_4bit_0_ff1_21_or_9 = aux_level5_up_down_counter_4bit_0_ff1_21_and_13 || aux_level5_up_down_counter_4bit_0_ff1_21_not_6;
    aux_level5_up_down_counter_4bit_0_ff1_21_nor_18 = !(aux_level5_up_down_counter_4bit_0_ff1_21_or_7 || aux_level5_up_down_counter_4bit_0_ff1_21_nor_19);
    aux_level5_up_down_counter_4bit_0_ff1_21_nor_14 = !(aux_level5_up_down_counter_4bit_0_ff1_21_or_9 || aux_level5_up_down_counter_4bit_0_ff1_21_nor_15);
    aux_level5_up_down_counter_4bit_0_ff1_21_nor_19 = !(aux_level5_up_down_counter_4bit_0_ff1_21_or_8 || aux_level5_up_down_counter_4bit_0_ff1_21_nor_18);
    aux_level5_up_down_counter_4bit_0_ff1_21_node_20 = aux_level5_up_down_counter_4bit_0_ff1_21_nor_18;
    aux_level5_up_down_counter_4bit_0_ff1_21_node_21 = aux_level5_up_down_counter_4bit_0_ff1_21_nor_19;
    aux_level5_up_down_counter_4bit_0_ff1_21_q = aux_level5_up_down_counter_4bit_0_ff1_21_node_20;
    aux_level5_up_down_counter_4bit_0_ff1_21_q_bar_1 = aux_level5_up_down_counter_4bit_0_ff1_21_node_21;
    // End IC: FF1
    aux_level5_up_down_counter_4bit_0_xnor_5 = !(aux_level5_up_down_counter_4bit_0_ff1_21_q ^ aux_level5_up_down_counter_4bit_0_node_1);
    aux_level5_up_down_counter_4bit_0_and_7 = aux_level5_up_down_counter_4bit_0_node_2 && aux_level5_up_down_counter_4bit_0_xnor_4;
    // IC: FF2
    aux_ic_input_level5_up_down_counter_4bit_0_ff2_22_0 = aux_level5_up_down_counter_4bit_0_xor_12;
    aux_ic_input_level5_up_down_counter_4bit_0_ff2_22_1 = aux_level5_up_down_counter_4bit_0_node_0;
    aux_ic_input_level5_up_down_counter_4bit_0_ff2_22_2 = HIGH;
    aux_ic_input_level5_up_down_counter_4bit_0_ff2_22_3 = aux_level5_up_down_counter_4bit_0_not_14;
    aux_level5_up_down_counter_4bit_0_ff2_22_node_0 = aux_ic_input_level5_up_down_counter_4bit_0_ff2_22_0;
    aux_level5_up_down_counter_4bit_0_ff2_22_node_2 = aux_ic_input_level5_up_down_counter_4bit_0_ff2_22_2;
    aux_level5_up_down_counter_4bit_0_ff2_22_node_1 = aux_ic_input_level5_up_down_counter_4bit_0_ff2_22_1;
    aux_level5_up_down_counter_4bit_0_ff2_22_node_3 = aux_ic_input_level5_up_down_counter_4bit_0_ff2_22_3;
    aux_level5_up_down_counter_4bit_0_ff2_22_not_4 = !aux_level5_up_down_counter_4bit_0_ff2_22_node_1;
    aux_level5_up_down_counter_4bit_0_ff2_22_not_5 = !aux_level5_up_down_counter_4bit_0_ff2_22_node_2;
    aux_level5_up_down_counter_4bit_0_ff2_22_and_12 = aux_level5_up_down_counter_4bit_0_ff2_22_node_0 && aux_level5_up_down_counter_4bit_0_ff2_22_not_4;
    aux_level5_up_down_counter_4bit_0_ff2_22_or_10 = aux_level5_up_down_counter_4bit_0_ff2_22_and_12 || aux_level5_up_down_counter_4bit_0_ff2_22_not_5;
    aux_level5_up_down_counter_4bit_0_ff2_22_nor_15 = !(aux_level5_up_down_counter_4bit_0_ff2_22_or_10 || aux_level5_up_down_counter_4bit_0_ff2_22_nor_14);
    aux_level5_up_down_counter_4bit_0_ff2_22_not_6 = !aux_level5_up_down_counter_4bit_0_ff2_22_node_3;
    aux_level5_up_down_counter_4bit_0_ff2_22_not_11 = !aux_level5_up_down_counter_4bit_0_ff2_22_node_0;
    aux_level5_up_down_counter_4bit_0_ff2_22_and_17 = aux_level5_up_down_counter_4bit_0_ff2_22_nor_15 && aux_level5_up_down_counter_4bit_0_ff2_22_node_1;
    aux_level5_up_down_counter_4bit_0_ff2_22_or_7 = aux_level5_up_down_counter_4bit_0_ff2_22_and_17 || aux_level5_up_down_counter_4bit_0_ff2_22_not_6;
    aux_level5_up_down_counter_4bit_0_ff2_22_and_13 = aux_level5_up_down_counter_4bit_0_ff2_22_not_11 && aux_level5_up_down_counter_4bit_0_ff2_22_not_4;
    aux_level5_up_down_counter_4bit_0_ff2_22_and_16 = aux_level5_up_down_counter_4bit_0_ff2_22_nor_14 && aux_level5_up_down_counter_4bit_0_ff2_22_node_1;
    aux_level5_up_down_counter_4bit_0_ff2_22_or_8 = aux_level5_up_down_counter_4bit_0_ff2_22_and_16 || aux_level5_up_down_counter_4bit_0_ff2_22_not_5;
    aux_level5_up_down_counter_4bit_0_ff2_22_or_9 = aux_level5_up_down_counter_4bit_0_ff2_22_and_13 || aux_level5_up_down_counter_4bit_0_ff2_22_not_6;
    aux_level5_up_down_counter_4bit_0_ff2_22_nor_18 = !(aux_level5_up_down_counter_4bit_0_ff2_22_or_7 || aux_level5_up_down_counter_4bit_0_ff2_22_nor_19);
    aux_level5_up_down_counter_4bit_0_ff2_22_nor_14 = !(aux_level5_up_down_counter_4bit_0_ff2_22_or_9 || aux_level5_up_down_counter_4bit_0_ff2_22_nor_15);
    aux_level5_up_down_counter_4bit_0_ff2_22_nor_19 = !(aux_level5_up_down_counter_4bit_0_ff2_22_or_8 || aux_level5_up_down_counter_4bit_0_ff2_22_nor_18);
    aux_level5_up_down_counter_4bit_0_ff2_22_node_20 = aux_level5_up_down_counter_4bit_0_ff2_22_nor_18;
    aux_level5_up_down_counter_4bit_0_ff2_22_node_21 = aux_level5_up_down_counter_4bit_0_ff2_22_nor_19;
    aux_level5_up_down_counter_4bit_0_ff2_22_q = aux_level5_up_down_counter_4bit_0_ff2_22_node_20;
    aux_level5_up_down_counter_4bit_0_ff2_22_q_bar_1 = aux_level5_up_down_counter_4bit_0_ff2_22_node_21;
    // End IC: FF2
    aux_level5_up_down_counter_4bit_0_xnor_6 = !(aux_level5_up_down_counter_4bit_0_ff2_22_q ^ aux_level5_up_down_counter_4bit_0_node_1);
    aux_level5_up_down_counter_4bit_0_and_8 = aux_level5_up_down_counter_4bit_0_and_7 && aux_level5_up_down_counter_4bit_0_xnor_5;
    aux_level5_up_down_counter_4bit_0_and_9 = aux_level5_up_down_counter_4bit_0_and_8 && aux_level5_up_down_counter_4bit_0_xnor_6;
    // IC: FF3
    aux_ic_input_level5_up_down_counter_4bit_0_ff3_23_0 = aux_level5_up_down_counter_4bit_0_xor_13;
    aux_ic_input_level5_up_down_counter_4bit_0_ff3_23_1 = aux_level5_up_down_counter_4bit_0_node_0;
    aux_ic_input_level5_up_down_counter_4bit_0_ff3_23_2 = HIGH;
    aux_ic_input_level5_up_down_counter_4bit_0_ff3_23_3 = aux_level5_up_down_counter_4bit_0_not_14;
    aux_level5_up_down_counter_4bit_0_ff3_23_node_0 = aux_ic_input_level5_up_down_counter_4bit_0_ff3_23_0;
    aux_level5_up_down_counter_4bit_0_ff3_23_node_2 = aux_ic_input_level5_up_down_counter_4bit_0_ff3_23_2;
    aux_level5_up_down_counter_4bit_0_ff3_23_node_1 = aux_ic_input_level5_up_down_counter_4bit_0_ff3_23_1;
    aux_level5_up_down_counter_4bit_0_ff3_23_node_3 = aux_ic_input_level5_up_down_counter_4bit_0_ff3_23_3;
    aux_level5_up_down_counter_4bit_0_ff3_23_not_4 = !aux_level5_up_down_counter_4bit_0_ff3_23_node_1;
    aux_level5_up_down_counter_4bit_0_ff3_23_not_5 = !aux_level5_up_down_counter_4bit_0_ff3_23_node_2;
    aux_level5_up_down_counter_4bit_0_ff3_23_and_12 = aux_level5_up_down_counter_4bit_0_ff3_23_node_0 && aux_level5_up_down_counter_4bit_0_ff3_23_not_4;
    aux_level5_up_down_counter_4bit_0_ff3_23_or_10 = aux_level5_up_down_counter_4bit_0_ff3_23_and_12 || aux_level5_up_down_counter_4bit_0_ff3_23_not_5;
    aux_level5_up_down_counter_4bit_0_ff3_23_nor_15 = !(aux_level5_up_down_counter_4bit_0_ff3_23_or_10 || aux_level5_up_down_counter_4bit_0_ff3_23_nor_14);
    aux_level5_up_down_counter_4bit_0_ff3_23_not_6 = !aux_level5_up_down_counter_4bit_0_ff3_23_node_3;
    aux_level5_up_down_counter_4bit_0_ff3_23_not_11 = !aux_level5_up_down_counter_4bit_0_ff3_23_node_0;
    aux_level5_up_down_counter_4bit_0_ff3_23_and_17 = aux_level5_up_down_counter_4bit_0_ff3_23_nor_15 && aux_level5_up_down_counter_4bit_0_ff3_23_node_1;
    aux_level5_up_down_counter_4bit_0_ff3_23_or_7 = aux_level5_up_down_counter_4bit_0_ff3_23_and_17 || aux_level5_up_down_counter_4bit_0_ff3_23_not_6;
    aux_level5_up_down_counter_4bit_0_ff3_23_and_13 = aux_level5_up_down_counter_4bit_0_ff3_23_not_11 && aux_level5_up_down_counter_4bit_0_ff3_23_not_4;
    aux_level5_up_down_counter_4bit_0_ff3_23_and_16 = aux_level5_up_down_counter_4bit_0_ff3_23_nor_14 && aux_level5_up_down_counter_4bit_0_ff3_23_node_1;
    aux_level5_up_down_counter_4bit_0_ff3_23_or_8 = aux_level5_up_down_counter_4bit_0_ff3_23_and_16 || aux_level5_up_down_counter_4bit_0_ff3_23_not_5;
    aux_level5_up_down_counter_4bit_0_ff3_23_or_9 = aux_level5_up_down_counter_4bit_0_ff3_23_and_13 || aux_level5_up_down_counter_4bit_0_ff3_23_not_6;
    aux_level5_up_down_counter_4bit_0_ff3_23_nor_18 = !(aux_level5_up_down_counter_4bit_0_ff3_23_or_7 || aux_level5_up_down_counter_4bit_0_ff3_23_nor_19);
    aux_level5_up_down_counter_4bit_0_ff3_23_nor_14 = !(aux_level5_up_down_counter_4bit_0_ff3_23_or_9 || aux_level5_up_down_counter_4bit_0_ff3_23_nor_15);
    aux_level5_up_down_counter_4bit_0_ff3_23_nor_19 = !(aux_level5_up_down_counter_4bit_0_ff3_23_or_8 || aux_level5_up_down_counter_4bit_0_ff3_23_nor_18);
    aux_level5_up_down_counter_4bit_0_ff3_23_node_20 = aux_level5_up_down_counter_4bit_0_ff3_23_nor_18;
    aux_level5_up_down_counter_4bit_0_ff3_23_node_21 = aux_level5_up_down_counter_4bit_0_ff3_23_nor_19;
    aux_level5_up_down_counter_4bit_0_ff3_23_q = aux_level5_up_down_counter_4bit_0_ff3_23_node_20;
    aux_level5_up_down_counter_4bit_0_ff3_23_q_bar_1 = aux_level5_up_down_counter_4bit_0_ff3_23_node_21;
    // End IC: FF3
    aux_level5_up_down_counter_4bit_0_xor_10 = aux_level5_up_down_counter_4bit_0_ff0_20_q ^ aux_level5_up_down_counter_4bit_0_node_2;
    aux_level5_up_down_counter_4bit_0_xor_11 = aux_level5_up_down_counter_4bit_0_ff1_21_q ^ aux_level5_up_down_counter_4bit_0_and_7;
    aux_level5_up_down_counter_4bit_0_xor_12 = aux_level5_up_down_counter_4bit_0_ff2_22_q ^ aux_level5_up_down_counter_4bit_0_and_8;
    aux_level5_up_down_counter_4bit_0_xor_13 = aux_level5_up_down_counter_4bit_0_ff3_23_q ^ aux_level5_up_down_counter_4bit_0_and_9;
    aux_level5_up_down_counter_4bit_0_node_16 = aux_level5_up_down_counter_4bit_0_ff0_20_q;
    aux_level5_up_down_counter_4bit_0_node_17 = aux_level5_up_down_counter_4bit_0_ff1_21_q;
    aux_level5_up_down_counter_4bit_0_node_18 = aux_level5_up_down_counter_4bit_0_ff2_22_q;
    aux_level5_up_down_counter_4bit_0_node_19 = aux_level5_up_down_counter_4bit_0_ff3_23_q;
    aux_level5_up_down_counter_4bit_0_q0 = aux_level5_up_down_counter_4bit_0_node_16;
    aux_level5_up_down_counter_4bit_0_q1_1 = aux_level5_up_down_counter_4bit_0_node_17;
    aux_level5_up_down_counter_4bit_0_q2_2 = aux_level5_up_down_counter_4bit_0_node_18;
    aux_level5_up_down_counter_4bit_0_q3_3 = aux_level5_up_down_counter_4bit_0_node_19;
    // End IC: LEVEL5_UP_DOWN_COUNTER_4BIT
}

void loop() {
    // Reading input data //.
    input_switch1_val = digitalRead(input_switch1);
    input_switch2_val = digitalRead(input_switch2);
    input_switch3_val = digitalRead(input_switch3);
    input_switch4_val = digitalRead(input_switch4);

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level5_up_down_counter_4bit_0_q0);
    digitalWrite(led2_1, aux_level5_up_down_counter_4bit_0_q1_1);
    digitalWrite(led3_1, aux_level5_up_down_counter_4bit_0_q2_2);
    digitalWrite(led4_1, aux_level5_up_down_counter_4bit_0_q3_3);
}
