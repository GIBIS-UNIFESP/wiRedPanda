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
const int input_switch7 = 2;

/* ========= Outputs ========== */
const int led1_1 = 3;
const int led2_1 = 4;
const int led3_1 = 5;
const int led4_1 = 6;

/* ====== Aux. Variables ====== */
bool input_switch1_val = LOW;
bool input_switch2_val = LOW;
bool input_switch3_val = LOW;
bool input_switch4_val = LOW;
bool input_switch5_val = LOW;
bool input_switch6_val = LOW;
bool input_switch7_val = LOW;
// IC: LEVEL5_BARREL_SHIFTER_4BIT
bool aux_level5_barrel_shifter_4bit_0_result0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_result1_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_result2_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_result3_3 = LOW;
// IC: LeftBy1
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_out0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_out1_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_out2_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_out3_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_6 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_7 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_8 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_9 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_10 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_11 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_node_12 = LOW;
// IC: Mux0
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_3 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_4 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_5 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_7 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_8 = LOW;
// End IC: LeftBy1
// IC: LeftBy2
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_out0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_out1_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_out2_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_out3_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_6 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_7 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_8 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_9 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_10 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_11 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_node_12 = LOW;
// IC: Mux0
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_3 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_4 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_5 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_7 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_8 = LOW;
// End IC: LeftBy2
// IC: RightBy1
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_out0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_out1_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_out2_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_out3_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_6 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_7 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_8 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_9 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_10 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_11 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_node_12 = LOW;
// IC: Mux0
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_3 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_4 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_5 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_7 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_8 = LOW;
// End IC: RightBy1
// IC: RightBy2
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_out0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_out1_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_out2_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_out3_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_6 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_7 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_8 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_9 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_10 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_11 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_node_12 = LOW;
// IC: Mux0
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_3 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_4 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_5 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_7 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_8 = LOW;
// End IC: RightBy2
// IC: Direction
bool aux_level5_barrel_shifter_4bit_0_direction_4_out0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_out1_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_out2_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_out3_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_6 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_7 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_8 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_9 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_10 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_11 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_node_12 = LOW;
// IC: Mux0
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux0_13_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux0_13_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux0_13_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux1_14_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux1_14_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux1_14_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux2_15_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux2_15_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux2_15_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_out = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_0 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_1 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_2 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_mux_3 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_4 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_and_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux3_16_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux3_16_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux3_16_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_3 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_4 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_5 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_6 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_7 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_8 = LOW;
// End IC: Direction
bool aux_level5_barrel_shifter_4bit_0_node_5 = LOW;
bool aux_level5_barrel_shifter_4bit_0_node_6 = LOW;
bool aux_level5_barrel_shifter_4bit_0_node_7 = LOW;
bool aux_level5_barrel_shifter_4bit_0_node_8 = LOW;
bool aux_level5_barrel_shifter_4bit_0_node_9 = LOW;
bool aux_level5_barrel_shifter_4bit_0_node_10 = LOW;
bool aux_level5_barrel_shifter_4bit_0_node_11 = LOW;
bool aux_level5_barrel_shifter_4bit_0_node_12 = LOW;
bool aux_level5_barrel_shifter_4bit_0_node_13 = LOW;
bool aux_level5_barrel_shifter_4bit_0_node_14 = LOW;
bool aux_level5_barrel_shifter_4bit_0_node_15 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_0 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_1 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_2 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_3 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_4 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_5 = LOW;
bool aux_ic_input_level5_barrel_shifter_4bit_0_6 = LOW;
// End IC: LEVEL5_BARREL_SHIFTER_4BIT

void setup() {
    pinMode(input_switch1, INPUT);
    pinMode(input_switch2, INPUT);
    pinMode(input_switch3, INPUT);
    pinMode(input_switch4, INPUT);
    pinMode(input_switch5, INPUT);
    pinMode(input_switch6, INPUT);
    pinMode(input_switch7, INPUT);
    pinMode(led1_1, OUTPUT);
    pinMode(led2_1, OUTPUT);
    pinMode(led3_1, OUTPUT);
    pinMode(led4_1, OUTPUT);
}

