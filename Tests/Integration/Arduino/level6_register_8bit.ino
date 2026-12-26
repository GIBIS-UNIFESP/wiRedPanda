// ==================================================================== //
// ======= This code was generated automatically by wiRedPanda ======== //
// ==================================================================== //
//
// Target Board: Arduino Mega 2560
// Pin Usage: 19/68 pins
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

/* ========= Outputs ========== */
const int led1_1 = A11;
const int led2_1 = A12;
const int led3_1 = A13;
const int led4_1 = A14;
const int led5_1 = A15;
const int led6_1 = 2;
const int led7_1 = 3;
const int led8_1 = 4;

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
// IC: LEVEL6_REGISTER_8BIT
bool aux_level6_register_8bit_0_q0 = LOW;
bool aux_level6_register_8bit_0_q1_1 = LOW;
bool aux_level6_register_8bit_0_q2_2 = LOW;
bool aux_level6_register_8bit_0_q3_3 = LOW;
bool aux_level6_register_8bit_0_q4_4 = LOW;
bool aux_level6_register_8bit_0_q5_5 = LOW;
bool aux_level6_register_8bit_0_q6_6 = LOW;
bool aux_level6_register_8bit_0_q7_7 = LOW;
bool aux_level6_register_8bit_0_node_0 = LOW;
bool aux_level6_register_8bit_0_node_1 = LOW;
bool aux_level6_register_8bit_0_node_2 = LOW;
bool aux_level6_register_8bit_0_node_3 = LOW;
bool aux_level6_register_8bit_0_node_4 = LOW;
bool aux_level6_register_8bit_0_node_5 = LOW;
bool aux_level6_register_8bit_0_node_6 = LOW;
bool aux_level6_register_8bit_0_node_7 = LOW;
bool aux_level6_register_8bit_0_node_8 = LOW;
bool aux_level6_register_8bit_0_node_9 = LOW;
bool aux_level6_register_8bit_0_node_10 = LOW;
bool aux_level6_register_8bit_0_node_11 = LOW;
bool aux_level6_register_8bit_0_node_12 = LOW;
bool aux_level6_register_8bit_0_node_13 = LOW;
bool aux_level6_register_8bit_0_node_14 = LOW;
bool aux_level6_register_8bit_0_node_15 = LOW;
bool aux_level6_register_8bit_0_node_16 = LOW;
bool aux_level6_register_8bit_0_node_17 = LOW;
bool aux_level6_register_8bit_0_node_18 = LOW;
// IC: Reg0
bool aux_level6_register_8bit_0_reg0_19_q = LOW;
bool aux_level6_register_8bit_0_reg0_19_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_reg0_19_node_0 = LOW;
bool aux_level6_register_8bit_0_reg0_19_node_1 = LOW;
bool aux_level6_register_8bit_0_reg0_19_node_2 = LOW;
bool aux_level6_register_8bit_0_reg0_19_node_3 = LOW;
bool aux_level6_register_8bit_0_reg0_19_mux_4 = LOW;
bool aux_level6_register_8bit_0_reg0_19_not_5 = LOW;
bool aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q = LOW;
bool aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q_next = LOW;
bool aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_1_q = HIGH;
bool aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_1_q_next = HIGH;
bool aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q_last = LOW;
bool aux_level6_register_8bit_0_reg0_19_node_8 = LOW;
bool aux_level6_register_8bit_0_reg0_19_node_9 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg0_19_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg0_19_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg0_19_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg0_19_3 = LOW;
// End IC: Reg0
// IC: Reg1
bool aux_level6_register_8bit_0_reg1_20_q = LOW;
bool aux_level6_register_8bit_0_reg1_20_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_reg1_20_node_0 = LOW;
bool aux_level6_register_8bit_0_reg1_20_node_1 = LOW;
bool aux_level6_register_8bit_0_reg1_20_node_2 = LOW;
bool aux_level6_register_8bit_0_reg1_20_node_3 = LOW;
bool aux_level6_register_8bit_0_reg1_20_mux_4 = LOW;
bool aux_level6_register_8bit_0_reg1_20_not_5 = LOW;
bool aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q = LOW;
bool aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q_next = LOW;
bool aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_1_q = HIGH;
bool aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_1_q_next = HIGH;
bool aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q_last = LOW;
bool aux_level6_register_8bit_0_reg1_20_node_8 = LOW;
bool aux_level6_register_8bit_0_reg1_20_node_9 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg1_20_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg1_20_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg1_20_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg1_20_3 = LOW;
// End IC: Reg1
// IC: Reg2
bool aux_level6_register_8bit_0_reg2_21_q = LOW;
bool aux_level6_register_8bit_0_reg2_21_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_reg2_21_node_0 = LOW;
bool aux_level6_register_8bit_0_reg2_21_node_1 = LOW;
bool aux_level6_register_8bit_0_reg2_21_node_2 = LOW;
bool aux_level6_register_8bit_0_reg2_21_node_3 = LOW;
bool aux_level6_register_8bit_0_reg2_21_mux_4 = LOW;
bool aux_level6_register_8bit_0_reg2_21_not_5 = LOW;
bool aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q = LOW;
bool aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q_next = LOW;
bool aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_1_q = HIGH;
bool aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_1_q_next = HIGH;
bool aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q_last = LOW;
bool aux_level6_register_8bit_0_reg2_21_node_8 = LOW;
bool aux_level6_register_8bit_0_reg2_21_node_9 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg2_21_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg2_21_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg2_21_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg2_21_3 = LOW;
// End IC: Reg2
// IC: Reg3
bool aux_level6_register_8bit_0_reg3_22_q = LOW;
bool aux_level6_register_8bit_0_reg3_22_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_reg3_22_node_0 = LOW;
bool aux_level6_register_8bit_0_reg3_22_node_1 = LOW;
bool aux_level6_register_8bit_0_reg3_22_node_2 = LOW;
bool aux_level6_register_8bit_0_reg3_22_node_3 = LOW;
bool aux_level6_register_8bit_0_reg3_22_mux_4 = LOW;
bool aux_level6_register_8bit_0_reg3_22_not_5 = LOW;
bool aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q = LOW;
bool aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q_next = LOW;
bool aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_1_q = HIGH;
bool aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_1_q_next = HIGH;
bool aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q_last = LOW;
bool aux_level6_register_8bit_0_reg3_22_node_8 = LOW;
bool aux_level6_register_8bit_0_reg3_22_node_9 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg3_22_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg3_22_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg3_22_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg3_22_3 = LOW;
// End IC: Reg3
// IC: Reg4
bool aux_level6_register_8bit_0_reg4_23_q = LOW;
bool aux_level6_register_8bit_0_reg4_23_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_reg4_23_node_0 = LOW;
bool aux_level6_register_8bit_0_reg4_23_node_1 = LOW;
bool aux_level6_register_8bit_0_reg4_23_node_2 = LOW;
bool aux_level6_register_8bit_0_reg4_23_node_3 = LOW;
bool aux_level6_register_8bit_0_reg4_23_mux_4 = LOW;
bool aux_level6_register_8bit_0_reg4_23_not_5 = LOW;
bool aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q = LOW;
bool aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q_next = LOW;
bool aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_1_q = HIGH;
bool aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_1_q_next = HIGH;
bool aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q_last = LOW;
bool aux_level6_register_8bit_0_reg4_23_node_8 = LOW;
bool aux_level6_register_8bit_0_reg4_23_node_9 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg4_23_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg4_23_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg4_23_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg4_23_3 = LOW;
// End IC: Reg4
// IC: Reg5
bool aux_level6_register_8bit_0_reg5_24_q = LOW;
bool aux_level6_register_8bit_0_reg5_24_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_reg5_24_node_0 = LOW;
bool aux_level6_register_8bit_0_reg5_24_node_1 = LOW;
bool aux_level6_register_8bit_0_reg5_24_node_2 = LOW;
bool aux_level6_register_8bit_0_reg5_24_node_3 = LOW;
bool aux_level6_register_8bit_0_reg5_24_mux_4 = LOW;
bool aux_level6_register_8bit_0_reg5_24_not_5 = LOW;
bool aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q = LOW;
bool aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q_next = LOW;
bool aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_1_q = HIGH;
bool aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_1_q_next = HIGH;
bool aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q_last = LOW;
bool aux_level6_register_8bit_0_reg5_24_node_8 = LOW;
bool aux_level6_register_8bit_0_reg5_24_node_9 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg5_24_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg5_24_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg5_24_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg5_24_3 = LOW;
// End IC: Reg5
// IC: Reg6
bool aux_level6_register_8bit_0_reg6_25_q = LOW;
bool aux_level6_register_8bit_0_reg6_25_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_reg6_25_node_0 = LOW;
bool aux_level6_register_8bit_0_reg6_25_node_1 = LOW;
bool aux_level6_register_8bit_0_reg6_25_node_2 = LOW;
bool aux_level6_register_8bit_0_reg6_25_node_3 = LOW;
bool aux_level6_register_8bit_0_reg6_25_mux_4 = LOW;
bool aux_level6_register_8bit_0_reg6_25_not_5 = LOW;
bool aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q = LOW;
bool aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q_next = LOW;
bool aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_1_q = HIGH;
bool aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_1_q_next = HIGH;
bool aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q_last = LOW;
bool aux_level6_register_8bit_0_reg6_25_node_8 = LOW;
bool aux_level6_register_8bit_0_reg6_25_node_9 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg6_25_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg6_25_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg6_25_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg6_25_3 = LOW;
// End IC: Reg6
// IC: Reg7
bool aux_level6_register_8bit_0_reg7_26_q = LOW;
bool aux_level6_register_8bit_0_reg7_26_q_bar_1 = LOW;
bool aux_level6_register_8bit_0_reg7_26_node_0 = LOW;
bool aux_level6_register_8bit_0_reg7_26_node_1 = LOW;
bool aux_level6_register_8bit_0_reg7_26_node_2 = LOW;
bool aux_level6_register_8bit_0_reg7_26_node_3 = LOW;
bool aux_level6_register_8bit_0_reg7_26_mux_4 = LOW;
bool aux_level6_register_8bit_0_reg7_26_not_5 = LOW;
bool aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q = LOW;
bool aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q_next = LOW;
bool aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_1_q = HIGH;
bool aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_1_q_next = HIGH;
bool aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q_inclk = HIGH;
bool aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q_last = LOW;
bool aux_level6_register_8bit_0_reg7_26_node_8 = LOW;
bool aux_level6_register_8bit_0_reg7_26_node_9 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg7_26_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg7_26_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg7_26_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_reg7_26_3 = LOW;
// End IC: Reg7
bool aux_ic_input_level6_register_8bit_0_0 = LOW;
bool aux_ic_input_level6_register_8bit_0_1 = LOW;
bool aux_ic_input_level6_register_8bit_0_2 = LOW;
bool aux_ic_input_level6_register_8bit_0_3 = LOW;
bool aux_ic_input_level6_register_8bit_0_4 = LOW;
bool aux_ic_input_level6_register_8bit_0_5 = LOW;
bool aux_ic_input_level6_register_8bit_0_6 = LOW;
bool aux_ic_input_level6_register_8bit_0_7 = LOW;
bool aux_ic_input_level6_register_8bit_0_8 = LOW;
bool aux_ic_input_level6_register_8bit_0_9 = LOW;
bool aux_ic_input_level6_register_8bit_0_10 = LOW;
// End IC: LEVEL6_REGISTER_8BIT

