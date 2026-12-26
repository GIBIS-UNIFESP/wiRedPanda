// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino UNO R3/R4
// Pin Usage: 7/18 pins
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

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
// IC: LEVEL4_SHIFT_REGISTER_PISO
bool aux_level4_shift_register_piso_0_serialout = LOW;
bool aux_level4_shift_register_piso_0_node_0 = LOW;
bool aux_level4_shift_register_piso_0_node_1 = LOW;
bool aux_level4_shift_register_piso_0_node_2 = LOW;
bool aux_level4_shift_register_piso_0_node_3 = LOW;
bool aux_level4_shift_register_piso_0_node_4 = LOW;
bool aux_level4_shift_register_piso_0_node_5 = LOW;
// IC: LoadMux
bool aux_level4_shift_register_piso_0_loadmux_6_out0 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_out1_1 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_out2_2 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_out3_3 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_0 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_1 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_2 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_3 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_4 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_5 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_6 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_7 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_8 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_9 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_10 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_11 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_node_12 = LOW;
// IC: Mux0
bool aux_level4_shift_register_piso_0_loadmux_6_mux0_13_out = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_0 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_1 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_2 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux0_13_mux_3 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_4 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux0_13_and_5 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_6 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux0_13_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux0_13_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux0_13_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level4_shift_register_piso_0_loadmux_6_mux1_14_out = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_0 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_1 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_2 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux1_14_mux_3 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_4 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux1_14_and_5 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_6 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux1_14_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux1_14_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux1_14_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level4_shift_register_piso_0_loadmux_6_mux2_15_out = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_0 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_1 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_2 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux2_15_mux_3 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_4 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux2_15_and_5 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_6 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux2_15_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux2_15_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux2_15_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level4_shift_register_piso_0_loadmux_6_mux3_16_out = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_0 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_1 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_2 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux3_16_mux_3 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_4 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux3_16_and_5 = LOW;
bool aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_6 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux3_16_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux3_16_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux3_16_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_3 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_4 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_5 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_6 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_7 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_loadmux_6_8 = LOW;
// End IC: LoadMux
bool aux_level4_shift_register_piso_0_node_9 = LOW;
// IC: FF0
bool aux_level4_shift_register_piso_0_ff0_10_q = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_q_bar_1 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_node_0 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_node_1 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_node_2 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_node_3 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_not_4 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_not_5 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_not_6 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_or_7 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_or_8 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_or_9 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_or_10 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_not_11 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_and_12 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_and_13 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_nor_14 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_nor_15 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_and_16 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_and_17 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_nor_18 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_nor_19 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_node_20 = LOW;
bool aux_level4_shift_register_piso_0_ff0_10_node_21 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff0_10_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff0_10_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff0_10_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff0_10_3 = LOW;
// End IC: FF0
// IC: FF1
bool aux_level4_shift_register_piso_0_ff1_11_q = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_q_bar_1 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_node_0 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_node_1 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_node_2 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_node_3 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_not_4 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_not_5 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_not_6 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_or_7 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_or_8 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_or_9 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_or_10 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_not_11 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_and_12 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_and_13 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_nor_14 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_nor_15 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_and_16 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_and_17 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_nor_18 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_nor_19 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_node_20 = LOW;
bool aux_level4_shift_register_piso_0_ff1_11_node_21 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff1_11_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff1_11_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff1_11_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff1_11_3 = LOW;
// End IC: FF1
// IC: FF2
bool aux_level4_shift_register_piso_0_ff2_12_q = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_q_bar_1 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_node_0 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_node_1 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_node_2 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_node_3 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_not_4 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_not_5 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_not_6 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_or_7 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_or_8 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_or_9 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_or_10 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_not_11 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_and_12 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_and_13 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_nor_14 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_nor_15 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_and_16 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_and_17 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_nor_18 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_nor_19 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_node_20 = LOW;
bool aux_level4_shift_register_piso_0_ff2_12_node_21 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff2_12_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff2_12_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff2_12_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff2_12_3 = LOW;
// End IC: FF2
// IC: FF3
bool aux_level4_shift_register_piso_0_ff3_13_q = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_q_bar_1 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_node_0 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_node_1 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_node_2 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_node_3 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_not_4 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_not_5 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_not_6 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_or_7 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_or_8 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_or_9 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_or_10 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_not_11 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_and_12 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_and_13 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_nor_14 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_nor_15 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_and_16 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_and_17 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_nor_18 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_nor_19 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_node_20 = LOW;
bool aux_level4_shift_register_piso_0_ff3_13_node_21 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff3_13_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff3_13_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff3_13_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_ff3_13_3 = LOW;
// End IC: FF3
bool aux_ic_input_level4_shift_register_piso_0_0 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_1 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_2 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_3 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_4 = LOW;
bool aux_ic_input_level4_shift_register_piso_0_5 = LOW;
// End IC: LEVEL4_SHIFT_REGISTER_PISO

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(input_switch6, INPUT);
    pinMode(led1_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL4_SHIFT_REGISTER_PISO
    aux_ic_input_level4_shift_register_piso_0_0 = input_switch1_val;
    aux_ic_input_level4_shift_register_piso_0_1 = input_switch2_val;
    aux_ic_input_level4_shift_register_piso_0_2 = input_switch3_val;
    aux_ic_input_level4_shift_register_piso_0_3 = input_switch4_val;
    aux_ic_input_level4_shift_register_piso_0_4 = input_switch5_val;
    aux_ic_input_level4_shift_register_piso_0_5 = input_switch6_val;
    aux_level4_shift_register_piso_0_node_0 = aux_ic_input_level4_shift_register_piso_0_0;
    aux_level4_shift_register_piso_0_node_1 = aux_ic_input_level4_shift_register_piso_0_1;
    aux_level4_shift_register_piso_0_node_2 = aux_ic_input_level4_shift_register_piso_0_2;
    aux_level4_shift_register_piso_0_node_3 = aux_ic_input_level4_shift_register_piso_0_3;
    aux_level4_shift_register_piso_0_node_4 = aux_ic_input_level4_shift_register_piso_0_4;
    aux_level4_shift_register_piso_0_node_5 = aux_ic_input_level4_shift_register_piso_0_5;
    // IC: FF0
    aux_ic_input_level4_shift_register_piso_0_ff0_10_0 = aux_level4_shift_register_piso_0_loadmux_6_out0;
    aux_ic_input_level4_shift_register_piso_0_ff0_10_1 = aux_level4_shift_register_piso_0_node_0;
    aux_ic_input_level4_shift_register_piso_0_ff0_10_2 = HIGH;
    aux_ic_input_level4_shift_register_piso_0_ff0_10_3 = HIGH;
    aux_level4_shift_register_piso_0_ff0_10_node_0 = aux_ic_input_level4_shift_register_piso_0_ff0_10_0;
    aux_level4_shift_register_piso_0_ff0_10_node_2 = aux_ic_input_level4_shift_register_piso_0_ff0_10_2;
    aux_level4_shift_register_piso_0_ff0_10_node_1 = aux_ic_input_level4_shift_register_piso_0_ff0_10_1;
    aux_level4_shift_register_piso_0_ff0_10_node_3 = aux_ic_input_level4_shift_register_piso_0_ff0_10_3;
    aux_level4_shift_register_piso_0_ff0_10_not_4 = !aux_level4_shift_register_piso_0_ff0_10_node_1;
    aux_level4_shift_register_piso_0_ff0_10_not_5 = !aux_level4_shift_register_piso_0_ff0_10_node_2;
    aux_level4_shift_register_piso_0_ff0_10_and_12 = aux_level4_shift_register_piso_0_ff0_10_node_0 && aux_level4_shift_register_piso_0_ff0_10_not_4;
    aux_level4_shift_register_piso_0_ff0_10_or_10 = aux_level4_shift_register_piso_0_ff0_10_and_12 || aux_level4_shift_register_piso_0_ff0_10_not_5;
    aux_level4_shift_register_piso_0_ff0_10_nor_15 = !(aux_level4_shift_register_piso_0_ff0_10_or_10 || aux_level4_shift_register_piso_0_ff0_10_nor_14);
    aux_level4_shift_register_piso_0_ff0_10_not_6 = !aux_level4_shift_register_piso_0_ff0_10_node_3;
    aux_level4_shift_register_piso_0_ff0_10_not_11 = !aux_level4_shift_register_piso_0_ff0_10_node_0;
    aux_level4_shift_register_piso_0_ff0_10_and_17 = aux_level4_shift_register_piso_0_ff0_10_nor_15 && aux_level4_shift_register_piso_0_ff0_10_node_1;
    aux_level4_shift_register_piso_0_ff0_10_or_7 = aux_level4_shift_register_piso_0_ff0_10_and_17 || aux_level4_shift_register_piso_0_ff0_10_not_6;
    aux_level4_shift_register_piso_0_ff0_10_and_13 = aux_level4_shift_register_piso_0_ff0_10_not_11 && aux_level4_shift_register_piso_0_ff0_10_not_4;
    aux_level4_shift_register_piso_0_ff0_10_and_16 = aux_level4_shift_register_piso_0_ff0_10_nor_14 && aux_level4_shift_register_piso_0_ff0_10_node_1;
    aux_level4_shift_register_piso_0_ff0_10_or_8 = aux_level4_shift_register_piso_0_ff0_10_and_16 || aux_level4_shift_register_piso_0_ff0_10_not_5;
    aux_level4_shift_register_piso_0_ff0_10_or_9 = aux_level4_shift_register_piso_0_ff0_10_and_13 || aux_level4_shift_register_piso_0_ff0_10_not_6;
    aux_level4_shift_register_piso_0_ff0_10_nor_18 = !(aux_level4_shift_register_piso_0_ff0_10_or_7 || aux_level4_shift_register_piso_0_ff0_10_nor_19);
    aux_level4_shift_register_piso_0_ff0_10_nor_14 = !(aux_level4_shift_register_piso_0_ff0_10_or_9 || aux_level4_shift_register_piso_0_ff0_10_nor_15);
    aux_level4_shift_register_piso_0_ff0_10_nor_19 = !(aux_level4_shift_register_piso_0_ff0_10_or_8 || aux_level4_shift_register_piso_0_ff0_10_nor_18);
    aux_level4_shift_register_piso_0_ff0_10_node_20 = aux_level4_shift_register_piso_0_ff0_10_nor_18;
    aux_level4_shift_register_piso_0_ff0_10_node_21 = aux_level4_shift_register_piso_0_ff0_10_nor_19;
    aux_level4_shift_register_piso_0_ff0_10_q = aux_level4_shift_register_piso_0_ff0_10_node_20;
    aux_level4_shift_register_piso_0_ff0_10_q_bar_1 = aux_level4_shift_register_piso_0_ff0_10_node_21;
    // End IC: FF0
    // IC: FF1
    aux_ic_input_level4_shift_register_piso_0_ff1_11_0 = aux_level4_shift_register_piso_0_loadmux_6_out1_1;
    aux_ic_input_level4_shift_register_piso_0_ff1_11_1 = aux_level4_shift_register_piso_0_node_0;
    aux_ic_input_level4_shift_register_piso_0_ff1_11_2 = HIGH;
    aux_ic_input_level4_shift_register_piso_0_ff1_11_3 = HIGH;
    aux_level4_shift_register_piso_0_ff1_11_node_0 = aux_ic_input_level4_shift_register_piso_0_ff1_11_0;
    aux_level4_shift_register_piso_0_ff1_11_node_2 = aux_ic_input_level4_shift_register_piso_0_ff1_11_2;
    aux_level4_shift_register_piso_0_ff1_11_node_1 = aux_ic_input_level4_shift_register_piso_0_ff1_11_1;
    aux_level4_shift_register_piso_0_ff1_11_node_3 = aux_ic_input_level4_shift_register_piso_0_ff1_11_3;
    aux_level4_shift_register_piso_0_ff1_11_not_4 = !aux_level4_shift_register_piso_0_ff1_11_node_1;
    aux_level4_shift_register_piso_0_ff1_11_not_5 = !aux_level4_shift_register_piso_0_ff1_11_node_2;
    aux_level4_shift_register_piso_0_ff1_11_and_12 = aux_level4_shift_register_piso_0_ff1_11_node_0 && aux_level4_shift_register_piso_0_ff1_11_not_4;
    aux_level4_shift_register_piso_0_ff1_11_or_10 = aux_level4_shift_register_piso_0_ff1_11_and_12 || aux_level4_shift_register_piso_0_ff1_11_not_5;
    aux_level4_shift_register_piso_0_ff1_11_nor_15 = !(aux_level4_shift_register_piso_0_ff1_11_or_10 || aux_level4_shift_register_piso_0_ff1_11_nor_14);
    aux_level4_shift_register_piso_0_ff1_11_not_6 = !aux_level4_shift_register_piso_0_ff1_11_node_3;
    aux_level4_shift_register_piso_0_ff1_11_not_11 = !aux_level4_shift_register_piso_0_ff1_11_node_0;
    aux_level4_shift_register_piso_0_ff1_11_and_17 = aux_level4_shift_register_piso_0_ff1_11_nor_15 && aux_level4_shift_register_piso_0_ff1_11_node_1;
    aux_level4_shift_register_piso_0_ff1_11_or_7 = aux_level4_shift_register_piso_0_ff1_11_and_17 || aux_level4_shift_register_piso_0_ff1_11_not_6;
    aux_level4_shift_register_piso_0_ff1_11_and_13 = aux_level4_shift_register_piso_0_ff1_11_not_11 && aux_level4_shift_register_piso_0_ff1_11_not_4;
    aux_level4_shift_register_piso_0_ff1_11_and_16 = aux_level4_shift_register_piso_0_ff1_11_nor_14 && aux_level4_shift_register_piso_0_ff1_11_node_1;
    aux_level4_shift_register_piso_0_ff1_11_or_8 = aux_level4_shift_register_piso_0_ff1_11_and_16 || aux_level4_shift_register_piso_0_ff1_11_not_5;
    aux_level4_shift_register_piso_0_ff1_11_or_9 = aux_level4_shift_register_piso_0_ff1_11_and_13 || aux_level4_shift_register_piso_0_ff1_11_not_6;
    aux_level4_shift_register_piso_0_ff1_11_nor_18 = !(aux_level4_shift_register_piso_0_ff1_11_or_7 || aux_level4_shift_register_piso_0_ff1_11_nor_19);
    aux_level4_shift_register_piso_0_ff1_11_nor_14 = !(aux_level4_shift_register_piso_0_ff1_11_or_9 || aux_level4_shift_register_piso_0_ff1_11_nor_15);
    aux_level4_shift_register_piso_0_ff1_11_nor_19 = !(aux_level4_shift_register_piso_0_ff1_11_or_8 || aux_level4_shift_register_piso_0_ff1_11_nor_18);
    aux_level4_shift_register_piso_0_ff1_11_node_20 = aux_level4_shift_register_piso_0_ff1_11_nor_18;
    aux_level4_shift_register_piso_0_ff1_11_node_21 = aux_level4_shift_register_piso_0_ff1_11_nor_19;
    aux_level4_shift_register_piso_0_ff1_11_q = aux_level4_shift_register_piso_0_ff1_11_node_20;
    aux_level4_shift_register_piso_0_ff1_11_q_bar_1 = aux_level4_shift_register_piso_0_ff1_11_node_21;
    // End IC: FF1
    // IC: FF2
    aux_ic_input_level4_shift_register_piso_0_ff2_12_0 = aux_level4_shift_register_piso_0_loadmux_6_out2_2;
    aux_ic_input_level4_shift_register_piso_0_ff2_12_1 = aux_level4_shift_register_piso_0_node_0;
    aux_ic_input_level4_shift_register_piso_0_ff2_12_2 = HIGH;
    aux_ic_input_level4_shift_register_piso_0_ff2_12_3 = HIGH;
    aux_level4_shift_register_piso_0_ff2_12_node_0 = aux_ic_input_level4_shift_register_piso_0_ff2_12_0;
    aux_level4_shift_register_piso_0_ff2_12_node_2 = aux_ic_input_level4_shift_register_piso_0_ff2_12_2;
    aux_level4_shift_register_piso_0_ff2_12_node_1 = aux_ic_input_level4_shift_register_piso_0_ff2_12_1;
    aux_level4_shift_register_piso_0_ff2_12_node_3 = aux_ic_input_level4_shift_register_piso_0_ff2_12_3;
    aux_level4_shift_register_piso_0_ff2_12_not_4 = !aux_level4_shift_register_piso_0_ff2_12_node_1;
    aux_level4_shift_register_piso_0_ff2_12_not_5 = !aux_level4_shift_register_piso_0_ff2_12_node_2;
    aux_level4_shift_register_piso_0_ff2_12_and_12 = aux_level4_shift_register_piso_0_ff2_12_node_0 && aux_level4_shift_register_piso_0_ff2_12_not_4;
    aux_level4_shift_register_piso_0_ff2_12_or_10 = aux_level4_shift_register_piso_0_ff2_12_and_12 || aux_level4_shift_register_piso_0_ff2_12_not_5;
    aux_level4_shift_register_piso_0_ff2_12_nor_15 = !(aux_level4_shift_register_piso_0_ff2_12_or_10 || aux_level4_shift_register_piso_0_ff2_12_nor_14);
    aux_level4_shift_register_piso_0_ff2_12_not_6 = !aux_level4_shift_register_piso_0_ff2_12_node_3;
    aux_level4_shift_register_piso_0_ff2_12_not_11 = !aux_level4_shift_register_piso_0_ff2_12_node_0;
    aux_level4_shift_register_piso_0_ff2_12_and_17 = aux_level4_shift_register_piso_0_ff2_12_nor_15 && aux_level4_shift_register_piso_0_ff2_12_node_1;
    aux_level4_shift_register_piso_0_ff2_12_or_7 = aux_level4_shift_register_piso_0_ff2_12_and_17 || aux_level4_shift_register_piso_0_ff2_12_not_6;
    aux_level4_shift_register_piso_0_ff2_12_and_13 = aux_level4_shift_register_piso_0_ff2_12_not_11 && aux_level4_shift_register_piso_0_ff2_12_not_4;
    aux_level4_shift_register_piso_0_ff2_12_and_16 = aux_level4_shift_register_piso_0_ff2_12_nor_14 && aux_level4_shift_register_piso_0_ff2_12_node_1;
    aux_level4_shift_register_piso_0_ff2_12_or_8 = aux_level4_shift_register_piso_0_ff2_12_and_16 || aux_level4_shift_register_piso_0_ff2_12_not_5;
    aux_level4_shift_register_piso_0_ff2_12_or_9 = aux_level4_shift_register_piso_0_ff2_12_and_13 || aux_level4_shift_register_piso_0_ff2_12_not_6;
    aux_level4_shift_register_piso_0_ff2_12_nor_18 = !(aux_level4_shift_register_piso_0_ff2_12_or_7 || aux_level4_shift_register_piso_0_ff2_12_nor_19);
    aux_level4_shift_register_piso_0_ff2_12_nor_14 = !(aux_level4_shift_register_piso_0_ff2_12_or_9 || aux_level4_shift_register_piso_0_ff2_12_nor_15);
    aux_level4_shift_register_piso_0_ff2_12_nor_19 = !(aux_level4_shift_register_piso_0_ff2_12_or_8 || aux_level4_shift_register_piso_0_ff2_12_nor_18);
    aux_level4_shift_register_piso_0_ff2_12_node_20 = aux_level4_shift_register_piso_0_ff2_12_nor_18;
    aux_level4_shift_register_piso_0_ff2_12_node_21 = aux_level4_shift_register_piso_0_ff2_12_nor_19;
    aux_level4_shift_register_piso_0_ff2_12_q = aux_level4_shift_register_piso_0_ff2_12_node_20;
    aux_level4_shift_register_piso_0_ff2_12_q_bar_1 = aux_level4_shift_register_piso_0_ff2_12_node_21;
    // End IC: FF2
    // IC: FF3
    aux_ic_input_level4_shift_register_piso_0_ff3_13_0 = aux_level4_shift_register_piso_0_loadmux_6_out3_3;
    aux_ic_input_level4_shift_register_piso_0_ff3_13_1 = aux_level4_shift_register_piso_0_node_0;
    aux_ic_input_level4_shift_register_piso_0_ff3_13_2 = HIGH;
    aux_ic_input_level4_shift_register_piso_0_ff3_13_3 = HIGH;
    aux_level4_shift_register_piso_0_ff3_13_node_0 = aux_ic_input_level4_shift_register_piso_0_ff3_13_0;
    aux_level4_shift_register_piso_0_ff3_13_node_2 = aux_ic_input_level4_shift_register_piso_0_ff3_13_2;
    aux_level4_shift_register_piso_0_ff3_13_node_1 = aux_ic_input_level4_shift_register_piso_0_ff3_13_1;
    aux_level4_shift_register_piso_0_ff3_13_node_3 = aux_ic_input_level4_shift_register_piso_0_ff3_13_3;
    aux_level4_shift_register_piso_0_ff3_13_not_4 = !aux_level4_shift_register_piso_0_ff3_13_node_1;
    aux_level4_shift_register_piso_0_ff3_13_not_5 = !aux_level4_shift_register_piso_0_ff3_13_node_2;
    aux_level4_shift_register_piso_0_ff3_13_and_12 = aux_level4_shift_register_piso_0_ff3_13_node_0 && aux_level4_shift_register_piso_0_ff3_13_not_4;
    aux_level4_shift_register_piso_0_ff3_13_or_10 = aux_level4_shift_register_piso_0_ff3_13_and_12 || aux_level4_shift_register_piso_0_ff3_13_not_5;
    aux_level4_shift_register_piso_0_ff3_13_nor_15 = !(aux_level4_shift_register_piso_0_ff3_13_or_10 || aux_level4_shift_register_piso_0_ff3_13_nor_14);
    aux_level4_shift_register_piso_0_ff3_13_not_6 = !aux_level4_shift_register_piso_0_ff3_13_node_3;
    aux_level4_shift_register_piso_0_ff3_13_not_11 = !aux_level4_shift_register_piso_0_ff3_13_node_0;
    aux_level4_shift_register_piso_0_ff3_13_and_17 = aux_level4_shift_register_piso_0_ff3_13_nor_15 && aux_level4_shift_register_piso_0_ff3_13_node_1;
    aux_level4_shift_register_piso_0_ff3_13_or_7 = aux_level4_shift_register_piso_0_ff3_13_and_17 || aux_level4_shift_register_piso_0_ff3_13_not_6;
    aux_level4_shift_register_piso_0_ff3_13_and_13 = aux_level4_shift_register_piso_0_ff3_13_not_11 && aux_level4_shift_register_piso_0_ff3_13_not_4;
    aux_level4_shift_register_piso_0_ff3_13_and_16 = aux_level4_shift_register_piso_0_ff3_13_nor_14 && aux_level4_shift_register_piso_0_ff3_13_node_1;
    aux_level4_shift_register_piso_0_ff3_13_or_8 = aux_level4_shift_register_piso_0_ff3_13_and_16 || aux_level4_shift_register_piso_0_ff3_13_not_5;
    aux_level4_shift_register_piso_0_ff3_13_or_9 = aux_level4_shift_register_piso_0_ff3_13_and_13 || aux_level4_shift_register_piso_0_ff3_13_not_6;
    aux_level4_shift_register_piso_0_ff3_13_nor_18 = !(aux_level4_shift_register_piso_0_ff3_13_or_7 || aux_level4_shift_register_piso_0_ff3_13_nor_19);
    aux_level4_shift_register_piso_0_ff3_13_nor_14 = !(aux_level4_shift_register_piso_0_ff3_13_or_9 || aux_level4_shift_register_piso_0_ff3_13_nor_15);
    aux_level4_shift_register_piso_0_ff3_13_nor_19 = !(aux_level4_shift_register_piso_0_ff3_13_or_8 || aux_level4_shift_register_piso_0_ff3_13_nor_18);
    aux_level4_shift_register_piso_0_ff3_13_node_20 = aux_level4_shift_register_piso_0_ff3_13_nor_18;
    aux_level4_shift_register_piso_0_ff3_13_node_21 = aux_level4_shift_register_piso_0_ff3_13_nor_19;
    aux_level4_shift_register_piso_0_ff3_13_q = aux_level4_shift_register_piso_0_ff3_13_node_20;
    aux_level4_shift_register_piso_0_ff3_13_q_bar_1 = aux_level4_shift_register_piso_0_ff3_13_node_21;
    // End IC: FF3
    // IC: LoadMux
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_0 = aux_level4_shift_register_piso_0_ff1_11_q;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_1 = aux_level4_shift_register_piso_0_ff2_12_q;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_2 = aux_level4_shift_register_piso_0_ff3_13_q;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_3 = LOW;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_4 = aux_level4_shift_register_piso_0_node_2;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_5 = aux_level4_shift_register_piso_0_node_3;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_6 = aux_level4_shift_register_piso_0_node_4;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_7 = aux_level4_shift_register_piso_0_node_5;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_8 = aux_level4_shift_register_piso_0_node_1;
    aux_level4_shift_register_piso_0_loadmux_6_node_0 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_0;
    aux_level4_shift_register_piso_0_loadmux_6_node_1 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_1;
    aux_level4_shift_register_piso_0_loadmux_6_node_2 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_2;
    aux_level4_shift_register_piso_0_loadmux_6_node_3 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_3;
    aux_level4_shift_register_piso_0_loadmux_6_node_4 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_4;
    aux_level4_shift_register_piso_0_loadmux_6_node_5 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_5;
    aux_level4_shift_register_piso_0_loadmux_6_node_6 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_6;
    aux_level4_shift_register_piso_0_loadmux_6_node_7 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_7;
    aux_level4_shift_register_piso_0_loadmux_6_node_8 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_8;
    // IC: Mux0
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux0_13_0 = aux_level4_shift_register_piso_0_loadmux_6_node_0;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux0_13_1 = aux_level4_shift_register_piso_0_loadmux_6_node_4;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux0_13_2 = aux_level4_shift_register_piso_0_loadmux_6_node_8;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux0_13_3 = HIGH;
    aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_0 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux0_13_0;
    aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_1 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux0_13_1;
    aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_2 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux0_13_2;
    aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_4 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux0_13_3;
    //Multiplexer
    if ((aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_2) == 0) {
        aux_level4_shift_register_piso_0_loadmux_6_mux0_13_mux_3 = aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_0;
    } else if ((aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_2) == 1) {
        aux_level4_shift_register_piso_0_loadmux_6_mux0_13_mux_3 = aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_1;
    } else {
        aux_level4_shift_register_piso_0_loadmux_6_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_shift_register_piso_0_loadmux_6_mux0_13_and_5 = aux_level4_shift_register_piso_0_loadmux_6_mux0_13_mux_3 && aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_4;
    aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_6 = aux_level4_shift_register_piso_0_loadmux_6_mux0_13_and_5;
    aux_level4_shift_register_piso_0_loadmux_6_mux0_13_out = aux_level4_shift_register_piso_0_loadmux_6_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux1_14_0 = aux_level4_shift_register_piso_0_loadmux_6_node_1;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux1_14_1 = aux_level4_shift_register_piso_0_loadmux_6_node_5;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux1_14_2 = aux_level4_shift_register_piso_0_loadmux_6_node_8;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux1_14_3 = HIGH;
    aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_0 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux1_14_0;
    aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_1 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux1_14_1;
    aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_2 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux1_14_2;
    aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_4 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux1_14_3;
    //Multiplexer
    if ((aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_2) == 0) {
        aux_level4_shift_register_piso_0_loadmux_6_mux1_14_mux_3 = aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_0;
    } else if ((aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_2) == 1) {
        aux_level4_shift_register_piso_0_loadmux_6_mux1_14_mux_3 = aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_1;
    } else {
        aux_level4_shift_register_piso_0_loadmux_6_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_shift_register_piso_0_loadmux_6_mux1_14_and_5 = aux_level4_shift_register_piso_0_loadmux_6_mux1_14_mux_3 && aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_4;
    aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_6 = aux_level4_shift_register_piso_0_loadmux_6_mux1_14_and_5;
    aux_level4_shift_register_piso_0_loadmux_6_mux1_14_out = aux_level4_shift_register_piso_0_loadmux_6_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux2_15_0 = aux_level4_shift_register_piso_0_loadmux_6_node_2;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux2_15_1 = aux_level4_shift_register_piso_0_loadmux_6_node_6;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux2_15_2 = aux_level4_shift_register_piso_0_loadmux_6_node_8;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux2_15_3 = HIGH;
    aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_0 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux2_15_0;
    aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_1 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux2_15_1;
    aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_2 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux2_15_2;
    aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_4 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux2_15_3;
    //Multiplexer
    if ((aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_2) == 0) {
        aux_level4_shift_register_piso_0_loadmux_6_mux2_15_mux_3 = aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_0;
    } else if ((aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_2) == 1) {
        aux_level4_shift_register_piso_0_loadmux_6_mux2_15_mux_3 = aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_1;
    } else {
        aux_level4_shift_register_piso_0_loadmux_6_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_shift_register_piso_0_loadmux_6_mux2_15_and_5 = aux_level4_shift_register_piso_0_loadmux_6_mux2_15_mux_3 && aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_4;
    aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_6 = aux_level4_shift_register_piso_0_loadmux_6_mux2_15_and_5;
    aux_level4_shift_register_piso_0_loadmux_6_mux2_15_out = aux_level4_shift_register_piso_0_loadmux_6_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux3_16_0 = aux_level4_shift_register_piso_0_loadmux_6_node_3;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux3_16_1 = aux_level4_shift_register_piso_0_loadmux_6_node_7;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux3_16_2 = aux_level4_shift_register_piso_0_loadmux_6_node_8;
    aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux3_16_3 = HIGH;
    aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_0 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux3_16_0;
    aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_1 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux3_16_1;
    aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_2 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux3_16_2;
    aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_4 = aux_ic_input_level4_shift_register_piso_0_loadmux_6_mux3_16_3;
    //Multiplexer
    if ((aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_2) == 0) {
        aux_level4_shift_register_piso_0_loadmux_6_mux3_16_mux_3 = aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_0;
    } else if ((aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_2) == 1) {
        aux_level4_shift_register_piso_0_loadmux_6_mux3_16_mux_3 = aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_1;
    } else {
        aux_level4_shift_register_piso_0_loadmux_6_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_shift_register_piso_0_loadmux_6_mux3_16_and_5 = aux_level4_shift_register_piso_0_loadmux_6_mux3_16_mux_3 && aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_4;
    aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_6 = aux_level4_shift_register_piso_0_loadmux_6_mux3_16_and_5;
    aux_level4_shift_register_piso_0_loadmux_6_mux3_16_out = aux_level4_shift_register_piso_0_loadmux_6_mux3_16_node_6;
    // End IC: Mux3
    aux_level4_shift_register_piso_0_loadmux_6_node_9 = aux_level4_shift_register_piso_0_loadmux_6_mux0_13_out;
    aux_level4_shift_register_piso_0_loadmux_6_node_10 = aux_level4_shift_register_piso_0_loadmux_6_mux1_14_out;
    aux_level4_shift_register_piso_0_loadmux_6_node_11 = aux_level4_shift_register_piso_0_loadmux_6_mux2_15_out;
    aux_level4_shift_register_piso_0_loadmux_6_node_12 = aux_level4_shift_register_piso_0_loadmux_6_mux3_16_out;
    aux_level4_shift_register_piso_0_loadmux_6_out0 = aux_level4_shift_register_piso_0_loadmux_6_node_9;
    aux_level4_shift_register_piso_0_loadmux_6_out1_1 = aux_level4_shift_register_piso_0_loadmux_6_node_10;
    aux_level4_shift_register_piso_0_loadmux_6_out2_2 = aux_level4_shift_register_piso_0_loadmux_6_node_11;
    aux_level4_shift_register_piso_0_loadmux_6_out3_3 = aux_level4_shift_register_piso_0_loadmux_6_node_12;
    // End IC: LoadMux
    aux_level4_shift_register_piso_0_node_9 = aux_level4_shift_register_piso_0_ff0_10_q;
    aux_level4_shift_register_piso_0_serialout = aux_level4_shift_register_piso_0_node_9;
    // End IC: LEVEL4_SHIFT_REGISTER_PISO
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
    digitalWrite(led1_1, aux_level4_shift_register_piso_0_serialout);
}
