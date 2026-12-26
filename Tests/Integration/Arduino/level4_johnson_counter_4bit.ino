// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 12/18 pins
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

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
bool input_switch7_val = LOW;
bool input_switch8_val = LOW;
// IC: LEVEL4_JOHNSON_COUNTER_4BIT
bool aux_level4_johnson_counter_4bit_0_q0 = LOW;
bool aux_level4_johnson_counter_4bit_0_q1_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_q2_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_q3_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_node_7 = LOW;
bool aux_level4_johnson_counter_4bit_0_not_9 = LOW;
// IC: hold_mux0
bool aux_level4_johnson_counter_4bit_0_hold_mux0_10_out = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux0_10_mux_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux0_10_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_6 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux0_10_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux0_10_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux0_10_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux0_10_3 = LOW;
// End IC: hold_mux0
// IC: load_mux0
bool aux_level4_johnson_counter_4bit_0_load_mux0_11_out = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux0_11_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux0_11_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux0_11_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux0_11_mux_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux0_11_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux0_11_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux0_11_node_6 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux0_11_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux0_11_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux0_11_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux0_11_3 = LOW;
// End IC: load_mux0
// IC: FF0
bool aux_level4_johnson_counter_4bit_0_ff0_12_q = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_q_bar_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_not_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_not_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_not_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_or_7 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_or_8 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_or_9 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_or_10 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_not_11 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_and_12 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_and_13 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_nor_14 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_nor_15 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_and_16 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_and_17 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_nor_18 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_nor_19 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_node_20 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff0_12_node_21 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff0_12_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff0_12_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff0_12_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff0_12_3 = LOW;
// End IC: FF0
bool aux_level4_johnson_counter_4bit_0_node_13 = LOW;
// IC: hold_mux1
bool aux_level4_johnson_counter_4bit_0_hold_mux1_14_out = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux1_14_mux_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux1_14_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_6 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux1_14_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux1_14_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux1_14_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux1_14_3 = LOW;
// End IC: hold_mux1
// IC: load_mux1
bool aux_level4_johnson_counter_4bit_0_load_mux1_15_out = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux1_15_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux1_15_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux1_15_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux1_15_mux_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux1_15_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux1_15_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux1_15_node_6 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux1_15_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux1_15_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux1_15_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux1_15_3 = LOW;
// End IC: load_mux1
// IC: FF1
bool aux_level4_johnson_counter_4bit_0_ff1_16_q = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_q_bar_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_not_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_not_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_not_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_or_7 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_or_8 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_or_9 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_or_10 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_not_11 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_and_12 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_and_13 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_nor_14 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_nor_15 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_and_16 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_and_17 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_nor_18 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_nor_19 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_node_20 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff1_16_node_21 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff1_16_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff1_16_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff1_16_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff1_16_3 = LOW;
// End IC: FF1
bool aux_level4_johnson_counter_4bit_0_node_17 = LOW;
// IC: hold_mux2
bool aux_level4_johnson_counter_4bit_0_hold_mux2_18_out = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux2_18_mux_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux2_18_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_6 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux2_18_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux2_18_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux2_18_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux2_18_3 = LOW;
// End IC: hold_mux2
// IC: load_mux2
bool aux_level4_johnson_counter_4bit_0_load_mux2_19_out = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux2_19_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux2_19_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux2_19_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux2_19_mux_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux2_19_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux2_19_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux2_19_node_6 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux2_19_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux2_19_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux2_19_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux2_19_3 = LOW;
// End IC: load_mux2
// IC: FF2
bool aux_level4_johnson_counter_4bit_0_ff2_20_q = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_q_bar_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_not_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_not_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_not_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_or_7 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_or_8 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_or_9 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_or_10 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_not_11 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_and_12 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_and_13 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_nor_14 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_nor_15 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_and_16 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_and_17 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_nor_18 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_nor_19 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_node_20 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff2_20_node_21 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff2_20_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff2_20_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff2_20_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff2_20_3 = LOW;
// End IC: FF2
bool aux_level4_johnson_counter_4bit_0_node_21 = LOW;
// IC: hold_mux3
bool aux_level4_johnson_counter_4bit_0_hold_mux3_22_out = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux3_22_mux_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux3_22_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_6 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux3_22_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux3_22_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux3_22_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_hold_mux3_22_3 = LOW;
// End IC: hold_mux3
// IC: load_mux3
bool aux_level4_johnson_counter_4bit_0_load_mux3_23_out = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux3_23_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux3_23_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux3_23_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux3_23_mux_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux3_23_node_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux3_23_and_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_load_mux3_23_node_6 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux3_23_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux3_23_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux3_23_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_load_mux3_23_3 = LOW;
// End IC: load_mux3
// IC: FF3
bool aux_level4_johnson_counter_4bit_0_ff3_24_q = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_q_bar_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_node_0 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_node_1 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_node_2 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_node_3 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_not_4 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_not_5 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_not_6 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_or_7 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_or_8 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_or_9 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_or_10 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_not_11 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_and_12 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_and_13 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_nor_14 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_nor_15 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_and_16 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_and_17 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_nor_18 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_nor_19 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_node_20 = LOW;
bool aux_level4_johnson_counter_4bit_0_ff3_24_node_21 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff3_24_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff3_24_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff3_24_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_ff3_24_3 = LOW;
// End IC: FF3
bool aux_level4_johnson_counter_4bit_0_node_25 = LOW;
bool aux_level4_johnson_counter_4bit_0_not_26 = LOW;
bool aux_level4_johnson_counter_4bit_0_or_27 = LOW;
bool aux_level4_johnson_counter_4bit_0_and_28 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_0 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_1 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_2 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_3 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_4 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_5 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_6 = LOW;
bool aux_ic_input_level4_johnson_counter_4bit_0_7 = LOW;
// End IC: LEVEL4_JOHNSON_COUNTER_4BIT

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
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL4_JOHNSON_COUNTER_4BIT
    aux_ic_input_level4_johnson_counter_4bit_0_0 = input_switch1_val;
    aux_ic_input_level4_johnson_counter_4bit_0_1 = input_switch2_val;
    aux_ic_input_level4_johnson_counter_4bit_0_2 = input_switch3_val;
    aux_ic_input_level4_johnson_counter_4bit_0_3 = input_switch4_val;
    aux_ic_input_level4_johnson_counter_4bit_0_4 = input_switch5_val;
    aux_ic_input_level4_johnson_counter_4bit_0_5 = input_switch6_val;
    aux_ic_input_level4_johnson_counter_4bit_0_6 = input_switch7_val;
    aux_ic_input_level4_johnson_counter_4bit_0_7 = input_switch8_val;
    aux_level4_johnson_counter_4bit_0_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_3;
    aux_level4_johnson_counter_4bit_0_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_0;
    aux_level4_johnson_counter_4bit_0_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_1;
    aux_level4_johnson_counter_4bit_0_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_2;
    aux_level4_johnson_counter_4bit_0_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_4;
    aux_level4_johnson_counter_4bit_0_node_5 = aux_ic_input_level4_johnson_counter_4bit_0_5;
    aux_level4_johnson_counter_4bit_0_node_6 = aux_ic_input_level4_johnson_counter_4bit_0_6;
    aux_level4_johnson_counter_4bit_0_node_7 = aux_ic_input_level4_johnson_counter_4bit_0_7;
    aux_level4_johnson_counter_4bit_0_not_9 = !aux_level4_johnson_counter_4bit_0_node_3;
    // IC: FF3
    aux_ic_input_level4_johnson_counter_4bit_0_ff3_24_0 = aux_level4_johnson_counter_4bit_0_load_mux3_23_out;
    aux_ic_input_level4_johnson_counter_4bit_0_ff3_24_1 = aux_level4_johnson_counter_4bit_0_node_0;
    aux_ic_input_level4_johnson_counter_4bit_0_ff3_24_2 = HIGH;
    aux_ic_input_level4_johnson_counter_4bit_0_ff3_24_3 = aux_level4_johnson_counter_4bit_0_not_9;
    aux_level4_johnson_counter_4bit_0_ff3_24_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_ff3_24_0;
    aux_level4_johnson_counter_4bit_0_ff3_24_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_ff3_24_2;
    aux_level4_johnson_counter_4bit_0_ff3_24_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_ff3_24_1;
    aux_level4_johnson_counter_4bit_0_ff3_24_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_ff3_24_3;
    aux_level4_johnson_counter_4bit_0_ff3_24_not_4 = !aux_level4_johnson_counter_4bit_0_ff3_24_node_1;
    aux_level4_johnson_counter_4bit_0_ff3_24_not_5 = !aux_level4_johnson_counter_4bit_0_ff3_24_node_2;
    aux_level4_johnson_counter_4bit_0_ff3_24_and_12 = aux_level4_johnson_counter_4bit_0_ff3_24_node_0 && aux_level4_johnson_counter_4bit_0_ff3_24_not_4;
    aux_level4_johnson_counter_4bit_0_ff3_24_or_10 = aux_level4_johnson_counter_4bit_0_ff3_24_and_12 || aux_level4_johnson_counter_4bit_0_ff3_24_not_5;
    aux_level4_johnson_counter_4bit_0_ff3_24_nor_15 = !(aux_level4_johnson_counter_4bit_0_ff3_24_or_10 || aux_level4_johnson_counter_4bit_0_ff3_24_nor_14);
    aux_level4_johnson_counter_4bit_0_ff3_24_not_6 = !aux_level4_johnson_counter_4bit_0_ff3_24_node_3;
    aux_level4_johnson_counter_4bit_0_ff3_24_not_11 = !aux_level4_johnson_counter_4bit_0_ff3_24_node_0;
    aux_level4_johnson_counter_4bit_0_ff3_24_and_17 = aux_level4_johnson_counter_4bit_0_ff3_24_nor_15 && aux_level4_johnson_counter_4bit_0_ff3_24_node_1;
    aux_level4_johnson_counter_4bit_0_ff3_24_or_7 = aux_level4_johnson_counter_4bit_0_ff3_24_and_17 || aux_level4_johnson_counter_4bit_0_ff3_24_not_6;
    aux_level4_johnson_counter_4bit_0_ff3_24_and_13 = aux_level4_johnson_counter_4bit_0_ff3_24_not_11 && aux_level4_johnson_counter_4bit_0_ff3_24_not_4;
    aux_level4_johnson_counter_4bit_0_ff3_24_and_16 = aux_level4_johnson_counter_4bit_0_ff3_24_nor_14 && aux_level4_johnson_counter_4bit_0_ff3_24_node_1;
    aux_level4_johnson_counter_4bit_0_ff3_24_or_8 = aux_level4_johnson_counter_4bit_0_ff3_24_and_16 || aux_level4_johnson_counter_4bit_0_ff3_24_not_5;
    aux_level4_johnson_counter_4bit_0_ff3_24_or_9 = aux_level4_johnson_counter_4bit_0_ff3_24_and_13 || aux_level4_johnson_counter_4bit_0_ff3_24_not_6;
    aux_level4_johnson_counter_4bit_0_ff3_24_nor_18 = !(aux_level4_johnson_counter_4bit_0_ff3_24_or_7 || aux_level4_johnson_counter_4bit_0_ff3_24_nor_19);
    aux_level4_johnson_counter_4bit_0_ff3_24_nor_14 = !(aux_level4_johnson_counter_4bit_0_ff3_24_or_9 || aux_level4_johnson_counter_4bit_0_ff3_24_nor_15);
    aux_level4_johnson_counter_4bit_0_ff3_24_nor_19 = !(aux_level4_johnson_counter_4bit_0_ff3_24_or_8 || aux_level4_johnson_counter_4bit_0_ff3_24_nor_18);
    aux_level4_johnson_counter_4bit_0_ff3_24_node_20 = aux_level4_johnson_counter_4bit_0_ff3_24_nor_18;
    aux_level4_johnson_counter_4bit_0_ff3_24_node_21 = aux_level4_johnson_counter_4bit_0_ff3_24_nor_19;
    aux_level4_johnson_counter_4bit_0_ff3_24_q = aux_level4_johnson_counter_4bit_0_ff3_24_node_20;
    aux_level4_johnson_counter_4bit_0_ff3_24_q_bar_1 = aux_level4_johnson_counter_4bit_0_ff3_24_node_21;
    // End IC: FF3
    // IC: FF0
    aux_ic_input_level4_johnson_counter_4bit_0_ff0_12_0 = aux_level4_johnson_counter_4bit_0_load_mux0_11_out;
    aux_ic_input_level4_johnson_counter_4bit_0_ff0_12_1 = aux_level4_johnson_counter_4bit_0_node_0;
    aux_ic_input_level4_johnson_counter_4bit_0_ff0_12_2 = aux_level4_johnson_counter_4bit_0_not_9;
    aux_ic_input_level4_johnson_counter_4bit_0_ff0_12_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_ff0_12_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_ff0_12_0;
    aux_level4_johnson_counter_4bit_0_ff0_12_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_ff0_12_2;
    aux_level4_johnson_counter_4bit_0_ff0_12_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_ff0_12_1;
    aux_level4_johnson_counter_4bit_0_ff0_12_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_ff0_12_3;
    aux_level4_johnson_counter_4bit_0_ff0_12_not_4 = !aux_level4_johnson_counter_4bit_0_ff0_12_node_1;
    aux_level4_johnson_counter_4bit_0_ff0_12_not_5 = !aux_level4_johnson_counter_4bit_0_ff0_12_node_2;
    aux_level4_johnson_counter_4bit_0_ff0_12_and_12 = aux_level4_johnson_counter_4bit_0_ff0_12_node_0 && aux_level4_johnson_counter_4bit_0_ff0_12_not_4;
    aux_level4_johnson_counter_4bit_0_ff0_12_or_10 = aux_level4_johnson_counter_4bit_0_ff0_12_and_12 || aux_level4_johnson_counter_4bit_0_ff0_12_not_5;
    aux_level4_johnson_counter_4bit_0_ff0_12_nor_15 = !(aux_level4_johnson_counter_4bit_0_ff0_12_or_10 || aux_level4_johnson_counter_4bit_0_ff0_12_nor_14);
    aux_level4_johnson_counter_4bit_0_ff0_12_not_6 = !aux_level4_johnson_counter_4bit_0_ff0_12_node_3;
    aux_level4_johnson_counter_4bit_0_ff0_12_not_11 = !aux_level4_johnson_counter_4bit_0_ff0_12_node_0;
    aux_level4_johnson_counter_4bit_0_ff0_12_and_17 = aux_level4_johnson_counter_4bit_0_ff0_12_nor_15 && aux_level4_johnson_counter_4bit_0_ff0_12_node_1;
    aux_level4_johnson_counter_4bit_0_ff0_12_or_7 = aux_level4_johnson_counter_4bit_0_ff0_12_and_17 || aux_level4_johnson_counter_4bit_0_ff0_12_not_6;
    aux_level4_johnson_counter_4bit_0_ff0_12_and_13 = aux_level4_johnson_counter_4bit_0_ff0_12_not_11 && aux_level4_johnson_counter_4bit_0_ff0_12_not_4;
    aux_level4_johnson_counter_4bit_0_ff0_12_and_16 = aux_level4_johnson_counter_4bit_0_ff0_12_nor_14 && aux_level4_johnson_counter_4bit_0_ff0_12_node_1;
    aux_level4_johnson_counter_4bit_0_ff0_12_or_8 = aux_level4_johnson_counter_4bit_0_ff0_12_and_16 || aux_level4_johnson_counter_4bit_0_ff0_12_not_5;
    aux_level4_johnson_counter_4bit_0_ff0_12_or_9 = aux_level4_johnson_counter_4bit_0_ff0_12_and_13 || aux_level4_johnson_counter_4bit_0_ff0_12_not_6;
    aux_level4_johnson_counter_4bit_0_ff0_12_nor_18 = !(aux_level4_johnson_counter_4bit_0_ff0_12_or_7 || aux_level4_johnson_counter_4bit_0_ff0_12_nor_19);
    aux_level4_johnson_counter_4bit_0_ff0_12_nor_14 = !(aux_level4_johnson_counter_4bit_0_ff0_12_or_9 || aux_level4_johnson_counter_4bit_0_ff0_12_nor_15);
    aux_level4_johnson_counter_4bit_0_ff0_12_nor_19 = !(aux_level4_johnson_counter_4bit_0_ff0_12_or_8 || aux_level4_johnson_counter_4bit_0_ff0_12_nor_18);
    aux_level4_johnson_counter_4bit_0_ff0_12_node_20 = aux_level4_johnson_counter_4bit_0_ff0_12_nor_18;
    aux_level4_johnson_counter_4bit_0_ff0_12_node_21 = aux_level4_johnson_counter_4bit_0_ff0_12_nor_19;
    aux_level4_johnson_counter_4bit_0_ff0_12_q = aux_level4_johnson_counter_4bit_0_ff0_12_node_20;
    aux_level4_johnson_counter_4bit_0_ff0_12_q_bar_1 = aux_level4_johnson_counter_4bit_0_ff0_12_node_21;
    // End IC: FF0
    // IC: FF1
    aux_ic_input_level4_johnson_counter_4bit_0_ff1_16_0 = aux_level4_johnson_counter_4bit_0_load_mux1_15_out;
    aux_ic_input_level4_johnson_counter_4bit_0_ff1_16_1 = aux_level4_johnson_counter_4bit_0_node_0;
    aux_ic_input_level4_johnson_counter_4bit_0_ff1_16_2 = HIGH;
    aux_ic_input_level4_johnson_counter_4bit_0_ff1_16_3 = aux_level4_johnson_counter_4bit_0_not_9;
    aux_level4_johnson_counter_4bit_0_ff1_16_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_ff1_16_0;
    aux_level4_johnson_counter_4bit_0_ff1_16_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_ff1_16_2;
    aux_level4_johnson_counter_4bit_0_ff1_16_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_ff1_16_1;
    aux_level4_johnson_counter_4bit_0_ff1_16_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_ff1_16_3;
    aux_level4_johnson_counter_4bit_0_ff1_16_not_4 = !aux_level4_johnson_counter_4bit_0_ff1_16_node_1;
    aux_level4_johnson_counter_4bit_0_ff1_16_not_5 = !aux_level4_johnson_counter_4bit_0_ff1_16_node_2;
    aux_level4_johnson_counter_4bit_0_ff1_16_and_12 = aux_level4_johnson_counter_4bit_0_ff1_16_node_0 && aux_level4_johnson_counter_4bit_0_ff1_16_not_4;
    aux_level4_johnson_counter_4bit_0_ff1_16_or_10 = aux_level4_johnson_counter_4bit_0_ff1_16_and_12 || aux_level4_johnson_counter_4bit_0_ff1_16_not_5;
    aux_level4_johnson_counter_4bit_0_ff1_16_nor_15 = !(aux_level4_johnson_counter_4bit_0_ff1_16_or_10 || aux_level4_johnson_counter_4bit_0_ff1_16_nor_14);
    aux_level4_johnson_counter_4bit_0_ff1_16_not_6 = !aux_level4_johnson_counter_4bit_0_ff1_16_node_3;
    aux_level4_johnson_counter_4bit_0_ff1_16_not_11 = !aux_level4_johnson_counter_4bit_0_ff1_16_node_0;
    aux_level4_johnson_counter_4bit_0_ff1_16_and_17 = aux_level4_johnson_counter_4bit_0_ff1_16_nor_15 && aux_level4_johnson_counter_4bit_0_ff1_16_node_1;
    aux_level4_johnson_counter_4bit_0_ff1_16_or_7 = aux_level4_johnson_counter_4bit_0_ff1_16_and_17 || aux_level4_johnson_counter_4bit_0_ff1_16_not_6;
    aux_level4_johnson_counter_4bit_0_ff1_16_and_13 = aux_level4_johnson_counter_4bit_0_ff1_16_not_11 && aux_level4_johnson_counter_4bit_0_ff1_16_not_4;
    aux_level4_johnson_counter_4bit_0_ff1_16_and_16 = aux_level4_johnson_counter_4bit_0_ff1_16_nor_14 && aux_level4_johnson_counter_4bit_0_ff1_16_node_1;
    aux_level4_johnson_counter_4bit_0_ff1_16_or_8 = aux_level4_johnson_counter_4bit_0_ff1_16_and_16 || aux_level4_johnson_counter_4bit_0_ff1_16_not_5;
    aux_level4_johnson_counter_4bit_0_ff1_16_or_9 = aux_level4_johnson_counter_4bit_0_ff1_16_and_13 || aux_level4_johnson_counter_4bit_0_ff1_16_not_6;
    aux_level4_johnson_counter_4bit_0_ff1_16_nor_18 = !(aux_level4_johnson_counter_4bit_0_ff1_16_or_7 || aux_level4_johnson_counter_4bit_0_ff1_16_nor_19);
    aux_level4_johnson_counter_4bit_0_ff1_16_nor_14 = !(aux_level4_johnson_counter_4bit_0_ff1_16_or_9 || aux_level4_johnson_counter_4bit_0_ff1_16_nor_15);
    aux_level4_johnson_counter_4bit_0_ff1_16_nor_19 = !(aux_level4_johnson_counter_4bit_0_ff1_16_or_8 || aux_level4_johnson_counter_4bit_0_ff1_16_nor_18);
    aux_level4_johnson_counter_4bit_0_ff1_16_node_20 = aux_level4_johnson_counter_4bit_0_ff1_16_nor_18;
    aux_level4_johnson_counter_4bit_0_ff1_16_node_21 = aux_level4_johnson_counter_4bit_0_ff1_16_nor_19;
    aux_level4_johnson_counter_4bit_0_ff1_16_q = aux_level4_johnson_counter_4bit_0_ff1_16_node_20;
    aux_level4_johnson_counter_4bit_0_ff1_16_q_bar_1 = aux_level4_johnson_counter_4bit_0_ff1_16_node_21;
    // End IC: FF1
    // IC: FF2
    aux_ic_input_level4_johnson_counter_4bit_0_ff2_20_0 = aux_level4_johnson_counter_4bit_0_load_mux2_19_out;
    aux_ic_input_level4_johnson_counter_4bit_0_ff2_20_1 = aux_level4_johnson_counter_4bit_0_node_0;
    aux_ic_input_level4_johnson_counter_4bit_0_ff2_20_2 = HIGH;
    aux_ic_input_level4_johnson_counter_4bit_0_ff2_20_3 = aux_level4_johnson_counter_4bit_0_not_9;
    aux_level4_johnson_counter_4bit_0_ff2_20_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_ff2_20_0;
    aux_level4_johnson_counter_4bit_0_ff2_20_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_ff2_20_2;
    aux_level4_johnson_counter_4bit_0_ff2_20_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_ff2_20_1;
    aux_level4_johnson_counter_4bit_0_ff2_20_node_3 = aux_ic_input_level4_johnson_counter_4bit_0_ff2_20_3;
    aux_level4_johnson_counter_4bit_0_ff2_20_not_4 = !aux_level4_johnson_counter_4bit_0_ff2_20_node_1;
    aux_level4_johnson_counter_4bit_0_ff2_20_not_5 = !aux_level4_johnson_counter_4bit_0_ff2_20_node_2;
    aux_level4_johnson_counter_4bit_0_ff2_20_and_12 = aux_level4_johnson_counter_4bit_0_ff2_20_node_0 && aux_level4_johnson_counter_4bit_0_ff2_20_not_4;
    aux_level4_johnson_counter_4bit_0_ff2_20_or_10 = aux_level4_johnson_counter_4bit_0_ff2_20_and_12 || aux_level4_johnson_counter_4bit_0_ff2_20_not_5;
    aux_level4_johnson_counter_4bit_0_ff2_20_nor_15 = !(aux_level4_johnson_counter_4bit_0_ff2_20_or_10 || aux_level4_johnson_counter_4bit_0_ff2_20_nor_14);
    aux_level4_johnson_counter_4bit_0_ff2_20_not_6 = !aux_level4_johnson_counter_4bit_0_ff2_20_node_3;
    aux_level4_johnson_counter_4bit_0_ff2_20_not_11 = !aux_level4_johnson_counter_4bit_0_ff2_20_node_0;
    aux_level4_johnson_counter_4bit_0_ff2_20_and_17 = aux_level4_johnson_counter_4bit_0_ff2_20_nor_15 && aux_level4_johnson_counter_4bit_0_ff2_20_node_1;
    aux_level4_johnson_counter_4bit_0_ff2_20_or_7 = aux_level4_johnson_counter_4bit_0_ff2_20_and_17 || aux_level4_johnson_counter_4bit_0_ff2_20_not_6;
    aux_level4_johnson_counter_4bit_0_ff2_20_and_13 = aux_level4_johnson_counter_4bit_0_ff2_20_not_11 && aux_level4_johnson_counter_4bit_0_ff2_20_not_4;
    aux_level4_johnson_counter_4bit_0_ff2_20_and_16 = aux_level4_johnson_counter_4bit_0_ff2_20_nor_14 && aux_level4_johnson_counter_4bit_0_ff2_20_node_1;
    aux_level4_johnson_counter_4bit_0_ff2_20_or_8 = aux_level4_johnson_counter_4bit_0_ff2_20_and_16 || aux_level4_johnson_counter_4bit_0_ff2_20_not_5;
    aux_level4_johnson_counter_4bit_0_ff2_20_or_9 = aux_level4_johnson_counter_4bit_0_ff2_20_and_13 || aux_level4_johnson_counter_4bit_0_ff2_20_not_6;
    aux_level4_johnson_counter_4bit_0_ff2_20_nor_18 = !(aux_level4_johnson_counter_4bit_0_ff2_20_or_7 || aux_level4_johnson_counter_4bit_0_ff2_20_nor_19);
    aux_level4_johnson_counter_4bit_0_ff2_20_nor_14 = !(aux_level4_johnson_counter_4bit_0_ff2_20_or_9 || aux_level4_johnson_counter_4bit_0_ff2_20_nor_15);
    aux_level4_johnson_counter_4bit_0_ff2_20_nor_19 = !(aux_level4_johnson_counter_4bit_0_ff2_20_or_8 || aux_level4_johnson_counter_4bit_0_ff2_20_nor_18);
    aux_level4_johnson_counter_4bit_0_ff2_20_node_20 = aux_level4_johnson_counter_4bit_0_ff2_20_nor_18;
    aux_level4_johnson_counter_4bit_0_ff2_20_node_21 = aux_level4_johnson_counter_4bit_0_ff2_20_nor_19;
    aux_level4_johnson_counter_4bit_0_ff2_20_q = aux_level4_johnson_counter_4bit_0_ff2_20_node_20;
    aux_level4_johnson_counter_4bit_0_ff2_20_q_bar_1 = aux_level4_johnson_counter_4bit_0_ff2_20_node_21;
    // End IC: FF2
    aux_level4_johnson_counter_4bit_0_not_26 = !aux_level4_johnson_counter_4bit_0_ff3_24_q;
    // IC: hold_mux0
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux0_10_0 = aux_level4_johnson_counter_4bit_0_ff0_12_q;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux0_10_1 = aux_level4_johnson_counter_4bit_0_not_26;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux0_10_2 = aux_level4_johnson_counter_4bit_0_node_1;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux0_10_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux0_10_0;
    aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux0_10_1;
    aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux0_10_2;
    aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux0_10_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_2) == 0) {
        aux_level4_johnson_counter_4bit_0_hold_mux0_10_mux_3 = aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_2) == 1) {
        aux_level4_johnson_counter_4bit_0_hold_mux0_10_mux_3 = aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_hold_mux0_10_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_hold_mux0_10_and_5 = aux_level4_johnson_counter_4bit_0_hold_mux0_10_mux_3 && aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_4;
    aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_6 = aux_level4_johnson_counter_4bit_0_hold_mux0_10_and_5;
    aux_level4_johnson_counter_4bit_0_hold_mux0_10_out = aux_level4_johnson_counter_4bit_0_hold_mux0_10_node_6;
    // End IC: hold_mux0
    // IC: hold_mux1
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux1_14_0 = aux_level4_johnson_counter_4bit_0_ff1_16_q;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux1_14_1 = aux_level4_johnson_counter_4bit_0_ff0_12_q;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux1_14_2 = aux_level4_johnson_counter_4bit_0_node_1;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux1_14_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux1_14_0;
    aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux1_14_1;
    aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux1_14_2;
    aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux1_14_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_2) == 0) {
        aux_level4_johnson_counter_4bit_0_hold_mux1_14_mux_3 = aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_2) == 1) {
        aux_level4_johnson_counter_4bit_0_hold_mux1_14_mux_3 = aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_hold_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_hold_mux1_14_and_5 = aux_level4_johnson_counter_4bit_0_hold_mux1_14_mux_3 && aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_4;
    aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_6 = aux_level4_johnson_counter_4bit_0_hold_mux1_14_and_5;
    aux_level4_johnson_counter_4bit_0_hold_mux1_14_out = aux_level4_johnson_counter_4bit_0_hold_mux1_14_node_6;
    // End IC: hold_mux1
    // IC: hold_mux2
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux2_18_0 = aux_level4_johnson_counter_4bit_0_ff2_20_q;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux2_18_1 = aux_level4_johnson_counter_4bit_0_and_28;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux2_18_2 = aux_level4_johnson_counter_4bit_0_node_1;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux2_18_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux2_18_0;
    aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux2_18_1;
    aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux2_18_2;
    aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux2_18_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_2) == 0) {
        aux_level4_johnson_counter_4bit_0_hold_mux2_18_mux_3 = aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_2) == 1) {
        aux_level4_johnson_counter_4bit_0_hold_mux2_18_mux_3 = aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_hold_mux2_18_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_hold_mux2_18_and_5 = aux_level4_johnson_counter_4bit_0_hold_mux2_18_mux_3 && aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_4;
    aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_6 = aux_level4_johnson_counter_4bit_0_hold_mux2_18_and_5;
    aux_level4_johnson_counter_4bit_0_hold_mux2_18_out = aux_level4_johnson_counter_4bit_0_hold_mux2_18_node_6;
    // End IC: hold_mux2
    // IC: hold_mux3
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux3_22_0 = aux_level4_johnson_counter_4bit_0_ff3_24_q;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux3_22_1 = aux_level4_johnson_counter_4bit_0_ff2_20_q;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux3_22_2 = aux_level4_johnson_counter_4bit_0_node_1;
    aux_ic_input_level4_johnson_counter_4bit_0_hold_mux3_22_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux3_22_0;
    aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux3_22_1;
    aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux3_22_2;
    aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_hold_mux3_22_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_2) == 0) {
        aux_level4_johnson_counter_4bit_0_hold_mux3_22_mux_3 = aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_2) == 1) {
        aux_level4_johnson_counter_4bit_0_hold_mux3_22_mux_3 = aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_hold_mux3_22_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_hold_mux3_22_and_5 = aux_level4_johnson_counter_4bit_0_hold_mux3_22_mux_3 && aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_4;
    aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_6 = aux_level4_johnson_counter_4bit_0_hold_mux3_22_and_5;
    aux_level4_johnson_counter_4bit_0_hold_mux3_22_out = aux_level4_johnson_counter_4bit_0_hold_mux3_22_node_6;
    // End IC: hold_mux3
    aux_level4_johnson_counter_4bit_0_or_27 = aux_level4_johnson_counter_4bit_0_ff0_12_q || aux_level4_johnson_counter_4bit_0_ff2_20_q;
    // IC: load_mux0
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux0_11_0 = aux_level4_johnson_counter_4bit_0_hold_mux0_10_out;
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux0_11_1 = aux_level4_johnson_counter_4bit_0_node_4;
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux0_11_2 = aux_level4_johnson_counter_4bit_0_node_2;
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux0_11_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_load_mux0_11_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux0_11_0;
    aux_level4_johnson_counter_4bit_0_load_mux0_11_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux0_11_1;
    aux_level4_johnson_counter_4bit_0_load_mux0_11_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux0_11_2;
    aux_level4_johnson_counter_4bit_0_load_mux0_11_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux0_11_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_load_mux0_11_node_2) == 0) {
        aux_level4_johnson_counter_4bit_0_load_mux0_11_mux_3 = aux_level4_johnson_counter_4bit_0_load_mux0_11_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_load_mux0_11_node_2) == 1) {
        aux_level4_johnson_counter_4bit_0_load_mux0_11_mux_3 = aux_level4_johnson_counter_4bit_0_load_mux0_11_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_load_mux0_11_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_load_mux0_11_and_5 = aux_level4_johnson_counter_4bit_0_load_mux0_11_mux_3 && aux_level4_johnson_counter_4bit_0_load_mux0_11_node_4;
    aux_level4_johnson_counter_4bit_0_load_mux0_11_node_6 = aux_level4_johnson_counter_4bit_0_load_mux0_11_and_5;
    aux_level4_johnson_counter_4bit_0_load_mux0_11_out = aux_level4_johnson_counter_4bit_0_load_mux0_11_node_6;
    // End IC: load_mux0
    aux_level4_johnson_counter_4bit_0_node_13 = aux_level4_johnson_counter_4bit_0_ff0_12_q;
    // IC: load_mux1
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux1_15_0 = aux_level4_johnson_counter_4bit_0_hold_mux1_14_out;
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux1_15_1 = aux_level4_johnson_counter_4bit_0_node_5;
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux1_15_2 = aux_level4_johnson_counter_4bit_0_node_2;
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux1_15_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_load_mux1_15_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux1_15_0;
    aux_level4_johnson_counter_4bit_0_load_mux1_15_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux1_15_1;
    aux_level4_johnson_counter_4bit_0_load_mux1_15_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux1_15_2;
    aux_level4_johnson_counter_4bit_0_load_mux1_15_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux1_15_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_load_mux1_15_node_2) == 0) {
        aux_level4_johnson_counter_4bit_0_load_mux1_15_mux_3 = aux_level4_johnson_counter_4bit_0_load_mux1_15_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_load_mux1_15_node_2) == 1) {
        aux_level4_johnson_counter_4bit_0_load_mux1_15_mux_3 = aux_level4_johnson_counter_4bit_0_load_mux1_15_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_load_mux1_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_load_mux1_15_and_5 = aux_level4_johnson_counter_4bit_0_load_mux1_15_mux_3 && aux_level4_johnson_counter_4bit_0_load_mux1_15_node_4;
    aux_level4_johnson_counter_4bit_0_load_mux1_15_node_6 = aux_level4_johnson_counter_4bit_0_load_mux1_15_and_5;
    aux_level4_johnson_counter_4bit_0_load_mux1_15_out = aux_level4_johnson_counter_4bit_0_load_mux1_15_node_6;
    // End IC: load_mux1
    aux_level4_johnson_counter_4bit_0_node_17 = aux_level4_johnson_counter_4bit_0_ff1_16_q;
    // IC: load_mux2
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux2_19_0 = aux_level4_johnson_counter_4bit_0_hold_mux2_18_out;
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux2_19_1 = aux_level4_johnson_counter_4bit_0_node_6;
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux2_19_2 = aux_level4_johnson_counter_4bit_0_node_2;
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux2_19_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_load_mux2_19_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux2_19_0;
    aux_level4_johnson_counter_4bit_0_load_mux2_19_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux2_19_1;
    aux_level4_johnson_counter_4bit_0_load_mux2_19_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux2_19_2;
    aux_level4_johnson_counter_4bit_0_load_mux2_19_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux2_19_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_load_mux2_19_node_2) == 0) {
        aux_level4_johnson_counter_4bit_0_load_mux2_19_mux_3 = aux_level4_johnson_counter_4bit_0_load_mux2_19_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_load_mux2_19_node_2) == 1) {
        aux_level4_johnson_counter_4bit_0_load_mux2_19_mux_3 = aux_level4_johnson_counter_4bit_0_load_mux2_19_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_load_mux2_19_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_load_mux2_19_and_5 = aux_level4_johnson_counter_4bit_0_load_mux2_19_mux_3 && aux_level4_johnson_counter_4bit_0_load_mux2_19_node_4;
    aux_level4_johnson_counter_4bit_0_load_mux2_19_node_6 = aux_level4_johnson_counter_4bit_0_load_mux2_19_and_5;
    aux_level4_johnson_counter_4bit_0_load_mux2_19_out = aux_level4_johnson_counter_4bit_0_load_mux2_19_node_6;
    // End IC: load_mux2
    aux_level4_johnson_counter_4bit_0_node_21 = aux_level4_johnson_counter_4bit_0_ff2_20_q;
    // IC: load_mux3
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux3_23_0 = aux_level4_johnson_counter_4bit_0_hold_mux3_22_out;
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux3_23_1 = aux_level4_johnson_counter_4bit_0_node_7;
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux3_23_2 = aux_level4_johnson_counter_4bit_0_node_2;
    aux_ic_input_level4_johnson_counter_4bit_0_load_mux3_23_3 = HIGH;
    aux_level4_johnson_counter_4bit_0_load_mux3_23_node_0 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux3_23_0;
    aux_level4_johnson_counter_4bit_0_load_mux3_23_node_1 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux3_23_1;
    aux_level4_johnson_counter_4bit_0_load_mux3_23_node_2 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux3_23_2;
    aux_level4_johnson_counter_4bit_0_load_mux3_23_node_4 = aux_ic_input_level4_johnson_counter_4bit_0_load_mux3_23_3;
    //Multiplexer
    if ((aux_level4_johnson_counter_4bit_0_load_mux3_23_node_2) == 0) {
        aux_level4_johnson_counter_4bit_0_load_mux3_23_mux_3 = aux_level4_johnson_counter_4bit_0_load_mux3_23_node_0;
    } else if ((aux_level4_johnson_counter_4bit_0_load_mux3_23_node_2) == 1) {
        aux_level4_johnson_counter_4bit_0_load_mux3_23_mux_3 = aux_level4_johnson_counter_4bit_0_load_mux3_23_node_1;
    } else {
        aux_level4_johnson_counter_4bit_0_load_mux3_23_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_johnson_counter_4bit_0_load_mux3_23_and_5 = aux_level4_johnson_counter_4bit_0_load_mux3_23_mux_3 && aux_level4_johnson_counter_4bit_0_load_mux3_23_node_4;
    aux_level4_johnson_counter_4bit_0_load_mux3_23_node_6 = aux_level4_johnson_counter_4bit_0_load_mux3_23_and_5;
    aux_level4_johnson_counter_4bit_0_load_mux3_23_out = aux_level4_johnson_counter_4bit_0_load_mux3_23_node_6;
    // End IC: load_mux3
    aux_level4_johnson_counter_4bit_0_node_25 = aux_level4_johnson_counter_4bit_0_ff3_24_q;
    aux_level4_johnson_counter_4bit_0_and_28 = aux_level4_johnson_counter_4bit_0_ff1_16_q && aux_level4_johnson_counter_4bit_0_or_27;
    aux_level4_johnson_counter_4bit_0_q0 = aux_level4_johnson_counter_4bit_0_node_13;
    aux_level4_johnson_counter_4bit_0_q1_1 = aux_level4_johnson_counter_4bit_0_node_17;
    aux_level4_johnson_counter_4bit_0_q2_2 = aux_level4_johnson_counter_4bit_0_node_21;
    aux_level4_johnson_counter_4bit_0_q3_3 = aux_level4_johnson_counter_4bit_0_node_25;
    // End IC: LEVEL4_JOHNSON_COUNTER_4BIT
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

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level4_johnson_counter_4bit_0_q0);
    digitalWrite(led2_1, aux_level4_johnson_counter_4bit_0_q1_1);
    digitalWrite(led3_1, aux_level4_johnson_counter_4bit_0_q2_2);
    digitalWrite(led4_1, aux_level4_johnson_counter_4bit_0_q3_3);
}
