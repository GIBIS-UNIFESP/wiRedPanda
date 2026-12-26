// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino Mega 2560
// Pin Usage: 21/68 pins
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

/* ========= Outputs ========== */
const int led1_1 = A13;
const int led2_1 = A14;
const int led3_1 = A15;
const int led4_1 = 2;
const int led5_1 = 3;
const int led6_1 = 4;
const int led7_1 = 5;
const int led8_1 = 6;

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
// IC: LEVEL6_STACK_POINTER_8BIT
bool aux_level6_stack_pointer_8bit_0_sp0 = LOW;
bool aux_level6_stack_pointer_8bit_0_sp1_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_sp2_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_sp3_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_sp4_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_sp5_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_sp6_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_sp7_7 = LOW;
// IC: Adder
bool aux_level6_stack_pointer_8bit_0_adder_0_sum0 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_sum1_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_sum2_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_sum3_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_sum4_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_sum5_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_sum6_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_sum7_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_carryout_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_12 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_13 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_14 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_15 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_16 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_17 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_18 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_19 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_20 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_21 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_22 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_23 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_24 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_node_25 = LOW;
// IC: FA0
bool aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_sum = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_carryout_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_xor_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_and_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_xor_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_and_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_9 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa0_26_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa0_26_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa0_26_2 = LOW;
// End IC: FA0
// IC: FA1
bool aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_sum = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_carryout_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_xor_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_and_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_xor_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_and_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_9 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa1_27_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa1_27_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa1_27_2 = LOW;
// End IC: FA1
// IC: FA2
bool aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_sum = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_carryout_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_xor_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_and_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_xor_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_and_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_9 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa2_28_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa2_28_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa2_28_2 = LOW;
// End IC: FA2
// IC: FA3
bool aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_sum = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_carryout_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_xor_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_and_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_xor_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_and_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_9 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa3_29_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa3_29_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa3_29_2 = LOW;
// End IC: FA3
// IC: FA4
bool aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_sum = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_carryout_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_xor_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_and_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_xor_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_and_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_9 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa4_30_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa4_30_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa4_30_2 = LOW;
// End IC: FA4
// IC: FA5
bool aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_sum = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_carryout_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_xor_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_and_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_xor_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_and_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_9 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa5_31_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa5_31_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa5_31_2 = LOW;
// End IC: FA5
// IC: FA6
bool aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_sum = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_carryout_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_xor_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_and_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_xor_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_and_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_9 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa6_32_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa6_32_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa6_32_2 = LOW;
// End IC: FA6
// IC: FA7
bool aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_sum = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_carryout_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_xor_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_and_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_xor_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_and_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_9 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa7_33_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa7_33_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa7_33_2 = LOW;
// End IC: FA7
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_3 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_4 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_5 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_7 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_8 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_9 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_10 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_11 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_12 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_13 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_14 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_15 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_adder_0_16 = LOW;
// End IC: Adder
// IC: CountMux
bool aux_level6_stack_pointer_8bit_0_countmux_1_out0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_out1_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_out2_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_out3_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_out4_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_out5_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_out6_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_out7_7 = LOW;
// IC: MuxLow
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_out0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_out1_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_out2_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_out3_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_12 = LOW;
// IC: Mux0
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_out = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_out = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_out = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_out = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_3 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_4 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_5 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_7 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_8 = LOW;
// End IC: MuxLow
// IC: MuxHigh
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_out0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_out1_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_out2_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_out3_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_12 = LOW;
// IC: Mux0
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_out = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_out = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_out = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_out = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_3 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_4 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_5 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_7 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_8 = LOW;
// End IC: MuxHigh
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_12 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_13 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_14 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_15 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_16 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_17 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_18 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_19 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_20 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_21 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_22 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_23 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_24 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_25 = LOW;
bool aux_level6_stack_pointer_8bit_0_countmux_1_node_26 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_3 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_4 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_5 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_7 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_8 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_9 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_10 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_11 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_12 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_13 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_14 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_15 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_16 = LOW;
// End IC: CountMux
// IC: LoadMux
bool aux_level6_stack_pointer_8bit_0_loadmux_2_out0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_out1_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_out2_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_out3_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_out4_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_out5_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_out6_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_out7_7 = LOW;
// IC: MuxLow
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_out0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_out1_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_out2_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_out3_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_12 = LOW;
// IC: Mux0
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_out = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_out = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_out = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_out = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_3 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_4 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_5 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_7 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_8 = LOW;
// End IC: MuxLow
// IC: MuxHigh
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_out0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_out1_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_out2_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_out3_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_12 = LOW;
// IC: Mux0
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_out = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_3 = LOW;
// End IC: Mux0
// IC: Mux1
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_out = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_3 = LOW;
// End IC: Mux1
// IC: Mux2
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_out = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_3 = LOW;
// End IC: Mux2
// IC: Mux3
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_out = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_mux_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_and_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_3 = LOW;
// End IC: Mux3
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_3 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_4 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_5 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_7 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_8 = LOW;
// End IC: MuxHigh
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_12 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_13 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_14 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_15 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_16 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_17 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_18 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_19 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_20 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_21 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_22 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_23 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_24 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_25 = LOW;
bool aux_level6_stack_pointer_8bit_0_loadmux_2_node_26 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_3 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_4 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_5 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_7 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_8 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_9 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_10 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_11 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_12 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_13 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_14 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_15 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_16 = LOW;
// End IC: LoadMux
bool aux_level6_stack_pointer_8bit_0_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_12 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_13 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_14 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_15 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_16 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_17 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_18 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_19 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_20 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_21 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_22 = LOW;
bool aux_level6_stack_pointer_8bit_0_node_23 = LOW;
bool aux_level6_stack_pointer_8bit_0_xor_24 = LOW;
bool aux_level6_stack_pointer_8bit_0_not_25 = LOW;
// IC: FF0
bool aux_level6_stack_pointer_8bit_0_ff0_28_q = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_q_bar_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_not_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_not_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_not_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_or_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_or_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_or_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_not_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_and_12 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_and_13 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_nor_14 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_nor_15 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_and_16 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_and_17 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_nor_18 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_nor_19 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_node_20 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff0_28_node_21 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff0_28_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff0_28_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff0_28_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff0_28_3 = LOW;
// End IC: FF0
// IC: FF1
bool aux_level6_stack_pointer_8bit_0_ff1_29_q = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_q_bar_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_not_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_not_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_not_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_or_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_or_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_or_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_not_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_and_12 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_and_13 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_nor_14 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_nor_15 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_and_16 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_and_17 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_nor_18 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_nor_19 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_node_20 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff1_29_node_21 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff1_29_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff1_29_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff1_29_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff1_29_3 = LOW;
// End IC: FF1
// IC: FF2
bool aux_level6_stack_pointer_8bit_0_ff2_30_q = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_q_bar_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_not_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_not_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_not_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_or_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_or_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_or_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_not_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_and_12 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_and_13 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_nor_14 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_nor_15 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_and_16 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_and_17 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_nor_18 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_nor_19 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_node_20 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff2_30_node_21 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff2_30_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff2_30_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff2_30_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff2_30_3 = LOW;
// End IC: FF2
// IC: FF3
bool aux_level6_stack_pointer_8bit_0_ff3_31_q = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_q_bar_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_not_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_not_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_not_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_or_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_or_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_or_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_not_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_and_12 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_and_13 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_nor_14 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_nor_15 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_and_16 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_and_17 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_nor_18 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_nor_19 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_node_20 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff3_31_node_21 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff3_31_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff3_31_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff3_31_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff3_31_3 = LOW;
// End IC: FF3
// IC: FF4
bool aux_level6_stack_pointer_8bit_0_ff4_32_q = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_q_bar_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_not_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_not_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_not_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_or_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_or_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_or_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_not_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_and_12 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_and_13 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_nor_14 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_nor_15 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_and_16 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_and_17 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_nor_18 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_nor_19 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_node_20 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff4_32_node_21 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff4_32_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff4_32_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff4_32_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff4_32_3 = LOW;
// End IC: FF4
// IC: FF5
bool aux_level6_stack_pointer_8bit_0_ff5_33_q = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_q_bar_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_not_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_not_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_not_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_or_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_or_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_or_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_not_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_and_12 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_and_13 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_nor_14 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_nor_15 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_and_16 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_and_17 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_nor_18 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_nor_19 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_node_20 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff5_33_node_21 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff5_33_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff5_33_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff5_33_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff5_33_3 = LOW;
// End IC: FF5
// IC: FF6
bool aux_level6_stack_pointer_8bit_0_ff6_34_q = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_q_bar_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_not_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_not_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_not_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_or_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_or_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_or_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_not_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_and_12 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_and_13 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_nor_14 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_nor_15 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_and_16 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_and_17 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_nor_18 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_nor_19 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_node_20 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff6_34_node_21 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff6_34_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff6_34_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff6_34_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff6_34_3 = LOW;
// End IC: FF6
// IC: FF7
bool aux_level6_stack_pointer_8bit_0_ff7_35_q = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_q_bar_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_node_0 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_node_1 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_node_2 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_node_3 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_not_4 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_not_5 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_not_6 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_or_7 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_or_8 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_or_9 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_or_10 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_not_11 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_and_12 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_and_13 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_nor_14 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_nor_15 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_and_16 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_and_17 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_nor_18 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_nor_19 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_node_20 = LOW;
bool aux_level6_stack_pointer_8bit_0_ff7_35_node_21 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff7_35_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff7_35_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff7_35_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_ff7_35_3 = LOW;
// End IC: FF7
bool aux_ic_input_level6_stack_pointer_8bit_0_0 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_1 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_2 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_3 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_4 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_5 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_6 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_7 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_8 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_9 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_10 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_11 = LOW;
bool aux_ic_input_level6_stack_pointer_8bit_0_12 = LOW;
// End IC: LEVEL6_STACK_POINTER_8BIT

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
    // IC: LEVEL6_STACK_POINTER_8BIT
    aux_ic_input_level6_stack_pointer_8bit_0_0 = input_switch1_val;
    aux_ic_input_level6_stack_pointer_8bit_0_1 = input_switch2_val;
    aux_ic_input_level6_stack_pointer_8bit_0_2 = input_switch3_val;
    aux_ic_input_level6_stack_pointer_8bit_0_3 = input_switch4_val;
    aux_ic_input_level6_stack_pointer_8bit_0_4 = input_switch5_val;
    aux_ic_input_level6_stack_pointer_8bit_0_5 = input_switch6_val;
    aux_ic_input_level6_stack_pointer_8bit_0_6 = input_switch7_val;
    aux_ic_input_level6_stack_pointer_8bit_0_7 = input_switch8_val;
    aux_ic_input_level6_stack_pointer_8bit_0_8 = input_switch9_val;
    aux_ic_input_level6_stack_pointer_8bit_0_9 = input_switch10_val;
    aux_ic_input_level6_stack_pointer_8bit_0_10 = input_switch11_val;
    aux_ic_input_level6_stack_pointer_8bit_0_11 = input_switch12_val;
    aux_ic_input_level6_stack_pointer_8bit_0_12 = input_switch13_val;
    aux_level6_stack_pointer_8bit_0_node_12 = aux_ic_input_level6_stack_pointer_8bit_0_9;
    aux_level6_stack_pointer_8bit_0_node_13 = aux_ic_input_level6_stack_pointer_8bit_0_10;
    aux_level6_stack_pointer_8bit_0_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_0;
    aux_level6_stack_pointer_8bit_0_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_1;
    aux_level6_stack_pointer_8bit_0_node_5 = aux_ic_input_level6_stack_pointer_8bit_0_2;
    aux_level6_stack_pointer_8bit_0_node_6 = aux_ic_input_level6_stack_pointer_8bit_0_3;
    aux_level6_stack_pointer_8bit_0_node_7 = aux_ic_input_level6_stack_pointer_8bit_0_4;
    aux_level6_stack_pointer_8bit_0_node_8 = aux_ic_input_level6_stack_pointer_8bit_0_5;
    aux_level6_stack_pointer_8bit_0_node_9 = aux_ic_input_level6_stack_pointer_8bit_0_6;
    aux_level6_stack_pointer_8bit_0_node_10 = aux_ic_input_level6_stack_pointer_8bit_0_7;
    aux_level6_stack_pointer_8bit_0_node_11 = aux_ic_input_level6_stack_pointer_8bit_0_8;
    aux_level6_stack_pointer_8bit_0_node_14 = aux_ic_input_level6_stack_pointer_8bit_0_11;
    aux_level6_stack_pointer_8bit_0_node_15 = aux_ic_input_level6_stack_pointer_8bit_0_12;
    aux_level6_stack_pointer_8bit_0_xor_24 = aux_level6_stack_pointer_8bit_0_node_12 ^ aux_level6_stack_pointer_8bit_0_node_13;
    // IC: Adder
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_0 = aux_level6_stack_pointer_8bit_0_ff0_28_q;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_1 = aux_level6_stack_pointer_8bit_0_ff1_29_q;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_2 = aux_level6_stack_pointer_8bit_0_ff2_30_q;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_3 = aux_level6_stack_pointer_8bit_0_ff3_31_q;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_4 = aux_level6_stack_pointer_8bit_0_ff4_32_q;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_5 = aux_level6_stack_pointer_8bit_0_ff5_33_q;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_6 = aux_level6_stack_pointer_8bit_0_ff6_34_q;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_7 = aux_level6_stack_pointer_8bit_0_ff7_35_q;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_8 = aux_level6_stack_pointer_8bit_0_xor_24;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_9 = aux_level6_stack_pointer_8bit_0_node_12;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_10 = aux_level6_stack_pointer_8bit_0_node_12;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_11 = aux_level6_stack_pointer_8bit_0_node_12;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_12 = aux_level6_stack_pointer_8bit_0_node_12;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_13 = aux_level6_stack_pointer_8bit_0_node_12;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_14 = aux_level6_stack_pointer_8bit_0_node_12;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_15 = aux_level6_stack_pointer_8bit_0_node_12;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_16 = LOW;
    aux_level6_stack_pointer_8bit_0_adder_0_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_0;
    aux_level6_stack_pointer_8bit_0_adder_0_node_8 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_8;
    aux_level6_stack_pointer_8bit_0_adder_0_node_16 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_16;
    aux_level6_stack_pointer_8bit_0_adder_0_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_1;
    aux_level6_stack_pointer_8bit_0_adder_0_node_9 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_9;
    aux_level6_stack_pointer_8bit_0_adder_0_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_2;
    aux_level6_stack_pointer_8bit_0_adder_0_node_10 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_10;
    aux_level6_stack_pointer_8bit_0_adder_0_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_3;
    aux_level6_stack_pointer_8bit_0_adder_0_node_11 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_11;
    aux_level6_stack_pointer_8bit_0_adder_0_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_4;
    aux_level6_stack_pointer_8bit_0_adder_0_node_12 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_12;
    aux_level6_stack_pointer_8bit_0_adder_0_node_5 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_5;
    aux_level6_stack_pointer_8bit_0_adder_0_node_13 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_13;
    aux_level6_stack_pointer_8bit_0_adder_0_node_6 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_6;
    aux_level6_stack_pointer_8bit_0_adder_0_node_14 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_14;
    aux_level6_stack_pointer_8bit_0_adder_0_node_7 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_7;
    aux_level6_stack_pointer_8bit_0_adder_0_node_15 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_15;
    // IC: FA0
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa0_26_0 = aux_level6_stack_pointer_8bit_0_adder_0_node_0;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa0_26_1 = aux_level6_stack_pointer_8bit_0_adder_0_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa0_26_2 = aux_level6_stack_pointer_8bit_0_adder_0_node_16;
    aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa0_26_0;
    aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa0_26_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa0_26_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_xor_3 = aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_0 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_and_4 = aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_0 && aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_and_6 = aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_xor_3 && aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_xor_5 = aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_xor_3 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_or_7 = aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_and_4 || aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_and_6;
    aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_8 = aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_xor_5;
    aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_9 = aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_or_7;
    aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_sum = aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_8;
    aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_carryout_1 = aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_node_9;
    // End IC: FA0
    // IC: FA1
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa1_27_0 = aux_level6_stack_pointer_8bit_0_adder_0_node_1;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa1_27_1 = aux_level6_stack_pointer_8bit_0_adder_0_node_9;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa1_27_2 = aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_carryout_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa1_27_0;
    aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa1_27_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa1_27_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_xor_3 = aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_0 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_and_4 = aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_0 && aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_and_6 = aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_xor_3 && aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_xor_5 = aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_xor_3 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_or_7 = aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_and_4 || aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_and_6;
    aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_8 = aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_xor_5;
    aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_9 = aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_or_7;
    aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_sum = aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_8;
    aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_carryout_1 = aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_node_9;
    // End IC: FA1
    // IC: FA2
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa2_28_0 = aux_level6_stack_pointer_8bit_0_adder_0_node_2;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa2_28_1 = aux_level6_stack_pointer_8bit_0_adder_0_node_10;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa2_28_2 = aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_carryout_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa2_28_0;
    aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa2_28_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa2_28_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_xor_3 = aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_0 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_and_4 = aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_0 && aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_and_6 = aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_xor_3 && aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_xor_5 = aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_xor_3 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_or_7 = aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_and_4 || aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_and_6;
    aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_8 = aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_xor_5;
    aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_9 = aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_or_7;
    aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_sum = aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_8;
    aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_carryout_1 = aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_node_9;
    // End IC: FA2
    // IC: FA3
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa3_29_0 = aux_level6_stack_pointer_8bit_0_adder_0_node_3;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa3_29_1 = aux_level6_stack_pointer_8bit_0_adder_0_node_11;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa3_29_2 = aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_carryout_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa3_29_0;
    aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa3_29_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa3_29_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_xor_3 = aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_0 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_and_4 = aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_0 && aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_and_6 = aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_xor_3 && aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_xor_5 = aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_xor_3 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_or_7 = aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_and_4 || aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_and_6;
    aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_8 = aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_xor_5;
    aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_9 = aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_or_7;
    aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_sum = aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_8;
    aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_carryout_1 = aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_node_9;
    // End IC: FA3
    // IC: FA4
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa4_30_0 = aux_level6_stack_pointer_8bit_0_adder_0_node_4;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa4_30_1 = aux_level6_stack_pointer_8bit_0_adder_0_node_12;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa4_30_2 = aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_carryout_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa4_30_0;
    aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa4_30_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa4_30_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_xor_3 = aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_0 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_and_4 = aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_0 && aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_and_6 = aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_xor_3 && aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_xor_5 = aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_xor_3 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_or_7 = aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_and_4 || aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_and_6;
    aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_8 = aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_xor_5;
    aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_9 = aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_or_7;
    aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_sum = aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_8;
    aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_carryout_1 = aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_node_9;
    // End IC: FA4
    // IC: FA5
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa5_31_0 = aux_level6_stack_pointer_8bit_0_adder_0_node_5;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa5_31_1 = aux_level6_stack_pointer_8bit_0_adder_0_node_13;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa5_31_2 = aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_carryout_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa5_31_0;
    aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa5_31_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa5_31_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_xor_3 = aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_0 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_and_4 = aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_0 && aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_and_6 = aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_xor_3 && aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_xor_5 = aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_xor_3 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_or_7 = aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_and_4 || aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_and_6;
    aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_8 = aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_xor_5;
    aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_9 = aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_or_7;
    aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_sum = aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_8;
    aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_carryout_1 = aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_node_9;
    // End IC: FA5
    // IC: FA6
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa6_32_0 = aux_level6_stack_pointer_8bit_0_adder_0_node_6;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa6_32_1 = aux_level6_stack_pointer_8bit_0_adder_0_node_14;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa6_32_2 = aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_carryout_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa6_32_0;
    aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa6_32_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa6_32_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_xor_3 = aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_0 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_and_4 = aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_0 && aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_and_6 = aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_xor_3 && aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_xor_5 = aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_xor_3 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_or_7 = aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_and_4 || aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_and_6;
    aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_8 = aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_xor_5;
    aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_9 = aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_or_7;
    aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_sum = aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_8;
    aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_carryout_1 = aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_node_9;
    // End IC: FA6
    // IC: FA7
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa7_33_0 = aux_level6_stack_pointer_8bit_0_adder_0_node_7;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa7_33_1 = aux_level6_stack_pointer_8bit_0_adder_0_node_15;
    aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa7_33_2 = aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_carryout_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa7_33_0;
    aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa7_33_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_adder_0_fa7_33_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_xor_3 = aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_0 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_and_4 = aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_0 && aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_1;
    aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_and_6 = aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_xor_3 && aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_xor_5 = aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_xor_3 ^ aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_2;
    aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_or_7 = aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_and_4 || aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_and_6;
    aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_8 = aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_xor_5;
    aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_9 = aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_or_7;
    aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_sum = aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_8;
    aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_carryout_1 = aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_node_9;
    // End IC: FA7
    aux_level6_stack_pointer_8bit_0_adder_0_node_17 = aux_level6_stack_pointer_8bit_0_adder_0_fa0_26_sum;
    aux_level6_stack_pointer_8bit_0_adder_0_node_18 = aux_level6_stack_pointer_8bit_0_adder_0_fa1_27_sum;
    aux_level6_stack_pointer_8bit_0_adder_0_node_19 = aux_level6_stack_pointer_8bit_0_adder_0_fa2_28_sum;
    aux_level6_stack_pointer_8bit_0_adder_0_node_20 = aux_level6_stack_pointer_8bit_0_adder_0_fa3_29_sum;
    aux_level6_stack_pointer_8bit_0_adder_0_node_21 = aux_level6_stack_pointer_8bit_0_adder_0_fa4_30_sum;
    aux_level6_stack_pointer_8bit_0_adder_0_node_22 = aux_level6_stack_pointer_8bit_0_adder_0_fa5_31_sum;
    aux_level6_stack_pointer_8bit_0_adder_0_node_23 = aux_level6_stack_pointer_8bit_0_adder_0_fa6_32_sum;
    aux_level6_stack_pointer_8bit_0_adder_0_node_24 = aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_sum;
    aux_level6_stack_pointer_8bit_0_adder_0_node_25 = aux_level6_stack_pointer_8bit_0_adder_0_fa7_33_carryout_1;
    aux_level6_stack_pointer_8bit_0_adder_0_sum0 = aux_level6_stack_pointer_8bit_0_adder_0_node_17;
    aux_level6_stack_pointer_8bit_0_adder_0_sum1_1 = aux_level6_stack_pointer_8bit_0_adder_0_node_18;
    aux_level6_stack_pointer_8bit_0_adder_0_sum2_2 = aux_level6_stack_pointer_8bit_0_adder_0_node_19;
    aux_level6_stack_pointer_8bit_0_adder_0_sum3_3 = aux_level6_stack_pointer_8bit_0_adder_0_node_20;
    aux_level6_stack_pointer_8bit_0_adder_0_sum4_4 = aux_level6_stack_pointer_8bit_0_adder_0_node_21;
    aux_level6_stack_pointer_8bit_0_adder_0_sum5_5 = aux_level6_stack_pointer_8bit_0_adder_0_node_22;
    aux_level6_stack_pointer_8bit_0_adder_0_sum6_6 = aux_level6_stack_pointer_8bit_0_adder_0_node_23;
    aux_level6_stack_pointer_8bit_0_adder_0_sum7_7 = aux_level6_stack_pointer_8bit_0_adder_0_node_24;
    aux_level6_stack_pointer_8bit_0_adder_0_carryout_8 = aux_level6_stack_pointer_8bit_0_adder_0_node_25;
    // End IC: Adder
    // IC: CountMux
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_0 = aux_level6_stack_pointer_8bit_0_ff0_28_q;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_1 = aux_level6_stack_pointer_8bit_0_ff1_29_q;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_2 = aux_level6_stack_pointer_8bit_0_ff2_30_q;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_3 = aux_level6_stack_pointer_8bit_0_ff3_31_q;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_4 = aux_level6_stack_pointer_8bit_0_ff4_32_q;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_5 = aux_level6_stack_pointer_8bit_0_ff5_33_q;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_6 = aux_level6_stack_pointer_8bit_0_ff6_34_q;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_7 = aux_level6_stack_pointer_8bit_0_ff7_35_q;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_8 = aux_level6_stack_pointer_8bit_0_adder_0_sum0;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_9 = aux_level6_stack_pointer_8bit_0_adder_0_sum1_1;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_10 = aux_level6_stack_pointer_8bit_0_adder_0_sum2_2;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_11 = aux_level6_stack_pointer_8bit_0_adder_0_sum3_3;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_12 = aux_level6_stack_pointer_8bit_0_adder_0_sum4_4;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_13 = aux_level6_stack_pointer_8bit_0_adder_0_sum5_5;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_14 = aux_level6_stack_pointer_8bit_0_adder_0_sum6_6;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_15 = aux_level6_stack_pointer_8bit_0_adder_0_sum7_7;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_16 = aux_level6_stack_pointer_8bit_0_xor_24;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_0;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_5 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_3;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_6 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_4;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_7 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_5;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_8 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_6;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_9 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_7;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_10 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_8;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_11 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_9;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_12 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_10;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_13 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_11;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_14 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_12;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_15 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_13;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_16 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_14;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_17 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_15;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_18 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_16;
    // IC: MuxLow
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_0 = aux_level6_stack_pointer_8bit_0_countmux_1_node_2;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_1 = aux_level6_stack_pointer_8bit_0_countmux_1_node_3;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_2 = aux_level6_stack_pointer_8bit_0_countmux_1_node_4;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_3 = aux_level6_stack_pointer_8bit_0_countmux_1_node_5;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_4 = aux_level6_stack_pointer_8bit_0_countmux_1_node_10;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_5 = aux_level6_stack_pointer_8bit_0_countmux_1_node_11;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_6 = aux_level6_stack_pointer_8bit_0_countmux_1_node_12;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_7 = aux_level6_stack_pointer_8bit_0_countmux_1_node_13;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_8 = aux_level6_stack_pointer_8bit_0_countmux_1_node_18;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_0;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_3;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_4;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_5 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_5;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_6 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_6;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_7 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_7;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_8 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_8;
    // IC: Mux0
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_0 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_0;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_1 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_4;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_2 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_0;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_and_5 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_mux_3 && aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_4;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_6 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_and_5;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_out = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_0 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_1;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_1 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_5;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_2 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_0;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_and_5 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_mux_3 && aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_4;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_6 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_and_5;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_out = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_0 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_2;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_1 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_6;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_2 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_0;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_and_5 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_mux_3 && aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_4;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_6 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_and_5;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_out = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_0 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_3;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_1 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_7;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_2 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_0;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_and_5 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_mux_3 && aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_4;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_6 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_and_5;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_out = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_node_6;
    // End IC: Mux3
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_9 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux0_13_out;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_10 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux1_14_out;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_11 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux2_15_out;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_12 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_mux3_16_out;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_out0 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_9;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_out1_1 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_10;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_out2_2 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_11;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_out3_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_node_12;
    // End IC: MuxLow
    // IC: MuxHigh
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_0 = aux_level6_stack_pointer_8bit_0_countmux_1_node_6;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_1 = aux_level6_stack_pointer_8bit_0_countmux_1_node_7;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_2 = aux_level6_stack_pointer_8bit_0_countmux_1_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_3 = aux_level6_stack_pointer_8bit_0_countmux_1_node_9;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_4 = aux_level6_stack_pointer_8bit_0_countmux_1_node_14;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_5 = aux_level6_stack_pointer_8bit_0_countmux_1_node_15;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_6 = aux_level6_stack_pointer_8bit_0_countmux_1_node_16;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_7 = aux_level6_stack_pointer_8bit_0_countmux_1_node_17;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_8 = aux_level6_stack_pointer_8bit_0_countmux_1_node_18;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_0;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_3;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_4;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_5 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_5;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_6 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_6;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_7 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_7;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_8 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_8;
    // IC: Mux0
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_0 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_0;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_1 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_4;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_2 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_0;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_and_5 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_mux_3 && aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_4;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_6 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_and_5;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_out = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_0 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_1;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_1 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_5;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_2 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_0;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_and_5 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_mux_3 && aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_4;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_6 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_and_5;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_out = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_0 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_2;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_1 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_6;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_2 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_0;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_and_5 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_mux_3 && aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_4;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_6 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_and_5;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_out = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_0 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_3;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_1 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_7;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_2 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_0;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_mux_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_and_5 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_mux_3 && aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_4;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_6 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_and_5;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_out = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_node_6;
    // End IC: Mux3
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_9 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux0_13_out;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_10 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux1_14_out;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_11 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux2_15_out;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_12 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_mux3_16_out;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_out0 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_9;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_out1_1 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_10;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_out2_2 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_11;
    aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_out3_3 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_node_12;
    // End IC: MuxHigh
    aux_level6_stack_pointer_8bit_0_countmux_1_node_19 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_out0;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_20 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_out1_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_21 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_out2_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_22 = aux_level6_stack_pointer_8bit_0_countmux_1_muxlow_0_out3_3;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_23 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_out0;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_24 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_out1_1;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_25 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_out2_2;
    aux_level6_stack_pointer_8bit_0_countmux_1_node_26 = aux_level6_stack_pointer_8bit_0_countmux_1_muxhigh_1_out3_3;
    aux_level6_stack_pointer_8bit_0_countmux_1_out0 = aux_level6_stack_pointer_8bit_0_countmux_1_node_19;
    aux_level6_stack_pointer_8bit_0_countmux_1_out1_1 = aux_level6_stack_pointer_8bit_0_countmux_1_node_20;
    aux_level6_stack_pointer_8bit_0_countmux_1_out2_2 = aux_level6_stack_pointer_8bit_0_countmux_1_node_21;
    aux_level6_stack_pointer_8bit_0_countmux_1_out3_3 = aux_level6_stack_pointer_8bit_0_countmux_1_node_22;
    aux_level6_stack_pointer_8bit_0_countmux_1_out4_4 = aux_level6_stack_pointer_8bit_0_countmux_1_node_23;
    aux_level6_stack_pointer_8bit_0_countmux_1_out5_5 = aux_level6_stack_pointer_8bit_0_countmux_1_node_24;
    aux_level6_stack_pointer_8bit_0_countmux_1_out6_6 = aux_level6_stack_pointer_8bit_0_countmux_1_node_25;
    aux_level6_stack_pointer_8bit_0_countmux_1_out7_7 = aux_level6_stack_pointer_8bit_0_countmux_1_node_26;
    // End IC: CountMux
    // IC: LoadMux
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_0 = aux_level6_stack_pointer_8bit_0_countmux_1_out0;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_1 = aux_level6_stack_pointer_8bit_0_countmux_1_out1_1;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_2 = aux_level6_stack_pointer_8bit_0_countmux_1_out2_2;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_3 = aux_level6_stack_pointer_8bit_0_countmux_1_out3_3;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_4 = aux_level6_stack_pointer_8bit_0_countmux_1_out4_4;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_5 = aux_level6_stack_pointer_8bit_0_countmux_1_out5_5;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_6 = aux_level6_stack_pointer_8bit_0_countmux_1_out6_6;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_7 = aux_level6_stack_pointer_8bit_0_countmux_1_out7_7;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_8 = aux_level6_stack_pointer_8bit_0_node_3;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_9 = aux_level6_stack_pointer_8bit_0_node_4;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_10 = aux_level6_stack_pointer_8bit_0_node_5;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_11 = aux_level6_stack_pointer_8bit_0_node_6;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_12 = aux_level6_stack_pointer_8bit_0_node_7;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_13 = aux_level6_stack_pointer_8bit_0_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_14 = aux_level6_stack_pointer_8bit_0_node_9;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_15 = aux_level6_stack_pointer_8bit_0_node_10;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_16 = aux_level6_stack_pointer_8bit_0_node_11;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_5 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_3;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_6 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_4;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_7 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_5;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_8 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_6;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_9 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_7;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_10 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_8;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_11 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_9;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_12 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_10;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_13 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_11;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_14 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_12;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_15 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_13;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_16 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_14;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_17 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_15;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_18 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_16;
    // IC: MuxLow
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_2;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_3;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_4;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_5;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_4 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_10;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_5 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_11;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_6 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_12;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_7 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_13;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_8 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_18;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_3;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_4;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_5 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_5;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_6 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_6;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_7 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_7;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_8 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_8;
    // IC: Mux0
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_0;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_4;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_and_5 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_mux_3 && aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_4;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_6 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_and_5;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_out = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_1;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_5;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_and_5 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_mux_3 && aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_4;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_6 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_and_5;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_out = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_2;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_6;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_and_5 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_mux_3 && aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_4;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_6 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_and_5;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_out = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_3;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_7;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_and_5 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_mux_3 && aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_4;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_6 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_and_5;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_out = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_node_6;
    // End IC: Mux3
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_9 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux0_13_out;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_10 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux1_14_out;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_11 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux2_15_out;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_12 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_mux3_16_out;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_out0 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_9;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_out1_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_10;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_out2_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_11;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_out3_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_node_12;
    // End IC: MuxLow
    // IC: MuxHigh
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_6;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_7;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_9;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_4 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_14;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_5 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_15;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_6 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_16;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_7 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_17;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_8 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_18;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_3;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_4;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_5 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_5;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_6 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_6;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_7 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_7;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_8 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_8;
    // IC: Mux0
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_0;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_4;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_and_5 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_mux_3 && aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_4;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_6 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_and_5;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_out = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_node_6;
    // End IC: Mux0
    // IC: Mux1
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_1;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_5;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_and_5 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_mux_3 && aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_4;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_6 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_and_5;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_out = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_node_6;
    // End IC: Mux1
    // IC: Mux2
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_2;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_6;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_and_5 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_mux_3 && aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_4;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_6 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_and_5;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_out = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_node_6;
    // End IC: Mux2
    // IC: Mux3
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_3;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_7;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_8;
    aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_4 = aux_ic_input_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_3;
    //Multiplexer
    if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_2) == 0) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_0;
    } else if ((aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_2) == 1) {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_mux_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_1;
    } else {
        aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_mux_3 = LOW;
    }
    //End of Multiplexer
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_and_5 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_mux_3 && aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_4;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_6 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_and_5;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_out = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_node_6;
    // End IC: Mux3
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_9 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux0_13_out;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_10 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux1_14_out;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_11 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux2_15_out;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_12 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_mux3_16_out;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_out0 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_9;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_out1_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_10;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_out2_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_11;
    aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_out3_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_node_12;
    // End IC: MuxHigh
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_19 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_out0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_20 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_out1_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_21 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_out2_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_22 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxlow_0_out3_3;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_23 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_out0;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_24 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_out1_1;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_25 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_out2_2;
    aux_level6_stack_pointer_8bit_0_loadmux_2_node_26 = aux_level6_stack_pointer_8bit_0_loadmux_2_muxhigh_1_out3_3;
    aux_level6_stack_pointer_8bit_0_loadmux_2_out0 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_19;
    aux_level6_stack_pointer_8bit_0_loadmux_2_out1_1 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_20;
    aux_level6_stack_pointer_8bit_0_loadmux_2_out2_2 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_21;
    aux_level6_stack_pointer_8bit_0_loadmux_2_out3_3 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_22;
    aux_level6_stack_pointer_8bit_0_loadmux_2_out4_4 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_23;
    aux_level6_stack_pointer_8bit_0_loadmux_2_out5_5 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_24;
    aux_level6_stack_pointer_8bit_0_loadmux_2_out6_6 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_25;
    aux_level6_stack_pointer_8bit_0_loadmux_2_out7_7 = aux_level6_stack_pointer_8bit_0_loadmux_2_node_26;
    // End IC: LoadMux
    aux_level6_stack_pointer_8bit_0_not_25 = !aux_level6_stack_pointer_8bit_0_node_14;
    aux_level6_stack_pointer_8bit_0_node_16 = aux_level6_stack_pointer_8bit_0_ff0_28_q;
    aux_level6_stack_pointer_8bit_0_node_17 = aux_level6_stack_pointer_8bit_0_ff1_29_q;
    aux_level6_stack_pointer_8bit_0_node_18 = aux_level6_stack_pointer_8bit_0_ff2_30_q;
    aux_level6_stack_pointer_8bit_0_node_19 = aux_level6_stack_pointer_8bit_0_ff3_31_q;
    aux_level6_stack_pointer_8bit_0_node_20 = aux_level6_stack_pointer_8bit_0_ff4_32_q;
    aux_level6_stack_pointer_8bit_0_node_21 = aux_level6_stack_pointer_8bit_0_ff5_33_q;
    aux_level6_stack_pointer_8bit_0_node_22 = aux_level6_stack_pointer_8bit_0_ff6_34_q;
    aux_level6_stack_pointer_8bit_0_node_23 = aux_level6_stack_pointer_8bit_0_ff7_35_q;
    // IC: FF0
    aux_ic_input_level6_stack_pointer_8bit_0_ff0_28_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_out0;
    aux_ic_input_level6_stack_pointer_8bit_0_ff0_28_1 = aux_level6_stack_pointer_8bit_0_node_15;
    aux_ic_input_level6_stack_pointer_8bit_0_ff0_28_2 = aux_level6_stack_pointer_8bit_0_not_25;
    aux_ic_input_level6_stack_pointer_8bit_0_ff0_28_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_ff0_28_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_ff0_28_0;
    aux_level6_stack_pointer_8bit_0_ff0_28_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_ff0_28_2;
    aux_level6_stack_pointer_8bit_0_ff0_28_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_ff0_28_1;
    aux_level6_stack_pointer_8bit_0_ff0_28_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_ff0_28_3;
    aux_level6_stack_pointer_8bit_0_ff0_28_not_4 = !aux_level6_stack_pointer_8bit_0_ff0_28_node_1;
    aux_level6_stack_pointer_8bit_0_ff0_28_not_5 = !aux_level6_stack_pointer_8bit_0_ff0_28_node_2;
    aux_level6_stack_pointer_8bit_0_ff0_28_and_12 = aux_level6_stack_pointer_8bit_0_ff0_28_node_0 && aux_level6_stack_pointer_8bit_0_ff0_28_not_4;
    aux_level6_stack_pointer_8bit_0_ff0_28_or_10 = aux_level6_stack_pointer_8bit_0_ff0_28_and_12 || aux_level6_stack_pointer_8bit_0_ff0_28_not_5;
    aux_level6_stack_pointer_8bit_0_ff0_28_nor_15 = !(aux_level6_stack_pointer_8bit_0_ff0_28_or_10 || aux_level6_stack_pointer_8bit_0_ff0_28_nor_14);
    aux_level6_stack_pointer_8bit_0_ff0_28_not_6 = !aux_level6_stack_pointer_8bit_0_ff0_28_node_3;
    aux_level6_stack_pointer_8bit_0_ff0_28_not_11 = !aux_level6_stack_pointer_8bit_0_ff0_28_node_0;
    aux_level6_stack_pointer_8bit_0_ff0_28_and_17 = aux_level6_stack_pointer_8bit_0_ff0_28_nor_15 && aux_level6_stack_pointer_8bit_0_ff0_28_node_1;
    aux_level6_stack_pointer_8bit_0_ff0_28_or_7 = aux_level6_stack_pointer_8bit_0_ff0_28_and_17 || aux_level6_stack_pointer_8bit_0_ff0_28_not_6;
    aux_level6_stack_pointer_8bit_0_ff0_28_and_13 = aux_level6_stack_pointer_8bit_0_ff0_28_not_11 && aux_level6_stack_pointer_8bit_0_ff0_28_not_4;
    aux_level6_stack_pointer_8bit_0_ff0_28_and_16 = aux_level6_stack_pointer_8bit_0_ff0_28_nor_14 && aux_level6_stack_pointer_8bit_0_ff0_28_node_1;
    aux_level6_stack_pointer_8bit_0_ff0_28_or_8 = aux_level6_stack_pointer_8bit_0_ff0_28_and_16 || aux_level6_stack_pointer_8bit_0_ff0_28_not_5;
    aux_level6_stack_pointer_8bit_0_ff0_28_or_9 = aux_level6_stack_pointer_8bit_0_ff0_28_and_13 || aux_level6_stack_pointer_8bit_0_ff0_28_not_6;
    aux_level6_stack_pointer_8bit_0_ff0_28_nor_18 = !(aux_level6_stack_pointer_8bit_0_ff0_28_or_7 || aux_level6_stack_pointer_8bit_0_ff0_28_nor_19);
    aux_level6_stack_pointer_8bit_0_ff0_28_nor_14 = !(aux_level6_stack_pointer_8bit_0_ff0_28_or_9 || aux_level6_stack_pointer_8bit_0_ff0_28_nor_15);
    aux_level6_stack_pointer_8bit_0_ff0_28_nor_19 = !(aux_level6_stack_pointer_8bit_0_ff0_28_or_8 || aux_level6_stack_pointer_8bit_0_ff0_28_nor_18);
    aux_level6_stack_pointer_8bit_0_ff0_28_node_20 = aux_level6_stack_pointer_8bit_0_ff0_28_nor_18;
    aux_level6_stack_pointer_8bit_0_ff0_28_node_21 = aux_level6_stack_pointer_8bit_0_ff0_28_nor_19;
    aux_level6_stack_pointer_8bit_0_ff0_28_q = aux_level6_stack_pointer_8bit_0_ff0_28_node_20;
    aux_level6_stack_pointer_8bit_0_ff0_28_q_bar_1 = aux_level6_stack_pointer_8bit_0_ff0_28_node_21;
    // End IC: FF0
    // IC: FF1
    aux_ic_input_level6_stack_pointer_8bit_0_ff1_29_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_out1_1;
    aux_ic_input_level6_stack_pointer_8bit_0_ff1_29_1 = aux_level6_stack_pointer_8bit_0_node_15;
    aux_ic_input_level6_stack_pointer_8bit_0_ff1_29_2 = aux_level6_stack_pointer_8bit_0_not_25;
    aux_ic_input_level6_stack_pointer_8bit_0_ff1_29_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_ff1_29_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_ff1_29_0;
    aux_level6_stack_pointer_8bit_0_ff1_29_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_ff1_29_2;
    aux_level6_stack_pointer_8bit_0_ff1_29_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_ff1_29_1;
    aux_level6_stack_pointer_8bit_0_ff1_29_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_ff1_29_3;
    aux_level6_stack_pointer_8bit_0_ff1_29_not_4 = !aux_level6_stack_pointer_8bit_0_ff1_29_node_1;
    aux_level6_stack_pointer_8bit_0_ff1_29_not_5 = !aux_level6_stack_pointer_8bit_0_ff1_29_node_2;
    aux_level6_stack_pointer_8bit_0_ff1_29_and_12 = aux_level6_stack_pointer_8bit_0_ff1_29_node_0 && aux_level6_stack_pointer_8bit_0_ff1_29_not_4;
    aux_level6_stack_pointer_8bit_0_ff1_29_or_10 = aux_level6_stack_pointer_8bit_0_ff1_29_and_12 || aux_level6_stack_pointer_8bit_0_ff1_29_not_5;
    aux_level6_stack_pointer_8bit_0_ff1_29_nor_15 = !(aux_level6_stack_pointer_8bit_0_ff1_29_or_10 || aux_level6_stack_pointer_8bit_0_ff1_29_nor_14);
    aux_level6_stack_pointer_8bit_0_ff1_29_not_6 = !aux_level6_stack_pointer_8bit_0_ff1_29_node_3;
    aux_level6_stack_pointer_8bit_0_ff1_29_not_11 = !aux_level6_stack_pointer_8bit_0_ff1_29_node_0;
    aux_level6_stack_pointer_8bit_0_ff1_29_and_17 = aux_level6_stack_pointer_8bit_0_ff1_29_nor_15 && aux_level6_stack_pointer_8bit_0_ff1_29_node_1;
    aux_level6_stack_pointer_8bit_0_ff1_29_or_7 = aux_level6_stack_pointer_8bit_0_ff1_29_and_17 || aux_level6_stack_pointer_8bit_0_ff1_29_not_6;
    aux_level6_stack_pointer_8bit_0_ff1_29_and_13 = aux_level6_stack_pointer_8bit_0_ff1_29_not_11 && aux_level6_stack_pointer_8bit_0_ff1_29_not_4;
    aux_level6_stack_pointer_8bit_0_ff1_29_and_16 = aux_level6_stack_pointer_8bit_0_ff1_29_nor_14 && aux_level6_stack_pointer_8bit_0_ff1_29_node_1;
    aux_level6_stack_pointer_8bit_0_ff1_29_or_8 = aux_level6_stack_pointer_8bit_0_ff1_29_and_16 || aux_level6_stack_pointer_8bit_0_ff1_29_not_5;
    aux_level6_stack_pointer_8bit_0_ff1_29_or_9 = aux_level6_stack_pointer_8bit_0_ff1_29_and_13 || aux_level6_stack_pointer_8bit_0_ff1_29_not_6;
    aux_level6_stack_pointer_8bit_0_ff1_29_nor_18 = !(aux_level6_stack_pointer_8bit_0_ff1_29_or_7 || aux_level6_stack_pointer_8bit_0_ff1_29_nor_19);
    aux_level6_stack_pointer_8bit_0_ff1_29_nor_14 = !(aux_level6_stack_pointer_8bit_0_ff1_29_or_9 || aux_level6_stack_pointer_8bit_0_ff1_29_nor_15);
    aux_level6_stack_pointer_8bit_0_ff1_29_nor_19 = !(aux_level6_stack_pointer_8bit_0_ff1_29_or_8 || aux_level6_stack_pointer_8bit_0_ff1_29_nor_18);
    aux_level6_stack_pointer_8bit_0_ff1_29_node_20 = aux_level6_stack_pointer_8bit_0_ff1_29_nor_18;
    aux_level6_stack_pointer_8bit_0_ff1_29_node_21 = aux_level6_stack_pointer_8bit_0_ff1_29_nor_19;
    aux_level6_stack_pointer_8bit_0_ff1_29_q = aux_level6_stack_pointer_8bit_0_ff1_29_node_20;
    aux_level6_stack_pointer_8bit_0_ff1_29_q_bar_1 = aux_level6_stack_pointer_8bit_0_ff1_29_node_21;
    // End IC: FF1
    // IC: FF2
    aux_ic_input_level6_stack_pointer_8bit_0_ff2_30_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_out2_2;
    aux_ic_input_level6_stack_pointer_8bit_0_ff2_30_1 = aux_level6_stack_pointer_8bit_0_node_15;
    aux_ic_input_level6_stack_pointer_8bit_0_ff2_30_2 = aux_level6_stack_pointer_8bit_0_not_25;
    aux_ic_input_level6_stack_pointer_8bit_0_ff2_30_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_ff2_30_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_ff2_30_0;
    aux_level6_stack_pointer_8bit_0_ff2_30_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_ff2_30_2;
    aux_level6_stack_pointer_8bit_0_ff2_30_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_ff2_30_1;
    aux_level6_stack_pointer_8bit_0_ff2_30_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_ff2_30_3;
    aux_level6_stack_pointer_8bit_0_ff2_30_not_4 = !aux_level6_stack_pointer_8bit_0_ff2_30_node_1;
    aux_level6_stack_pointer_8bit_0_ff2_30_not_5 = !aux_level6_stack_pointer_8bit_0_ff2_30_node_2;
    aux_level6_stack_pointer_8bit_0_ff2_30_and_12 = aux_level6_stack_pointer_8bit_0_ff2_30_node_0 && aux_level6_stack_pointer_8bit_0_ff2_30_not_4;
    aux_level6_stack_pointer_8bit_0_ff2_30_or_10 = aux_level6_stack_pointer_8bit_0_ff2_30_and_12 || aux_level6_stack_pointer_8bit_0_ff2_30_not_5;
    aux_level6_stack_pointer_8bit_0_ff2_30_nor_15 = !(aux_level6_stack_pointer_8bit_0_ff2_30_or_10 || aux_level6_stack_pointer_8bit_0_ff2_30_nor_14);
    aux_level6_stack_pointer_8bit_0_ff2_30_not_6 = !aux_level6_stack_pointer_8bit_0_ff2_30_node_3;
    aux_level6_stack_pointer_8bit_0_ff2_30_not_11 = !aux_level6_stack_pointer_8bit_0_ff2_30_node_0;
    aux_level6_stack_pointer_8bit_0_ff2_30_and_17 = aux_level6_stack_pointer_8bit_0_ff2_30_nor_15 && aux_level6_stack_pointer_8bit_0_ff2_30_node_1;
    aux_level6_stack_pointer_8bit_0_ff2_30_or_7 = aux_level6_stack_pointer_8bit_0_ff2_30_and_17 || aux_level6_stack_pointer_8bit_0_ff2_30_not_6;
    aux_level6_stack_pointer_8bit_0_ff2_30_and_13 = aux_level6_stack_pointer_8bit_0_ff2_30_not_11 && aux_level6_stack_pointer_8bit_0_ff2_30_not_4;
    aux_level6_stack_pointer_8bit_0_ff2_30_and_16 = aux_level6_stack_pointer_8bit_0_ff2_30_nor_14 && aux_level6_stack_pointer_8bit_0_ff2_30_node_1;
    aux_level6_stack_pointer_8bit_0_ff2_30_or_8 = aux_level6_stack_pointer_8bit_0_ff2_30_and_16 || aux_level6_stack_pointer_8bit_0_ff2_30_not_5;
    aux_level6_stack_pointer_8bit_0_ff2_30_or_9 = aux_level6_stack_pointer_8bit_0_ff2_30_and_13 || aux_level6_stack_pointer_8bit_0_ff2_30_not_6;
    aux_level6_stack_pointer_8bit_0_ff2_30_nor_18 = !(aux_level6_stack_pointer_8bit_0_ff2_30_or_7 || aux_level6_stack_pointer_8bit_0_ff2_30_nor_19);
    aux_level6_stack_pointer_8bit_0_ff2_30_nor_14 = !(aux_level6_stack_pointer_8bit_0_ff2_30_or_9 || aux_level6_stack_pointer_8bit_0_ff2_30_nor_15);
    aux_level6_stack_pointer_8bit_0_ff2_30_nor_19 = !(aux_level6_stack_pointer_8bit_0_ff2_30_or_8 || aux_level6_stack_pointer_8bit_0_ff2_30_nor_18);
    aux_level6_stack_pointer_8bit_0_ff2_30_node_20 = aux_level6_stack_pointer_8bit_0_ff2_30_nor_18;
    aux_level6_stack_pointer_8bit_0_ff2_30_node_21 = aux_level6_stack_pointer_8bit_0_ff2_30_nor_19;
    aux_level6_stack_pointer_8bit_0_ff2_30_q = aux_level6_stack_pointer_8bit_0_ff2_30_node_20;
    aux_level6_stack_pointer_8bit_0_ff2_30_q_bar_1 = aux_level6_stack_pointer_8bit_0_ff2_30_node_21;
    // End IC: FF2
    // IC: FF3
    aux_ic_input_level6_stack_pointer_8bit_0_ff3_31_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_out3_3;
    aux_ic_input_level6_stack_pointer_8bit_0_ff3_31_1 = aux_level6_stack_pointer_8bit_0_node_15;
    aux_ic_input_level6_stack_pointer_8bit_0_ff3_31_2 = aux_level6_stack_pointer_8bit_0_not_25;
    aux_ic_input_level6_stack_pointer_8bit_0_ff3_31_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_ff3_31_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_ff3_31_0;
    aux_level6_stack_pointer_8bit_0_ff3_31_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_ff3_31_2;
    aux_level6_stack_pointer_8bit_0_ff3_31_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_ff3_31_1;
    aux_level6_stack_pointer_8bit_0_ff3_31_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_ff3_31_3;
    aux_level6_stack_pointer_8bit_0_ff3_31_not_4 = !aux_level6_stack_pointer_8bit_0_ff3_31_node_1;
    aux_level6_stack_pointer_8bit_0_ff3_31_not_5 = !aux_level6_stack_pointer_8bit_0_ff3_31_node_2;
    aux_level6_stack_pointer_8bit_0_ff3_31_and_12 = aux_level6_stack_pointer_8bit_0_ff3_31_node_0 && aux_level6_stack_pointer_8bit_0_ff3_31_not_4;
    aux_level6_stack_pointer_8bit_0_ff3_31_or_10 = aux_level6_stack_pointer_8bit_0_ff3_31_and_12 || aux_level6_stack_pointer_8bit_0_ff3_31_not_5;
    aux_level6_stack_pointer_8bit_0_ff3_31_nor_15 = !(aux_level6_stack_pointer_8bit_0_ff3_31_or_10 || aux_level6_stack_pointer_8bit_0_ff3_31_nor_14);
    aux_level6_stack_pointer_8bit_0_ff3_31_not_6 = !aux_level6_stack_pointer_8bit_0_ff3_31_node_3;
    aux_level6_stack_pointer_8bit_0_ff3_31_not_11 = !aux_level6_stack_pointer_8bit_0_ff3_31_node_0;
    aux_level6_stack_pointer_8bit_0_ff3_31_and_17 = aux_level6_stack_pointer_8bit_0_ff3_31_nor_15 && aux_level6_stack_pointer_8bit_0_ff3_31_node_1;
    aux_level6_stack_pointer_8bit_0_ff3_31_or_7 = aux_level6_stack_pointer_8bit_0_ff3_31_and_17 || aux_level6_stack_pointer_8bit_0_ff3_31_not_6;
    aux_level6_stack_pointer_8bit_0_ff3_31_and_13 = aux_level6_stack_pointer_8bit_0_ff3_31_not_11 && aux_level6_stack_pointer_8bit_0_ff3_31_not_4;
    aux_level6_stack_pointer_8bit_0_ff3_31_and_16 = aux_level6_stack_pointer_8bit_0_ff3_31_nor_14 && aux_level6_stack_pointer_8bit_0_ff3_31_node_1;
    aux_level6_stack_pointer_8bit_0_ff3_31_or_8 = aux_level6_stack_pointer_8bit_0_ff3_31_and_16 || aux_level6_stack_pointer_8bit_0_ff3_31_not_5;
    aux_level6_stack_pointer_8bit_0_ff3_31_or_9 = aux_level6_stack_pointer_8bit_0_ff3_31_and_13 || aux_level6_stack_pointer_8bit_0_ff3_31_not_6;
    aux_level6_stack_pointer_8bit_0_ff3_31_nor_18 = !(aux_level6_stack_pointer_8bit_0_ff3_31_or_7 || aux_level6_stack_pointer_8bit_0_ff3_31_nor_19);
    aux_level6_stack_pointer_8bit_0_ff3_31_nor_14 = !(aux_level6_stack_pointer_8bit_0_ff3_31_or_9 || aux_level6_stack_pointer_8bit_0_ff3_31_nor_15);
    aux_level6_stack_pointer_8bit_0_ff3_31_nor_19 = !(aux_level6_stack_pointer_8bit_0_ff3_31_or_8 || aux_level6_stack_pointer_8bit_0_ff3_31_nor_18);
    aux_level6_stack_pointer_8bit_0_ff3_31_node_20 = aux_level6_stack_pointer_8bit_0_ff3_31_nor_18;
    aux_level6_stack_pointer_8bit_0_ff3_31_node_21 = aux_level6_stack_pointer_8bit_0_ff3_31_nor_19;
    aux_level6_stack_pointer_8bit_0_ff3_31_q = aux_level6_stack_pointer_8bit_0_ff3_31_node_20;
    aux_level6_stack_pointer_8bit_0_ff3_31_q_bar_1 = aux_level6_stack_pointer_8bit_0_ff3_31_node_21;
    // End IC: FF3
    // IC: FF4
    aux_ic_input_level6_stack_pointer_8bit_0_ff4_32_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_out4_4;
    aux_ic_input_level6_stack_pointer_8bit_0_ff4_32_1 = aux_level6_stack_pointer_8bit_0_node_15;
    aux_ic_input_level6_stack_pointer_8bit_0_ff4_32_2 = aux_level6_stack_pointer_8bit_0_not_25;
    aux_ic_input_level6_stack_pointer_8bit_0_ff4_32_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_ff4_32_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_ff4_32_0;
    aux_level6_stack_pointer_8bit_0_ff4_32_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_ff4_32_2;
    aux_level6_stack_pointer_8bit_0_ff4_32_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_ff4_32_1;
    aux_level6_stack_pointer_8bit_0_ff4_32_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_ff4_32_3;
    aux_level6_stack_pointer_8bit_0_ff4_32_not_4 = !aux_level6_stack_pointer_8bit_0_ff4_32_node_1;
    aux_level6_stack_pointer_8bit_0_ff4_32_not_5 = !aux_level6_stack_pointer_8bit_0_ff4_32_node_2;
    aux_level6_stack_pointer_8bit_0_ff4_32_and_12 = aux_level6_stack_pointer_8bit_0_ff4_32_node_0 && aux_level6_stack_pointer_8bit_0_ff4_32_not_4;
    aux_level6_stack_pointer_8bit_0_ff4_32_or_10 = aux_level6_stack_pointer_8bit_0_ff4_32_and_12 || aux_level6_stack_pointer_8bit_0_ff4_32_not_5;
    aux_level6_stack_pointer_8bit_0_ff4_32_nor_15 = !(aux_level6_stack_pointer_8bit_0_ff4_32_or_10 || aux_level6_stack_pointer_8bit_0_ff4_32_nor_14);
    aux_level6_stack_pointer_8bit_0_ff4_32_not_6 = !aux_level6_stack_pointer_8bit_0_ff4_32_node_3;
    aux_level6_stack_pointer_8bit_0_ff4_32_not_11 = !aux_level6_stack_pointer_8bit_0_ff4_32_node_0;
    aux_level6_stack_pointer_8bit_0_ff4_32_and_17 = aux_level6_stack_pointer_8bit_0_ff4_32_nor_15 && aux_level6_stack_pointer_8bit_0_ff4_32_node_1;
    aux_level6_stack_pointer_8bit_0_ff4_32_or_7 = aux_level6_stack_pointer_8bit_0_ff4_32_and_17 || aux_level6_stack_pointer_8bit_0_ff4_32_not_6;
    aux_level6_stack_pointer_8bit_0_ff4_32_and_13 = aux_level6_stack_pointer_8bit_0_ff4_32_not_11 && aux_level6_stack_pointer_8bit_0_ff4_32_not_4;
    aux_level6_stack_pointer_8bit_0_ff4_32_and_16 = aux_level6_stack_pointer_8bit_0_ff4_32_nor_14 && aux_level6_stack_pointer_8bit_0_ff4_32_node_1;
    aux_level6_stack_pointer_8bit_0_ff4_32_or_8 = aux_level6_stack_pointer_8bit_0_ff4_32_and_16 || aux_level6_stack_pointer_8bit_0_ff4_32_not_5;
    aux_level6_stack_pointer_8bit_0_ff4_32_or_9 = aux_level6_stack_pointer_8bit_0_ff4_32_and_13 || aux_level6_stack_pointer_8bit_0_ff4_32_not_6;
    aux_level6_stack_pointer_8bit_0_ff4_32_nor_18 = !(aux_level6_stack_pointer_8bit_0_ff4_32_or_7 || aux_level6_stack_pointer_8bit_0_ff4_32_nor_19);
    aux_level6_stack_pointer_8bit_0_ff4_32_nor_14 = !(aux_level6_stack_pointer_8bit_0_ff4_32_or_9 || aux_level6_stack_pointer_8bit_0_ff4_32_nor_15);
    aux_level6_stack_pointer_8bit_0_ff4_32_nor_19 = !(aux_level6_stack_pointer_8bit_0_ff4_32_or_8 || aux_level6_stack_pointer_8bit_0_ff4_32_nor_18);
    aux_level6_stack_pointer_8bit_0_ff4_32_node_20 = aux_level6_stack_pointer_8bit_0_ff4_32_nor_18;
    aux_level6_stack_pointer_8bit_0_ff4_32_node_21 = aux_level6_stack_pointer_8bit_0_ff4_32_nor_19;
    aux_level6_stack_pointer_8bit_0_ff4_32_q = aux_level6_stack_pointer_8bit_0_ff4_32_node_20;
    aux_level6_stack_pointer_8bit_0_ff4_32_q_bar_1 = aux_level6_stack_pointer_8bit_0_ff4_32_node_21;
    // End IC: FF4
    // IC: FF5
    aux_ic_input_level6_stack_pointer_8bit_0_ff5_33_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_out5_5;
    aux_ic_input_level6_stack_pointer_8bit_0_ff5_33_1 = aux_level6_stack_pointer_8bit_0_node_15;
    aux_ic_input_level6_stack_pointer_8bit_0_ff5_33_2 = aux_level6_stack_pointer_8bit_0_not_25;
    aux_ic_input_level6_stack_pointer_8bit_0_ff5_33_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_ff5_33_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_ff5_33_0;
    aux_level6_stack_pointer_8bit_0_ff5_33_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_ff5_33_2;
    aux_level6_stack_pointer_8bit_0_ff5_33_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_ff5_33_1;
    aux_level6_stack_pointer_8bit_0_ff5_33_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_ff5_33_3;
    aux_level6_stack_pointer_8bit_0_ff5_33_not_4 = !aux_level6_stack_pointer_8bit_0_ff5_33_node_1;
    aux_level6_stack_pointer_8bit_0_ff5_33_not_5 = !aux_level6_stack_pointer_8bit_0_ff5_33_node_2;
    aux_level6_stack_pointer_8bit_0_ff5_33_and_12 = aux_level6_stack_pointer_8bit_0_ff5_33_node_0 && aux_level6_stack_pointer_8bit_0_ff5_33_not_4;
    aux_level6_stack_pointer_8bit_0_ff5_33_or_10 = aux_level6_stack_pointer_8bit_0_ff5_33_and_12 || aux_level6_stack_pointer_8bit_0_ff5_33_not_5;
    aux_level6_stack_pointer_8bit_0_ff5_33_nor_15 = !(aux_level6_stack_pointer_8bit_0_ff5_33_or_10 || aux_level6_stack_pointer_8bit_0_ff5_33_nor_14);
    aux_level6_stack_pointer_8bit_0_ff5_33_not_6 = !aux_level6_stack_pointer_8bit_0_ff5_33_node_3;
    aux_level6_stack_pointer_8bit_0_ff5_33_not_11 = !aux_level6_stack_pointer_8bit_0_ff5_33_node_0;
    aux_level6_stack_pointer_8bit_0_ff5_33_and_17 = aux_level6_stack_pointer_8bit_0_ff5_33_nor_15 && aux_level6_stack_pointer_8bit_0_ff5_33_node_1;
    aux_level6_stack_pointer_8bit_0_ff5_33_or_7 = aux_level6_stack_pointer_8bit_0_ff5_33_and_17 || aux_level6_stack_pointer_8bit_0_ff5_33_not_6;
    aux_level6_stack_pointer_8bit_0_ff5_33_and_13 = aux_level6_stack_pointer_8bit_0_ff5_33_not_11 && aux_level6_stack_pointer_8bit_0_ff5_33_not_4;
    aux_level6_stack_pointer_8bit_0_ff5_33_and_16 = aux_level6_stack_pointer_8bit_0_ff5_33_nor_14 && aux_level6_stack_pointer_8bit_0_ff5_33_node_1;
    aux_level6_stack_pointer_8bit_0_ff5_33_or_8 = aux_level6_stack_pointer_8bit_0_ff5_33_and_16 || aux_level6_stack_pointer_8bit_0_ff5_33_not_5;
    aux_level6_stack_pointer_8bit_0_ff5_33_or_9 = aux_level6_stack_pointer_8bit_0_ff5_33_and_13 || aux_level6_stack_pointer_8bit_0_ff5_33_not_6;
    aux_level6_stack_pointer_8bit_0_ff5_33_nor_18 = !(aux_level6_stack_pointer_8bit_0_ff5_33_or_7 || aux_level6_stack_pointer_8bit_0_ff5_33_nor_19);
    aux_level6_stack_pointer_8bit_0_ff5_33_nor_14 = !(aux_level6_stack_pointer_8bit_0_ff5_33_or_9 || aux_level6_stack_pointer_8bit_0_ff5_33_nor_15);
    aux_level6_stack_pointer_8bit_0_ff5_33_nor_19 = !(aux_level6_stack_pointer_8bit_0_ff5_33_or_8 || aux_level6_stack_pointer_8bit_0_ff5_33_nor_18);
    aux_level6_stack_pointer_8bit_0_ff5_33_node_20 = aux_level6_stack_pointer_8bit_0_ff5_33_nor_18;
    aux_level6_stack_pointer_8bit_0_ff5_33_node_21 = aux_level6_stack_pointer_8bit_0_ff5_33_nor_19;
    aux_level6_stack_pointer_8bit_0_ff5_33_q = aux_level6_stack_pointer_8bit_0_ff5_33_node_20;
    aux_level6_stack_pointer_8bit_0_ff5_33_q_bar_1 = aux_level6_stack_pointer_8bit_0_ff5_33_node_21;
    // End IC: FF5
    // IC: FF6
    aux_ic_input_level6_stack_pointer_8bit_0_ff6_34_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_out6_6;
    aux_ic_input_level6_stack_pointer_8bit_0_ff6_34_1 = aux_level6_stack_pointer_8bit_0_node_15;
    aux_ic_input_level6_stack_pointer_8bit_0_ff6_34_2 = aux_level6_stack_pointer_8bit_0_not_25;
    aux_ic_input_level6_stack_pointer_8bit_0_ff6_34_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_ff6_34_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_ff6_34_0;
    aux_level6_stack_pointer_8bit_0_ff6_34_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_ff6_34_2;
    aux_level6_stack_pointer_8bit_0_ff6_34_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_ff6_34_1;
    aux_level6_stack_pointer_8bit_0_ff6_34_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_ff6_34_3;
    aux_level6_stack_pointer_8bit_0_ff6_34_not_4 = !aux_level6_stack_pointer_8bit_0_ff6_34_node_1;
    aux_level6_stack_pointer_8bit_0_ff6_34_not_5 = !aux_level6_stack_pointer_8bit_0_ff6_34_node_2;
    aux_level6_stack_pointer_8bit_0_ff6_34_and_12 = aux_level6_stack_pointer_8bit_0_ff6_34_node_0 && aux_level6_stack_pointer_8bit_0_ff6_34_not_4;
    aux_level6_stack_pointer_8bit_0_ff6_34_or_10 = aux_level6_stack_pointer_8bit_0_ff6_34_and_12 || aux_level6_stack_pointer_8bit_0_ff6_34_not_5;
    aux_level6_stack_pointer_8bit_0_ff6_34_nor_15 = !(aux_level6_stack_pointer_8bit_0_ff6_34_or_10 || aux_level6_stack_pointer_8bit_0_ff6_34_nor_14);
    aux_level6_stack_pointer_8bit_0_ff6_34_not_6 = !aux_level6_stack_pointer_8bit_0_ff6_34_node_3;
    aux_level6_stack_pointer_8bit_0_ff6_34_not_11 = !aux_level6_stack_pointer_8bit_0_ff6_34_node_0;
    aux_level6_stack_pointer_8bit_0_ff6_34_and_17 = aux_level6_stack_pointer_8bit_0_ff6_34_nor_15 && aux_level6_stack_pointer_8bit_0_ff6_34_node_1;
    aux_level6_stack_pointer_8bit_0_ff6_34_or_7 = aux_level6_stack_pointer_8bit_0_ff6_34_and_17 || aux_level6_stack_pointer_8bit_0_ff6_34_not_6;
    aux_level6_stack_pointer_8bit_0_ff6_34_and_13 = aux_level6_stack_pointer_8bit_0_ff6_34_not_11 && aux_level6_stack_pointer_8bit_0_ff6_34_not_4;
    aux_level6_stack_pointer_8bit_0_ff6_34_and_16 = aux_level6_stack_pointer_8bit_0_ff6_34_nor_14 && aux_level6_stack_pointer_8bit_0_ff6_34_node_1;
    aux_level6_stack_pointer_8bit_0_ff6_34_or_8 = aux_level6_stack_pointer_8bit_0_ff6_34_and_16 || aux_level6_stack_pointer_8bit_0_ff6_34_not_5;
    aux_level6_stack_pointer_8bit_0_ff6_34_or_9 = aux_level6_stack_pointer_8bit_0_ff6_34_and_13 || aux_level6_stack_pointer_8bit_0_ff6_34_not_6;
    aux_level6_stack_pointer_8bit_0_ff6_34_nor_18 = !(aux_level6_stack_pointer_8bit_0_ff6_34_or_7 || aux_level6_stack_pointer_8bit_0_ff6_34_nor_19);
    aux_level6_stack_pointer_8bit_0_ff6_34_nor_14 = !(aux_level6_stack_pointer_8bit_0_ff6_34_or_9 || aux_level6_stack_pointer_8bit_0_ff6_34_nor_15);
    aux_level6_stack_pointer_8bit_0_ff6_34_nor_19 = !(aux_level6_stack_pointer_8bit_0_ff6_34_or_8 || aux_level6_stack_pointer_8bit_0_ff6_34_nor_18);
    aux_level6_stack_pointer_8bit_0_ff6_34_node_20 = aux_level6_stack_pointer_8bit_0_ff6_34_nor_18;
    aux_level6_stack_pointer_8bit_0_ff6_34_node_21 = aux_level6_stack_pointer_8bit_0_ff6_34_nor_19;
    aux_level6_stack_pointer_8bit_0_ff6_34_q = aux_level6_stack_pointer_8bit_0_ff6_34_node_20;
    aux_level6_stack_pointer_8bit_0_ff6_34_q_bar_1 = aux_level6_stack_pointer_8bit_0_ff6_34_node_21;
    // End IC: FF6
    // IC: FF7
    aux_ic_input_level6_stack_pointer_8bit_0_ff7_35_0 = aux_level6_stack_pointer_8bit_0_loadmux_2_out7_7;
    aux_ic_input_level6_stack_pointer_8bit_0_ff7_35_1 = aux_level6_stack_pointer_8bit_0_node_15;
    aux_ic_input_level6_stack_pointer_8bit_0_ff7_35_2 = aux_level6_stack_pointer_8bit_0_not_25;
    aux_ic_input_level6_stack_pointer_8bit_0_ff7_35_3 = HIGH;
    aux_level6_stack_pointer_8bit_0_ff7_35_node_0 = aux_ic_input_level6_stack_pointer_8bit_0_ff7_35_0;
    aux_level6_stack_pointer_8bit_0_ff7_35_node_2 = aux_ic_input_level6_stack_pointer_8bit_0_ff7_35_2;
    aux_level6_stack_pointer_8bit_0_ff7_35_node_1 = aux_ic_input_level6_stack_pointer_8bit_0_ff7_35_1;
    aux_level6_stack_pointer_8bit_0_ff7_35_node_3 = aux_ic_input_level6_stack_pointer_8bit_0_ff7_35_3;
    aux_level6_stack_pointer_8bit_0_ff7_35_not_4 = !aux_level6_stack_pointer_8bit_0_ff7_35_node_1;
    aux_level6_stack_pointer_8bit_0_ff7_35_not_5 = !aux_level6_stack_pointer_8bit_0_ff7_35_node_2;
    aux_level6_stack_pointer_8bit_0_ff7_35_and_12 = aux_level6_stack_pointer_8bit_0_ff7_35_node_0 && aux_level6_stack_pointer_8bit_0_ff7_35_not_4;
    aux_level6_stack_pointer_8bit_0_ff7_35_or_10 = aux_level6_stack_pointer_8bit_0_ff7_35_and_12 || aux_level6_stack_pointer_8bit_0_ff7_35_not_5;
    aux_level6_stack_pointer_8bit_0_ff7_35_nor_15 = !(aux_level6_stack_pointer_8bit_0_ff7_35_or_10 || aux_level6_stack_pointer_8bit_0_ff7_35_nor_14);
    aux_level6_stack_pointer_8bit_0_ff7_35_not_6 = !aux_level6_stack_pointer_8bit_0_ff7_35_node_3;
    aux_level6_stack_pointer_8bit_0_ff7_35_not_11 = !aux_level6_stack_pointer_8bit_0_ff7_35_node_0;
    aux_level6_stack_pointer_8bit_0_ff7_35_and_17 = aux_level6_stack_pointer_8bit_0_ff7_35_nor_15 && aux_level6_stack_pointer_8bit_0_ff7_35_node_1;
    aux_level6_stack_pointer_8bit_0_ff7_35_or_7 = aux_level6_stack_pointer_8bit_0_ff7_35_and_17 || aux_level6_stack_pointer_8bit_0_ff7_35_not_6;
    aux_level6_stack_pointer_8bit_0_ff7_35_and_13 = aux_level6_stack_pointer_8bit_0_ff7_35_not_11 && aux_level6_stack_pointer_8bit_0_ff7_35_not_4;
    aux_level6_stack_pointer_8bit_0_ff7_35_and_16 = aux_level6_stack_pointer_8bit_0_ff7_35_nor_14 && aux_level6_stack_pointer_8bit_0_ff7_35_node_1;
    aux_level6_stack_pointer_8bit_0_ff7_35_or_8 = aux_level6_stack_pointer_8bit_0_ff7_35_and_16 || aux_level6_stack_pointer_8bit_0_ff7_35_not_5;
    aux_level6_stack_pointer_8bit_0_ff7_35_or_9 = aux_level6_stack_pointer_8bit_0_ff7_35_and_13 || aux_level6_stack_pointer_8bit_0_ff7_35_not_6;
    aux_level6_stack_pointer_8bit_0_ff7_35_nor_18 = !(aux_level6_stack_pointer_8bit_0_ff7_35_or_7 || aux_level6_stack_pointer_8bit_0_ff7_35_nor_19);
    aux_level6_stack_pointer_8bit_0_ff7_35_nor_14 = !(aux_level6_stack_pointer_8bit_0_ff7_35_or_9 || aux_level6_stack_pointer_8bit_0_ff7_35_nor_15);
    aux_level6_stack_pointer_8bit_0_ff7_35_nor_19 = !(aux_level6_stack_pointer_8bit_0_ff7_35_or_8 || aux_level6_stack_pointer_8bit_0_ff7_35_nor_18);
    aux_level6_stack_pointer_8bit_0_ff7_35_node_20 = aux_level6_stack_pointer_8bit_0_ff7_35_nor_18;
    aux_level6_stack_pointer_8bit_0_ff7_35_node_21 = aux_level6_stack_pointer_8bit_0_ff7_35_nor_19;
    aux_level6_stack_pointer_8bit_0_ff7_35_q = aux_level6_stack_pointer_8bit_0_ff7_35_node_20;
    aux_level6_stack_pointer_8bit_0_ff7_35_q_bar_1 = aux_level6_stack_pointer_8bit_0_ff7_35_node_21;
    // End IC: FF7
    aux_level6_stack_pointer_8bit_0_sp0 = aux_level6_stack_pointer_8bit_0_node_16;
    aux_level6_stack_pointer_8bit_0_sp1_1 = aux_level6_stack_pointer_8bit_0_node_17;
    aux_level6_stack_pointer_8bit_0_sp2_2 = aux_level6_stack_pointer_8bit_0_node_18;
    aux_level6_stack_pointer_8bit_0_sp3_3 = aux_level6_stack_pointer_8bit_0_node_19;
    aux_level6_stack_pointer_8bit_0_sp4_4 = aux_level6_stack_pointer_8bit_0_node_20;
    aux_level6_stack_pointer_8bit_0_sp5_5 = aux_level6_stack_pointer_8bit_0_node_21;
    aux_level6_stack_pointer_8bit_0_sp6_6 = aux_level6_stack_pointer_8bit_0_node_22;
    aux_level6_stack_pointer_8bit_0_sp7_7 = aux_level6_stack_pointer_8bit_0_node_23;
    // End IC: LEVEL6_STACK_POINTER_8BIT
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

    // Updating clocks. //

    computeLogic();

    // Writing output data. //
    digitalWrite(led1_1, aux_level6_stack_pointer_8bit_0_sp0);
    digitalWrite(led2_1, aux_level6_stack_pointer_8bit_0_sp1_1);
    digitalWrite(led3_1, aux_level6_stack_pointer_8bit_0_sp2_2);
    digitalWrite(led4_1, aux_level6_stack_pointer_8bit_0_sp3_3);
    digitalWrite(led5_1, aux_level6_stack_pointer_8bit_0_sp4_4);
    digitalWrite(led6_1, aux_level6_stack_pointer_8bit_0_sp5_5);
    digitalWrite(led7_1, aux_level6_stack_pointer_8bit_0_sp6_6);
    digitalWrite(led8_1, aux_level6_stack_pointer_8bit_0_sp7_7);
}
