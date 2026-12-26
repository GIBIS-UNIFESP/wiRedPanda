// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 6/18 pins
//


#include <elapsedMillis.h>
/* ========= Inputs ========== */
const int input_switch1 = A0;
const int input_switch2 = A1;

/* ========= Outputs ========== */
const int led1_1 = A2;
const int led2_1 = A3;
const int led3_1 = A4;
const int led4_1 = A5;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
// IC: LEVEL4_SHIFT_REGISTER_SIPO
bool aux_level4_shift_register_sipo_0_q0 = LOW;
bool aux_level4_shift_register_sipo_0_q1_1 = LOW;
bool aux_level4_shift_register_sipo_0_q2_2 = LOW;
bool aux_level4_shift_register_sipo_0_q3_3 = LOW;
bool aux_level4_shift_register_sipo_0_node_0 = LOW;
bool aux_level4_shift_register_sipo_0_node_1 = LOW;
// IC: FF0
bool aux_level4_shift_register_sipo_0_ff0_3_q = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_q_bar_1 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_node_0 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_node_1 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_node_2 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_node_3 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_not_4 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_not_5 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_not_6 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_or_7 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_or_8 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_or_9 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_or_10 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_not_11 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_and_12 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_and_13 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_nor_14 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_nor_15 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_and_16 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_and_17 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_nor_18 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_nor_19 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_node_20 = LOW;
bool aux_level4_shift_register_sipo_0_ff0_3_node_21 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff0_3_0 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff0_3_1 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff0_3_2 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff0_3_3 = LOW;
// End IC: FF0
bool aux_level4_shift_register_sipo_0_node_4 = LOW;
// IC: FF1
bool aux_level4_shift_register_sipo_0_ff1_5_q = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_q_bar_1 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_node_0 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_node_1 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_node_2 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_node_3 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_not_4 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_not_5 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_not_6 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_or_7 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_or_8 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_or_9 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_or_10 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_not_11 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_and_12 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_and_13 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_nor_14 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_nor_15 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_and_16 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_and_17 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_nor_18 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_nor_19 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_node_20 = LOW;
bool aux_level4_shift_register_sipo_0_ff1_5_node_21 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff1_5_0 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff1_5_1 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff1_5_2 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff1_5_3 = LOW;
// End IC: FF1
bool aux_level4_shift_register_sipo_0_node_6 = LOW;
// IC: FF2
bool aux_level4_shift_register_sipo_0_ff2_7_q = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_q_bar_1 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_node_0 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_node_1 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_node_2 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_node_3 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_not_4 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_not_5 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_not_6 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_or_7 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_or_8 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_or_9 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_or_10 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_not_11 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_and_12 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_and_13 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_nor_14 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_nor_15 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_and_16 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_and_17 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_nor_18 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_nor_19 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_node_20 = LOW;
bool aux_level4_shift_register_sipo_0_ff2_7_node_21 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff2_7_0 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff2_7_1 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff2_7_2 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff2_7_3 = LOW;
// End IC: FF2
bool aux_level4_shift_register_sipo_0_node_8 = LOW;
// IC: FF3
bool aux_level4_shift_register_sipo_0_ff3_9_q = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_q_bar_1 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_node_0 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_node_1 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_node_2 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_node_3 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_not_4 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_not_5 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_not_6 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_or_7 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_or_8 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_or_9 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_or_10 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_not_11 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_and_12 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_and_13 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_nor_14 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_nor_15 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_and_16 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_and_17 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_nor_18 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_nor_19 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_node_20 = LOW;
bool aux_level4_shift_register_sipo_0_ff3_9_node_21 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff3_9_0 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff3_9_1 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff3_9_2 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_ff3_9_3 = LOW;
// End IC: FF3
bool aux_level4_shift_register_sipo_0_node_10 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_0 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_1 = LOW;
// End IC: LEVEL4_SHIFT_REGISTER_SIPO

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL4_SHIFT_REGISTER_SIPO
    aux_ic_input_level4_shift_register_sipo_0_0 = input_switch1_val;
    aux_ic_input_level4_shift_register_sipo_0_1 = input_switch2_val;
    aux_level4_shift_register_sipo_0_node_0 = aux_ic_input_level4_shift_register_sipo_0_0;
    aux_level4_shift_register_sipo_0_node_1 = aux_ic_input_level4_shift_register_sipo_0_1;
    // IC: FF0
    aux_ic_input_level4_shift_register_sipo_0_ff0_3_0 = aux_level4_shift_register_sipo_0_node_1;
    aux_ic_input_level4_shift_register_sipo_0_ff0_3_1 = aux_level4_shift_register_sipo_0_node_0;
    aux_ic_input_level4_shift_register_sipo_0_ff0_3_2 = HIGH;
    aux_ic_input_level4_shift_register_sipo_0_ff0_3_3 = HIGH;
    aux_level4_shift_register_sipo_0_ff0_3_node_0 = aux_ic_input_level4_shift_register_sipo_0_ff0_3_0;
    aux_level4_shift_register_sipo_0_ff0_3_node_2 = aux_ic_input_level4_shift_register_sipo_0_ff0_3_2;
    aux_level4_shift_register_sipo_0_ff0_3_node_1 = aux_ic_input_level4_shift_register_sipo_0_ff0_3_1;
    aux_level4_shift_register_sipo_0_ff0_3_node_3 = aux_ic_input_level4_shift_register_sipo_0_ff0_3_3;
    aux_level4_shift_register_sipo_0_ff0_3_not_4 = !aux_level4_shift_register_sipo_0_ff0_3_node_1;
    aux_level4_shift_register_sipo_0_ff0_3_not_5 = !aux_level4_shift_register_sipo_0_ff0_3_node_2;
    aux_level4_shift_register_sipo_0_ff0_3_and_12 = aux_level4_shift_register_sipo_0_ff0_3_node_0 && aux_level4_shift_register_sipo_0_ff0_3_not_4;
    aux_level4_shift_register_sipo_0_ff0_3_or_10 = aux_level4_shift_register_sipo_0_ff0_3_and_12 || aux_level4_shift_register_sipo_0_ff0_3_not_5;
    aux_level4_shift_register_sipo_0_ff0_3_nor_15 = !(aux_level4_shift_register_sipo_0_ff0_3_or_10 || aux_level4_shift_register_sipo_0_ff0_3_nor_14);
    aux_level4_shift_register_sipo_0_ff0_3_not_6 = !aux_level4_shift_register_sipo_0_ff0_3_node_3;
    aux_level4_shift_register_sipo_0_ff0_3_not_11 = !aux_level4_shift_register_sipo_0_ff0_3_node_0;
    aux_level4_shift_register_sipo_0_ff0_3_and_17 = aux_level4_shift_register_sipo_0_ff0_3_nor_15 && aux_level4_shift_register_sipo_0_ff0_3_node_1;
    aux_level4_shift_register_sipo_0_ff0_3_or_7 = aux_level4_shift_register_sipo_0_ff0_3_and_17 || aux_level4_shift_register_sipo_0_ff0_3_not_6;
    aux_level4_shift_register_sipo_0_ff0_3_and_13 = aux_level4_shift_register_sipo_0_ff0_3_not_11 && aux_level4_shift_register_sipo_0_ff0_3_not_4;
    aux_level4_shift_register_sipo_0_ff0_3_and_16 = aux_level4_shift_register_sipo_0_ff0_3_nor_14 && aux_level4_shift_register_sipo_0_ff0_3_node_1;
    aux_level4_shift_register_sipo_0_ff0_3_or_8 = aux_level4_shift_register_sipo_0_ff0_3_and_16 || aux_level4_shift_register_sipo_0_ff0_3_not_5;
    aux_level4_shift_register_sipo_0_ff0_3_or_9 = aux_level4_shift_register_sipo_0_ff0_3_and_13 || aux_level4_shift_register_sipo_0_ff0_3_not_6;
    aux_level4_shift_register_sipo_0_ff0_3_nor_18 = !(aux_level4_shift_register_sipo_0_ff0_3_or_7 || aux_level4_shift_register_sipo_0_ff0_3_nor_19);
    aux_level4_shift_register_sipo_0_ff0_3_nor_14 = !(aux_level4_shift_register_sipo_0_ff0_3_or_9 || aux_level4_shift_register_sipo_0_ff0_3_nor_15);
    aux_level4_shift_register_sipo_0_ff0_3_nor_19 = !(aux_level4_shift_register_sipo_0_ff0_3_or_8 || aux_level4_shift_register_sipo_0_ff0_3_nor_18);
    aux_level4_shift_register_sipo_0_ff0_3_node_20 = aux_level4_shift_register_sipo_0_ff0_3_nor_18;
    aux_level4_shift_register_sipo_0_ff0_3_node_21 = aux_level4_shift_register_sipo_0_ff0_3_nor_19;
    aux_level4_shift_register_sipo_0_ff0_3_q = aux_level4_shift_register_sipo_0_ff0_3_node_20;
    aux_level4_shift_register_sipo_0_ff0_3_q_bar_1 = aux_level4_shift_register_sipo_0_ff0_3_node_21;
    // End IC: FF0
    // IC: FF1
    aux_ic_input_level4_shift_register_sipo_0_ff1_5_0 = aux_level4_shift_register_sipo_0_ff0_3_q;
    aux_ic_input_level4_shift_register_sipo_0_ff1_5_1 = aux_level4_shift_register_sipo_0_node_0;
    aux_ic_input_level4_shift_register_sipo_0_ff1_5_2 = HIGH;
    aux_ic_input_level4_shift_register_sipo_0_ff1_5_3 = HIGH;
    aux_level4_shift_register_sipo_0_ff1_5_node_0 = aux_ic_input_level4_shift_register_sipo_0_ff1_5_0;
    aux_level4_shift_register_sipo_0_ff1_5_node_2 = aux_ic_input_level4_shift_register_sipo_0_ff1_5_2;
    aux_level4_shift_register_sipo_0_ff1_5_node_1 = aux_ic_input_level4_shift_register_sipo_0_ff1_5_1;
    aux_level4_shift_register_sipo_0_ff1_5_node_3 = aux_ic_input_level4_shift_register_sipo_0_ff1_5_3;
    aux_level4_shift_register_sipo_0_ff1_5_not_4 = !aux_level4_shift_register_sipo_0_ff1_5_node_1;
    aux_level4_shift_register_sipo_0_ff1_5_not_5 = !aux_level4_shift_register_sipo_0_ff1_5_node_2;
    aux_level4_shift_register_sipo_0_ff1_5_and_12 = aux_level4_shift_register_sipo_0_ff1_5_node_0 && aux_level4_shift_register_sipo_0_ff1_5_not_4;
    aux_level4_shift_register_sipo_0_ff1_5_or_10 = aux_level4_shift_register_sipo_0_ff1_5_and_12 || aux_level4_shift_register_sipo_0_ff1_5_not_5;
    aux_level4_shift_register_sipo_0_ff1_5_nor_15 = !(aux_level4_shift_register_sipo_0_ff1_5_or_10 || aux_level4_shift_register_sipo_0_ff1_5_nor_14);
    aux_level4_shift_register_sipo_0_ff1_5_not_6 = !aux_level4_shift_register_sipo_0_ff1_5_node_3;
    aux_level4_shift_register_sipo_0_ff1_5_not_11 = !aux_level4_shift_register_sipo_0_ff1_5_node_0;
    aux_level4_shift_register_sipo_0_ff1_5_and_17 = aux_level4_shift_register_sipo_0_ff1_5_nor_15 && aux_level4_shift_register_sipo_0_ff1_5_node_1;
    aux_level4_shift_register_sipo_0_ff1_5_or_7 = aux_level4_shift_register_sipo_0_ff1_5_and_17 || aux_level4_shift_register_sipo_0_ff1_5_not_6;
    aux_level4_shift_register_sipo_0_ff1_5_and_13 = aux_level4_shift_register_sipo_0_ff1_5_not_11 && aux_level4_shift_register_sipo_0_ff1_5_not_4;
    aux_level4_shift_register_sipo_0_ff1_5_and_16 = aux_level4_shift_register_sipo_0_ff1_5_nor_14 && aux_level4_shift_register_sipo_0_ff1_5_node_1;
    aux_level4_shift_register_sipo_0_ff1_5_or_8 = aux_level4_shift_register_sipo_0_ff1_5_and_16 || aux_level4_shift_register_sipo_0_ff1_5_not_5;
    aux_level4_shift_register_sipo_0_ff1_5_or_9 = aux_level4_shift_register_sipo_0_ff1_5_and_13 || aux_level4_shift_register_sipo_0_ff1_5_not_6;
    aux_level4_shift_register_sipo_0_ff1_5_nor_18 = !(aux_level4_shift_register_sipo_0_ff1_5_or_7 || aux_level4_shift_register_sipo_0_ff1_5_nor_19);
    aux_level4_shift_register_sipo_0_ff1_5_nor_14 = !(aux_level4_shift_register_sipo_0_ff1_5_or_9 || aux_level4_shift_register_sipo_0_ff1_5_nor_15);
    aux_level4_shift_register_sipo_0_ff1_5_nor_19 = !(aux_level4_shift_register_sipo_0_ff1_5_or_8 || aux_level4_shift_register_sipo_0_ff1_5_nor_18);
    aux_level4_shift_register_sipo_0_ff1_5_node_20 = aux_level4_shift_register_sipo_0_ff1_5_nor_18;
    aux_level4_shift_register_sipo_0_ff1_5_node_21 = aux_level4_shift_register_sipo_0_ff1_5_nor_19;
    aux_level4_shift_register_sipo_0_ff1_5_q = aux_level4_shift_register_sipo_0_ff1_5_node_20;
    aux_level4_shift_register_sipo_0_ff1_5_q_bar_1 = aux_level4_shift_register_sipo_0_ff1_5_node_21;
    // End IC: FF1
    // IC: FF2
    aux_ic_input_level4_shift_register_sipo_0_ff2_7_0 = aux_level4_shift_register_sipo_0_ff1_5_q;
    aux_ic_input_level4_shift_register_sipo_0_ff2_7_1 = aux_level4_shift_register_sipo_0_node_0;
    aux_ic_input_level4_shift_register_sipo_0_ff2_7_2 = HIGH;
    aux_ic_input_level4_shift_register_sipo_0_ff2_7_3 = HIGH;
    aux_level4_shift_register_sipo_0_ff2_7_node_0 = aux_ic_input_level4_shift_register_sipo_0_ff2_7_0;
    aux_level4_shift_register_sipo_0_ff2_7_node_2 = aux_ic_input_level4_shift_register_sipo_0_ff2_7_2;
    aux_level4_shift_register_sipo_0_ff2_7_node_1 = aux_ic_input_level4_shift_register_sipo_0_ff2_7_1;
    aux_level4_shift_register_sipo_0_ff2_7_node_3 = aux_ic_input_level4_shift_register_sipo_0_ff2_7_3;
    aux_level4_shift_register_sipo_0_ff2_7_not_4 = !aux_level4_shift_register_sipo_0_ff2_7_node_1;
    aux_level4_shift_register_sipo_0_ff2_7_not_5 = !aux_level4_shift_register_sipo_0_ff2_7_node_2;
    aux_level4_shift_register_sipo_0_ff2_7_and_12 = aux_level4_shift_register_sipo_0_ff2_7_node_0 && aux_level4_shift_register_sipo_0_ff2_7_not_4;
    aux_level4_shift_register_sipo_0_ff2_7_or_10 = aux_level4_shift_register_sipo_0_ff2_7_and_12 || aux_level4_shift_register_sipo_0_ff2_7_not_5;
    aux_level4_shift_register_sipo_0_ff2_7_nor_15 = !(aux_level4_shift_register_sipo_0_ff2_7_or_10 || aux_level4_shift_register_sipo_0_ff2_7_nor_14);
    aux_level4_shift_register_sipo_0_ff2_7_not_6 = !aux_level4_shift_register_sipo_0_ff2_7_node_3;
    aux_level4_shift_register_sipo_0_ff2_7_not_11 = !aux_level4_shift_register_sipo_0_ff2_7_node_0;
    aux_level4_shift_register_sipo_0_ff2_7_and_17 = aux_level4_shift_register_sipo_0_ff2_7_nor_15 && aux_level4_shift_register_sipo_0_ff2_7_node_1;
    aux_level4_shift_register_sipo_0_ff2_7_or_7 = aux_level4_shift_register_sipo_0_ff2_7_and_17 || aux_level4_shift_register_sipo_0_ff2_7_not_6;
    aux_level4_shift_register_sipo_0_ff2_7_and_13 = aux_level4_shift_register_sipo_0_ff2_7_not_11 && aux_level4_shift_register_sipo_0_ff2_7_not_4;
    aux_level4_shift_register_sipo_0_ff2_7_and_16 = aux_level4_shift_register_sipo_0_ff2_7_nor_14 && aux_level4_shift_register_sipo_0_ff2_7_node_1;
    aux_level4_shift_register_sipo_0_ff2_7_or_8 = aux_level4_shift_register_sipo_0_ff2_7_and_16 || aux_level4_shift_register_sipo_0_ff2_7_not_5;
    aux_level4_shift_register_sipo_0_ff2_7_or_9 = aux_level4_shift_register_sipo_0_ff2_7_and_13 || aux_level4_shift_register_sipo_0_ff2_7_not_6;
    aux_level4_shift_register_sipo_0_ff2_7_nor_18 = !(aux_level4_shift_register_sipo_0_ff2_7_or_7 || aux_level4_shift_register_sipo_0_ff2_7_nor_19);
    aux_level4_shift_register_sipo_0_ff2_7_nor_14 = !(aux_level4_shift_register_sipo_0_ff2_7_or_9 || aux_level4_shift_register_sipo_0_ff2_7_nor_15);
    aux_level4_shift_register_sipo_0_ff2_7_nor_19 = !(aux_level4_shift_register_sipo_0_ff2_7_or_8 || aux_level4_shift_register_sipo_0_ff2_7_nor_18);
    aux_level4_shift_register_sipo_0_ff2_7_node_20 = aux_level4_shift_register_sipo_0_ff2_7_nor_18;
    aux_level4_shift_register_sipo_0_ff2_7_node_21 = aux_level4_shift_register_sipo_0_ff2_7_nor_19;
    aux_level4_shift_register_sipo_0_ff2_7_q = aux_level4_shift_register_sipo_0_ff2_7_node_20;
    aux_level4_shift_register_sipo_0_ff2_7_q_bar_1 = aux_level4_shift_register_sipo_0_ff2_7_node_21;
    // End IC: FF2
    // IC: FF3
    aux_ic_input_level4_shift_register_sipo_0_ff3_9_0 = aux_level4_shift_register_sipo_0_ff2_7_q;
    aux_ic_input_level4_shift_register_sipo_0_ff3_9_1 = aux_level4_shift_register_sipo_0_node_0;
    aux_ic_input_level4_shift_register_sipo_0_ff3_9_2 = HIGH;
    aux_ic_input_level4_shift_register_sipo_0_ff3_9_3 = HIGH;
    aux_level4_shift_register_sipo_0_ff3_9_node_0 = aux_ic_input_level4_shift_register_sipo_0_ff3_9_0;
    aux_level4_shift_register_sipo_0_ff3_9_node_2 = aux_ic_input_level4_shift_register_sipo_0_ff3_9_2;
    aux_level4_shift_register_sipo_0_ff3_9_node_1 = aux_ic_input_level4_shift_register_sipo_0_ff3_9_1;
    aux_level4_shift_register_sipo_0_ff3_9_node_3 = aux_ic_input_level4_shift_register_sipo_0_ff3_9_3;
    aux_level4_shift_register_sipo_0_ff3_9_not_4 = !aux_level4_shift_register_sipo_0_ff3_9_node_1;
    aux_level4_shift_register_sipo_0_ff3_9_not_5 = !aux_level4_shift_register_sipo_0_ff3_9_node_2;
    aux_level4_shift_register_sipo_0_ff3_9_and_12 = aux_level4_shift_register_sipo_0_ff3_9_node_0 && aux_level4_shift_register_sipo_0_ff3_9_not_4;
    aux_level4_shift_register_sipo_0_ff3_9_or_10 = aux_level4_shift_register_sipo_0_ff3_9_and_12 || aux_level4_shift_register_sipo_0_ff3_9_not_5;
    aux_level4_shift_register_sipo_0_ff3_9_nor_15 = !(aux_level4_shift_register_sipo_0_ff3_9_or_10 || aux_level4_shift_register_sipo_0_ff3_9_nor_14);
    aux_level4_shift_register_sipo_0_ff3_9_not_6 = !aux_level4_shift_register_sipo_0_ff3_9_node_3;
    aux_level4_shift_register_sipo_0_ff3_9_not_11 = !aux_level4_shift_register_sipo_0_ff3_9_node_0;
    aux_level4_shift_register_sipo_0_ff3_9_and_17 = aux_level4_shift_register_sipo_0_ff3_9_nor_15 && aux_level4_shift_register_sipo_0_ff3_9_node_1;
    aux_level4_shift_register_sipo_0_ff3_9_or_7 = aux_level4_shift_register_sipo_0_ff3_9_and_17 || aux_level4_shift_register_sipo_0_ff3_9_not_6;
    aux_level4_shift_register_sipo_0_ff3_9_and_13 = aux_level4_shift_register_sipo_0_ff3_9_not_11 && aux_level4_shift_register_sipo_0_ff3_9_not_4;
    aux_level4_shift_register_sipo_0_ff3_9_and_16 = aux_level4_shift_register_sipo_0_ff3_9_nor_14 && aux_level4_shift_register_sipo_0_ff3_9_node_1;
    aux_level4_shift_register_sipo_0_ff3_9_or_8 = aux_level4_shift_register_sipo_0_ff3_9_and_16 || aux_level4_shift_register_sipo_0_ff3_9_not_5;
    aux_level4_shift_register_sipo_0_ff3_9_or_9 = aux_level4_shift_register_sipo_0_ff3_9_and_13 || aux_level4_shift_register_sipo_0_ff3_9_not_6;
    aux_level4_shift_register_sipo_0_ff3_9_nor_18 = !(aux_level4_shift_register_sipo_0_ff3_9_or_7 || aux_level4_shift_register_sipo_0_ff3_9_nor_19);
    aux_level4_shift_register_sipo_0_ff3_9_nor_14 = !(aux_level4_shift_register_sipo_0_ff3_9_or_9 || aux_level4_shift_register_sipo_0_ff3_9_nor_15);
    aux_level4_shift_register_sipo_0_ff3_9_nor_19 = !(aux_level4_shift_register_sipo_0_ff3_9_or_8 || aux_level4_shift_register_sipo_0_ff3_9_nor_18);
    aux_level4_shift_register_sipo_0_ff3_9_node_20 = aux_level4_shift_register_sipo_0_ff3_9_nor_18;
    aux_level4_shift_register_sipo_0_ff3_9_node_21 = aux_level4_shift_register_sipo_0_ff3_9_nor_19;
    aux_level4_shift_register_sipo_0_ff3_9_q = aux_level4_shift_register_sipo_0_ff3_9_node_20;
    aux_level4_shift_register_sipo_0_ff3_9_q_bar_1 = aux_level4_shift_register_sipo_0_ff3_9_node_21;
    // End IC: FF3
    aux_level4_shift_register_sipo_0_node_4 = aux_level4_shift_register_sipo_0_ff0_3_q;
    aux_level4_shift_register_sipo_0_node_6 = aux_level4_shift_register_sipo_0_ff1_5_q;
    aux_level4_shift_register_sipo_0_node_8 = aux_level4_shift_register_sipo_0_ff2_7_q;
    aux_level4_shift_register_sipo_0_node_10 = aux_level4_shift_register_sipo_0_ff3_9_q;
    aux_level4_shift_register_sipo_0_q0 = aux_level4_shift_register_sipo_0_node_4;
    aux_level4_shift_register_sipo_0_q1_1 = aux_level4_shift_register_sipo_0_node_6;
    aux_level4_shift_register_sipo_0_q2_2 = aux_level4_shift_register_sipo_0_node_8;
    aux_level4_shift_register_sipo_0_q3_3 = aux_level4_shift_register_sipo_0_node_10;
    // End IC: LEVEL4_SHIFT_REGISTER_SIPO
}

void loop() {
    // Reading input data //.
    input_switch1_val = digitalRead(input_switch1);
    input_switch2_val = digitalRead(input_switch2);

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level4_shift_register_sipo_0_q0);
    digitalWrite(led2_1, aux_level4_shift_register_sipo_0_q1_1);
    digitalWrite(led3_1, aux_level4_shift_register_sipo_0_q2_2);
    digitalWrite(led4_1, aux_level4_shift_register_sipo_0_q3_3);
}
