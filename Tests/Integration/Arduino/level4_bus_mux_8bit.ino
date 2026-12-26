// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino Mega 2560
// Pin Usage: 25/68 pins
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
// IC: LEVEL4_BUS_MUX_8BIT
bool aux_level4_bus_mux_8bit_0_out0 = LOW;
bool aux_level4_bus_mux_8bit_0_out1_1 = LOW;
bool aux_level4_bus_mux_8bit_0_out2_2 = LOW;
bool aux_level4_bus_mux_8bit_0_out3_3 = LOW;
bool aux_level4_bus_mux_8bit_0_out4_4 = LOW;
bool aux_level4_bus_mux_8bit_0_out5_5 = LOW;
bool aux_level4_bus_mux_8bit_0_out6_6 = LOW;
bool aux_level4_bus_mux_8bit_0_out7_7 = LOW;
// IC: MuxLow
bool aux_level4_bus_mux_8bit_0_muxlow_0_out0 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_out1_1 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_out2_2 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_out3_3 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_0 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_1 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_2 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_3 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_4 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_5 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_6 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_7 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_8 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_9 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_10 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_11 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_node_12 = LOW;
// IC: Mux0
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_out = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_0 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_1 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_2 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_mux_3 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_4 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_and_5 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_6 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux0_13_0 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux0_13_1 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux0_13_2 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_out = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_0 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_1 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_2 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_mux_3 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_4 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_and_5 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_6 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux1_14_0 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux1_14_1 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux1_14_2 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_out = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_0 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_1 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_2 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_mux_3 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_4 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_and_5 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_6 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux2_15_0 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux2_15_1 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux2_15_2 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_out = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_0 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_1 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_2 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_mux_3 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_4 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_and_5 = LOW;
bool aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_6 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux3_16_0 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux3_16_1 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux3_16_2 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_0 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_1 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_2 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_3 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_4 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_5 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_6 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_7 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_8 = LOW;
// End IC: MuxLow
// IC: MuxHigh
bool aux_level4_bus_mux_8bit_0_muxhigh_1_out0 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_out1_1 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_out2_2 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_out3_3 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_0 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_1 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_2 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_3 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_4 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_5 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_6 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_7 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_8 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_9 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_10 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_11 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_node_12 = LOW;
// IC: Mux0
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_out = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_0 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_1 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_2 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_mux_3 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_4 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_and_5 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_6 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_0 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_1 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_2 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_out = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_0 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_1 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_2 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_mux_3 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_4 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_and_5 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_6 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_0 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_1 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_2 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_out = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_0 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_1 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_2 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_mux_3 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_4 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_and_5 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_6 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_0 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_1 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_2 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_out = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_0 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_1 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_2 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_mux_3 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_4 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_and_5 = LOW;
bool aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_6 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_0 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_1 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_2 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_0 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_1 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_2 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_3 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_4 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_5 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_6 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_7 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_8 = LOW;
// End IC: MuxHigh
bool aux_level4_bus_mux_8bit_0_node_2 = LOW;
bool aux_level4_bus_mux_8bit_0_node_3 = LOW;
bool aux_level4_bus_mux_8bit_0_node_4 = LOW;
bool aux_level4_bus_mux_8bit_0_node_5 = LOW;
bool aux_level4_bus_mux_8bit_0_node_6 = LOW;
bool aux_level4_bus_mux_8bit_0_node_7 = LOW;
bool aux_level4_bus_mux_8bit_0_node_8 = LOW;
bool aux_level4_bus_mux_8bit_0_node_9 = LOW;
bool aux_level4_bus_mux_8bit_0_node_10 = LOW;
bool aux_level4_bus_mux_8bit_0_node_11 = LOW;
bool aux_level4_bus_mux_8bit_0_node_12 = LOW;
bool aux_level4_bus_mux_8bit_0_node_13 = LOW;
bool aux_level4_bus_mux_8bit_0_node_14 = LOW;
bool aux_level4_bus_mux_8bit_0_node_15 = LOW;
bool aux_level4_bus_mux_8bit_0_node_16 = LOW;
bool aux_level4_bus_mux_8bit_0_node_17 = LOW;
bool aux_level4_bus_mux_8bit_0_node_18 = LOW;
bool aux_level4_bus_mux_8bit_0_node_19 = LOW;
bool aux_level4_bus_mux_8bit_0_node_20 = LOW;
bool aux_level4_bus_mux_8bit_0_node_21 = LOW;
bool aux_level4_bus_mux_8bit_0_node_22 = LOW;
bool aux_level4_bus_mux_8bit_0_node_23 = LOW;
bool aux_level4_bus_mux_8bit_0_node_24 = LOW;
bool aux_level4_bus_mux_8bit_0_node_25 = LOW;
bool aux_level4_bus_mux_8bit_0_node_26 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_0 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_1 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_2 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_3 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_4 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_5 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_6 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_7 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_8 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_9 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_10 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_11 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_12 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_13 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_14 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_15 = LOW;
bool aux_ic_input_level4_bus_mux_8bit_0_16 = LOW;
// End IC: LEVEL4_BUS_MUX_8BIT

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
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL4_BUS_MUX_8BIT
    aux_ic_input_level4_bus_mux_8bit_0_0 = input_switch1_val;
    aux_ic_input_level4_bus_mux_8bit_0_1 = input_switch2_val;
    aux_ic_input_level4_bus_mux_8bit_0_2 = input_switch3_val;
    aux_ic_input_level4_bus_mux_8bit_0_3 = input_switch4_val;
    aux_ic_input_level4_bus_mux_8bit_0_4 = input_switch5_val;
    aux_ic_input_level4_bus_mux_8bit_0_5 = input_switch6_val;
    aux_ic_input_level4_bus_mux_8bit_0_6 = input_switch7_val;
    aux_ic_input_level4_bus_mux_8bit_0_7 = input_switch8_val;
    aux_ic_input_level4_bus_mux_8bit_0_8 = input_switch9_val;
    aux_ic_input_level4_bus_mux_8bit_0_9 = input_switch10_val;
    aux_ic_input_level4_bus_mux_8bit_0_10 = input_switch11_val;
    aux_ic_input_level4_bus_mux_8bit_0_11 = input_switch12_val;
    aux_ic_input_level4_bus_mux_8bit_0_12 = input_switch13_val;
    aux_ic_input_level4_bus_mux_8bit_0_13 = input_switch14_val;
    aux_ic_input_level4_bus_mux_8bit_0_14 = input_switch15_val;
    aux_ic_input_level4_bus_mux_8bit_0_15 = input_switch16_val;
    aux_ic_input_level4_bus_mux_8bit_0_16 = input_switch17_val;
    aux_level4_bus_mux_8bit_0_node_2 = aux_ic_input_level4_bus_mux_8bit_0_0;
    aux_level4_bus_mux_8bit_0_node_3 = aux_ic_input_level4_bus_mux_8bit_0_1;
    aux_level4_bus_mux_8bit_0_node_4 = aux_ic_input_level4_bus_mux_8bit_0_2;
    aux_level4_bus_mux_8bit_0_node_5 = aux_ic_input_level4_bus_mux_8bit_0_3;
    aux_level4_bus_mux_8bit_0_node_6 = aux_ic_input_level4_bus_mux_8bit_0_4;
    aux_level4_bus_mux_8bit_0_node_7 = aux_ic_input_level4_bus_mux_8bit_0_5;
    aux_level4_bus_mux_8bit_0_node_8 = aux_ic_input_level4_bus_mux_8bit_0_6;
    aux_level4_bus_mux_8bit_0_node_9 = aux_ic_input_level4_bus_mux_8bit_0_7;
    aux_level4_bus_mux_8bit_0_node_10 = aux_ic_input_level4_bus_mux_8bit_0_8;
    aux_level4_bus_mux_8bit_0_node_11 = aux_ic_input_level4_bus_mux_8bit_0_9;
    aux_level4_bus_mux_8bit_0_node_12 = aux_ic_input_level4_bus_mux_8bit_0_10;
    aux_level4_bus_mux_8bit_0_node_13 = aux_ic_input_level4_bus_mux_8bit_0_11;
    aux_level4_bus_mux_8bit_0_node_14 = aux_ic_input_level4_bus_mux_8bit_0_12;
    aux_level4_bus_mux_8bit_0_node_15 = aux_ic_input_level4_bus_mux_8bit_0_13;
    aux_level4_bus_mux_8bit_0_node_16 = aux_ic_input_level4_bus_mux_8bit_0_14;
    aux_level4_bus_mux_8bit_0_node_17 = aux_ic_input_level4_bus_mux_8bit_0_15;
    aux_level4_bus_mux_8bit_0_node_18 = aux_ic_input_level4_bus_mux_8bit_0_16;
    // IC: MuxLow
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_0 = aux_level4_bus_mux_8bit_0_node_2;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_1 = aux_level4_bus_mux_8bit_0_node_3;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_2 = aux_level4_bus_mux_8bit_0_node_4;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_3 = aux_level4_bus_mux_8bit_0_node_5;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_4 = aux_level4_bus_mux_8bit_0_node_10;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_5 = aux_level4_bus_mux_8bit_0_node_11;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_6 = aux_level4_bus_mux_8bit_0_node_12;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_7 = aux_level4_bus_mux_8bit_0_node_13;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_8 = aux_level4_bus_mux_8bit_0_node_18;
    aux_level4_bus_mux_8bit_0_muxlow_0_node_0 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_0;
    aux_level4_bus_mux_8bit_0_muxlow_0_node_1 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_1;
    aux_level4_bus_mux_8bit_0_muxlow_0_node_2 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_2;
    aux_level4_bus_mux_8bit_0_muxlow_0_node_3 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_3;
    aux_level4_bus_mux_8bit_0_muxlow_0_node_4 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_4;
    aux_level4_bus_mux_8bit_0_muxlow_0_node_5 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_5;
    aux_level4_bus_mux_8bit_0_muxlow_0_node_6 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_6;
    aux_level4_bus_mux_8bit_0_muxlow_0_node_7 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_7;
    aux_level4_bus_mux_8bit_0_muxlow_0_node_8 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_8;
    // IC: Mux0
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux0_13_0 = aux_level4_bus_mux_8bit_0_muxlow_0_node_0;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux0_13_1 = aux_level4_bus_mux_8bit_0_muxlow_0_node_4;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux0_13_2 = aux_level4_bus_mux_8bit_0_muxlow_0_node_8;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux0_13_3 = HIGH;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_0 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux0_13_0;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_1 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux0_13_1;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_2 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux0_13_2;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_4 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux0_13_3;
    //Multiplexer
    if ((aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_2) == 0) {
        aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_mux_3 = aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_0;
    } else if ((aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_2) == 1) {
        aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_mux_3 = aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_1;
    } else {
        aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_and_5 = aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_mux_3 && aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_4;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_6 = aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_and_5;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_out = aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux1_14_0 = aux_level4_bus_mux_8bit_0_muxlow_0_node_1;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux1_14_1 = aux_level4_bus_mux_8bit_0_muxlow_0_node_5;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux1_14_2 = aux_level4_bus_mux_8bit_0_muxlow_0_node_8;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux1_14_3 = HIGH;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_0 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux1_14_0;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_1 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux1_14_1;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_2 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux1_14_2;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_4 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux1_14_3;
    //Multiplexer
    if ((aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_2) == 0) {
        aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_mux_3 = aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_0;
    } else if ((aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_2) == 1) {
        aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_mux_3 = aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_1;
    } else {
        aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_and_5 = aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_mux_3 && aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_4;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_6 = aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_and_5;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_out = aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux2_15_0 = aux_level4_bus_mux_8bit_0_muxlow_0_node_2;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux2_15_1 = aux_level4_bus_mux_8bit_0_muxlow_0_node_6;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux2_15_2 = aux_level4_bus_mux_8bit_0_muxlow_0_node_8;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux2_15_3 = HIGH;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_0 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux2_15_0;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_1 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux2_15_1;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_2 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux2_15_2;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_4 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux2_15_3;
    //Multiplexer
    if ((aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_2) == 0) {
        aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_mux_3 = aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_0;
    } else if ((aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_2) == 1) {
        aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_mux_3 = aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_1;
    } else {
        aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_and_5 = aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_mux_3 && aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_4;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_6 = aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_and_5;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_out = aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux3_16_0 = aux_level4_bus_mux_8bit_0_muxlow_0_node_3;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux3_16_1 = aux_level4_bus_mux_8bit_0_muxlow_0_node_7;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux3_16_2 = aux_level4_bus_mux_8bit_0_muxlow_0_node_8;
    aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux3_16_3 = HIGH;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_0 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux3_16_0;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_1 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux3_16_1;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_2 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux3_16_2;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_4 = aux_ic_input_level4_bus_mux_8bit_0_muxlow_0_mux3_16_3;
    //Multiplexer
    if ((aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_2) == 0) {
        aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_mux_3 = aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_0;
    } else if ((aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_2) == 1) {
        aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_mux_3 = aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_1;
    } else {
        aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_and_5 = aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_mux_3 && aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_4;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_6 = aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_and_5;
    aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_out = aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_node_6;
    // End IC: Mux3
    aux_level4_bus_mux_8bit_0_muxlow_0_node_9 = aux_level4_bus_mux_8bit_0_muxlow_0_mux0_13_out;
    aux_level4_bus_mux_8bit_0_muxlow_0_node_10 = aux_level4_bus_mux_8bit_0_muxlow_0_mux1_14_out;
    aux_level4_bus_mux_8bit_0_muxlow_0_node_11 = aux_level4_bus_mux_8bit_0_muxlow_0_mux2_15_out;
    aux_level4_bus_mux_8bit_0_muxlow_0_node_12 = aux_level4_bus_mux_8bit_0_muxlow_0_mux3_16_out;
    aux_level4_bus_mux_8bit_0_muxlow_0_out0 = aux_level4_bus_mux_8bit_0_muxlow_0_node_9;
    aux_level4_bus_mux_8bit_0_muxlow_0_out1_1 = aux_level4_bus_mux_8bit_0_muxlow_0_node_10;
    aux_level4_bus_mux_8bit_0_muxlow_0_out2_2 = aux_level4_bus_mux_8bit_0_muxlow_0_node_11;
    aux_level4_bus_mux_8bit_0_muxlow_0_out3_3 = aux_level4_bus_mux_8bit_0_muxlow_0_node_12;
    // End IC: MuxLow
    // IC: MuxHigh
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_0 = aux_level4_bus_mux_8bit_0_node_6;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_1 = aux_level4_bus_mux_8bit_0_node_7;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_2 = aux_level4_bus_mux_8bit_0_node_8;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_3 = aux_level4_bus_mux_8bit_0_node_9;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_4 = aux_level4_bus_mux_8bit_0_node_14;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_5 = aux_level4_bus_mux_8bit_0_node_15;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_6 = aux_level4_bus_mux_8bit_0_node_16;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_7 = aux_level4_bus_mux_8bit_0_node_17;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_8 = aux_level4_bus_mux_8bit_0_node_18;
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_0 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_0;
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_1 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_1;
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_2 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_2;
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_3 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_3;
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_4 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_4;
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_5 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_5;
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_6 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_6;
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_7 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_7;
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_8 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_8;
    // IC: Mux0
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_0 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_0;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_1 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_4;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_2 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_8;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_3 = HIGH;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_0 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_0;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_1 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_1;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_2 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_2;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_4 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_3;
    //Multiplexer
    if ((aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_2) == 0) {
        aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_mux_3 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_0;
    } else if ((aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_2) == 1) {
        aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_mux_3 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_1;
    } else {
        aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_and_5 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_mux_3 && aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_4;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_6 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_and_5;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_out = aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_0 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_1;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_1 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_5;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_2 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_8;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_3 = HIGH;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_0 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_0;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_1 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_1;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_2 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_2;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_4 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_3;
    //Multiplexer
    if ((aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_2) == 0) {
        aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_mux_3 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_0;
    } else if ((aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_2) == 1) {
        aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_mux_3 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_1;
    } else {
        aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_and_5 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_mux_3 && aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_4;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_6 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_and_5;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_out = aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_0 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_2;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_1 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_6;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_2 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_8;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_3 = HIGH;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_0 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_0;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_1 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_1;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_2 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_2;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_4 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_3;
    //Multiplexer
    if ((aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_2) == 0) {
        aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_mux_3 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_0;
    } else if ((aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_2) == 1) {
        aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_mux_3 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_1;
    } else {
        aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_and_5 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_mux_3 && aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_4;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_6 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_and_5;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_out = aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_0 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_3;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_1 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_7;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_2 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_8;
    aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_3 = HIGH;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_0 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_0;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_1 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_1;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_2 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_2;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_4 = aux_ic_input_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_3;
    //Multiplexer
    if ((aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_2) == 0) {
        aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_mux_3 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_0;
    } else if ((aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_2) == 1) {
        aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_mux_3 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_1;
    } else {
        aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_and_5 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_mux_3 && aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_4;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_6 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_and_5;
    aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_out = aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_node_6;
    // End IC: Mux3
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_9 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux0_13_out;
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_10 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux1_14_out;
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_11 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux2_15_out;
    aux_level4_bus_mux_8bit_0_muxhigh_1_node_12 = aux_level4_bus_mux_8bit_0_muxhigh_1_mux3_16_out;
    aux_level4_bus_mux_8bit_0_muxhigh_1_out0 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_9;
    aux_level4_bus_mux_8bit_0_muxhigh_1_out1_1 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_10;
    aux_level4_bus_mux_8bit_0_muxhigh_1_out2_2 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_11;
    aux_level4_bus_mux_8bit_0_muxhigh_1_out3_3 = aux_level4_bus_mux_8bit_0_muxhigh_1_node_12;
    // End IC: MuxHigh
    aux_level4_bus_mux_8bit_0_node_19 = aux_level4_bus_mux_8bit_0_muxlow_0_out0;
    aux_level4_bus_mux_8bit_0_node_20 = aux_level4_bus_mux_8bit_0_muxlow_0_out1_1;
    aux_level4_bus_mux_8bit_0_node_21 = aux_level4_bus_mux_8bit_0_muxlow_0_out2_2;
    aux_level4_bus_mux_8bit_0_node_22 = aux_level4_bus_mux_8bit_0_muxlow_0_out3_3;
    aux_level4_bus_mux_8bit_0_node_23 = aux_level4_bus_mux_8bit_0_muxhigh_1_out0;
    aux_level4_bus_mux_8bit_0_node_24 = aux_level4_bus_mux_8bit_0_muxhigh_1_out1_1;
    aux_level4_bus_mux_8bit_0_node_25 = aux_level4_bus_mux_8bit_0_muxhigh_1_out2_2;
    aux_level4_bus_mux_8bit_0_node_26 = aux_level4_bus_mux_8bit_0_muxhigh_1_out3_3;
    aux_level4_bus_mux_8bit_0_out0 = aux_level4_bus_mux_8bit_0_node_19;
    aux_level4_bus_mux_8bit_0_out1_1 = aux_level4_bus_mux_8bit_0_node_20;
    aux_level4_bus_mux_8bit_0_out2_2 = aux_level4_bus_mux_8bit_0_node_21;
    aux_level4_bus_mux_8bit_0_out3_3 = aux_level4_bus_mux_8bit_0_node_22;
    aux_level4_bus_mux_8bit_0_out4_4 = aux_level4_bus_mux_8bit_0_node_23;
    aux_level4_bus_mux_8bit_0_out5_5 = aux_level4_bus_mux_8bit_0_node_24;
    aux_level4_bus_mux_8bit_0_out6_6 = aux_level4_bus_mux_8bit_0_node_25;
    aux_level4_bus_mux_8bit_0_out7_7 = aux_level4_bus_mux_8bit_0_node_26;
    // End IC: LEVEL4_BUS_MUX_8BIT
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
    digitalWrite(led1_1, aux_level4_bus_mux_8bit_0_out0);
    digitalWrite(led2_1, aux_level4_bus_mux_8bit_0_out1_1);
    digitalWrite(led3_1, aux_level4_bus_mux_8bit_0_out2_2);
    digitalWrite(led4_1, aux_level4_bus_mux_8bit_0_out3_3);
    digitalWrite(led5_1, aux_level4_bus_mux_8bit_0_out4_4);
    digitalWrite(led6_1, aux_level4_bus_mux_8bit_0_out5_5);
    digitalWrite(led7_1, aux_level4_bus_mux_8bit_0_out6_6);
    digitalWrite(led8_1, aux_level4_bus_mux_8bit_0_out7_7);
}
