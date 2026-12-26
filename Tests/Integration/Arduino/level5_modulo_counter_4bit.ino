// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 11/18 pins
//


#include <elapsedMillis.h>
/* ========= Inputs ========== */
const int input_switch1 = A0;
const int input_switch2 = A1;
const int input_switch3 = A2;
const int input_switch4 = A3;
const int input_switch5 = A4;
const int input_switch6 = A5;

/* ========= Outputs ========== */
const int led1_1 = 2;
const int led2_1 = 3;
const int led3_1 = 4;
const int led4_1 = 5;
const int led5_1 = 6;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
// IC: LEVEL5_MODULO_COUNTER_4BIT
bool aux_level5_modulo_counter_4bit_0_q0 = LOW;
bool aux_level5_modulo_counter_4bit_0_q1_1 = LOW;
bool aux_level5_modulo_counter_4bit_0_q2_2 = LOW;
bool aux_level5_modulo_counter_4bit_0_q3_3 = LOW;
bool aux_level5_modulo_counter_4bit_0_overflow_4 = LOW;
bool aux_level5_modulo_counter_4bit_0_node_0 = LOW;
// IC: FF0
bool aux_level5_modulo_counter_4bit_0_ff0_1_q = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_q_bar_1 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_node_0 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_node_1 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_node_2 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_node_3 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_not_4 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_not_5 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_not_6 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_or_7 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_or_8 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_or_9 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_or_10 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_not_11 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_and_12 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_and_13 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_nor_14 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_nor_15 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_and_16 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_and_17 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_nor_18 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_nor_19 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_node_20 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff0_1_node_21 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff0_1_0 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff0_1_1 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff0_1_2 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff0_1_3 = LOW;
// End IC: FF0
// IC: FF1
bool aux_level5_modulo_counter_4bit_0_ff1_2_q = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_q_bar_1 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_node_0 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_node_1 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_node_2 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_node_3 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_not_4 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_not_5 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_not_6 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_or_7 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_or_8 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_or_9 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_or_10 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_not_11 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_and_12 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_and_13 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_nor_14 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_nor_15 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_and_16 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_and_17 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_nor_18 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_nor_19 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_node_20 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff1_2_node_21 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff1_2_0 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff1_2_1 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff1_2_2 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff1_2_3 = LOW;
// End IC: FF1
// IC: FF2
bool aux_level5_modulo_counter_4bit_0_ff2_3_q = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_q_bar_1 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_node_0 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_node_1 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_node_2 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_node_3 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_not_4 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_not_5 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_not_6 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_or_7 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_or_8 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_or_9 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_or_10 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_not_11 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_and_12 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_and_13 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_nor_14 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_nor_15 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_and_16 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_and_17 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_nor_18 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_nor_19 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_node_20 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff2_3_node_21 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff2_3_0 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff2_3_1 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff2_3_2 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff2_3_3 = LOW;
// End IC: FF2
// IC: FF3
bool aux_level5_modulo_counter_4bit_0_ff3_4_q = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_q_bar_1 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_node_0 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_node_1 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_node_2 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_node_3 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_not_4 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_not_5 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_not_6 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_or_7 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_or_8 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_or_9 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_or_10 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_not_11 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_and_12 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_and_13 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_nor_14 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_nor_15 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_and_16 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_and_17 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_nor_18 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_nor_19 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_node_20 = LOW;
bool aux_level5_modulo_counter_4bit_0_ff3_4_node_21 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff3_4_0 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff3_4_1 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff3_4_2 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_ff3_4_3 = LOW;
// End IC: FF3
bool aux_level5_modulo_counter_4bit_0_node_5 = LOW;
bool aux_level5_modulo_counter_4bit_0_node_6 = LOW;
bool aux_level5_modulo_counter_4bit_0_node_7 = LOW;
bool aux_level5_modulo_counter_4bit_0_node_8 = LOW;
bool aux_level5_modulo_counter_4bit_0_not_10 = LOW;
bool aux_level5_modulo_counter_4bit_0_and_11 = LOW;
bool aux_level5_modulo_counter_4bit_0_and_12 = LOW;
bool aux_level5_modulo_counter_4bit_0_xor_13 = LOW;
bool aux_level5_modulo_counter_4bit_0_xor_14 = LOW;
bool aux_level5_modulo_counter_4bit_0_xor_15 = LOW;
bool aux_level5_modulo_counter_4bit_0_node_16 = LOW;
bool aux_level5_modulo_counter_4bit_0_node_17 = LOW;
bool aux_level5_modulo_counter_4bit_0_node_18 = LOW;
bool aux_level5_modulo_counter_4bit_0_node_19 = LOW;
bool aux_level5_modulo_counter_4bit_0_node_20 = LOW;
bool aux_level5_modulo_counter_4bit_0_not_21 = LOW;
bool aux_level5_modulo_counter_4bit_0_or_22 = LOW;
bool aux_level5_modulo_counter_4bit_0_or_23 = LOW;
bool aux_level5_modulo_counter_4bit_0_xnor_24 = LOW;
bool aux_level5_modulo_counter_4bit_0_xnor_25 = LOW;
bool aux_level5_modulo_counter_4bit_0_xnor_26 = LOW;
// IC: Comparator
bool aux_level5_modulo_counter_4bit_0_comparator_27_greater = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_equal_1 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_less_2 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_0 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_1 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_2 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_3 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_4 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_5 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_6 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_7 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_8 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_9 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_10 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_not_11 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_not_12 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_not_13 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_not_14 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_not_15 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_not_16 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_not_17 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_not_18 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_xnor_19 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_20 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_21 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_xnor_22 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_23 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_24 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_xnor_25 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_26 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_27 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_xnor_28 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_29 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_30 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_31 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_32 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_or_33 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_34 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_or_35 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_36 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_or_37 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_38 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_or_39 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_40 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_or_41 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_42 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_or_43 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_44 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_or_45 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_46 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_and_47 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_or_48 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_49 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_50 = LOW;
bool aux_level5_modulo_counter_4bit_0_comparator_27_node_51 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_0 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_1 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_2 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_3 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_4 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_5 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_6 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_7 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_8 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_9 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_10 = LOW;
// End IC: Comparator
bool aux_level5_modulo_counter_4bit_0_not_30 = LOW;
bool aux_level5_modulo_counter_4bit_0_node_31 = LOW;
bool aux_level5_modulo_counter_4bit_0_and_32 = LOW;
bool aux_level5_modulo_counter_4bit_0_and_33 = LOW;
bool aux_level5_modulo_counter_4bit_0_and_34 = LOW;
bool aux_level5_modulo_counter_4bit_0_and_35 = LOW;
bool aux_level5_modulo_counter_4bit_0_not_36 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_0 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_1 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_2 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_3 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_4 = LOW;
bool aux_ic_input_level5_modulo_counter_4bit_0_5 = LOW;
// End IC: LEVEL5_MODULO_COUNTER_4BIT

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(input_switch6, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
    pinMode(led5_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL5_MODULO_COUNTER_4BIT
    aux_ic_input_level5_modulo_counter_4bit_0_0 = input_switch1_val;
    aux_ic_input_level5_modulo_counter_4bit_0_1 = input_switch2_val;
    aux_ic_input_level5_modulo_counter_4bit_0_2 = input_switch3_val;
    aux_ic_input_level5_modulo_counter_4bit_0_3 = input_switch4_val;
    aux_ic_input_level5_modulo_counter_4bit_0_4 = input_switch5_val;
    aux_ic_input_level5_modulo_counter_4bit_0_5 = input_switch6_val;
    aux_level5_modulo_counter_4bit_0_node_16 = aux_ic_input_level5_modulo_counter_4bit_0_1;
    aux_level5_modulo_counter_4bit_0_node_17 = aux_ic_input_level5_modulo_counter_4bit_0_2;
    aux_level5_modulo_counter_4bit_0_node_20 = aux_ic_input_level5_modulo_counter_4bit_0_5;
    aux_level5_modulo_counter_4bit_0_node_0 = aux_ic_input_level5_modulo_counter_4bit_0_0;
    aux_level5_modulo_counter_4bit_0_node_18 = aux_ic_input_level5_modulo_counter_4bit_0_3;
    aux_level5_modulo_counter_4bit_0_node_19 = aux_ic_input_level5_modulo_counter_4bit_0_4;
    aux_level5_modulo_counter_4bit_0_or_22 = aux_level5_modulo_counter_4bit_0_node_16 || aux_level5_modulo_counter_4bit_0_node_17;
    aux_level5_modulo_counter_4bit_0_not_36 = !aux_level5_modulo_counter_4bit_0_node_20;
    // IC: FF0
    aux_ic_input_level5_modulo_counter_4bit_0_ff0_1_0 = aux_level5_modulo_counter_4bit_0_and_32;
    aux_ic_input_level5_modulo_counter_4bit_0_ff0_1_1 = aux_level5_modulo_counter_4bit_0_node_0;
    aux_ic_input_level5_modulo_counter_4bit_0_ff0_1_2 = HIGH;
    aux_ic_input_level5_modulo_counter_4bit_0_ff0_1_3 = aux_level5_modulo_counter_4bit_0_not_36;
    aux_level5_modulo_counter_4bit_0_ff0_1_node_0 = aux_ic_input_level5_modulo_counter_4bit_0_ff0_1_0;
    aux_level5_modulo_counter_4bit_0_ff0_1_node_2 = aux_ic_input_level5_modulo_counter_4bit_0_ff0_1_2;
    aux_level5_modulo_counter_4bit_0_ff0_1_node_1 = aux_ic_input_level5_modulo_counter_4bit_0_ff0_1_1;
    aux_level5_modulo_counter_4bit_0_ff0_1_node_3 = aux_ic_input_level5_modulo_counter_4bit_0_ff0_1_3;
    aux_level5_modulo_counter_4bit_0_ff0_1_not_4 = !aux_level5_modulo_counter_4bit_0_ff0_1_node_1;
    aux_level5_modulo_counter_4bit_0_ff0_1_not_5 = !aux_level5_modulo_counter_4bit_0_ff0_1_node_2;
    aux_level5_modulo_counter_4bit_0_ff0_1_and_12 = aux_level5_modulo_counter_4bit_0_ff0_1_node_0 && aux_level5_modulo_counter_4bit_0_ff0_1_not_4;
    aux_level5_modulo_counter_4bit_0_ff0_1_or_10 = aux_level5_modulo_counter_4bit_0_ff0_1_and_12 || aux_level5_modulo_counter_4bit_0_ff0_1_not_5;
    aux_level5_modulo_counter_4bit_0_ff0_1_nor_15 = !(aux_level5_modulo_counter_4bit_0_ff0_1_or_10 || aux_level5_modulo_counter_4bit_0_ff0_1_nor_14);
    aux_level5_modulo_counter_4bit_0_ff0_1_not_6 = !aux_level5_modulo_counter_4bit_0_ff0_1_node_3;
    aux_level5_modulo_counter_4bit_0_ff0_1_not_11 = !aux_level5_modulo_counter_4bit_0_ff0_1_node_0;
    aux_level5_modulo_counter_4bit_0_ff0_1_and_17 = aux_level5_modulo_counter_4bit_0_ff0_1_nor_15 && aux_level5_modulo_counter_4bit_0_ff0_1_node_1;
    aux_level5_modulo_counter_4bit_0_ff0_1_or_7 = aux_level5_modulo_counter_4bit_0_ff0_1_and_17 || aux_level5_modulo_counter_4bit_0_ff0_1_not_6;
    aux_level5_modulo_counter_4bit_0_ff0_1_and_13 = aux_level5_modulo_counter_4bit_0_ff0_1_not_11 && aux_level5_modulo_counter_4bit_0_ff0_1_not_4;
    aux_level5_modulo_counter_4bit_0_ff0_1_and_16 = aux_level5_modulo_counter_4bit_0_ff0_1_nor_14 && aux_level5_modulo_counter_4bit_0_ff0_1_node_1;
    aux_level5_modulo_counter_4bit_0_ff0_1_or_8 = aux_level5_modulo_counter_4bit_0_ff0_1_and_16 || aux_level5_modulo_counter_4bit_0_ff0_1_not_5;
    aux_level5_modulo_counter_4bit_0_ff0_1_or_9 = aux_level5_modulo_counter_4bit_0_ff0_1_and_13 || aux_level5_modulo_counter_4bit_0_ff0_1_not_6;
    aux_level5_modulo_counter_4bit_0_ff0_1_nor_18 = !(aux_level5_modulo_counter_4bit_0_ff0_1_or_7 || aux_level5_modulo_counter_4bit_0_ff0_1_nor_19);
    aux_level5_modulo_counter_4bit_0_ff0_1_nor_14 = !(aux_level5_modulo_counter_4bit_0_ff0_1_or_9 || aux_level5_modulo_counter_4bit_0_ff0_1_nor_15);
    aux_level5_modulo_counter_4bit_0_ff0_1_nor_19 = !(aux_level5_modulo_counter_4bit_0_ff0_1_or_8 || aux_level5_modulo_counter_4bit_0_ff0_1_nor_18);
    aux_level5_modulo_counter_4bit_0_ff0_1_node_20 = aux_level5_modulo_counter_4bit_0_ff0_1_nor_18;
    aux_level5_modulo_counter_4bit_0_ff0_1_node_21 = aux_level5_modulo_counter_4bit_0_ff0_1_nor_19;
    aux_level5_modulo_counter_4bit_0_ff0_1_q = aux_level5_modulo_counter_4bit_0_ff0_1_node_20;
    aux_level5_modulo_counter_4bit_0_ff0_1_q_bar_1 = aux_level5_modulo_counter_4bit_0_ff0_1_node_21;
    // End IC: FF0
    // IC: FF1
    aux_ic_input_level5_modulo_counter_4bit_0_ff1_2_0 = aux_level5_modulo_counter_4bit_0_and_33;
    aux_ic_input_level5_modulo_counter_4bit_0_ff1_2_1 = aux_level5_modulo_counter_4bit_0_node_0;
    aux_ic_input_level5_modulo_counter_4bit_0_ff1_2_2 = HIGH;
    aux_ic_input_level5_modulo_counter_4bit_0_ff1_2_3 = aux_level5_modulo_counter_4bit_0_not_36;
    aux_level5_modulo_counter_4bit_0_ff1_2_node_0 = aux_ic_input_level5_modulo_counter_4bit_0_ff1_2_0;
    aux_level5_modulo_counter_4bit_0_ff1_2_node_2 = aux_ic_input_level5_modulo_counter_4bit_0_ff1_2_2;
    aux_level5_modulo_counter_4bit_0_ff1_2_node_1 = aux_ic_input_level5_modulo_counter_4bit_0_ff1_2_1;
    aux_level5_modulo_counter_4bit_0_ff1_2_node_3 = aux_ic_input_level5_modulo_counter_4bit_0_ff1_2_3;
    aux_level5_modulo_counter_4bit_0_ff1_2_not_4 = !aux_level5_modulo_counter_4bit_0_ff1_2_node_1;
    aux_level5_modulo_counter_4bit_0_ff1_2_not_5 = !aux_level5_modulo_counter_4bit_0_ff1_2_node_2;
    aux_level5_modulo_counter_4bit_0_ff1_2_and_12 = aux_level5_modulo_counter_4bit_0_ff1_2_node_0 && aux_level5_modulo_counter_4bit_0_ff1_2_not_4;
    aux_level5_modulo_counter_4bit_0_ff1_2_or_10 = aux_level5_modulo_counter_4bit_0_ff1_2_and_12 || aux_level5_modulo_counter_4bit_0_ff1_2_not_5;
    aux_level5_modulo_counter_4bit_0_ff1_2_nor_15 = !(aux_level5_modulo_counter_4bit_0_ff1_2_or_10 || aux_level5_modulo_counter_4bit_0_ff1_2_nor_14);
    aux_level5_modulo_counter_4bit_0_ff1_2_not_6 = !aux_level5_modulo_counter_4bit_0_ff1_2_node_3;
    aux_level5_modulo_counter_4bit_0_ff1_2_not_11 = !aux_level5_modulo_counter_4bit_0_ff1_2_node_0;
    aux_level5_modulo_counter_4bit_0_ff1_2_and_17 = aux_level5_modulo_counter_4bit_0_ff1_2_nor_15 && aux_level5_modulo_counter_4bit_0_ff1_2_node_1;
    aux_level5_modulo_counter_4bit_0_ff1_2_or_7 = aux_level5_modulo_counter_4bit_0_ff1_2_and_17 || aux_level5_modulo_counter_4bit_0_ff1_2_not_6;
    aux_level5_modulo_counter_4bit_0_ff1_2_and_13 = aux_level5_modulo_counter_4bit_0_ff1_2_not_11 && aux_level5_modulo_counter_4bit_0_ff1_2_not_4;
    aux_level5_modulo_counter_4bit_0_ff1_2_and_16 = aux_level5_modulo_counter_4bit_0_ff1_2_nor_14 && aux_level5_modulo_counter_4bit_0_ff1_2_node_1;
    aux_level5_modulo_counter_4bit_0_ff1_2_or_8 = aux_level5_modulo_counter_4bit_0_ff1_2_and_16 || aux_level5_modulo_counter_4bit_0_ff1_2_not_5;
    aux_level5_modulo_counter_4bit_0_ff1_2_or_9 = aux_level5_modulo_counter_4bit_0_ff1_2_and_13 || aux_level5_modulo_counter_4bit_0_ff1_2_not_6;
    aux_level5_modulo_counter_4bit_0_ff1_2_nor_18 = !(aux_level5_modulo_counter_4bit_0_ff1_2_or_7 || aux_level5_modulo_counter_4bit_0_ff1_2_nor_19);
    aux_level5_modulo_counter_4bit_0_ff1_2_nor_14 = !(aux_level5_modulo_counter_4bit_0_ff1_2_or_9 || aux_level5_modulo_counter_4bit_0_ff1_2_nor_15);
    aux_level5_modulo_counter_4bit_0_ff1_2_nor_19 = !(aux_level5_modulo_counter_4bit_0_ff1_2_or_8 || aux_level5_modulo_counter_4bit_0_ff1_2_nor_18);
    aux_level5_modulo_counter_4bit_0_ff1_2_node_20 = aux_level5_modulo_counter_4bit_0_ff1_2_nor_18;
    aux_level5_modulo_counter_4bit_0_ff1_2_node_21 = aux_level5_modulo_counter_4bit_0_ff1_2_nor_19;
    aux_level5_modulo_counter_4bit_0_ff1_2_q = aux_level5_modulo_counter_4bit_0_ff1_2_node_20;
    aux_level5_modulo_counter_4bit_0_ff1_2_q_bar_1 = aux_level5_modulo_counter_4bit_0_ff1_2_node_21;
    // End IC: FF1
    aux_level5_modulo_counter_4bit_0_or_23 = aux_level5_modulo_counter_4bit_0_or_22 || aux_level5_modulo_counter_4bit_0_node_18;
    // IC: FF2
    aux_ic_input_level5_modulo_counter_4bit_0_ff2_3_0 = aux_level5_modulo_counter_4bit_0_and_34;
    aux_ic_input_level5_modulo_counter_4bit_0_ff2_3_1 = aux_level5_modulo_counter_4bit_0_node_0;
    aux_ic_input_level5_modulo_counter_4bit_0_ff2_3_2 = HIGH;
    aux_ic_input_level5_modulo_counter_4bit_0_ff2_3_3 = aux_level5_modulo_counter_4bit_0_not_36;
    aux_level5_modulo_counter_4bit_0_ff2_3_node_0 = aux_ic_input_level5_modulo_counter_4bit_0_ff2_3_0;
    aux_level5_modulo_counter_4bit_0_ff2_3_node_2 = aux_ic_input_level5_modulo_counter_4bit_0_ff2_3_2;
    aux_level5_modulo_counter_4bit_0_ff2_3_node_1 = aux_ic_input_level5_modulo_counter_4bit_0_ff2_3_1;
    aux_level5_modulo_counter_4bit_0_ff2_3_node_3 = aux_ic_input_level5_modulo_counter_4bit_0_ff2_3_3;
    aux_level5_modulo_counter_4bit_0_ff2_3_not_4 = !aux_level5_modulo_counter_4bit_0_ff2_3_node_1;
    aux_level5_modulo_counter_4bit_0_ff2_3_not_5 = !aux_level5_modulo_counter_4bit_0_ff2_3_node_2;
    aux_level5_modulo_counter_4bit_0_ff2_3_and_12 = aux_level5_modulo_counter_4bit_0_ff2_3_node_0 && aux_level5_modulo_counter_4bit_0_ff2_3_not_4;
    aux_level5_modulo_counter_4bit_0_ff2_3_or_10 = aux_level5_modulo_counter_4bit_0_ff2_3_and_12 || aux_level5_modulo_counter_4bit_0_ff2_3_not_5;
    aux_level5_modulo_counter_4bit_0_ff2_3_nor_15 = !(aux_level5_modulo_counter_4bit_0_ff2_3_or_10 || aux_level5_modulo_counter_4bit_0_ff2_3_nor_14);
    aux_level5_modulo_counter_4bit_0_ff2_3_not_6 = !aux_level5_modulo_counter_4bit_0_ff2_3_node_3;
    aux_level5_modulo_counter_4bit_0_ff2_3_not_11 = !aux_level5_modulo_counter_4bit_0_ff2_3_node_0;
    aux_level5_modulo_counter_4bit_0_ff2_3_and_17 = aux_level5_modulo_counter_4bit_0_ff2_3_nor_15 && aux_level5_modulo_counter_4bit_0_ff2_3_node_1;
    aux_level5_modulo_counter_4bit_0_ff2_3_or_7 = aux_level5_modulo_counter_4bit_0_ff2_3_and_17 || aux_level5_modulo_counter_4bit_0_ff2_3_not_6;
    aux_level5_modulo_counter_4bit_0_ff2_3_and_13 = aux_level5_modulo_counter_4bit_0_ff2_3_not_11 && aux_level5_modulo_counter_4bit_0_ff2_3_not_4;
    aux_level5_modulo_counter_4bit_0_ff2_3_and_16 = aux_level5_modulo_counter_4bit_0_ff2_3_nor_14 && aux_level5_modulo_counter_4bit_0_ff2_3_node_1;
    aux_level5_modulo_counter_4bit_0_ff2_3_or_8 = aux_level5_modulo_counter_4bit_0_ff2_3_and_16 || aux_level5_modulo_counter_4bit_0_ff2_3_not_5;
    aux_level5_modulo_counter_4bit_0_ff2_3_or_9 = aux_level5_modulo_counter_4bit_0_ff2_3_and_13 || aux_level5_modulo_counter_4bit_0_ff2_3_not_6;
    aux_level5_modulo_counter_4bit_0_ff2_3_nor_18 = !(aux_level5_modulo_counter_4bit_0_ff2_3_or_7 || aux_level5_modulo_counter_4bit_0_ff2_3_nor_19);
    aux_level5_modulo_counter_4bit_0_ff2_3_nor_14 = !(aux_level5_modulo_counter_4bit_0_ff2_3_or_9 || aux_level5_modulo_counter_4bit_0_ff2_3_nor_15);
    aux_level5_modulo_counter_4bit_0_ff2_3_nor_19 = !(aux_level5_modulo_counter_4bit_0_ff2_3_or_8 || aux_level5_modulo_counter_4bit_0_ff2_3_nor_18);
    aux_level5_modulo_counter_4bit_0_ff2_3_node_20 = aux_level5_modulo_counter_4bit_0_ff2_3_nor_18;
    aux_level5_modulo_counter_4bit_0_ff2_3_node_21 = aux_level5_modulo_counter_4bit_0_ff2_3_nor_19;
    aux_level5_modulo_counter_4bit_0_ff2_3_q = aux_level5_modulo_counter_4bit_0_ff2_3_node_20;
    aux_level5_modulo_counter_4bit_0_ff2_3_q_bar_1 = aux_level5_modulo_counter_4bit_0_ff2_3_node_21;
    // End IC: FF2
    // IC: FF3
    aux_ic_input_level5_modulo_counter_4bit_0_ff3_4_0 = aux_level5_modulo_counter_4bit_0_and_35;
    aux_ic_input_level5_modulo_counter_4bit_0_ff3_4_1 = aux_level5_modulo_counter_4bit_0_node_0;
    aux_ic_input_level5_modulo_counter_4bit_0_ff3_4_2 = HIGH;
    aux_ic_input_level5_modulo_counter_4bit_0_ff3_4_3 = aux_level5_modulo_counter_4bit_0_not_36;
    aux_level5_modulo_counter_4bit_0_ff3_4_node_0 = aux_ic_input_level5_modulo_counter_4bit_0_ff3_4_0;
    aux_level5_modulo_counter_4bit_0_ff3_4_node_2 = aux_ic_input_level5_modulo_counter_4bit_0_ff3_4_2;
    aux_level5_modulo_counter_4bit_0_ff3_4_node_1 = aux_ic_input_level5_modulo_counter_4bit_0_ff3_4_1;
    aux_level5_modulo_counter_4bit_0_ff3_4_node_3 = aux_ic_input_level5_modulo_counter_4bit_0_ff3_4_3;
    aux_level5_modulo_counter_4bit_0_ff3_4_not_4 = !aux_level5_modulo_counter_4bit_0_ff3_4_node_1;
    aux_level5_modulo_counter_4bit_0_ff3_4_not_5 = !aux_level5_modulo_counter_4bit_0_ff3_4_node_2;
    aux_level5_modulo_counter_4bit_0_ff3_4_and_12 = aux_level5_modulo_counter_4bit_0_ff3_4_node_0 && aux_level5_modulo_counter_4bit_0_ff3_4_not_4;
    aux_level5_modulo_counter_4bit_0_ff3_4_or_10 = aux_level5_modulo_counter_4bit_0_ff3_4_and_12 || aux_level5_modulo_counter_4bit_0_ff3_4_not_5;
    aux_level5_modulo_counter_4bit_0_ff3_4_nor_15 = !(aux_level5_modulo_counter_4bit_0_ff3_4_or_10 || aux_level5_modulo_counter_4bit_0_ff3_4_nor_14);
    aux_level5_modulo_counter_4bit_0_ff3_4_not_6 = !aux_level5_modulo_counter_4bit_0_ff3_4_node_3;
    aux_level5_modulo_counter_4bit_0_ff3_4_not_11 = !aux_level5_modulo_counter_4bit_0_ff3_4_node_0;
    aux_level5_modulo_counter_4bit_0_ff3_4_and_17 = aux_level5_modulo_counter_4bit_0_ff3_4_nor_15 && aux_level5_modulo_counter_4bit_0_ff3_4_node_1;
    aux_level5_modulo_counter_4bit_0_ff3_4_or_7 = aux_level5_modulo_counter_4bit_0_ff3_4_and_17 || aux_level5_modulo_counter_4bit_0_ff3_4_not_6;
    aux_level5_modulo_counter_4bit_0_ff3_4_and_13 = aux_level5_modulo_counter_4bit_0_ff3_4_not_11 && aux_level5_modulo_counter_4bit_0_ff3_4_not_4;
    aux_level5_modulo_counter_4bit_0_ff3_4_and_16 = aux_level5_modulo_counter_4bit_0_ff3_4_nor_14 && aux_level5_modulo_counter_4bit_0_ff3_4_node_1;
    aux_level5_modulo_counter_4bit_0_ff3_4_or_8 = aux_level5_modulo_counter_4bit_0_ff3_4_and_16 || aux_level5_modulo_counter_4bit_0_ff3_4_not_5;
    aux_level5_modulo_counter_4bit_0_ff3_4_or_9 = aux_level5_modulo_counter_4bit_0_ff3_4_and_13 || aux_level5_modulo_counter_4bit_0_ff3_4_not_6;
    aux_level5_modulo_counter_4bit_0_ff3_4_nor_18 = !(aux_level5_modulo_counter_4bit_0_ff3_4_or_7 || aux_level5_modulo_counter_4bit_0_ff3_4_nor_19);
    aux_level5_modulo_counter_4bit_0_ff3_4_nor_14 = !(aux_level5_modulo_counter_4bit_0_ff3_4_or_9 || aux_level5_modulo_counter_4bit_0_ff3_4_nor_15);
    aux_level5_modulo_counter_4bit_0_ff3_4_nor_19 = !(aux_level5_modulo_counter_4bit_0_ff3_4_or_8 || aux_level5_modulo_counter_4bit_0_ff3_4_nor_18);
    aux_level5_modulo_counter_4bit_0_ff3_4_node_20 = aux_level5_modulo_counter_4bit_0_ff3_4_nor_18;
    aux_level5_modulo_counter_4bit_0_ff3_4_node_21 = aux_level5_modulo_counter_4bit_0_ff3_4_nor_19;
    aux_level5_modulo_counter_4bit_0_ff3_4_q = aux_level5_modulo_counter_4bit_0_ff3_4_node_20;
    aux_level5_modulo_counter_4bit_0_ff3_4_q_bar_1 = aux_level5_modulo_counter_4bit_0_ff3_4_node_21;
    // End IC: FF3
    aux_level5_modulo_counter_4bit_0_and_11 = aux_level5_modulo_counter_4bit_0_ff0_1_q && aux_level5_modulo_counter_4bit_0_ff1_2_q;
    aux_level5_modulo_counter_4bit_0_not_21 = !aux_level5_modulo_counter_4bit_0_node_16;
    aux_level5_modulo_counter_4bit_0_xnor_24 = !(aux_level5_modulo_counter_4bit_0_node_17 ^ aux_level5_modulo_counter_4bit_0_node_16);
    aux_level5_modulo_counter_4bit_0_xnor_25 = !(aux_level5_modulo_counter_4bit_0_node_18 ^ aux_level5_modulo_counter_4bit_0_or_22);
    aux_level5_modulo_counter_4bit_0_xnor_26 = !(aux_level5_modulo_counter_4bit_0_node_19 ^ aux_level5_modulo_counter_4bit_0_or_23);
    aux_level5_modulo_counter_4bit_0_and_12 = aux_level5_modulo_counter_4bit_0_and_11 && aux_level5_modulo_counter_4bit_0_ff2_3_q;
    // IC: Comparator
    aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_0 = aux_level5_modulo_counter_4bit_0_ff0_1_q;
    aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_1 = aux_level5_modulo_counter_4bit_0_ff1_2_q;
    aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_2 = aux_level5_modulo_counter_4bit_0_ff2_3_q;
    aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_3 = aux_level5_modulo_counter_4bit_0_ff3_4_q;
    aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_4 = aux_level5_modulo_counter_4bit_0_not_21;
    aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_5 = aux_level5_modulo_counter_4bit_0_xnor_24;
    aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_6 = aux_level5_modulo_counter_4bit_0_xnor_25;
    aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_7 = aux_level5_modulo_counter_4bit_0_xnor_26;
    aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_8 = LOW;
    aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_9 = HIGH;
    aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_10 = LOW;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_0 = aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_0;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_4 = aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_4;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_1 = aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_1;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_5 = aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_5;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_2 = aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_2;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_6 = aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_6;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_3 = aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_3;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_7 = aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_7;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_8 = aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_8;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_10 = aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_10;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_9 = aux_ic_input_level5_modulo_counter_4bit_0_comparator_27_9;
    aux_level5_modulo_counter_4bit_0_comparator_27_not_11 = !aux_level5_modulo_counter_4bit_0_comparator_27_node_0;
    aux_level5_modulo_counter_4bit_0_comparator_27_not_12 = !aux_level5_modulo_counter_4bit_0_comparator_27_node_4;
    aux_level5_modulo_counter_4bit_0_comparator_27_not_13 = !aux_level5_modulo_counter_4bit_0_comparator_27_node_1;
    aux_level5_modulo_counter_4bit_0_comparator_27_not_14 = !aux_level5_modulo_counter_4bit_0_comparator_27_node_5;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_20 = aux_level5_modulo_counter_4bit_0_comparator_27_node_0 && aux_level5_modulo_counter_4bit_0_comparator_27_not_12;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_21 = aux_level5_modulo_counter_4bit_0_comparator_27_not_11 && aux_level5_modulo_counter_4bit_0_comparator_27_node_4;
    aux_level5_modulo_counter_4bit_0_comparator_27_xnor_22 = !(aux_level5_modulo_counter_4bit_0_comparator_27_node_1 ^ aux_level5_modulo_counter_4bit_0_comparator_27_node_5);
    aux_level5_modulo_counter_4bit_0_comparator_27_and_23 = aux_level5_modulo_counter_4bit_0_comparator_27_node_1 && aux_level5_modulo_counter_4bit_0_comparator_27_not_14;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_24 = aux_level5_modulo_counter_4bit_0_comparator_27_not_13 && aux_level5_modulo_counter_4bit_0_comparator_27_node_5;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_32 = aux_level5_modulo_counter_4bit_0_comparator_27_xnor_22 && aux_level5_modulo_counter_4bit_0_comparator_27_and_20;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_34 = aux_level5_modulo_counter_4bit_0_comparator_27_xnor_22 && aux_level5_modulo_counter_4bit_0_comparator_27_and_21;
    aux_level5_modulo_counter_4bit_0_comparator_27_not_15 = !aux_level5_modulo_counter_4bit_0_comparator_27_node_2;
    aux_level5_modulo_counter_4bit_0_comparator_27_not_16 = !aux_level5_modulo_counter_4bit_0_comparator_27_node_6;
    aux_level5_modulo_counter_4bit_0_comparator_27_xnor_25 = !(aux_level5_modulo_counter_4bit_0_comparator_27_node_2 ^ aux_level5_modulo_counter_4bit_0_comparator_27_node_6);
    aux_level5_modulo_counter_4bit_0_comparator_27_or_33 = aux_level5_modulo_counter_4bit_0_comparator_27_and_23 || aux_level5_modulo_counter_4bit_0_comparator_27_and_32;
    aux_level5_modulo_counter_4bit_0_comparator_27_or_35 = aux_level5_modulo_counter_4bit_0_comparator_27_and_24 || aux_level5_modulo_counter_4bit_0_comparator_27_and_34;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_26 = aux_level5_modulo_counter_4bit_0_comparator_27_node_2 && aux_level5_modulo_counter_4bit_0_comparator_27_not_16;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_27 = aux_level5_modulo_counter_4bit_0_comparator_27_not_15 && aux_level5_modulo_counter_4bit_0_comparator_27_node_6;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_36 = aux_level5_modulo_counter_4bit_0_comparator_27_xnor_25 && aux_level5_modulo_counter_4bit_0_comparator_27_or_33;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_38 = aux_level5_modulo_counter_4bit_0_comparator_27_xnor_25 && aux_level5_modulo_counter_4bit_0_comparator_27_or_35;
    aux_level5_modulo_counter_4bit_0_comparator_27_not_17 = !aux_level5_modulo_counter_4bit_0_comparator_27_node_3;
    aux_level5_modulo_counter_4bit_0_comparator_27_not_18 = !aux_level5_modulo_counter_4bit_0_comparator_27_node_7;
    aux_level5_modulo_counter_4bit_0_comparator_27_xnor_19 = !(aux_level5_modulo_counter_4bit_0_comparator_27_node_0 ^ aux_level5_modulo_counter_4bit_0_comparator_27_node_4);
    aux_level5_modulo_counter_4bit_0_comparator_27_xnor_28 = !(aux_level5_modulo_counter_4bit_0_comparator_27_node_3 ^ aux_level5_modulo_counter_4bit_0_comparator_27_node_7);
    aux_level5_modulo_counter_4bit_0_comparator_27_or_37 = aux_level5_modulo_counter_4bit_0_comparator_27_and_26 || aux_level5_modulo_counter_4bit_0_comparator_27_and_36;
    aux_level5_modulo_counter_4bit_0_comparator_27_or_39 = aux_level5_modulo_counter_4bit_0_comparator_27_and_27 || aux_level5_modulo_counter_4bit_0_comparator_27_and_38;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_29 = aux_level5_modulo_counter_4bit_0_comparator_27_node_3 && aux_level5_modulo_counter_4bit_0_comparator_27_not_18;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_30 = aux_level5_modulo_counter_4bit_0_comparator_27_not_17 && aux_level5_modulo_counter_4bit_0_comparator_27_node_7;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_31 = aux_level5_modulo_counter_4bit_0_comparator_27_xnor_19 && aux_level5_modulo_counter_4bit_0_comparator_27_xnor_22 && aux_level5_modulo_counter_4bit_0_comparator_27_xnor_25 && aux_level5_modulo_counter_4bit_0_comparator_27_xnor_28;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_40 = aux_level5_modulo_counter_4bit_0_comparator_27_xnor_28 && aux_level5_modulo_counter_4bit_0_comparator_27_or_37;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_42 = aux_level5_modulo_counter_4bit_0_comparator_27_xnor_28 && aux_level5_modulo_counter_4bit_0_comparator_27_or_39;
    aux_level5_modulo_counter_4bit_0_comparator_27_or_41 = aux_level5_modulo_counter_4bit_0_comparator_27_and_29 || aux_level5_modulo_counter_4bit_0_comparator_27_and_40;
    aux_level5_modulo_counter_4bit_0_comparator_27_or_43 = aux_level5_modulo_counter_4bit_0_comparator_27_and_30 || aux_level5_modulo_counter_4bit_0_comparator_27_and_42;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_44 = aux_level5_modulo_counter_4bit_0_comparator_27_and_31 && aux_level5_modulo_counter_4bit_0_comparator_27_node_8;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_47 = aux_level5_modulo_counter_4bit_0_comparator_27_and_31 && aux_level5_modulo_counter_4bit_0_comparator_27_node_10;
    aux_level5_modulo_counter_4bit_0_comparator_27_or_45 = aux_level5_modulo_counter_4bit_0_comparator_27_or_41 || aux_level5_modulo_counter_4bit_0_comparator_27_and_44;
    aux_level5_modulo_counter_4bit_0_comparator_27_and_46 = aux_level5_modulo_counter_4bit_0_comparator_27_and_31 && aux_level5_modulo_counter_4bit_0_comparator_27_node_9;
    aux_level5_modulo_counter_4bit_0_comparator_27_or_48 = aux_level5_modulo_counter_4bit_0_comparator_27_or_43 || aux_level5_modulo_counter_4bit_0_comparator_27_and_47;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_49 = aux_level5_modulo_counter_4bit_0_comparator_27_or_45;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_50 = aux_level5_modulo_counter_4bit_0_comparator_27_and_46;
    aux_level5_modulo_counter_4bit_0_comparator_27_node_51 = aux_level5_modulo_counter_4bit_0_comparator_27_or_48;
    aux_level5_modulo_counter_4bit_0_comparator_27_greater = aux_level5_modulo_counter_4bit_0_comparator_27_node_49;
    aux_level5_modulo_counter_4bit_0_comparator_27_equal_1 = aux_level5_modulo_counter_4bit_0_comparator_27_node_50;
    aux_level5_modulo_counter_4bit_0_comparator_27_less_2 = aux_level5_modulo_counter_4bit_0_comparator_27_node_51;
    // End IC: Comparator
    aux_level5_modulo_counter_4bit_0_not_10 = !aux_level5_modulo_counter_4bit_0_ff0_1_q;
    aux_level5_modulo_counter_4bit_0_xor_13 = aux_level5_modulo_counter_4bit_0_ff1_2_q ^ aux_level5_modulo_counter_4bit_0_ff0_1_q;
    aux_level5_modulo_counter_4bit_0_xor_14 = aux_level5_modulo_counter_4bit_0_ff2_3_q ^ aux_level5_modulo_counter_4bit_0_and_11;
    aux_level5_modulo_counter_4bit_0_xor_15 = aux_level5_modulo_counter_4bit_0_ff3_4_q ^ aux_level5_modulo_counter_4bit_0_and_12;
    aux_level5_modulo_counter_4bit_0_not_30 = !aux_level5_modulo_counter_4bit_0_comparator_27_less_2;
    aux_level5_modulo_counter_4bit_0_node_5 = aux_level5_modulo_counter_4bit_0_ff0_1_q;
    aux_level5_modulo_counter_4bit_0_node_6 = aux_level5_modulo_counter_4bit_0_ff1_2_q;
    aux_level5_modulo_counter_4bit_0_node_7 = aux_level5_modulo_counter_4bit_0_ff2_3_q;
    aux_level5_modulo_counter_4bit_0_node_8 = aux_level5_modulo_counter_4bit_0_ff3_4_q;
    aux_level5_modulo_counter_4bit_0_node_31 = aux_level5_modulo_counter_4bit_0_not_30;
    aux_level5_modulo_counter_4bit_0_and_32 = aux_level5_modulo_counter_4bit_0_not_10 && aux_level5_modulo_counter_4bit_0_comparator_27_less_2;
    aux_level5_modulo_counter_4bit_0_and_33 = aux_level5_modulo_counter_4bit_0_xor_13 && aux_level5_modulo_counter_4bit_0_comparator_27_less_2;
    aux_level5_modulo_counter_4bit_0_and_34 = aux_level5_modulo_counter_4bit_0_xor_14 && aux_level5_modulo_counter_4bit_0_comparator_27_less_2;
    aux_level5_modulo_counter_4bit_0_and_35 = aux_level5_modulo_counter_4bit_0_xor_15 && aux_level5_modulo_counter_4bit_0_comparator_27_less_2;
    aux_level5_modulo_counter_4bit_0_q0 = aux_level5_modulo_counter_4bit_0_node_5;
    aux_level5_modulo_counter_4bit_0_q1_1 = aux_level5_modulo_counter_4bit_0_node_6;
    aux_level5_modulo_counter_4bit_0_q2_2 = aux_level5_modulo_counter_4bit_0_node_7;
    aux_level5_modulo_counter_4bit_0_q3_3 = aux_level5_modulo_counter_4bit_0_node_8;
    aux_level5_modulo_counter_4bit_0_overflow_4 = aux_level5_modulo_counter_4bit_0_node_31;
    // End IC: LEVEL5_MODULO_COUNTER_4BIT
}

void loop() {
    // Reading input data //.
    input_switch1_val = digitalRead(input_switch1);
    input_switch2_val = digitalRead(input_switch2);
    input_switch3_val = digitalRead(input_switch3);
    input_switch4_val = digitalRead(input_switch4);
    input_switch5_val = digitalRead(input_switch5);
    input_switch6_val = digitalRead(input_switch6);

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level5_modulo_counter_4bit_0_q0);
    digitalWrite(led2_1, aux_level5_modulo_counter_4bit_0_q1_1);
    digitalWrite(led3_1, aux_level5_modulo_counter_4bit_0_q2_2);
    digitalWrite(led4_1, aux_level5_modulo_counter_4bit_0_q3_3);
    digitalWrite(led5_1, aux_level5_modulo_counter_4bit_0_overflow_4);
}
