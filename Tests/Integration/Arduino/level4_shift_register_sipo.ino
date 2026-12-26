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
// IC: BIT 0
bool aux_level4_shift_register_sipo_0_bit_0_2_q = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_q_bar_1 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_0 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_1 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_2 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_3 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_not_4 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_not_5 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_not_6 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_not_7 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_and_8 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_and_9 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_or_10 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_or_11 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_nor_12 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_nor_13 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_14 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_15 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_and_16 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_and_17 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_or_18 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_or_19 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_nor_20 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_nor_21 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_22 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_23 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_24 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_25 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_26 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_27 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_28 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_29 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_30 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_31 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_32 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_33 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_34 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_35 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_36 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_37 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_38 = LOW;
bool aux_level4_shift_register_sipo_0_bit_0_2_node_39 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_0_2_0 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_0_2_1 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_0_2_2 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_0_2_3 = LOW;
// End IC: BIT 0
bool aux_level4_shift_register_sipo_0_node_3 = LOW;
bool aux_level4_shift_register_sipo_0_node_4 = LOW;
bool aux_level4_shift_register_sipo_0_node_5 = LOW;
bool aux_level4_shift_register_sipo_0_node_6 = LOW;
bool aux_level4_shift_register_sipo_0_node_7 = LOW;
bool aux_level4_shift_register_sipo_0_node_8 = LOW;
bool aux_level4_shift_register_sipo_0_node_9 = LOW;
// IC: BIT 1
bool aux_level4_shift_register_sipo_0_bit_1_10_q = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_q_bar_1 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_0 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_1 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_2 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_3 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_not_4 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_not_5 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_not_6 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_not_7 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_and_8 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_and_9 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_or_10 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_or_11 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_nor_12 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_nor_13 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_14 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_15 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_and_16 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_and_17 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_or_18 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_or_19 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_nor_20 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_nor_21 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_22 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_23 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_24 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_25 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_26 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_27 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_28 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_29 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_30 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_31 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_32 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_33 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_34 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_35 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_36 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_37 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_38 = LOW;
bool aux_level4_shift_register_sipo_0_bit_1_10_node_39 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_1_10_0 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_1_10_1 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_1_10_2 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_1_10_3 = LOW;
// End IC: BIT 1
bool aux_level4_shift_register_sipo_0_node_11 = LOW;
bool aux_level4_shift_register_sipo_0_node_12 = LOW;
bool aux_level4_shift_register_sipo_0_node_13 = LOW;
bool aux_level4_shift_register_sipo_0_node_14 = LOW;
bool aux_level4_shift_register_sipo_0_node_15 = LOW;
// IC: BIT 2
bool aux_level4_shift_register_sipo_0_bit_2_16_q = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_q_bar_1 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_0 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_1 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_2 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_3 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_not_4 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_not_5 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_not_6 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_not_7 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_and_8 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_and_9 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_or_10 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_or_11 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_nor_12 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_nor_13 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_14 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_15 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_and_16 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_and_17 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_or_18 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_or_19 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_nor_20 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_nor_21 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_22 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_23 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_24 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_25 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_26 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_27 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_28 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_29 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_30 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_31 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_32 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_33 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_34 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_35 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_36 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_37 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_38 = LOW;
bool aux_level4_shift_register_sipo_0_bit_2_16_node_39 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_2_16_0 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_2_16_1 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_2_16_2 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_2_16_3 = LOW;
// End IC: BIT 2
bool aux_level4_shift_register_sipo_0_node_17 = LOW;
bool aux_level4_shift_register_sipo_0_node_18 = LOW;
bool aux_level4_shift_register_sipo_0_node_19 = LOW;
bool aux_level4_shift_register_sipo_0_node_20 = LOW;
bool aux_level4_shift_register_sipo_0_node_21 = LOW;
// IC: BIT 3
bool aux_level4_shift_register_sipo_0_bit_3_22_q = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_q_bar_1 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_0 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_1 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_2 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_3 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_not_4 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_not_5 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_not_6 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_not_7 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_and_8 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_and_9 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_or_10 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_or_11 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_nor_12 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_nor_13 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_14 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_15 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_and_16 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_and_17 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_or_18 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_or_19 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_nor_20 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_nor_21 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_22 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_23 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_24 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_25 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_26 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_27 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_28 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_29 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_30 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_31 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_32 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_33 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_34 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_35 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_36 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_37 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_38 = LOW;
bool aux_level4_shift_register_sipo_0_bit_3_22_node_39 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_3_22_0 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_3_22_1 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_3_22_2 = LOW;
bool aux_ic_input_level4_shift_register_sipo_0_bit_3_22_3 = LOW;
// End IC: BIT 3
bool aux_level4_shift_register_sipo_0_node_23 = LOW;
bool aux_level4_shift_register_sipo_0_node_24 = LOW;
bool aux_level4_shift_register_sipo_0_node_25 = LOW;
bool aux_level4_shift_register_sipo_0_node_26 = LOW;
bool aux_level4_shift_register_sipo_0_node_27 = LOW;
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
    aux_level4_shift_register_sipo_0_node_3 = aux_level4_shift_register_sipo_0_node_1;
    aux_level4_shift_register_sipo_0_node_5 = aux_level4_shift_register_sipo_0_node_0;
    aux_level4_shift_register_sipo_0_node_4 = aux_level4_shift_register_sipo_0_node_3;
    aux_level4_shift_register_sipo_0_node_6 = aux_level4_shift_register_sipo_0_node_5;
    // IC: BIT 0
    aux_ic_input_level4_shift_register_sipo_0_bit_0_2_0 = aux_level4_shift_register_sipo_0_node_4;
    aux_ic_input_level4_shift_register_sipo_0_bit_0_2_1 = aux_level4_shift_register_sipo_0_node_6;
    aux_ic_input_level4_shift_register_sipo_0_bit_0_2_2 = HIGH;
    aux_ic_input_level4_shift_register_sipo_0_bit_0_2_3 = HIGH;
    aux_level4_shift_register_sipo_0_bit_0_2_node_1 = aux_ic_input_level4_shift_register_sipo_0_bit_0_2_1;
    aux_level4_shift_register_sipo_0_bit_0_2_node_0 = aux_ic_input_level4_shift_register_sipo_0_bit_0_2_0;
    aux_level4_shift_register_sipo_0_bit_0_2_node_3 = aux_ic_input_level4_shift_register_sipo_0_bit_0_2_3;
    aux_level4_shift_register_sipo_0_bit_0_2_node_2 = aux_ic_input_level4_shift_register_sipo_0_bit_0_2_2;
    aux_level4_shift_register_sipo_0_bit_0_2_node_24 = aux_level4_shift_register_sipo_0_bit_0_2_node_1;
    aux_level4_shift_register_sipo_0_bit_0_2_not_4 = !aux_level4_shift_register_sipo_0_bit_0_2_node_24;
    aux_level4_shift_register_sipo_0_bit_0_2_node_14 = aux_level4_shift_register_sipo_0_bit_0_2_node_0;
    aux_level4_shift_register_sipo_0_bit_0_2_not_6 = !aux_level4_shift_register_sipo_0_bit_0_2_node_3;
    aux_level4_shift_register_sipo_0_bit_0_2_node_15 = aux_level4_shift_register_sipo_0_bit_0_2_node_14;
    aux_level4_shift_register_sipo_0_bit_0_2_node_25 = aux_level4_shift_register_sipo_0_bit_0_2_not_4;
    aux_level4_shift_register_sipo_0_bit_0_2_not_7 = !aux_level4_shift_register_sipo_0_bit_0_2_node_15;
    aux_level4_shift_register_sipo_0_bit_0_2_node_27 = aux_level4_shift_register_sipo_0_bit_0_2_node_25;
    aux_level4_shift_register_sipo_0_bit_0_2_node_36 = aux_level4_shift_register_sipo_0_bit_0_2_not_6;
    aux_level4_shift_register_sipo_0_bit_0_2_not_5 = !aux_level4_shift_register_sipo_0_bit_0_2_node_2;
    aux_level4_shift_register_sipo_0_bit_0_2_and_9 = aux_level4_shift_register_sipo_0_bit_0_2_node_27 && aux_level4_shift_register_sipo_0_bit_0_2_not_7;
    aux_level4_shift_register_sipo_0_bit_0_2_node_28 = aux_level4_shift_register_sipo_0_bit_0_2_node_24;
    aux_level4_shift_register_sipo_0_bit_0_2_node_37 = aux_level4_shift_register_sipo_0_bit_0_2_node_36;
    aux_level4_shift_register_sipo_0_bit_0_2_or_11 = aux_level4_shift_register_sipo_0_bit_0_2_and_9 || aux_level4_shift_register_sipo_0_bit_0_2_node_37;
    aux_level4_shift_register_sipo_0_bit_0_2_node_29 = aux_level4_shift_register_sipo_0_bit_0_2_node_28;
    aux_level4_shift_register_sipo_0_bit_0_2_node_32 = aux_level4_shift_register_sipo_0_bit_0_2_not_5;
    aux_level4_shift_register_sipo_0_bit_0_2_nor_13 = !(aux_level4_shift_register_sipo_0_bit_0_2_nor_12 || aux_level4_shift_register_sipo_0_bit_0_2_or_11);
    aux_level4_shift_register_sipo_0_bit_0_2_node_30 = aux_level4_shift_register_sipo_0_bit_0_2_node_29;
    aux_level4_shift_register_sipo_0_bit_0_2_node_34 = aux_level4_shift_register_sipo_0_bit_0_2_node_32;
    aux_level4_shift_register_sipo_0_bit_0_2_and_17 = aux_level4_shift_register_sipo_0_bit_0_2_nor_13 && aux_level4_shift_register_sipo_0_bit_0_2_node_30;
    aux_level4_shift_register_sipo_0_bit_0_2_node_26 = aux_level4_shift_register_sipo_0_bit_0_2_node_25;
    aux_level4_shift_register_sipo_0_bit_0_2_node_35 = aux_level4_shift_register_sipo_0_bit_0_2_node_34;
    aux_level4_shift_register_sipo_0_bit_0_2_node_38 = aux_level4_shift_register_sipo_0_bit_0_2_node_36;
    aux_level4_shift_register_sipo_0_bit_0_2_and_8 = aux_level4_shift_register_sipo_0_bit_0_2_node_14 && aux_level4_shift_register_sipo_0_bit_0_2_node_26;
    aux_level4_shift_register_sipo_0_bit_0_2_and_16 = aux_level4_shift_register_sipo_0_bit_0_2_nor_12 && aux_level4_shift_register_sipo_0_bit_0_2_node_31;
    aux_level4_shift_register_sipo_0_bit_0_2_or_18 = aux_level4_shift_register_sipo_0_bit_0_2_and_17 || aux_level4_shift_register_sipo_0_bit_0_2_node_35;
    aux_level4_shift_register_sipo_0_bit_0_2_node_33 = aux_level4_shift_register_sipo_0_bit_0_2_node_32;
    aux_level4_shift_register_sipo_0_bit_0_2_node_39 = aux_level4_shift_register_sipo_0_bit_0_2_node_38;
    aux_level4_shift_register_sipo_0_bit_0_2_or_10 = aux_level4_shift_register_sipo_0_bit_0_2_and_8 || aux_level4_shift_register_sipo_0_bit_0_2_node_33;
    aux_level4_shift_register_sipo_0_bit_0_2_or_19 = aux_level4_shift_register_sipo_0_bit_0_2_and_16 || aux_level4_shift_register_sipo_0_bit_0_2_node_39;
    aux_level4_shift_register_sipo_0_bit_0_2_nor_21 = !(aux_level4_shift_register_sipo_0_bit_0_2_nor_20 || aux_level4_shift_register_sipo_0_bit_0_2_or_18);
    aux_level4_shift_register_sipo_0_bit_0_2_nor_12 = !(aux_level4_shift_register_sipo_0_bit_0_2_or_10 || aux_level4_shift_register_sipo_0_bit_0_2_nor_13);
    aux_level4_shift_register_sipo_0_bit_0_2_nor_20 = !(aux_level4_shift_register_sipo_0_bit_0_2_or_19 || aux_level4_shift_register_sipo_0_bit_0_2_nor_21);
    aux_level4_shift_register_sipo_0_bit_0_2_node_22 = aux_level4_shift_register_sipo_0_bit_0_2_nor_20;
    aux_level4_shift_register_sipo_0_bit_0_2_node_23 = aux_level4_shift_register_sipo_0_bit_0_2_nor_21;
    aux_level4_shift_register_sipo_0_bit_0_2_node_31 = aux_level4_shift_register_sipo_0_bit_0_2_node_30;
    aux_level4_shift_register_sipo_0_bit_0_2_q = aux_level4_shift_register_sipo_0_bit_0_2_node_22;
    aux_level4_shift_register_sipo_0_bit_0_2_q_bar_1 = aux_level4_shift_register_sipo_0_bit_0_2_node_23;
    // End IC: BIT 0
    aux_level4_shift_register_sipo_0_node_11 = aux_level4_shift_register_sipo_0_node_5;
    aux_level4_shift_register_sipo_0_node_7 = aux_level4_shift_register_sipo_0_bit_0_2_q;
    aux_level4_shift_register_sipo_0_node_12 = aux_level4_shift_register_sipo_0_node_11;
    // IC: BIT 1
    aux_ic_input_level4_shift_register_sipo_0_bit_1_10_0 = aux_level4_shift_register_sipo_0_node_7;
    aux_ic_input_level4_shift_register_sipo_0_bit_1_10_1 = aux_level4_shift_register_sipo_0_node_12;
    aux_ic_input_level4_shift_register_sipo_0_bit_1_10_2 = HIGH;
    aux_ic_input_level4_shift_register_sipo_0_bit_1_10_3 = HIGH;
    aux_level4_shift_register_sipo_0_bit_1_10_node_1 = aux_ic_input_level4_shift_register_sipo_0_bit_1_10_1;
    aux_level4_shift_register_sipo_0_bit_1_10_node_0 = aux_ic_input_level4_shift_register_sipo_0_bit_1_10_0;
    aux_level4_shift_register_sipo_0_bit_1_10_node_3 = aux_ic_input_level4_shift_register_sipo_0_bit_1_10_3;
    aux_level4_shift_register_sipo_0_bit_1_10_node_2 = aux_ic_input_level4_shift_register_sipo_0_bit_1_10_2;
    aux_level4_shift_register_sipo_0_bit_1_10_node_24 = aux_level4_shift_register_sipo_0_bit_1_10_node_1;
    aux_level4_shift_register_sipo_0_bit_1_10_not_4 = !aux_level4_shift_register_sipo_0_bit_1_10_node_24;
    aux_level4_shift_register_sipo_0_bit_1_10_node_14 = aux_level4_shift_register_sipo_0_bit_1_10_node_0;
    aux_level4_shift_register_sipo_0_bit_1_10_not_6 = !aux_level4_shift_register_sipo_0_bit_1_10_node_3;
    aux_level4_shift_register_sipo_0_bit_1_10_node_15 = aux_level4_shift_register_sipo_0_bit_1_10_node_14;
    aux_level4_shift_register_sipo_0_bit_1_10_node_25 = aux_level4_shift_register_sipo_0_bit_1_10_not_4;
    aux_level4_shift_register_sipo_0_bit_1_10_not_7 = !aux_level4_shift_register_sipo_0_bit_1_10_node_15;
    aux_level4_shift_register_sipo_0_bit_1_10_node_27 = aux_level4_shift_register_sipo_0_bit_1_10_node_25;
    aux_level4_shift_register_sipo_0_bit_1_10_node_36 = aux_level4_shift_register_sipo_0_bit_1_10_not_6;
    aux_level4_shift_register_sipo_0_bit_1_10_not_5 = !aux_level4_shift_register_sipo_0_bit_1_10_node_2;
    aux_level4_shift_register_sipo_0_bit_1_10_and_9 = aux_level4_shift_register_sipo_0_bit_1_10_node_27 && aux_level4_shift_register_sipo_0_bit_1_10_not_7;
    aux_level4_shift_register_sipo_0_bit_1_10_node_28 = aux_level4_shift_register_sipo_0_bit_1_10_node_24;
    aux_level4_shift_register_sipo_0_bit_1_10_node_37 = aux_level4_shift_register_sipo_0_bit_1_10_node_36;
    aux_level4_shift_register_sipo_0_bit_1_10_or_11 = aux_level4_shift_register_sipo_0_bit_1_10_and_9 || aux_level4_shift_register_sipo_0_bit_1_10_node_37;
    aux_level4_shift_register_sipo_0_bit_1_10_node_29 = aux_level4_shift_register_sipo_0_bit_1_10_node_28;
    aux_level4_shift_register_sipo_0_bit_1_10_node_32 = aux_level4_shift_register_sipo_0_bit_1_10_not_5;
    aux_level4_shift_register_sipo_0_bit_1_10_nor_13 = !(aux_level4_shift_register_sipo_0_bit_1_10_nor_12 || aux_level4_shift_register_sipo_0_bit_1_10_or_11);
    aux_level4_shift_register_sipo_0_bit_1_10_node_30 = aux_level4_shift_register_sipo_0_bit_1_10_node_29;
    aux_level4_shift_register_sipo_0_bit_1_10_node_34 = aux_level4_shift_register_sipo_0_bit_1_10_node_32;
    aux_level4_shift_register_sipo_0_bit_1_10_and_17 = aux_level4_shift_register_sipo_0_bit_1_10_nor_13 && aux_level4_shift_register_sipo_0_bit_1_10_node_30;
    aux_level4_shift_register_sipo_0_bit_1_10_node_26 = aux_level4_shift_register_sipo_0_bit_1_10_node_25;
    aux_level4_shift_register_sipo_0_bit_1_10_node_35 = aux_level4_shift_register_sipo_0_bit_1_10_node_34;
    aux_level4_shift_register_sipo_0_bit_1_10_node_38 = aux_level4_shift_register_sipo_0_bit_1_10_node_36;
    aux_level4_shift_register_sipo_0_bit_1_10_and_8 = aux_level4_shift_register_sipo_0_bit_1_10_node_14 && aux_level4_shift_register_sipo_0_bit_1_10_node_26;
    aux_level4_shift_register_sipo_0_bit_1_10_and_16 = aux_level4_shift_register_sipo_0_bit_1_10_nor_12 && aux_level4_shift_register_sipo_0_bit_1_10_node_31;
    aux_level4_shift_register_sipo_0_bit_1_10_or_18 = aux_level4_shift_register_sipo_0_bit_1_10_and_17 || aux_level4_shift_register_sipo_0_bit_1_10_node_35;
    aux_level4_shift_register_sipo_0_bit_1_10_node_33 = aux_level4_shift_register_sipo_0_bit_1_10_node_32;
    aux_level4_shift_register_sipo_0_bit_1_10_node_39 = aux_level4_shift_register_sipo_0_bit_1_10_node_38;
    aux_level4_shift_register_sipo_0_bit_1_10_or_10 = aux_level4_shift_register_sipo_0_bit_1_10_and_8 || aux_level4_shift_register_sipo_0_bit_1_10_node_33;
    aux_level4_shift_register_sipo_0_bit_1_10_or_19 = aux_level4_shift_register_sipo_0_bit_1_10_and_16 || aux_level4_shift_register_sipo_0_bit_1_10_node_39;
    aux_level4_shift_register_sipo_0_bit_1_10_nor_21 = !(aux_level4_shift_register_sipo_0_bit_1_10_nor_20 || aux_level4_shift_register_sipo_0_bit_1_10_or_18);
    aux_level4_shift_register_sipo_0_bit_1_10_nor_12 = !(aux_level4_shift_register_sipo_0_bit_1_10_or_10 || aux_level4_shift_register_sipo_0_bit_1_10_nor_13);
    aux_level4_shift_register_sipo_0_bit_1_10_nor_20 = !(aux_level4_shift_register_sipo_0_bit_1_10_or_19 || aux_level4_shift_register_sipo_0_bit_1_10_nor_21);
    aux_level4_shift_register_sipo_0_bit_1_10_node_22 = aux_level4_shift_register_sipo_0_bit_1_10_nor_20;
    aux_level4_shift_register_sipo_0_bit_1_10_node_23 = aux_level4_shift_register_sipo_0_bit_1_10_nor_21;
    aux_level4_shift_register_sipo_0_bit_1_10_node_31 = aux_level4_shift_register_sipo_0_bit_1_10_node_30;
    aux_level4_shift_register_sipo_0_bit_1_10_q = aux_level4_shift_register_sipo_0_bit_1_10_node_22;
    aux_level4_shift_register_sipo_0_bit_1_10_q_bar_1 = aux_level4_shift_register_sipo_0_bit_1_10_node_23;
    // End IC: BIT 1
    aux_level4_shift_register_sipo_0_node_17 = aux_level4_shift_register_sipo_0_node_11;
    aux_level4_shift_register_sipo_0_node_13 = aux_level4_shift_register_sipo_0_bit_1_10_q;
    aux_level4_shift_register_sipo_0_node_18 = aux_level4_shift_register_sipo_0_node_17;
    // IC: BIT 2
    aux_ic_input_level4_shift_register_sipo_0_bit_2_16_0 = aux_level4_shift_register_sipo_0_node_13;
    aux_ic_input_level4_shift_register_sipo_0_bit_2_16_1 = aux_level4_shift_register_sipo_0_node_18;
    aux_ic_input_level4_shift_register_sipo_0_bit_2_16_2 = HIGH;
    aux_ic_input_level4_shift_register_sipo_0_bit_2_16_3 = HIGH;
    aux_level4_shift_register_sipo_0_bit_2_16_node_1 = aux_ic_input_level4_shift_register_sipo_0_bit_2_16_1;
    aux_level4_shift_register_sipo_0_bit_2_16_node_0 = aux_ic_input_level4_shift_register_sipo_0_bit_2_16_0;
    aux_level4_shift_register_sipo_0_bit_2_16_node_3 = aux_ic_input_level4_shift_register_sipo_0_bit_2_16_3;
    aux_level4_shift_register_sipo_0_bit_2_16_node_2 = aux_ic_input_level4_shift_register_sipo_0_bit_2_16_2;
    aux_level4_shift_register_sipo_0_bit_2_16_node_24 = aux_level4_shift_register_sipo_0_bit_2_16_node_1;
    aux_level4_shift_register_sipo_0_bit_2_16_not_4 = !aux_level4_shift_register_sipo_0_bit_2_16_node_24;
    aux_level4_shift_register_sipo_0_bit_2_16_node_14 = aux_level4_shift_register_sipo_0_bit_2_16_node_0;
    aux_level4_shift_register_sipo_0_bit_2_16_not_6 = !aux_level4_shift_register_sipo_0_bit_2_16_node_3;
    aux_level4_shift_register_sipo_0_bit_2_16_node_15 = aux_level4_shift_register_sipo_0_bit_2_16_node_14;
    aux_level4_shift_register_sipo_0_bit_2_16_node_25 = aux_level4_shift_register_sipo_0_bit_2_16_not_4;
    aux_level4_shift_register_sipo_0_bit_2_16_not_7 = !aux_level4_shift_register_sipo_0_bit_2_16_node_15;
    aux_level4_shift_register_sipo_0_bit_2_16_node_27 = aux_level4_shift_register_sipo_0_bit_2_16_node_25;
    aux_level4_shift_register_sipo_0_bit_2_16_node_36 = aux_level4_shift_register_sipo_0_bit_2_16_not_6;
    aux_level4_shift_register_sipo_0_bit_2_16_not_5 = !aux_level4_shift_register_sipo_0_bit_2_16_node_2;
    aux_level4_shift_register_sipo_0_bit_2_16_and_9 = aux_level4_shift_register_sipo_0_bit_2_16_node_27 && aux_level4_shift_register_sipo_0_bit_2_16_not_7;
    aux_level4_shift_register_sipo_0_bit_2_16_node_28 = aux_level4_shift_register_sipo_0_bit_2_16_node_24;
    aux_level4_shift_register_sipo_0_bit_2_16_node_37 = aux_level4_shift_register_sipo_0_bit_2_16_node_36;
    aux_level4_shift_register_sipo_0_bit_2_16_or_11 = aux_level4_shift_register_sipo_0_bit_2_16_and_9 || aux_level4_shift_register_sipo_0_bit_2_16_node_37;
    aux_level4_shift_register_sipo_0_bit_2_16_node_29 = aux_level4_shift_register_sipo_0_bit_2_16_node_28;
    aux_level4_shift_register_sipo_0_bit_2_16_node_32 = aux_level4_shift_register_sipo_0_bit_2_16_not_5;
    aux_level4_shift_register_sipo_0_bit_2_16_nor_13 = !(aux_level4_shift_register_sipo_0_bit_2_16_nor_12 || aux_level4_shift_register_sipo_0_bit_2_16_or_11);
    aux_level4_shift_register_sipo_0_bit_2_16_node_30 = aux_level4_shift_register_sipo_0_bit_2_16_node_29;
    aux_level4_shift_register_sipo_0_bit_2_16_node_34 = aux_level4_shift_register_sipo_0_bit_2_16_node_32;
    aux_level4_shift_register_sipo_0_bit_2_16_and_17 = aux_level4_shift_register_sipo_0_bit_2_16_nor_13 && aux_level4_shift_register_sipo_0_bit_2_16_node_30;
    aux_level4_shift_register_sipo_0_bit_2_16_node_26 = aux_level4_shift_register_sipo_0_bit_2_16_node_25;
    aux_level4_shift_register_sipo_0_bit_2_16_node_35 = aux_level4_shift_register_sipo_0_bit_2_16_node_34;
    aux_level4_shift_register_sipo_0_bit_2_16_node_38 = aux_level4_shift_register_sipo_0_bit_2_16_node_36;
    aux_level4_shift_register_sipo_0_bit_2_16_and_8 = aux_level4_shift_register_sipo_0_bit_2_16_node_14 && aux_level4_shift_register_sipo_0_bit_2_16_node_26;
    aux_level4_shift_register_sipo_0_bit_2_16_and_16 = aux_level4_shift_register_sipo_0_bit_2_16_nor_12 && aux_level4_shift_register_sipo_0_bit_2_16_node_31;
    aux_level4_shift_register_sipo_0_bit_2_16_or_18 = aux_level4_shift_register_sipo_0_bit_2_16_and_17 || aux_level4_shift_register_sipo_0_bit_2_16_node_35;
    aux_level4_shift_register_sipo_0_bit_2_16_node_33 = aux_level4_shift_register_sipo_0_bit_2_16_node_32;
    aux_level4_shift_register_sipo_0_bit_2_16_node_39 = aux_level4_shift_register_sipo_0_bit_2_16_node_38;
    aux_level4_shift_register_sipo_0_bit_2_16_or_10 = aux_level4_shift_register_sipo_0_bit_2_16_and_8 || aux_level4_shift_register_sipo_0_bit_2_16_node_33;
    aux_level4_shift_register_sipo_0_bit_2_16_or_19 = aux_level4_shift_register_sipo_0_bit_2_16_and_16 || aux_level4_shift_register_sipo_0_bit_2_16_node_39;
    aux_level4_shift_register_sipo_0_bit_2_16_nor_21 = !(aux_level4_shift_register_sipo_0_bit_2_16_nor_20 || aux_level4_shift_register_sipo_0_bit_2_16_or_18);
    aux_level4_shift_register_sipo_0_bit_2_16_nor_12 = !(aux_level4_shift_register_sipo_0_bit_2_16_or_10 || aux_level4_shift_register_sipo_0_bit_2_16_nor_13);
    aux_level4_shift_register_sipo_0_bit_2_16_nor_20 = !(aux_level4_shift_register_sipo_0_bit_2_16_or_19 || aux_level4_shift_register_sipo_0_bit_2_16_nor_21);
    aux_level4_shift_register_sipo_0_bit_2_16_node_22 = aux_level4_shift_register_sipo_0_bit_2_16_nor_20;
    aux_level4_shift_register_sipo_0_bit_2_16_node_23 = aux_level4_shift_register_sipo_0_bit_2_16_nor_21;
    aux_level4_shift_register_sipo_0_bit_2_16_node_31 = aux_level4_shift_register_sipo_0_bit_2_16_node_30;
    aux_level4_shift_register_sipo_0_bit_2_16_q = aux_level4_shift_register_sipo_0_bit_2_16_node_22;
    aux_level4_shift_register_sipo_0_bit_2_16_q_bar_1 = aux_level4_shift_register_sipo_0_bit_2_16_node_23;
    // End IC: BIT 2
    aux_level4_shift_register_sipo_0_node_23 = aux_level4_shift_register_sipo_0_node_17;
    aux_level4_shift_register_sipo_0_node_19 = aux_level4_shift_register_sipo_0_bit_2_16_q;
    aux_level4_shift_register_sipo_0_node_24 = aux_level4_shift_register_sipo_0_node_23;
    // IC: BIT 3
    aux_ic_input_level4_shift_register_sipo_0_bit_3_22_0 = aux_level4_shift_register_sipo_0_node_19;
    aux_ic_input_level4_shift_register_sipo_0_bit_3_22_1 = aux_level4_shift_register_sipo_0_node_24;
    aux_ic_input_level4_shift_register_sipo_0_bit_3_22_2 = HIGH;
    aux_ic_input_level4_shift_register_sipo_0_bit_3_22_3 = HIGH;
    aux_level4_shift_register_sipo_0_bit_3_22_node_1 = aux_ic_input_level4_shift_register_sipo_0_bit_3_22_1;
    aux_level4_shift_register_sipo_0_bit_3_22_node_0 = aux_ic_input_level4_shift_register_sipo_0_bit_3_22_0;
    aux_level4_shift_register_sipo_0_bit_3_22_node_3 = aux_ic_input_level4_shift_register_sipo_0_bit_3_22_3;
    aux_level4_shift_register_sipo_0_bit_3_22_node_2 = aux_ic_input_level4_shift_register_sipo_0_bit_3_22_2;
    aux_level4_shift_register_sipo_0_bit_3_22_node_24 = aux_level4_shift_register_sipo_0_bit_3_22_node_1;
    aux_level4_shift_register_sipo_0_bit_3_22_not_4 = !aux_level4_shift_register_sipo_0_bit_3_22_node_24;
    aux_level4_shift_register_sipo_0_bit_3_22_node_14 = aux_level4_shift_register_sipo_0_bit_3_22_node_0;
    aux_level4_shift_register_sipo_0_bit_3_22_not_6 = !aux_level4_shift_register_sipo_0_bit_3_22_node_3;
    aux_level4_shift_register_sipo_0_bit_3_22_node_15 = aux_level4_shift_register_sipo_0_bit_3_22_node_14;
    aux_level4_shift_register_sipo_0_bit_3_22_node_25 = aux_level4_shift_register_sipo_0_bit_3_22_not_4;
    aux_level4_shift_register_sipo_0_bit_3_22_not_7 = !aux_level4_shift_register_sipo_0_bit_3_22_node_15;
    aux_level4_shift_register_sipo_0_bit_3_22_node_27 = aux_level4_shift_register_sipo_0_bit_3_22_node_25;
    aux_level4_shift_register_sipo_0_bit_3_22_node_36 = aux_level4_shift_register_sipo_0_bit_3_22_not_6;
    aux_level4_shift_register_sipo_0_bit_3_22_not_5 = !aux_level4_shift_register_sipo_0_bit_3_22_node_2;
    aux_level4_shift_register_sipo_0_bit_3_22_and_9 = aux_level4_shift_register_sipo_0_bit_3_22_node_27 && aux_level4_shift_register_sipo_0_bit_3_22_not_7;
    aux_level4_shift_register_sipo_0_bit_3_22_node_28 = aux_level4_shift_register_sipo_0_bit_3_22_node_24;
    aux_level4_shift_register_sipo_0_bit_3_22_node_37 = aux_level4_shift_register_sipo_0_bit_3_22_node_36;
    aux_level4_shift_register_sipo_0_bit_3_22_or_11 = aux_level4_shift_register_sipo_0_bit_3_22_and_9 || aux_level4_shift_register_sipo_0_bit_3_22_node_37;
    aux_level4_shift_register_sipo_0_bit_3_22_node_29 = aux_level4_shift_register_sipo_0_bit_3_22_node_28;
    aux_level4_shift_register_sipo_0_bit_3_22_node_32 = aux_level4_shift_register_sipo_0_bit_3_22_not_5;
    aux_level4_shift_register_sipo_0_bit_3_22_nor_13 = !(aux_level4_shift_register_sipo_0_bit_3_22_nor_12 || aux_level4_shift_register_sipo_0_bit_3_22_or_11);
    aux_level4_shift_register_sipo_0_bit_3_22_node_30 = aux_level4_shift_register_sipo_0_bit_3_22_node_29;
    aux_level4_shift_register_sipo_0_bit_3_22_node_34 = aux_level4_shift_register_sipo_0_bit_3_22_node_32;
    aux_level4_shift_register_sipo_0_bit_3_22_and_17 = aux_level4_shift_register_sipo_0_bit_3_22_nor_13 && aux_level4_shift_register_sipo_0_bit_3_22_node_30;
    aux_level4_shift_register_sipo_0_bit_3_22_node_26 = aux_level4_shift_register_sipo_0_bit_3_22_node_25;
    aux_level4_shift_register_sipo_0_bit_3_22_node_35 = aux_level4_shift_register_sipo_0_bit_3_22_node_34;
    aux_level4_shift_register_sipo_0_bit_3_22_node_38 = aux_level4_shift_register_sipo_0_bit_3_22_node_36;
    aux_level4_shift_register_sipo_0_bit_3_22_and_8 = aux_level4_shift_register_sipo_0_bit_3_22_node_14 && aux_level4_shift_register_sipo_0_bit_3_22_node_26;
    aux_level4_shift_register_sipo_0_bit_3_22_and_16 = aux_level4_shift_register_sipo_0_bit_3_22_nor_12 && aux_level4_shift_register_sipo_0_bit_3_22_node_31;
    aux_level4_shift_register_sipo_0_bit_3_22_or_18 = aux_level4_shift_register_sipo_0_bit_3_22_and_17 || aux_level4_shift_register_sipo_0_bit_3_22_node_35;
    aux_level4_shift_register_sipo_0_bit_3_22_node_33 = aux_level4_shift_register_sipo_0_bit_3_22_node_32;
    aux_level4_shift_register_sipo_0_bit_3_22_node_39 = aux_level4_shift_register_sipo_0_bit_3_22_node_38;
    aux_level4_shift_register_sipo_0_bit_3_22_or_10 = aux_level4_shift_register_sipo_0_bit_3_22_and_8 || aux_level4_shift_register_sipo_0_bit_3_22_node_33;
    aux_level4_shift_register_sipo_0_bit_3_22_or_19 = aux_level4_shift_register_sipo_0_bit_3_22_and_16 || aux_level4_shift_register_sipo_0_bit_3_22_node_39;
    aux_level4_shift_register_sipo_0_bit_3_22_nor_21 = !(aux_level4_shift_register_sipo_0_bit_3_22_nor_20 || aux_level4_shift_register_sipo_0_bit_3_22_or_18);
    aux_level4_shift_register_sipo_0_bit_3_22_nor_12 = !(aux_level4_shift_register_sipo_0_bit_3_22_or_10 || aux_level4_shift_register_sipo_0_bit_3_22_nor_13);
    aux_level4_shift_register_sipo_0_bit_3_22_nor_20 = !(aux_level4_shift_register_sipo_0_bit_3_22_or_19 || aux_level4_shift_register_sipo_0_bit_3_22_nor_21);
    aux_level4_shift_register_sipo_0_bit_3_22_node_22 = aux_level4_shift_register_sipo_0_bit_3_22_nor_20;
    aux_level4_shift_register_sipo_0_bit_3_22_node_23 = aux_level4_shift_register_sipo_0_bit_3_22_nor_21;
    aux_level4_shift_register_sipo_0_bit_3_22_node_31 = aux_level4_shift_register_sipo_0_bit_3_22_node_30;
    aux_level4_shift_register_sipo_0_bit_3_22_q = aux_level4_shift_register_sipo_0_bit_3_22_node_22;
    aux_level4_shift_register_sipo_0_bit_3_22_q_bar_1 = aux_level4_shift_register_sipo_0_bit_3_22_node_23;
    // End IC: BIT 3
    aux_level4_shift_register_sipo_0_node_25 = aux_level4_shift_register_sipo_0_bit_3_22_q;
    aux_level4_shift_register_sipo_0_node_9 = aux_level4_shift_register_sipo_0_node_7;
    aux_level4_shift_register_sipo_0_node_15 = aux_level4_shift_register_sipo_0_node_13;
    aux_level4_shift_register_sipo_0_node_21 = aux_level4_shift_register_sipo_0_node_19;
    aux_level4_shift_register_sipo_0_node_27 = aux_level4_shift_register_sipo_0_node_25;
    aux_level4_shift_register_sipo_0_node_8 = aux_level4_shift_register_sipo_0_node_9;
    aux_level4_shift_register_sipo_0_node_14 = aux_level4_shift_register_sipo_0_node_15;
    aux_level4_shift_register_sipo_0_node_20 = aux_level4_shift_register_sipo_0_node_21;
    aux_level4_shift_register_sipo_0_node_26 = aux_level4_shift_register_sipo_0_node_27;
    aux_level4_shift_register_sipo_0_q0 = aux_level4_shift_register_sipo_0_node_8;
    aux_level4_shift_register_sipo_0_q1_1 = aux_level4_shift_register_sipo_0_node_14;
    aux_level4_shift_register_sipo_0_q2_2 = aux_level4_shift_register_sipo_0_node_20;
    aux_level4_shift_register_sipo_0_q3_3 = aux_level4_shift_register_sipo_0_node_26;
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