bool g_sample = true;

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
    // IC: LEVEL6_REGISTER_8BIT
    aux_ic_input_level6_register_8bit_0_0 = input_switch1_val;
    aux_ic_input_level6_register_8bit_0_1 = input_switch2_val;
    aux_ic_input_level6_register_8bit_0_2 = input_switch3_val;
    aux_ic_input_level6_register_8bit_0_3 = input_switch4_val;
    aux_ic_input_level6_register_8bit_0_4 = input_switch5_val;
    aux_ic_input_level6_register_8bit_0_5 = input_switch6_val;
    aux_ic_input_level6_register_8bit_0_6 = input_switch7_val;
    aux_ic_input_level6_register_8bit_0_7 = input_switch8_val;
    aux_ic_input_level6_register_8bit_0_8 = input_switch9_val;
    aux_ic_input_level6_register_8bit_0_9 = input_switch10_val;
    aux_ic_input_level6_register_8bit_0_10 = input_switch11_val;
    aux_level6_register_8bit_0_node_0 = aux_ic_input_level6_register_8bit_0_0;
    aux_level6_register_8bit_0_node_1 = aux_ic_input_level6_register_8bit_0_1;
    aux_level6_register_8bit_0_node_2 = aux_ic_input_level6_register_8bit_0_2;
    aux_level6_register_8bit_0_node_3 = aux_ic_input_level6_register_8bit_0_3;
    aux_level6_register_8bit_0_node_4 = aux_ic_input_level6_register_8bit_0_4;
    aux_level6_register_8bit_0_node_5 = aux_ic_input_level6_register_8bit_0_5;
    aux_level6_register_8bit_0_node_6 = aux_ic_input_level6_register_8bit_0_6;
    aux_level6_register_8bit_0_node_7 = aux_ic_input_level6_register_8bit_0_7;
    aux_level6_register_8bit_0_node_8 = aux_ic_input_level6_register_8bit_0_8;
    aux_level6_register_8bit_0_node_9 = aux_ic_input_level6_register_8bit_0_9;
    aux_level6_register_8bit_0_node_10 = aux_ic_input_level6_register_8bit_0_10;
    // IC: Reg0
    aux_ic_input_level6_register_8bit_0_reg0_19_0 = aux_level6_register_8bit_0_node_0;
    aux_ic_input_level6_register_8bit_0_reg0_19_1 = aux_level6_register_8bit_0_node_8;
    aux_ic_input_level6_register_8bit_0_reg0_19_2 = aux_level6_register_8bit_0_node_9;
    aux_ic_input_level6_register_8bit_0_reg0_19_3 = aux_level6_register_8bit_0_node_10;
    aux_level6_register_8bit_0_reg0_19_node_0 = aux_ic_input_level6_register_8bit_0_reg0_19_0;
    aux_level6_register_8bit_0_reg0_19_node_2 = aux_ic_input_level6_register_8bit_0_reg0_19_2;
    aux_level6_register_8bit_0_reg0_19_node_3 = aux_ic_input_level6_register_8bit_0_reg0_19_3;
    aux_level6_register_8bit_0_reg0_19_node_1 = aux_ic_input_level6_register_8bit_0_reg0_19_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_reg0_19_node_2) == 0) {
        aux_level6_register_8bit_0_reg0_19_mux_4 = aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q;
    } else if ((aux_level6_register_8bit_0_reg0_19_node_2) == 1) {
        aux_level6_register_8bit_0_reg0_19_mux_4 = aux_level6_register_8bit_0_reg0_19_node_0;
    } else {
        aux_level6_register_8bit_0_reg0_19_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_reg0_19_not_5 = !aux_level6_register_8bit_0_reg0_19_node_3;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_1_q_next = aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_1_q;
    if (aux_level6_register_8bit_0_reg0_19_node_1 && !aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q_inclk) { 
        aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q_last;
        aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_reg0_19_not_5) { 
        aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg0_19_not_5; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_reg0_19_node_8 = aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg0_19_node_9 = aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_1_q;
    aux_level6_register_8bit_0_reg0_19_q = aux_level6_register_8bit_0_reg0_19_node_8;
    aux_level6_register_8bit_0_reg0_19_q_bar_1 = aux_level6_register_8bit_0_reg0_19_node_9;
    // End IC: Reg0
    // IC: Reg1
    aux_ic_input_level6_register_8bit_0_reg1_20_0 = aux_level6_register_8bit_0_node_1;
    aux_ic_input_level6_register_8bit_0_reg1_20_1 = aux_level6_register_8bit_0_node_8;
    aux_ic_input_level6_register_8bit_0_reg1_20_2 = aux_level6_register_8bit_0_node_9;
    aux_ic_input_level6_register_8bit_0_reg1_20_3 = aux_level6_register_8bit_0_node_10;
    aux_level6_register_8bit_0_reg1_20_node_0 = aux_ic_input_level6_register_8bit_0_reg1_20_0;
    aux_level6_register_8bit_0_reg1_20_node_2 = aux_ic_input_level6_register_8bit_0_reg1_20_2;
    aux_level6_register_8bit_0_reg1_20_node_3 = aux_ic_input_level6_register_8bit_0_reg1_20_3;
    aux_level6_register_8bit_0_reg1_20_node_1 = aux_ic_input_level6_register_8bit_0_reg1_20_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_reg1_20_node_2) == 0) {
        aux_level6_register_8bit_0_reg1_20_mux_4 = aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q;
    } else if ((aux_level6_register_8bit_0_reg1_20_node_2) == 1) {
        aux_level6_register_8bit_0_reg1_20_mux_4 = aux_level6_register_8bit_0_reg1_20_node_0;
    } else {
        aux_level6_register_8bit_0_reg1_20_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_reg1_20_not_5 = !aux_level6_register_8bit_0_reg1_20_node_3;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_1_q_next = aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_1_q;
    if (aux_level6_register_8bit_0_reg1_20_node_1 && !aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q_inclk) { 
        aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q_last;
        aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_reg1_20_not_5) { 
        aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg1_20_not_5; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_reg1_20_node_8 = aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg1_20_node_9 = aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_1_q;
    aux_level6_register_8bit_0_reg1_20_q = aux_level6_register_8bit_0_reg1_20_node_8;
    aux_level6_register_8bit_0_reg1_20_q_bar_1 = aux_level6_register_8bit_0_reg1_20_node_9;
    // End IC: Reg1
    // IC: Reg2
    aux_ic_input_level6_register_8bit_0_reg2_21_0 = aux_level6_register_8bit_0_node_2;
    aux_ic_input_level6_register_8bit_0_reg2_21_1 = aux_level6_register_8bit_0_node_8;
    aux_ic_input_level6_register_8bit_0_reg2_21_2 = aux_level6_register_8bit_0_node_9;
    aux_ic_input_level6_register_8bit_0_reg2_21_3 = aux_level6_register_8bit_0_node_10;
    aux_level6_register_8bit_0_reg2_21_node_0 = aux_ic_input_level6_register_8bit_0_reg2_21_0;
    aux_level6_register_8bit_0_reg2_21_node_2 = aux_ic_input_level6_register_8bit_0_reg2_21_2;
    aux_level6_register_8bit_0_reg2_21_node_3 = aux_ic_input_level6_register_8bit_0_reg2_21_3;
    aux_level6_register_8bit_0_reg2_21_node_1 = aux_ic_input_level6_register_8bit_0_reg2_21_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_reg2_21_node_2) == 0) {
        aux_level6_register_8bit_0_reg2_21_mux_4 = aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q;
    } else if ((aux_level6_register_8bit_0_reg2_21_node_2) == 1) {
        aux_level6_register_8bit_0_reg2_21_mux_4 = aux_level6_register_8bit_0_reg2_21_node_0;
    } else {
        aux_level6_register_8bit_0_reg2_21_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_reg2_21_not_5 = !aux_level6_register_8bit_0_reg2_21_node_3;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_1_q_next = aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_1_q;
    if (aux_level6_register_8bit_0_reg2_21_node_1 && !aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q_inclk) { 
        aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q_last;
        aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_reg2_21_not_5) { 
        aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg2_21_not_5; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_reg2_21_node_8 = aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg2_21_node_9 = aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_1_q;
    aux_level6_register_8bit_0_reg2_21_q = aux_level6_register_8bit_0_reg2_21_node_8;
    aux_level6_register_8bit_0_reg2_21_q_bar_1 = aux_level6_register_8bit_0_reg2_21_node_9;
    // End IC: Reg2
    // IC: Reg3
    aux_ic_input_level6_register_8bit_0_reg3_22_0 = aux_level6_register_8bit_0_node_3;
    aux_ic_input_level6_register_8bit_0_reg3_22_1 = aux_level6_register_8bit_0_node_8;
    aux_ic_input_level6_register_8bit_0_reg3_22_2 = aux_level6_register_8bit_0_node_9;
    aux_ic_input_level6_register_8bit_0_reg3_22_3 = aux_level6_register_8bit_0_node_10;
    aux_level6_register_8bit_0_reg3_22_node_0 = aux_ic_input_level6_register_8bit_0_reg3_22_0;
    aux_level6_register_8bit_0_reg3_22_node_2 = aux_ic_input_level6_register_8bit_0_reg3_22_2;
    aux_level6_register_8bit_0_reg3_22_node_3 = aux_ic_input_level6_register_8bit_0_reg3_22_3;
    aux_level6_register_8bit_0_reg3_22_node_1 = aux_ic_input_level6_register_8bit_0_reg3_22_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_reg3_22_node_2) == 0) {
        aux_level6_register_8bit_0_reg3_22_mux_4 = aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q;
    } else if ((aux_level6_register_8bit_0_reg3_22_node_2) == 1) {
        aux_level6_register_8bit_0_reg3_22_mux_4 = aux_level6_register_8bit_0_reg3_22_node_0;
    } else {
        aux_level6_register_8bit_0_reg3_22_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_reg3_22_not_5 = !aux_level6_register_8bit_0_reg3_22_node_3;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_1_q_next = aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_1_q;
    if (aux_level6_register_8bit_0_reg3_22_node_1 && !aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q_inclk) { 
        aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q_last;
        aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_reg3_22_not_5) { 
        aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg3_22_not_5; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_reg3_22_node_8 = aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg3_22_node_9 = aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_1_q;
    aux_level6_register_8bit_0_reg3_22_q = aux_level6_register_8bit_0_reg3_22_node_8;
    aux_level6_register_8bit_0_reg3_22_q_bar_1 = aux_level6_register_8bit_0_reg3_22_node_9;
    // End IC: Reg3
    // IC: Reg4
    aux_ic_input_level6_register_8bit_0_reg4_23_0 = aux_level6_register_8bit_0_node_4;
    aux_ic_input_level6_register_8bit_0_reg4_23_1 = aux_level6_register_8bit_0_node_8;
    aux_ic_input_level6_register_8bit_0_reg4_23_2 = aux_level6_register_8bit_0_node_9;
    aux_ic_input_level6_register_8bit_0_reg4_23_3 = aux_level6_register_8bit_0_node_10;
    aux_level6_register_8bit_0_reg4_23_node_0 = aux_ic_input_level6_register_8bit_0_reg4_23_0;
    aux_level6_register_8bit_0_reg4_23_node_2 = aux_ic_input_level6_register_8bit_0_reg4_23_2;
    aux_level6_register_8bit_0_reg4_23_node_3 = aux_ic_input_level6_register_8bit_0_reg4_23_3;
    aux_level6_register_8bit_0_reg4_23_node_1 = aux_ic_input_level6_register_8bit_0_reg4_23_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_reg4_23_node_2) == 0) {
        aux_level6_register_8bit_0_reg4_23_mux_4 = aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q;
    } else if ((aux_level6_register_8bit_0_reg4_23_node_2) == 1) {
        aux_level6_register_8bit_0_reg4_23_mux_4 = aux_level6_register_8bit_0_reg4_23_node_0;
    } else {
        aux_level6_register_8bit_0_reg4_23_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_reg4_23_not_5 = !aux_level6_register_8bit_0_reg4_23_node_3;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_1_q_next = aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_1_q;
    if (aux_level6_register_8bit_0_reg4_23_node_1 && !aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q_inclk) { 
        aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q_last;
        aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_reg4_23_not_5) { 
        aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg4_23_not_5; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_reg4_23_node_8 = aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg4_23_node_9 = aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_1_q;
    aux_level6_register_8bit_0_reg4_23_q = aux_level6_register_8bit_0_reg4_23_node_8;
    aux_level6_register_8bit_0_reg4_23_q_bar_1 = aux_level6_register_8bit_0_reg4_23_node_9;
    // End IC: Reg4
    // IC: Reg5
    aux_ic_input_level6_register_8bit_0_reg5_24_0 = aux_level6_register_8bit_0_node_5;
    aux_ic_input_level6_register_8bit_0_reg5_24_1 = aux_level6_register_8bit_0_node_8;
    aux_ic_input_level6_register_8bit_0_reg5_24_2 = aux_level6_register_8bit_0_node_9;
    aux_ic_input_level6_register_8bit_0_reg5_24_3 = aux_level6_register_8bit_0_node_10;
    aux_level6_register_8bit_0_reg5_24_node_0 = aux_ic_input_level6_register_8bit_0_reg5_24_0;
    aux_level6_register_8bit_0_reg5_24_node_2 = aux_ic_input_level6_register_8bit_0_reg5_24_2;
    aux_level6_register_8bit_0_reg5_24_node_3 = aux_ic_input_level6_register_8bit_0_reg5_24_3;
    aux_level6_register_8bit_0_reg5_24_node_1 = aux_ic_input_level6_register_8bit_0_reg5_24_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_reg5_24_node_2) == 0) {
        aux_level6_register_8bit_0_reg5_24_mux_4 = aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q;
    } else if ((aux_level6_register_8bit_0_reg5_24_node_2) == 1) {
        aux_level6_register_8bit_0_reg5_24_mux_4 = aux_level6_register_8bit_0_reg5_24_node_0;
    } else {
        aux_level6_register_8bit_0_reg5_24_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_reg5_24_not_5 = !aux_level6_register_8bit_0_reg5_24_node_3;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_1_q_next = aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_1_q;
    if (aux_level6_register_8bit_0_reg5_24_node_1 && !aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q_inclk) { 
        aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q_last;
        aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_reg5_24_not_5) { 
        aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg5_24_not_5; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_reg5_24_node_8 = aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg5_24_node_9 = aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_1_q;
    aux_level6_register_8bit_0_reg5_24_q = aux_level6_register_8bit_0_reg5_24_node_8;
    aux_level6_register_8bit_0_reg5_24_q_bar_1 = aux_level6_register_8bit_0_reg5_24_node_9;
    // End IC: Reg5
    // IC: Reg6
    aux_ic_input_level6_register_8bit_0_reg6_25_0 = aux_level6_register_8bit_0_node_6;
    aux_ic_input_level6_register_8bit_0_reg6_25_1 = aux_level6_register_8bit_0_node_8;
    aux_ic_input_level6_register_8bit_0_reg6_25_2 = aux_level6_register_8bit_0_node_9;
    aux_ic_input_level6_register_8bit_0_reg6_25_3 = aux_level6_register_8bit_0_node_10;
    aux_level6_register_8bit_0_reg6_25_node_0 = aux_ic_input_level6_register_8bit_0_reg6_25_0;
    aux_level6_register_8bit_0_reg6_25_node_2 = aux_ic_input_level6_register_8bit_0_reg6_25_2;
    aux_level6_register_8bit_0_reg6_25_node_3 = aux_ic_input_level6_register_8bit_0_reg6_25_3;
    aux_level6_register_8bit_0_reg6_25_node_1 = aux_ic_input_level6_register_8bit_0_reg6_25_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_reg6_25_node_2) == 0) {
        aux_level6_register_8bit_0_reg6_25_mux_4 = aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q;
    } else if ((aux_level6_register_8bit_0_reg6_25_node_2) == 1) {
        aux_level6_register_8bit_0_reg6_25_mux_4 = aux_level6_register_8bit_0_reg6_25_node_0;
    } else {
        aux_level6_register_8bit_0_reg6_25_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_reg6_25_not_5 = !aux_level6_register_8bit_0_reg6_25_node_3;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_1_q_next = aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_1_q;
    if (aux_level6_register_8bit_0_reg6_25_node_1 && !aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q_inclk) { 
        aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q_last;
        aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_reg6_25_not_5) { 
        aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg6_25_not_5; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_reg6_25_node_8 = aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg6_25_node_9 = aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_1_q;
    aux_level6_register_8bit_0_reg6_25_q = aux_level6_register_8bit_0_reg6_25_node_8;
    aux_level6_register_8bit_0_reg6_25_q_bar_1 = aux_level6_register_8bit_0_reg6_25_node_9;
    // End IC: Reg6
    // IC: Reg7
    aux_ic_input_level6_register_8bit_0_reg7_26_0 = aux_level6_register_8bit_0_node_7;
    aux_ic_input_level6_register_8bit_0_reg7_26_1 = aux_level6_register_8bit_0_node_8;
    aux_ic_input_level6_register_8bit_0_reg7_26_2 = aux_level6_register_8bit_0_node_9;
    aux_ic_input_level6_register_8bit_0_reg7_26_3 = aux_level6_register_8bit_0_node_10;
    aux_level6_register_8bit_0_reg7_26_node_0 = aux_ic_input_level6_register_8bit_0_reg7_26_0;
    aux_level6_register_8bit_0_reg7_26_node_2 = aux_ic_input_level6_register_8bit_0_reg7_26_2;
    aux_level6_register_8bit_0_reg7_26_node_3 = aux_ic_input_level6_register_8bit_0_reg7_26_3;
    aux_level6_register_8bit_0_reg7_26_node_1 = aux_ic_input_level6_register_8bit_0_reg7_26_1;
    //Multiplexer
    if ((aux_level6_register_8bit_0_reg7_26_node_2) == 0) {
        aux_level6_register_8bit_0_reg7_26_mux_4 = aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q;
    } else if ((aux_level6_register_8bit_0_reg7_26_node_2) == 1) {
        aux_level6_register_8bit_0_reg7_26_mux_4 = aux_level6_register_8bit_0_reg7_26_node_0;
    } else {
        aux_level6_register_8bit_0_reg7_26_mux_4 = LOW;
    }
    //End of Multiplexer
    aux_level6_register_8bit_0_reg7_26_not_5 = !aux_level6_register_8bit_0_reg7_26_node_3;
    //D FlipFlop
    if (g_sample) {
    aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_1_q_next = aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_1_q;
    if (aux_level6_register_8bit_0_reg7_26_node_1 && !aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q_inclk) { 
        aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q_next = aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q_last;
        aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q_last;
    }
    if (!HIGH || !aux_level6_register_8bit_0_reg7_26_not_5) { 
        aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q_next = !HIGH; //Preset
        aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_1_q_next = !aux_level6_register_8bit_0_reg7_26_not_5; //Clear
    }
    }
    //End of D FlipFlop
    aux_level6_register_8bit_0_reg7_26_node_8 = aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q;
    aux_level6_register_8bit_0_reg7_26_node_9 = aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_1_q;
    aux_level6_register_8bit_0_reg7_26_q = aux_level6_register_8bit_0_reg7_26_node_8;
    aux_level6_register_8bit_0_reg7_26_q_bar_1 = aux_level6_register_8bit_0_reg7_26_node_9;
    // End IC: Reg7
    aux_level6_register_8bit_0_node_11 = aux_level6_register_8bit_0_reg0_19_q;
    aux_level6_register_8bit_0_node_12 = aux_level6_register_8bit_0_reg1_20_q;
    aux_level6_register_8bit_0_node_13 = aux_level6_register_8bit_0_reg2_21_q;
    aux_level6_register_8bit_0_node_14 = aux_level6_register_8bit_0_reg3_22_q;
    aux_level6_register_8bit_0_node_15 = aux_level6_register_8bit_0_reg4_23_q;
    aux_level6_register_8bit_0_node_16 = aux_level6_register_8bit_0_reg5_24_q;
    aux_level6_register_8bit_0_node_17 = aux_level6_register_8bit_0_reg6_25_q;
    aux_level6_register_8bit_0_node_18 = aux_level6_register_8bit_0_reg7_26_q;
    aux_level6_register_8bit_0_q0 = aux_level6_register_8bit_0_node_11;
    aux_level6_register_8bit_0_q1_1 = aux_level6_register_8bit_0_node_12;
    aux_level6_register_8bit_0_q2_2 = aux_level6_register_8bit_0_node_13;
    aux_level6_register_8bit_0_q3_3 = aux_level6_register_8bit_0_node_14;
    aux_level6_register_8bit_0_q4_4 = aux_level6_register_8bit_0_node_15;
    aux_level6_register_8bit_0_q5_5 = aux_level6_register_8bit_0_node_16;
    aux_level6_register_8bit_0_q6_6 = aux_level6_register_8bit_0_node_17;
    aux_level6_register_8bit_0_q7_7 = aux_level6_register_8bit_0_node_18;
    // End IC: LEVEL6_REGISTER_8BIT
}

void commitFlipFlops() {
    // Clocks and data at the end of this tick, for the next one to compare with. //
    aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q_inclk = aux_level6_register_8bit_0_reg0_19_node_1;
    aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q_last = aux_level6_register_8bit_0_reg0_19_mux_4;
    aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q_inclk = aux_level6_register_8bit_0_reg1_20_node_1;
    aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q_last = aux_level6_register_8bit_0_reg1_20_mux_4;
    aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q_inclk = aux_level6_register_8bit_0_reg2_21_node_1;
    aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q_last = aux_level6_register_8bit_0_reg2_21_mux_4;
    aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q_inclk = aux_level6_register_8bit_0_reg3_22_node_1;
    aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q_last = aux_level6_register_8bit_0_reg3_22_mux_4;
    aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q_inclk = aux_level6_register_8bit_0_reg4_23_node_1;
    aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q_last = aux_level6_register_8bit_0_reg4_23_mux_4;
    aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q_inclk = aux_level6_register_8bit_0_reg5_24_node_1;
    aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q_last = aux_level6_register_8bit_0_reg5_24_mux_4;
    aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q_inclk = aux_level6_register_8bit_0_reg6_25_node_1;
    aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q_last = aux_level6_register_8bit_0_reg6_25_mux_4;
    aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q_inclk = aux_level6_register_8bit_0_reg7_26_node_1;
    aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q_last = aux_level6_register_8bit_0_reg7_26_mux_4;
    // All outputs at once. //
    aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q = aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_0_q_next;
    aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_1_q = aux_level6_register_8bit_0_reg0_19_d_flip_flop_7_1_q_next;
    aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q = aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_0_q_next;
    aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_1_q = aux_level6_register_8bit_0_reg1_20_d_flip_flop_7_1_q_next;
    aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q = aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_0_q_next;
    aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_1_q = aux_level6_register_8bit_0_reg2_21_d_flip_flop_7_1_q_next;
    aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q = aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_0_q_next;
    aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_1_q = aux_level6_register_8bit_0_reg3_22_d_flip_flop_7_1_q_next;
    aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q = aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_0_q_next;
    aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_1_q = aux_level6_register_8bit_0_reg4_23_d_flip_flop_7_1_q_next;
    aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q = aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_0_q_next;
    aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_1_q = aux_level6_register_8bit_0_reg5_24_d_flip_flop_7_1_q_next;
    aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q = aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_0_q_next;
    aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_1_q = aux_level6_register_8bit_0_reg6_25_d_flip_flop_7_1_q_next;
    aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q = aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_0_q_next;
    aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_1_q = aux_level6_register_8bit_0_reg7_26_d_flip_flop_7_1_q_next;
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

    // Updating clocks. //

    g_sample = true;
    for (int s = 0; s < 10; s++) { computeLogic(); }
    commitFlipFlops();
    g_sample = false;
    for (int s = 0; s < 10; s++) { computeLogic(); }

    // Writing output data. //
    digitalWrite(led1_1, aux_level6_register_8bit_0_q0);
    digitalWrite(led2_1, aux_level6_register_8bit_0_q1_1);
    digitalWrite(led3_1, aux_level6_register_8bit_0_q2_2);
    digitalWrite(led4_1, aux_level6_register_8bit_0_q3_3);
    digitalWrite(led5_1, aux_level6_register_8bit_0_q4_4);
    digitalWrite(led6_1, aux_level6_register_8bit_0_q5_5);
    digitalWrite(led7_1, aux_level6_register_8bit_0_q6_6);
    digitalWrite(led8_1, aux_level6_register_8bit_0_q7_7);
}