void computeLogic() {
    // Assigning aux variables. //
    // IC: LEVEL5_BARREL_SHIFTER_4BIT
    aux_ic_input_level5_barrel_shifter_4bit_0_0 = input_switch1_val;
    aux_ic_input_level5_barrel_shifter_4bit_0_1 = input_switch2_val;
    aux_ic_input_level5_barrel_shifter_4bit_0_2 = input_switch3_val;
    aux_ic_input_level5_barrel_shifter_4bit_0_3 = input_switch4_val;
    aux_ic_input_level5_barrel_shifter_4bit_0_4 = input_switch5_val;
    aux_ic_input_level5_barrel_shifter_4bit_0_5 = input_switch6_val;
    aux_ic_input_level5_barrel_shifter_4bit_0_6 = input_switch7_val;
    aux_level5_barrel_shifter_4bit_0_node_5 = aux_ic_input_level5_barrel_shifter_4bit_0_0;
    aux_level5_barrel_shifter_4bit_0_node_6 = aux_ic_input_level5_barrel_shifter_4bit_0_1;
    aux_level5_barrel_shifter_4bit_0_node_7 = aux_ic_input_level5_barrel_shifter_4bit_0_2;
    aux_level5_barrel_shifter_4bit_0_node_8 = aux_ic_input_level5_barrel_shifter_4bit_0_3;
    aux_level5_barrel_shifter_4bit_0_node_9 = aux_ic_input_level5_barrel_shifter_4bit_0_4;
    aux_level5_barrel_shifter_4bit_0_node_10 = aux_ic_input_level5_barrel_shifter_4bit_0_5;
    aux_level5_barrel_shifter_4bit_0_node_11 = aux_ic_input_level5_barrel_shifter_4bit_0_6;
    // IC: LeftBy1
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_0 = aux_level5_barrel_shifter_4bit_0_node_5;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_1 = aux_level5_barrel_shifter_4bit_0_node_6;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_2 = aux_level5_barrel_shifter_4bit_0_node_7;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_3 = aux_level5_barrel_shifter_4bit_0_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_4 = LOW;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_5 = aux_level5_barrel_shifter_4bit_0_node_5;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_6 = aux_level5_barrel_shifter_4bit_0_node_6;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_7 = aux_level5_barrel_shifter_4bit_0_node_7;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_8 = aux_level5_barrel_shifter_4bit_0_node_9;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_0;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_1;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_2;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_3 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_3;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_4;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_5 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_5;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_6 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_6;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_7 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_7;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_8 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_8;
    // IC: Mux0
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_0 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_0;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_1 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_4;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_2 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_0;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_1;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_2;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_and_5 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_mux_3 && aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_4;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_6 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_and_5;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_out = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_0 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_1;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_1 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_5;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_2 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_0;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_1;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_2;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_and_5 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_mux_3 && aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_4;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_6 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_and_5;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_out = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_0 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_2;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_1 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_6;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_2 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_0;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_1;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_2;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_and_5 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_mux_3 && aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_4;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_6 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_and_5;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_out = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_0 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_3;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_1 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_7;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_2 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_0;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_1;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_2;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_and_5 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_mux_3 && aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_4;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_6 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_and_5;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_out = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_node_6;
    // End IC: Mux3
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_9 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux0_13_out;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_10 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux1_14_out;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_11 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux2_15_out;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_node_12 = aux_level5_barrel_shifter_4bit_0_leftby1_0_mux3_16_out;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_out0 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_9;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_out1_1 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_10;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_out2_2 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_11;
    aux_level5_barrel_shifter_4bit_0_leftby1_0_out3_3 = aux_level5_barrel_shifter_4bit_0_leftby1_0_node_12;
    // End IC: LeftBy1
    // IC: RightBy1
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_0 = aux_level5_barrel_shifter_4bit_0_node_5;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_1 = aux_level5_barrel_shifter_4bit_0_node_6;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_2 = aux_level5_barrel_shifter_4bit_0_node_7;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_3 = aux_level5_barrel_shifter_4bit_0_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_4 = aux_level5_barrel_shifter_4bit_0_node_6;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_5 = aux_level5_barrel_shifter_4bit_0_node_7;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_6 = aux_level5_barrel_shifter_4bit_0_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_7 = LOW;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_8 = aux_level5_barrel_shifter_4bit_0_node_9;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_0;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_1;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_2;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_3 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_3;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_4;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_5 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_5;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_6 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_6;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_7 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_7;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_8 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_8;
    // IC: Mux0
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_0 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_0;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_1 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_4;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_2 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_0;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_1;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_2;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_and_5 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_mux_3 && aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_4;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_6 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_and_5;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_out = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_0 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_1;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_1 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_5;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_2 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_0;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_1;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_2;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_and_5 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_mux_3 && aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_4;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_6 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_and_5;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_out = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_0 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_2;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_1 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_6;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_2 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_0;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_1;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_2;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_and_5 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_mux_3 && aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_4;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_6 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_and_5;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_out = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_0 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_3;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_1 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_7;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_2 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_0;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_1;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_2;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_and_5 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_mux_3 && aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_4;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_6 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_and_5;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_out = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_node_6;
    // End IC: Mux3
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_9 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux0_13_out;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_10 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux1_14_out;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_11 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux2_15_out;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_node_12 = aux_level5_barrel_shifter_4bit_0_rightby1_2_mux3_16_out;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_out0 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_9;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_out1_1 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_10;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_out2_2 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_11;
    aux_level5_barrel_shifter_4bit_0_rightby1_2_out3_3 = aux_level5_barrel_shifter_4bit_0_rightby1_2_node_12;
    // End IC: RightBy1
    // IC: LeftBy2
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_0 = aux_level5_barrel_shifter_4bit_0_leftby1_0_out0;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_1 = aux_level5_barrel_shifter_4bit_0_leftby1_0_out1_1;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_2 = aux_level5_barrel_shifter_4bit_0_leftby1_0_out2_2;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_3 = aux_level5_barrel_shifter_4bit_0_leftby1_0_out3_3;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_4 = LOW;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_5 = LOW;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_6 = aux_level5_barrel_shifter_4bit_0_leftby1_0_out0;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_7 = aux_level5_barrel_shifter_4bit_0_leftby1_0_out1_1;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_8 = aux_level5_barrel_shifter_4bit_0_node_10;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_0;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_1;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_2;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_3 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_3;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_4;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_5 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_5;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_6 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_6;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_7 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_7;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_8 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_8;
    // IC: Mux0
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_0 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_0;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_1 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_4;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_2 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_0;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_1;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_2;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_and_5 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_mux_3 && aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_4;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_6 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_and_5;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_out = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_0 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_1;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_1 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_5;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_2 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_0;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_1;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_2;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_and_5 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_mux_3 && aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_4;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_6 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_and_5;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_out = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_0 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_2;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_1 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_6;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_2 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_0;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_1;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_2;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_and_5 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_mux_3 && aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_4;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_6 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_and_5;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_out = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_0 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_3;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_1 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_7;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_2 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_0;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_1;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_2;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_mux_3 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_and_5 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_mux_3 && aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_4;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_6 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_and_5;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_out = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_node_6;
    // End IC: Mux3
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_9 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux0_13_out;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_10 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux1_14_out;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_11 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux2_15_out;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_node_12 = aux_level5_barrel_shifter_4bit_0_leftby2_1_mux3_16_out;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_out0 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_9;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_out1_1 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_10;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_out2_2 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_11;
    aux_level5_barrel_shifter_4bit_0_leftby2_1_out3_3 = aux_level5_barrel_shifter_4bit_0_leftby2_1_node_12;
    // End IC: LeftBy2
    // IC: RightBy2
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_0 = aux_level5_barrel_shifter_4bit_0_rightby1_2_out0;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_1 = aux_level5_barrel_shifter_4bit_0_rightby1_2_out1_1;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_2 = aux_level5_barrel_shifter_4bit_0_rightby1_2_out2_2;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_3 = aux_level5_barrel_shifter_4bit_0_rightby1_2_out3_3;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_4 = aux_level5_barrel_shifter_4bit_0_rightby1_2_out2_2;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_5 = aux_level5_barrel_shifter_4bit_0_rightby1_2_out3_3;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_6 = LOW;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_7 = LOW;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_8 = aux_level5_barrel_shifter_4bit_0_node_10;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_0;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_1;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_2;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_3 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_3;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_4;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_5 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_5;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_6 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_6;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_7 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_7;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_8 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_8;
    // IC: Mux0
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_0 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_0;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_1 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_4;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_2 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_0;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_1;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_2;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_and_5 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_mux_3 && aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_4;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_6 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_and_5;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_out = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_0 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_1;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_1 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_5;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_2 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_0;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_1;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_2;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_and_5 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_mux_3 && aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_4;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_6 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_and_5;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_out = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_0 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_2;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_1 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_6;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_2 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_0;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_1;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_2;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_and_5 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_mux_3 && aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_4;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_6 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_and_5;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_out = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_0 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_3;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_1 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_7;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_2 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_0;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_1;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_2;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_mux_3 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_and_5 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_mux_3 && aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_4;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_6 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_and_5;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_out = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_node_6;
    // End IC: Mux3
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_9 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux0_13_out;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_10 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux1_14_out;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_11 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux2_15_out;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_node_12 = aux_level5_barrel_shifter_4bit_0_rightby2_3_mux3_16_out;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_out0 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_9;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_out1_1 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_10;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_out2_2 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_11;
    aux_level5_barrel_shifter_4bit_0_rightby2_3_out3_3 = aux_level5_barrel_shifter_4bit_0_rightby2_3_node_12;
    // End IC: RightBy2
    // IC: Direction
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_0 = aux_level5_barrel_shifter_4bit_0_leftby2_1_out0;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_1 = aux_level5_barrel_shifter_4bit_0_leftby2_1_out1_1;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_2 = aux_level5_barrel_shifter_4bit_0_leftby2_1_out2_2;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_3 = aux_level5_barrel_shifter_4bit_0_leftby2_1_out3_3;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_4 = aux_level5_barrel_shifter_4bit_0_rightby2_3_out0;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_5 = aux_level5_barrel_shifter_4bit_0_rightby2_3_out1_1;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_6 = aux_level5_barrel_shifter_4bit_0_rightby2_3_out2_2;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_7 = aux_level5_barrel_shifter_4bit_0_rightby2_3_out3_3;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_8 = aux_level5_barrel_shifter_4bit_0_node_11;
    aux_level5_barrel_shifter_4bit_0_direction_4_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_0;
    aux_level5_barrel_shifter_4bit_0_direction_4_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_1;
    aux_level5_barrel_shifter_4bit_0_direction_4_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_2;
    aux_level5_barrel_shifter_4bit_0_direction_4_node_3 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_3;
    aux_level5_barrel_shifter_4bit_0_direction_4_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_4;
    aux_level5_barrel_shifter_4bit_0_direction_4_node_5 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_5;
    aux_level5_barrel_shifter_4bit_0_direction_4_node_6 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_6;
    aux_level5_barrel_shifter_4bit_0_direction_4_node_7 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_7;
    aux_level5_barrel_shifter_4bit_0_direction_4_node_8 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_8;
    // IC: Mux0
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux0_13_0 = aux_level5_barrel_shifter_4bit_0_direction_4_node_0;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux0_13_1 = aux_level5_barrel_shifter_4bit_0_direction_4_node_4;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux0_13_2 = aux_level5_barrel_shifter_4bit_0_direction_4_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux0_13_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux0_13_0;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux0_13_1;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux0_13_2;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux0_13_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_mux_3 = aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_mux_3 = aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_and_5 = aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_mux_3 && aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_4;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_6 = aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_and_5;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_out = aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux1_14_0 = aux_level5_barrel_shifter_4bit_0_direction_4_node_1;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux1_14_1 = aux_level5_barrel_shifter_4bit_0_direction_4_node_5;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux1_14_2 = aux_level5_barrel_shifter_4bit_0_direction_4_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux1_14_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux1_14_0;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux1_14_1;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux1_14_2;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux1_14_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_mux_3 = aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_mux_3 = aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_and_5 = aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_mux_3 && aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_4;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_6 = aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_and_5;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_out = aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux2_15_0 = aux_level5_barrel_shifter_4bit_0_direction_4_node_2;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux2_15_1 = aux_level5_barrel_shifter_4bit_0_direction_4_node_6;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux2_15_2 = aux_level5_barrel_shifter_4bit_0_direction_4_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux2_15_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux2_15_0;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux2_15_1;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux2_15_2;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux2_15_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_mux_3 = aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_mux_3 = aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_and_5 = aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_mux_3 && aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_4;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_6 = aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_and_5;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_out = aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux3_16_0 = aux_level5_barrel_shifter_4bit_0_direction_4_node_3;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux3_16_1 = aux_level5_barrel_shifter_4bit_0_direction_4_node_7;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux3_16_2 = aux_level5_barrel_shifter_4bit_0_direction_4_node_8;
    aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux3_16_3 = HIGH;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_0 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux3_16_0;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_1 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux3_16_1;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_2 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux3_16_2;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_4 = aux_ic_input_level5_barrel_shifter_4bit_0_direction_4_mux3_16_3;
    //Multiplexer
    if ((aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_2) == 0) {
        aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_mux_3 = aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_0;
    } else if ((aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_2) == 1) {
        aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_mux_3 = aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_1;
    } else {
        aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_and_5 = aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_mux_3 && aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_4;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_6 = aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_and_5;
    aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_out = aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_node_6;
    // End IC: Mux3
    aux_level5_barrel_shifter_4bit_0_direction_4_node_9 = aux_level5_barrel_shifter_4bit_0_direction_4_mux0_13_out;
    aux_level5_barrel_shifter_4bit_0_direction_4_node_10 = aux_level5_barrel_shifter_4bit_0_direction_4_mux1_14_out;
    aux_level5_barrel_shifter_4bit_0_direction_4_node_11 = aux_level5_barrel_shifter_4bit_0_direction_4_mux2_15_out;
    aux_level5_barrel_shifter_4bit_0_direction_4_node_12 = aux_level5_barrel_shifter_4bit_0_direction_4_mux3_16_out;
    aux_level5_barrel_shifter_4bit_0_direction_4_out0 = aux_level5_barrel_shifter_4bit_0_direction_4_node_9;
    aux_level5_barrel_shifter_4bit_0_direction_4_out1_1 = aux_level5_barrel_shifter_4bit_0_direction_4_node_10;
    aux_level5_barrel_shifter_4bit_0_direction_4_out2_2 = aux_level5_barrel_shifter_4bit_0_direction_4_node_11;
    aux_level5_barrel_shifter_4bit_0_direction_4_out3_3 = aux_level5_barrel_shifter_4bit_0_direction_4_node_12;
    // End IC: Direction
    aux_level5_barrel_shifter_4bit_0_node_12 = aux_level5_barrel_shifter_4bit_0_direction_4_out0;
    aux_level5_barrel_shifter_4bit_0_node_13 = aux_level5_barrel_shifter_4bit_0_direction_4_out1_1;
    aux_level5_barrel_shifter_4bit_0_node_14 = aux_level5_barrel_shifter_4bit_0_direction_4_out2_2;
    aux_level5_barrel_shifter_4bit_0_node_15 = aux_level5_barrel_shifter_4bit_0_direction_4_out3_3;
    aux_level5_barrel_shifter_4bit_0_result0 = aux_level5_barrel_shifter_4bit_0_node_12;
    aux_level5_barrel_shifter_4bit_0_result1_1 = aux_level5_barrel_shifter_4bit_0_node_13;
    aux_level5_barrel_shifter_4bit_0_result2_2 = aux_level5_barrel_shifter_4bit_0_node_14;
    aux_level5_barrel_shifter_4bit_0_result3_3 = aux_level5_barrel_shifter_4bit_0_node_15;
    // End IC: LEVEL5_BARREL_SHIFTER_4BIT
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

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level5_barrel_shifter_4bit_0_result0);
    digitalWrite(led2_1, aux_level5_barrel_shifter_4bit_0_result1_1);
    digitalWrite(led3_1, aux_level5_barrel_shifter_4bit_0_result2_2);
    digitalWrite(led4_1, aux_level5_barrel_shifter_4bit_0_result3_3);
}
